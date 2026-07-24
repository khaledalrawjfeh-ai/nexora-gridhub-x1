# Purpose
توثيق تفصيلي لكل حالة اختبار فعلية موجودة بـ`docs/testing-summary.md`، بنتائجها الحرفية كما هي مسجَّلة — بدون أي رقم أو نتيجة مُضافة أو مُقرَّبة.

# Overview
3 حالات اختبار منفَّذة فعلياً (محاكاة Wokwi)، و3 حالات غير منفَّذة (بانتظار عتاد حقيقي) — كلها منقولة حرفياً من `docs/testing-summary.md`، المصدر الوحيد لهذه الأرقام.

# Technical Details

**الحالات المنفَّذة فعلياً:**

| # | الاختبار | الملف | النتيجة الفعلية المسجَّلة | الحالة |
|---|---|---|---|---|
| 1 | DSP Self-Test (Goertzel + القسمة المركّبة) | `firmware/wokwi-validation/step1_dsp_selftest.ino` | 3/3 حالات ناجحة: مقاوم (0.0°)، حثي (89.1° بدل 90.0° المتوقَّعة)، سعوي (-90.9° بدل -90.0° المتوقَّعة) — الانحراف موثَّق كضمن هامش scalloping loss المتوقع لخوارزمية Goertzel | ✅ Verified by Simulation |
| 2 | WiFi Connection | `firmware/wokwi-validation/step2_wifi_test.ino` | اتصال ناجح؛ عنوان IP وقيمة RSSI ظهرا بشكل صحيح | ✅ Verified by Simulation |
| 3 | Web Server + REST API + Dashboard (مسارات محاكاة) | `firmware/wokwi-validation/step3_webserver_api.ino` | WiFi اتصل بعنوان `10.10.0.2`؛ كل المسارات (`/`, `/style.css`, `/app.js`, `/status`) سجّلت وشغّلت بدون أعطال | ✅ Verified by Simulation |

**الحالات غير المنفَّذة (بانتظار العتاد):**

| الاختبار | السبب المسجَّل | الحالة |
|---|---|---|
| دائرة AD9833 + MCP6022 + الفلتر على عتاد فعلي | Wokwi لا يدعم محاكاة فيزيائية حقيقية لهذه الشرائح (نص صريح بـ`docs/testing-summary.md`) | Needs Experimental Validation |
| معايرة ZMPT101B / SCT-013 الفعلية | تعتمد على العيّنة الفعلية المُشتراة | Needs Experimental Validation |
| تمييز AIS لأجهزة كهربائية حقيقية (الهدف الأساسي للمشروع) | يحتاج حقن إشارة فعلي على حمل كهربائي حقيقي | Needs Experimental Validation |

# Components
`firmware/wokwi-validation/step1_dsp_selftest.ino`, `firmware/wokwi-validation/step2_wifi_test.ino`, `firmware/wokwi-validation/step3_webserver_api.ino`.

# Current Implementation
كل الحالات أعلاه (منفَّذة وغير منفَّذة) منقولة حرفياً من `docs/testing-summary.md` — لا حالة اختبار واحدة أُضيفت أو افتُرضت خارج ذلك الملف.

# Dependencies
`docs/testing-summary.md` (المصدر الحرفي الوحيد لكل رقم/نتيجة بهذا الملف)، `06_Testing/UnitTesting.md`، `06_Testing/IntegrationTesting.md`.

# Limitations
- الانحراف الملاحَظ بالحالة الحثية (89.1° بدل 90.0°) والسعوية (-90.9° بدل -90.0°) موسوم بـ`docs/testing-summary.md` كـ"ضمن هامش scalloping loss المتوقع" — هذا تفسير موجود بالمصدر نفسه، وليس استنتاجاً مضافاً هنا؛ لا قياس تجريبي إضافي يؤكد حجم هذا الهامش رقمياً بأي مكان آخر بالمستودع.
- الحالة الثالثة (Web Server) تختبر مسارات محاكاة (`/status`, `/style.css`, `/app.js`) مختلفة تماماً عن مسارات REST API الحقيقية المستخدَمة بالمنتج النهائي — موثَّق بالتفصيل بـ`06_Testing/IntegrationTesting.md`.
- 3 من أصل 6 حالات إجمالية (نصف الحالات الموثَّقة) لم تُنفَّذ بعد وتشمل الهدف الأساسي للمشروع نفسه.

# Future Work
حسب `docs/testing-summary.md`: كل ملف بـ`firmware/wokwi-validation/` قابل لإعادة التشغيل مباشرة (لصقه على `https://wokwi.com/projects/new/esp32-s3`) لإعادة التحقق من نفس النتائج. تنفيذ الحالات الثلاث غير المنفَّذة يتطلب توفر عتاد فعلي حسب `03_Hardware/HardwareValidationPlan.md`.

# Status
3/6 حالات موثَّقة ✅ Verified by Simulation، 3/6 حالات Needs Experimental Validation.

# Repository Traceability
كل صف بالجدولين أعلاه منقول حرفياً من `docs/testing-summary.md` — لا رقم واحد بهذا الملف غير قابل للتتبّع المباشر لذلك المصدر.

# References
`docs/testing-summary.md`, `firmware/wokwi-validation/step1_dsp_selftest.ino`, `firmware/wokwi-validation/step2_wifi_test.ino`, `firmware/wokwi-validation/step3_webserver_api.ino`, `06_Testing/UnitTesting.md`, `06_Testing/IntegrationTesting.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/SystemValidation.md.
