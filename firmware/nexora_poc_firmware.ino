/*
  Nexora GridHub X1 — Single-Channel Proof-of-Concept Firmware
  ==============================================================
  Board:        ESP32-S3 (Arduino core)
  Libraries:    WiFi, WebServer, LittleFS  (all bundled with the ESP32 Arduino core)
                ArduinoJson  (install via Library Manager, v6.x)
                SPI          (bundled)

  What this does
  --------------
  1. Steps AD9833 through a 10-point frequency sweep (10-100 kHz).
  2. At each step, samples the voltage sensor (ZMPT101B) and current sensor
     channels, runs a Goertzel filter tuned to that exact frequency, and
     computes the complex impedance Z = V / I.
  3. Builds a 10-point (magnitude, phase) "fingerprint" for whatever is
     plugged in.
  4. Compares that fingerprint against reference fingerprints you save
     yourself (one per known appliance) using nearest-neighbour matching.
  5. Serves a small REST API + the dashboard (from LittleFS) so you can
     watch this live from a phone, tablet, or laptop on the same WiFi.

  IMPORTANT — read before wiring anything
  ----------------------------------------
  - This firmware assumes a LOW-VOLTAGE, ISOLATED test bench (an isolation
    transformer stepping mains down to ~12-24V AC feeding simple test loads).
    Do NOT connect this directly to your home's 220V wiring. See the safety
    section in the reference doc / earlier discussion before ever moving to
    a mains-connected design, and do that step only under supervision.
  - Pin numbers below are PLACEHOLDERS. Confirm them against your exact
    ESP32-S3 board's pinout diagram before wiring — boards vary.
  - This sketch has not been hardware-tested by Claude (no ESP32 toolchain
    in this environment) — treat it as a carefully-written starting point,
    read through it before flashing, and expect to tune constants
    (settling time, ADC scaling, sample count) against your real hardware.

  Folder layout expected by the Arduino IDE:
    nexora_poc_firmware/
      nexora_poc_firmware.ino   <- this file
      data/
        dashboard.html          <- upload separately via "ESP32 LittleFS Data Upload"
*/

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <math.h>

// ---------------------------------------------------------------------
// Configuration — edit these for your setup
// ---------------------------------------------------------------------
static const char* WIFI_SSID = "YOUR_WIFI_NAME";
static const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// AD9833 (SPI signal generator)
static const int PIN_AD9833_CS  = 5;    // any free GPIO, active-low chip select
// SPI SCK/MOSI use the board's default hardware SPI pins (see your board's pinout)

// Sensor inputs — must be ADC1-capable pins on the ESP32-S3 (WiFi uses ADC2)
static const int PIN_ADC_VOLTAGE = 1;   // ZMPT101B output
static const int PIN_ADC_CURRENT = 2;   // current sensor output

static const double AD9833_MCLK_HZ = 25000000.0;  // crystal on your AD9833 module — confirm on the PCB

static const int    N_FREQS       = 10;
static const float  SWEEP_FREQS[N_FREQS] = {
  10000, 20000, 30000, 40000, 50000, 60000, 70000, 80000, 90000, 100000
};

static const int    N_SAMPLES        = 200;     // samples per Goertzel measurement window
static const float  ADC_SAMPLE_RATE  = 400000.0; // Hz — approximate; see note in sampleVI()
static const int    SETTLING_MS      = 2;        // wait after changing frequency, before sampling

static const int    N_DEVICES_MAX = 8;

// ---------------------------------------------------------------------
// AD9833 driver — Direct Digital Synthesis signal generator
// ---------------------------------------------------------------------
void ad9833WriteRegister(uint16_t value) {
  digitalWrite(PIN_AD9833_CS, LOW);
  SPI.transfer16(value);
  digitalWrite(PIN_AD9833_CS, HIGH);
}

void ad9833SetFrequency(float freqHz) {
  // 28-bit frequency register: freqReg = freq * 2^28 / MCLK
  uint32_t freqReg = (uint32_t)((freqHz * 268435456.0) / AD9833_MCLK_HZ); // 2^28 = 268435456
  uint16_t lsb = (uint16_t)(freqReg & 0x3FFF) | 0x4000;         // FREQ0 register, lower 14 bits
  uint16_t msb = (uint16_t)((freqReg >> 14) & 0x3FFF) | 0x4000; // FREQ0 register, upper 14 bits

  ad9833WriteRegister(0x2100); // control reg: reset=1, select FREQ0, 14-bit load
  ad9833WriteRegister(lsb);
  ad9833WriteRegister(msb);
  ad9833WriteRegister(0x2000); // control reg: reset=0, sine wave output enabled
}

