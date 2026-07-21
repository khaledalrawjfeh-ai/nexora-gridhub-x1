/*
  Nexora GridHub X1 — ESP32 Web Server + Dashboard + REST API
  ================================================================================
  الحالة: Component Test 3 (نسخة محسّنة) — قيم محاكاة، بانتظار الحساسات الحقيقية.

  الفصل المنطقي بين الملفات (HTML/CSS/JS) محفوظ عبر مسارات منفصلة بأنواع
  محتوى صحيحة، رغم إنها مخزّنة كنصوص PROGMEM بدل ملفات LittleFS منفصلة —
  السبب: Wokwi ما بيدعم رفع مجلد data/ عبر واجهته (بعكس Arduino IDE الحقيقي).
  الفيرموير الحقيقي لاحقاً يستخدم LittleFS فعلي بملفات منفصلة حقيقية.

  المكتبات المطلوبة: ولا وحدة إضافية — WiFi, WebServer, time.h كلها
  مرفقة أصلاً مع دعم لوحة ESP32. تم تعمّد إزالة الاعتماد على ArduinoJson
  عشان نتجنب مشاكل تثبيت المكتبات على Wokwi.

  البورد: ESP32-S3 — https://wokwi.com/projects/new/esp32-s3
*/

#include <WiFi.h>
#include <WebServer.h>
#include <time.h>
#include <math.h>
// ملاحظة: ما عاد نحتاج ArduinoJson — الـJSON مسطّح وبسيط، فبنيناه يدوياً
// تحت (buildStatusJson) — هيك نتجنب أي مشكلة تثبيت مكتبات على Wokwi.

// ---------------------------------------------------------------------
// إعدادات
// ---------------------------------------------------------------------
const char* WIFI_SSID = "Wokwi-GUEST";   // شبكة المحاكاة فقط — غيّرها على العتاد الحقيقي
const char* WIFI_PASS = "";
const char* NTP_SERVER = "pool.ntp.org";

WebServer server(80);

// ---------------------------------------------------------------------
// محرك البيانات المحاكاة — سيُستبدل لاحقاً بقراءات AIS الحقيقية
// دون تغيير شكل الـJSON أو الداشبورد (هذا كامل سبب فصلهما بهذا الشكل)
// ---------------------------------------------------------------------
const char* SIMULATED_DEVICES[] = {"Iron", "Fan", "Kettle", "Refrigerator"};
const int   NUM_SIMULATED_DEVICES = 4;

struct SimulatedReading {
  float voltage, current, power, powerFactor, phaseAngle, frequency;
  String deviceName;
  int confidence;
};

SimulatedReading getSimulatedReading() {
  float t = millis() / 1000.0f;
  SimulatedReading r;
  r.voltage     = 230.0f + 2.5f * sinf(t * 0.3f);
  r.current     = 5.0f + 0.3f * sinf(t * 0.5f + 1.0f);
  r.powerFactor = 0.96f + 0.02f * sinf(t * 0.2f);
  r.power       = r.voltage * r.current * r.powerFactor;
  r.phaseAngle  = 2.0f + 1.5f * sinf(t * 0.4f);
  r.frequency   = 50.0f + 0.02f * sinf(t * 0.1f);
  // يبدّل الجهاز "المتعرَّف عليه" كل ~8 ثواني، لمحاكاة تبدّل الأحمال —
  // لاحقاً هذا السطر وحده يُستبدل بنتيجة identifyDevice() الحقيقية
  r.deviceName  = SIMULATED_DEVICES[(millis() / 8000) % NUM_SIMULATED_DEVICES];
  r.confidence  = 90 + (int)(7.0f * sinf(t * 0.15f));
  return r;
}

String getIsoTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 100)) {
    // NTP لسا ما تزامن — نرجع وقت التشغيل النسبي بدل ما نفشل
    char buf[24];
    snprintf(buf, sizeof(buf), "uptime+%lums", millis());
    return String(buf);
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);
  return String(buf);
}

// ---------------------------------------------------------------------
// dashboard.html — الهيكل بس، بدون تنسيق أو منطق (مفصولين بمساراتهم)
// ---------------------------------------------------------------------
const char PAGE_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="ar" dir="rtl">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Nexora GridHub X1 — Live Status</title>
  <link rel="stylesheet" href="/style.css">
</head>
<body>
  <h1><span class="dot" id="statusDot"></span>Nexora GridHub X1 — Live Status</h1>
  <p class="sub">Simulated data — real AIS pipeline connects here later</p>
  <div class="grid" id="grid"></div>
  <p class="footer" id="lastUpdate">—</p>
  <script src="/app.js"></script>
</body>
</html>
)HTML";

