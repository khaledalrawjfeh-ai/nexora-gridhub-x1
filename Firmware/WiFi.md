**الهدف (Purpose):** توثيق اتصال WiFi الفعلي بالفيرموير — Station Mode بسيط، لا أكثر.

**الوصف (Description):** اتصال WiFi واحد، وضع Station، بيانات دخول ثابتة بالكود المصدري.

**التصميم (Design):**

**الإعداد الفعلي بالكود:**
```
WiFi.mode(WIFI_STA);
WiFi.begin(WIFI_SSID, WIFI_PASS);
while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
```
- `WIFI_SSID` و`WIFI_PASS`: ثوابت نصية بأعلى الملف، **قيمتها الافتراضية الحالية placeholder** (`"YOUR_WIFI_NAME"` / `"YOUR_WIFI_PASSWORD"`) — يجب تعديلها يدوياً قبل الرفع لأي عتاد.
- حلقة الاتصال **حاجبة (blocking)** — الفيرموير لا يفعل أي شيء آخر (لا يخدم السيرفر، لا يشغّل أي منطق) لحين نجاح الاتصال.
- عند النجاح: طباعة IP المحلي عبر Serial فقط (`WiFi.localIP()`) — لا عرض له على الداشبورد نفسه.

**المكونات (Components):** مكتبة `WiFi.h` القياسية المرفقة مع نواة ESP32 Arduino.

**الاعتماديات (Dependencies):** `REST_API.md` (السيرفر يبدأ فقط بعد نجاح هذا الاتصال)، `Security.md` (خطر بيانات الدخول الثابتة بالمصدر).

**القيود (Limitations):**
- **لا إعادة محاولة تلقائية عند انقطاع الاتصال بعد الإقلاع** — لا معالجة لحالة `WiFi.status() != WL_CONNECTED` داخل `loop()` نفسه؛ الفحص فقط أثناء `setup()`.
- **لا وضع Access Point احتياطي** (fallback AP) لو فشل الاتصال بالشبكة المحفوظة.
- بيانات الدخول (SSID/Password) **مكتوبة كنص صريح (cleartext) داخل الكود المصدري** نفسه — لا NVS، لا ملف إعداد منفصل، لا تشفير. راجع `Security.md` للتفصيل الأمني الكامل.
- لا اسم مضيف (`WiFi.setHostname()`) مضبوط — الجهاز يظهر على الشبكة باسمه الافتراضي من نواة ESP32.

**حالة الملف (Status):** الكود مكتوب ومنطقي حسب نمط WiFi.begin القياسي — غير مختبر فعلياً على شبكة حقيقية بهذا المستودع → Needs Experimental Validation. (اختبار منفصل بسيط موجود بـ`firmware/wokwi-validation/step2_wifi_test.ino` على محاكي Wokwi فقط، وليس على عتاد حقيقي.)

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino` (الأسطر 53-54، 330-339), `firmware/wokwi-validation/step2_wifi_test.ino`.
