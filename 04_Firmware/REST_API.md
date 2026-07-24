**الهدف (Purpose):** توثيق نقاط النهاية (endpoints) الفعلية الخمس المطبَّقة بالفيرموير الرئيسي — لا تُخلط مع اختبار المحاكاة المنفصل بـ`wokwi-validation`.

**الوصف (Description):** سيرفر `WebServer server(80)` بسيط، بدون مصادقة، يخدم الداشبورد + 4 نقاط REST.

**التصميم (Design):**

| المسار | Method | الدالة | الوظيفة |
|---|---|---|---|
| `/` | GET | `handleRoot()` | يبث `dashboard.html` من LittleFS مباشرة (`server.streamFile`) — يرجّع HTTP 500 لو الملف غير موجود |
| `/api/spectrum` | GET | `handleSpectrum()` | يشغّل `runSweep()` كاملاً (سويب 10 ترددات)، يرجّع JSON: `frequencies[]`, `magnitude[]` (خام غير مطبَّع), `phase[]`, `identified` (اسم أقرب جهاز محفوظ أو `"unknown"`), `distance` (المسافة الإقليدية، أو `null` لو لا أجهزة محفوظة) |
| `/api/calibrate?name=X` | GET | `handleCalibrate()` | يشغّل `runSweep()` من جديد، ويحفظ البصمة (magnitude **المطبَّعة**، وليست الخام) باسم `name` كمرجع جديد. يرجّع HTTP 400 لو `name` فارغ/مفقود، أو لو `deviceCount >= N_DEVICES_MAX` (8) |
| `/api/devices` | GET | `handleDevicesList()` | يرجّع JSON بقائمة `{id, name}` لكل الأجهزة المحفوظة |
| `/api/device?id=N` | GET | `handleDeviceOne()` | يرجّع تفاصيل بصمة جهاز محدَّد (`name`, `magnitude[]`, `phase[]`) — HTTP 400 لو `id` مفقود، HTTP 404 لو غير موجود |

**ملاحظة تصميمية مهمة (وليست خطأ):** `/api/calibrate` يُغيّر حالة الجهاز (state-mutating — يضيف جهاز جديد للذاكرة) لكنه مُعرَّض عبر GET بدل POST. هذا مقصود لبساطة الاختبار من المتصفح مباشرة بمرحلة POC (يكفي فتح رابط)، وليس ممارسة REST مثالية. أي تحويل لـPOST مستقبلاً هو **تصميم مقترح، غير منفَّذ**.

**تنسيق JSON:** عبر مكتبة `ArduinoJson` (`DynamicJsonDocument`) بأحجام بايت ثابتة مختلفة لكل نقطة — التفاصيل الدقيقة بـ`MemoryManagement.md`.

**المكونات (Components):** `WebServer` (مكتبة Arduino ESP32 القياسية)، `LittleFS` (لملف الداشبورد فقط، وليس لأي بيانات API).

**الاعتماديات (Dependencies):** `Modules.md` (قسم Sweep Orchestration الذي تستدعيه كل نقطة تقريباً)، `firmware/data/dashboard.html` (المستهلك الفعلي لهذه الـAPI حالياً).

**القيود (Limitations):**
- **لا مصادقة ولا تفويض على أي نقطة** — أي جهاز على نفس شبكة WiFi يقدر يستدعي `/api/calibrate` ويكتب فوق بيانات موجودة. راجع `Security.md`.
- لا Rate Limiting.
- لا CORS headers مضبوطة صراحة بالكود — الاعتماد على افتراضيات المكتبة.
- **لا يوجد نظام للحذف** (لا `DELETE /api/device` مثلاً) — الأجهزة المحفوظة تُمسح فقط بإعادة إقلاع اللوحة (تُخزَّن بالذاكرة RAM فقط، وليس LittleFS/NVS — تُفقد كل البصمات عند فقدان الطاقة).
- **ملاحظة توضيحية مهمة:** ملف `firmware/wokwi-validation/step3_webserver_api.ino` يحتوي مسارات مختلفة تماماً (`/status`, `/style.css`, `/app.js`) ببيانات محاكاة فقط، ولا يعكس نقاط النهاية الفعلية أعلاه — كان اختبار مكوّن مبكر منفصل، وليس الفيرموير الحقيقي.

**حالة الملف (Status):** الكود مكتوب ومنطقي — الوظائف لم تُختبر فعلياً بطلبات HTTP حقيقية على عتاد → Needs Experimental Validation.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino` (الأسطر 235-346), `firmware/wokwi-validation/step3_webserver_api.ino`.