// ---------------------------------------------------------------------
// style.css — تصميم منفصل تماماً عن المنطق والبنية
// ---------------------------------------------------------------------
const char PAGE_CSS[] PROGMEM = R"CSS(
:root{
  --bg:#0B1420; --panel:#121D2E; --line:#1E2E44;
  --text:#E7EDF5; --sub:#7C8AA0; --accent:#4FA8E0; --good:#45C48A;
}
*{box-sizing:border-box;}
body{background:var(--bg); color:var(--text); font-family:-apple-system,Segoe UI,Roboto,sans-serif; margin:0; padding:18px;}
h1{font-size:16px; display:flex; align-items:center; gap:8px; margin:0 0 4px;}
.sub{font-size:12px; color:var(--sub); margin:0 0 16px;}
.dot{width:9px; height:9px; border-radius:50%; background:var(--good); box-shadow:0 0 6px 1px #45C48A80;}
.grid{display:grid; grid-template-columns:repeat(auto-fill,minmax(150px,1fr)); gap:10px;}
.card{background:var(--panel); border:1px solid var(--line); border-radius:8px; padding:12px;}
.label{font-size:11px; color:var(--sub); text-transform:uppercase; letter-spacing:.05em; margin-bottom:6px;}
.value{font-family:ui-monospace,monospace; font-size:19px; font-weight:600;}
.footer{margin-top:16px; font-size:11px; color:var(--sub); font-family:ui-monospace,monospace;}
)CSS";

// ---------------------------------------------------------------------
// app.js — منطق الجلب والعرض فقط، بدون أي HTML أو CSS مدمج
// ---------------------------------------------------------------------
const char PAGE_JS[] PROGMEM = R"JS(
const fields = [
  ["status","Status"], ["voltage","Voltage (V)"], ["current","Current (A)"],
  ["power","Power (W)"], ["powerFactor","Power Factor"], ["phase","Phase (°)"],
  ["frequency","Frequency (Hz)"], ["device","Device"], ["confidence","Confidence (%)"]
];

const grid = document.getElementById('grid');
fields.forEach(([key])=>{
  const div = document.createElement('div');
  div.className = 'card';
  div.innerHTML = `<div class="label">${key}</div><div class="value" id="v_${key}">—</div>`;
  grid.appendChild(div);
});

async function poll(){
  try{
    const res = await fetch('/status');
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    fields.forEach(([key])=>{
      const el = document.getElementById('v_'+key);
      if (el) el.textContent = data[key];
    });
    document.getElementById('lastUpdate').textContent = 'last update: ' + data.lastUpdate;
    document.getElementById('statusDot').style.background = 'var(--good)';
  }catch(e){
    document.getElementById('statusDot').style.background = '#E0A83E';
    console.error('poll failed:', e);
  }
}
poll();
setInterval(poll, 1000);
)JS";

// ---------------------------------------------------------------------
// Route handlers
// ---------------------------------------------------------------------
void handleRoot()   { server.send_P(200, "text/html", PAGE_HTML); }
void handleCss()    { server.send_P(200, "text/css", PAGE_CSS); }
void handleJs()     { server.send_P(200, "text/javascript", PAGE_JS); }

// بناء JSON يدوي بدون أي مكتبة خارجية — آمن هون لأن كل القيم إما أرقام
// (ما فيها أي احتمال تحتوي على علامات اقتباس) أو نصوص بسيطة نتحكم فيها
// نحن (device name, timestamp) — لو لاحقاً صار في نص من مصدر خارجي غير
// موثوق، لازم عندها escaping صحيح أو الرجوع لمكتبة JSON حقيقية.
String buildStatusJson() {
  SimulatedReading r = getSimulatedReading();
  String json = "{";
  json += "\"status\":\"online\",";
  json += "\"voltage\":"     + String(r.voltage, 1)     + ",";
  json += "\"current\":"     + String(r.current, 2)     + ",";
  json += "\"power\":"       + String(r.power, 0)        + ",";
  json += "\"powerFactor\":" + String(r.powerFactor, 2)  + ",";
  json += "\"phase\":"       + String(r.phaseAngle, 1)   + ",";
  json += "\"frequency\":"   + String(r.frequency, 2)    + ",";
  json += "\"device\":\""    + r.deviceName + "\",";
  json += "\"confidence\":"  + String(r.confidence)      + ",";
  json += "\"lastUpdate\":\""+ getIsoTimestamp() + "\"";
  json += "}";
  return json;
}

void handleStatus() {
  server.send(200, "application/json", buildStatusJson());
}

void handleNotFound() {
  server.send(404, "application/json", "{\"error\":\"not_found\"}");
}

// ---------------------------------------------------------------------
// WiFi + NTP + Setup / loop
// ---------------------------------------------------------------------
bool connectWiFi() {
  Serial.print("جاري الاتصال بـ WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi متصل — http://" + WiFi.localIP().toString());
    return true;
  }
  Serial.println("\n❌ فشل اتصال WiFi");
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (!connectWiFi()) {
    Serial.println("لن يبدأ السيرفر بدون WiFi — تحقق من SSID/PASS");
    return;
  }

  configTime(0, 0, NTP_SERVER); // UTC، بدون فرق توقيت — Wokwi عنده إنترنت حقيقي فعلاً

  server.on("/", handleRoot);
  server.on("/style.css", handleCss);
  server.on("/app.js", handleJs);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.println("السيرفر شغّال. المسارات: / , /style.css , /app.js , /status");
}

void loop() {
  server.handleClient();
}
