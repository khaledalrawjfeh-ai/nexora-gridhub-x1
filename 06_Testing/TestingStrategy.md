# Purpose
توثيق منهجية الاختبار الفعلية المتّبَعة بالمشروع كما هي موجودة بالمستودع — وليس منهجية نظرية أو مقترحة.

# Overview
المنهجية الفعلية المستخلَصة من `docs/testing-summary.md` وملفات `firmware/wokwi-validation/`: اختبار كل مكوّن منطقي بمعزل عن غيره عبر محاكاة Wokwi أولاً (قبل توفر العتاد الفعلي)، ثم الانتقال لاختبار عتاد فعلي حسب تسلسل `03_Hardware/HardwareValidationPlan.md` عند توفر القطع. هذه ليست خطة موضوعة مسبقاً بمستند استراتيجية منفصل — بل النمط الفعلي القابل للاستنتاج من الملفات الموجودة.

# Technical Details
**المرحلة الأولى (منفَّذة فعلياً):** اختبار مكوّنات منفصلة بمحاكاة، كل مكوّن بملف `.ino` مستقل قابل للتشغيل مباشرة على Wokwi:
- `step1_dsp_selftest.ino` — يختبر منطق Goertzel والقسمة المركّبة بمعزل عن أي عتاد حقيقي أو اتصال شبكة.
- `step2_wifi_test.ino` — يختبر اتصال WiFi بمعزل عن منطق DSP أو REST API.
- `step3_webserver_api.ino` — يختبر WebServer والمسارات والداشبورد بمعزل عن منطق DSP الفعلي (بيانات محاكاة، موثَّق بـ`04_Firmware/REST_API.md`).

هذا النمط يعني: **لا اختبار تكامل واحد يغطي الفيرموير الرئيسي (`firmware/nexora_poc_firmware.ino`) بكامله دفعة واحدة** — الاختبارات الثلاثة ملفات منفصلة تماماً عنه وعن بعضها، كل واحد يثبت جزءاً منطقياً واحداً فقط.

**المرحلة الثانية (غير منفَّذة، مخطَّطة فقط):** تسلسل 7 خطوات على عتاد فعلي حسب `03_Hardware/HardwareValidationPlan.md`، من الأبسط (اختبار بنش العزل لوحده) للأعقد (مقارنة بصمة حمل معروف مع التوقع النظري) — **لم تُنفَّذ أي خطوة منها بعد** بحسب نص الملف نفسه صراحة.

# Components
لا إطار اختبار برمجي (لا PlatformIO Unit Testing، لا Google Test، لا Unity) مستخدَم بأي مكان بالمستودع. الأداة الوحيدة المستخدَمة فعلياً: محاكي Wokwi أونلاين (`https://wokwi.com/projects/new/esp32-s3`)، يدوياً، بدون أتمتة.

# Current Implementation
3 اختبارات محاكاة منفَّذة فعلياً بنتائج حقيقية موثَّقة (تفاصيلها الكاملة بـ`TestCases.md`). 0 اختبارات عتاد حقيقي منفَّذة.

# Dependencies
`docs/testing-summary.md`، `firmware/wokwi-validation/step1_dsp_selftest.ino`، `firmware/wokwi-validation/step2_wifi_test.ino`، `firmware/wokwi-validation/step3_webserver_api.ino`، `03_Hardware/HardwareValidationPlan.md`.

# Limitations
- لا اختبار آلي (CI/CD) — كل تشغيل اختبار يدوي بالكامل، يتطلب لصق الكود بمنصة خارجية (Wokwi) يدوياً.
- لا اختبار وحدة (Unit Testing) بمعنى إطار عمل مخصَّص — الأمر أقرب لـ"سكربتات تحقق يدوية" منفصلة عن الفيرموير الرئيسي.
- المرحلة الثانية (اختبار العتاد) بأكملها **Needs Experimental Validation** — لا نتيجة واحدة حقيقية موجودة لأي خطوة منها.
- لا استراتيجية موثَّقة صراحة بأي ملف بالمستودع لكيفية اختبار طبقة 05_Software (الداشبورد) بمحاكاة — الاختبار الوحيد المرتبط بها (`step3_webserver_api.ino`) يستخدم مسارات وبيانات مختلفة تماماً عن الداشبورد الحقيقي (موثَّق بـ`04_Firmware/REST_API.md`).

# Future Work
حسب `03_Hardware/HardwareValidationPlan.md`: تنفيذ تسلسل الخطوات السبع على عتاد فعلي بعد توفر القطع، وتحديث `docs/testing-summary.md` بالنتائج الفعلية بعد كل خطوة (نص صريح بالملف نفسه: "لتحديث النتائج الفعلية هناك بعد كل خطوة").

# Status
Reflects repository as committed — منهجية موثَّقة من نمط فعلي، وليست مستنداً استراتيجياً مكتوباً مسبقاً بالمستودع.

# Repository Traceability
`docs/testing-summary.md`، `firmware/wokwi-validation/step1_dsp_selftest.ino`، `firmware/wokwi-validation/step2_wifi_test.ino`، `firmware/wokwi-validation/step3_webserver_api.ino`، `03_Hardware/HardwareValidationPlan.md`.

# References
`docs/testing-summary.md`, `firmware/wokwi-validation/`, `03_Hardware/HardwareValidationPlan.md`, `docs/risk-register.md`, `04_Firmware/REST_API.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/README.md.