void ad9833Init() {
  pinMode(PIN_AD9833_CS, OUTPUT);
  digitalWrite(PIN_AD9833_CS, HIGH);
  SPI.begin(); // uses default hardware SPI pins for your board
  ad9833WriteRegister(0x2100); // hold in reset until first frequency is set
}

// ---------------------------------------------------------------------
// Goertzel algorithm — extracts one known frequency component cheaply
// ---------------------------------------------------------------------
void goertzel(const float* samples, int n, float targetFreq, float fs,
              float* outRe, float* outIm) {
  float k = 0.5f + (n * targetFreq / fs);
  float w = (2.0f * PI / n) * k;
  float coeff = 2.0f * cosf(w);
  float q0 = 0, q1 = 0, q2 = 0;

  for (int i = 0; i < n; i++) {
    q0 = coeff * q1 - q2 + samples[i];
    q2 = q1;
    q1 = q0;
  }
  *outRe = q1 - q2 * cosf(w);
  *outIm = q2 * sinf(w);
}

// ---------------------------------------------------------------------
// Sampling — reads both channels in an alternating (round-robin) loop
// ---------------------------------------------------------------------
// The ESP32's ADC cannot read two channels at the true same instant, so
// there is a small, FIXED, known delay between a voltage sample and the
// current sample taken right after it. We correct for that fixed delay
// as a phase rotation after the Goertzel step (see runSweep()) instead
// of pretending it does not exist.
static float vBuf[N_SAMPLES];
static float iBuf[N_SAMPLES];

void sampleVI() {
  for (int i = 0; i < N_SAMPLES; i++) {
    vBuf[i] = (float)analogRead(PIN_ADC_VOLTAGE);
    iBuf[i] = (float)analogRead(PIN_ADC_CURRENT);
  }
  // Remove DC bias from each channel — analogRead on an AC-coupled sensor
  // sits around a bias midpoint (commonly ~1.65V / half of 3.3V), and that
  // DC term would otherwise leak into the Goertzel result.
  float vMean = 0, iMean = 0;
  for (int i = 0; i < N_SAMPLES; i++) { vMean += vBuf[i]; iMean += iBuf[i]; }
  vMean /= N_SAMPLES; iMean /= N_SAMPLES;
  for (int i = 0; i < N_SAMPLES; i++) { vBuf[i] -= vMean; iBuf[i] -= iMean; }
}

// ---------------------------------------------------------------------
// Complex impedance
// ---------------------------------------------------------------------
void complexDivide(float Vr, float Vi, float Ir, float Ii, float* Zr, float* Zi) {
  float denom = Ir * Ir + Ii * Ii;
  if (denom < 1e-6f) denom = 1e-6f; // guard against near-zero current reading
  *Zr = (Vr * Ir + Vi * Ii) / denom;
  *Zi = (Vi * Ir - Vr * Ii) / denom;
}

// ---------------------------------------------------------------------
// Fingerprint storage + nearest-neighbour matching
// ---------------------------------------------------------------------
struct DeviceProfile {
  String name;
  float mag[N_FREQS];
  float phase[N_FREQS];
};
DeviceProfile devices[N_DEVICES_MAX];
int deviceCount = 0;

void normalizeVector(float* v, int n) {
  float norm = 0;
  for (int i = 0; i < n; i++) norm += v[i] * v[i];
  norm = sqrtf(norm);
  if (norm < 1e-6f) norm = 1e-6f;
  for (int i = 0; i < n; i++) v[i] /= norm;
}

// Returns best match index, or -1 if no references saved. Writes the
// (already-normalized) distance to the best match into *outDistance.
int identifyDevice(const float* mag, const float* phase, float* outDistance) {
  if (deviceCount == 0) { *outDistance = -1; return -1; }
  float best = 1e9f; int bestIdx = -1;
  for (int d = 0; d < deviceCount; d++) {
    float dist = 0;
    for (int k = 0; k < N_FREQS; k++) {
      float dm = mag[k] - devices[d].mag[k];
      float dp = phase[k] - devices[d].phase[k];
      dist += dm * dm + dp * dp;
    }
    if (dist < best) { best = dist; bestIdx = d; }
  }
  *outDistance = best;
  return bestIdx;
}

// ---------------------------------------------------------------------
// Sweep — steps through every test frequency and builds one fingerprint
// ---------------------------------------------------------------------
static float lastMagRaw[N_FREQS];     // raw |Z|, kept for display (not normalized)
static float lastPhase[N_FREQS];
static float lastMagNorm[N_FREQS];    // normalized copy, used for matching

