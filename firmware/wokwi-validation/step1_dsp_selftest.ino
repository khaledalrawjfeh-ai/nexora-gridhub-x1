/*
  Nexora GridHub X1 — Phase 0 Step 1: Self-Test (DSP Math Only)
  ================================================================
  لا يحتاج أي عتاد أو توصيل — بورد ESP32 فاضي على Wokwi كافي.

  الفكرة: نولّد إشارتين اصطناعيتين (v و i) بمعادلة sin() معروفة سلفاً،
  بدل ما ناخذهم من ADC حقيقي، ونشغّل عليهم نفس دوال Goertzel والقسمة
  المركّبة من الفيرموير الحقيقي. لو الأرقام طلعت متوقعة، معناها
  الرياضيات نفسها صحيحة.
*/

#include <math.h>

const int   N        = 200;
const float FS        = 400000.0;   // نفس معدل العينات المفترض بالفيرموير الحقيقي
const float TEST_FREQ = 50000.0;    // نختبر عند 50 كيلوهرتز (نقطة وسط الـsweep)

// ---------- نفس دالتي goertzel وcomplexDivide من الفيرموير الحقيقي، بدون أي تغيير ----------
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

void complexDivide(float Vr, float Vi, float Ir, float Ii, float* Zr, float* Zi) {
  float denom = Ir * Ir + Ii * Ii;
  if (denom < 1e-6f) denom = 1e-6f;
  *Zr = (Vr * Ir + Vi * Ii) / denom;
  *Zi = (Vi * Ir - Vr * Ii) / denom;
}

// ---------- توليد إشارة اصطناعية معروفة: sin بسعة وطور محددين ----------
void generateSynthetic(float* buf, int n, float freq, float fs, float amplitude, float phaseRad) {
  for (int i = 0; i < n; i++) {
    buf[i] = amplitude * sinf(2.0f * PI * freq * i / fs + phaseRad);
  }
}

void runCase(const char* label, float vAmp, float iAmp, float iPhaseShift, float expectedMagApprox, float expectedPhaseDeg) {
  static float v[N], iBuf[N];
  generateSynthetic(v, N, TEST_FREQ, FS, vAmp, 0.0f);
  generateSynthetic(iBuf, N, TEST_FREQ, FS, iAmp, iPhaseShift);

  float Vr, Vi, Ir, Ii;
  goertzel(v, N, TEST_FREQ, FS, &Vr, &Vi);
  goertzel(iBuf, N, TEST_FREQ, FS, &Ir, &Ii);

  float Zr, Zi;
  complexDivide(Vr, Vi, Ir, Ii, &Zr, &Zi);

  float mag   = sqrtf(Zr * Zr + Zi * Zi);
  float phase = atan2f(Zi, Zr) * 180.0f / PI;

  Serial.println("---------------------------------------");
  Serial.print("الحالة: "); Serial.println(label);
  Serial.print("المقدار المحسوب |Z| = "); Serial.print(mag, 3);
  Serial.print("   (المتوقع تقريباً: "); Serial.print(expectedMagApprox, 3); Serial.println(")");
  Serial.print("الزاوية المحسوبة ∠Z = "); Serial.print(phase, 1);
  Serial.print(" درجة   (المتوقعة: "); Serial.print(expectedPhaseDeg, 1); Serial.println(" درجة)");

  float phaseError = fabsf(phase - expectedPhaseDeg);
  bool pass = (fabsf(mag - expectedMagApprox) < 0.05f * expectedMagApprox + 0.05f) && (phaseError < 5.0f);
  Serial.println(pass ? "✅ ناجح (ضمن هامش خطأ معقول)" : "❌ فاشل — راجع المعادلة");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=========================================");
  Serial.println("Nexora Phase 0 — DSP Self-Test");
  Serial.println("=========================================");

  // الحالة 1: حمل مقاوم بحت — V وI بنفس الطور تماماً (فرق طور = 0)
  // V سعته 1.0، I سعته 0.5 → المتوقع |Z| = 1.0/0.5 = 2.0، والزاوية 0 درجة
  runCase("مقاوم بحت (سخان)", 1.0f, 0.5f, 0.0f, 2.0f, 0.0f);

  // الحالة 2: حمل حثي — الفولت سابق التيار بـ90 درجة (π/2 راديان)
  // نفس المقادير، بس التيار متأخر 90 درجة عن الفولت
  runCase("حثي بحت (موتور)", 1.0f, 0.5f, -PI/2.0f, 2.0f, 90.0f);

  // الحالة 3: حمل سعوي — الفولت متأخر عن التيار بـ90 درجة
  runCase("سعوي بحت (LED driver)", 1.0f, 0.5f, +PI/2.0f, 2.0f, -90.0f);

  Serial.println("=========================================");
  Serial.println("انتهى الاختبار. راجع النتائج فوق.");
}

void loop() {
  // مافي شي هون — الاختبار بيصير مرة وحدة بالـsetup()
}