void runSweep() {
  const float dt = 1.0f / ADC_SAMPLE_RATE; // fixed, known offset between a V read and the I read taken right after it

  for (int f = 0; f < N_FREQS; f++) {
    ad9833SetFrequency(SWEEP_FREQS[f]);
    delay(SETTLING_MS);
    sampleVI();

    float Vr, Vi, Ir, Ii;
    goertzel(vBuf, N_SAMPLES, SWEEP_FREQS[f], ADC_SAMPLE_RATE, &Vr, &Vi);
    goertzel(iBuf, N_SAMPLES, SWEEP_FREQS[f], ADC_SAMPLE_RATE, &Ir, &Ii);

    // Correct the current reading's phase for the fixed V->I sampling delay
    float correction = 2.0f * PI * SWEEP_FREQS[f] * dt;
    float cosC = cosf(correction), sinC = sinf(correction);
    float IrCorrected = Ir * cosC - Ii * sinC;
    float IiCorrected = Ir * sinC + Ii * cosC;

    float Zr, Zi;
    complexDivide(Vr, Vi, IrCorrected, IiCorrected, &Zr, &Zi);

    lastMagRaw[f] = sqrtf(Zr * Zr + Zi * Zi);
    lastPhase[f]  = atan2f(Zi, Zr);
  }

  memcpy(lastMagNorm, lastMagRaw, sizeof(lastMagRaw));
  normalizeVector(lastMagNorm, N_FREQS);
}

// ---------------------------------------------------------------------
// Web server
// ---------------------------------------------------------------------
WebServer server(80);

void handleRoot() {
  File f = LittleFS.open("/dashboard.html", "r");
  if (!f) { server.send(500, "text/plain", "dashboard.html not found in LittleFS"); return; }
  server.streamFile(f, "text/html");
  f.close();
}

void handleSpectrum() {
  runSweep();
  float distance;
  int match = identifyDevice(lastMagNorm, lastPhase, &distance);

  DynamicJsonDocument doc(1536);
  JsonArray freqArr  = doc.createNestedArray("frequencies");
  JsonArray magArr   = doc.createNestedArray("magnitude");
  JsonArray phaseArr = doc.createNestedArray("phase");
  for (int i = 0; i < N_FREQS; i++) {
    freqArr.add(SWEEP_FREQS[i]);
    magArr.add(lastMagRaw[i]);
    phaseArr.add(lastPhase[i]);
  }
  doc["identified"] = (match >= 0) ? devices[match].name : "unknown";
  doc["distance"]   = (match >= 0) ? distance : nullptr;

  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleCalibrate() {
  if (!server.hasArg("name") || server.arg("name").length() == 0) {
    server.send(400, "text/plain", "missing ?name=");
    return;
  }
  if (deviceCount >= N_DEVICES_MAX) {
    server.send(400, "text/plain", "reference storage full");
    return;
  }
  runSweep();
  DeviceProfile& d = devices[deviceCount];
  d.name = server.arg("name");
  memcpy(d.mag, lastMagNorm, sizeof(lastMagNorm)); // store the normalized shape
  memcpy(d.phase, lastPhase, sizeof(lastPhase));
  deviceCount++;
  server.send(200, "text/plain", "saved");
}

void handleDevicesList() {
  DynamicJsonDocument doc(512);
  JsonArray arr = doc.createNestedArray("devices");
  for (int i = 0; i < deviceCount; i++) {
    JsonObject o = arr.createNestedObject();
    o["id"] = i;
    o["name"] = devices[i].name;
  }
  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleDeviceOne() {
  if (!server.hasArg("id")) { server.send(400, "text/plain", "missing ?id="); return; }
  int id = server.arg("id").toInt();
  if (id < 0 || id >= deviceCount) { server.send(404, "text/plain", "no such device"); return; }

  DynamicJsonDocument doc(1024);
  doc["name"] = devices[id].name;
  JsonArray magArr = doc.createNestedArray("magnitude");
  JsonArray phaseArr = doc.createNestedArray("phase");
  for (int i = 0; i < N_FREQS; i++) {
    magArr.add(devices[id].mag[i]);
    phaseArr.add(devices[id].phase[i]);
  }
  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

// ---------------------------------------------------------------------
// Setup / loop
// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(300);

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed — did you upload the data/ folder?");
  }

  ad9833Init();

  analogReadResolution(12); // 0-4095

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected. Open http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/api/spectrum", handleSpectrum);
  server.on("/api/calibrate", handleCalibrate);
  server.on("/api/devices", handleDevicesList);
  server.on("/api/device", handleDeviceOne);
  server.begin();
}

void loop() {
  server.handleClient();
}
