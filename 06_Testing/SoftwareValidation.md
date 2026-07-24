# Purpose
توضيح صريح: **لا يوجد اختبار مباشر لطبقة 05_Software** (`firmware/data/dashboard.html`) بأي محاكاة أو عتاد حقيقي موثَّق بالمستودع.

# Overview
لا واحد من الاختبارات الثلاثة الموجودة فعلياً بـ`firmware/wokwi-validation/` يختبر `firmware/data/dashboard.html` نفسه. أقرب اختبار موجود (`step3_webserver_api.ino`) يختبر بنية WebServer عامة بمسارات ومحتوى مختلفين تماماً (`/status`, `/style.css`, `/app.js`) — وليس الداشبورد الفعلي أو نقاط الـREST API الحقيقية (`/api/spectrum`, `/api/calibrate`, `/api/devices`, `/api/device`).

# Technical Details
`firmware/data/dashboard.html` يعتمد بالكامل على نقاط REST API الحقيقية الموثَّقة بـ`04_Firmware/REST_API.md` — لا واحدة من هذه النقاط اختُبِرت فعلياً بطلبات HTTP حقيقية حسب النص الصريح بذلك الملف: "الوظائف لم تُختبَر فعلياً بطلبات HTTP حقيقية على عتاد". وبالتالي، كل سلوك موثَّق بملفات 05_Software (Polling كل 1600ms، تحديث الرسم، تحديد الهوية، حفظ مرجع، إلخ) **مبني على قراءة الكود المصدري فقط، وليس على تشغيل فعلي مُختبَر**.

# Components
لا يوجد أي مكوّن اختبار مخصَّص لطبقة 05_Software بالمستودع.

# Current Implementation
غير مطبَّق. لا سجل اختبار واحد لـ`dashboard.html` بـ`docs/testing-summary.md`.

# Dependencies
`04_Firmware/REST_API.md` (النص الصريح بعدم اختبار النقاط فعلياً)، `05_Software/RealTimeMonitoring.md`, `05_Software/DashboardOverview.md`، `docs/testing-summary.md` (لا يذكر أي اختبار لهذه الطبقة).

# Limitations
- لا اختبار واحد لتفاعل `dashboard.html` مع `/api/spectrum`, `/api/calibrate`, `/api/devices`, `/api/device` الفعلية على أي بيئة (محاكاة أو عتاد حقيقي).
- لا اختبار للرسم البياني (`05_Software/Charts.md`) أو منطق التطبيع/الرسم (`scaleSeries()`, `pathFor()`) بمعزل أو ضمن تكامل.
- لا اختبار لسلوك الـPolling الفعلي (فاصل 1600ms، التعافي من الفشل) تحت ظروف شبكة حقيقية — كل ما هو موثَّق بـ`05_Software/RealTimeMonitoring.md` استنتاج من الكود فقط.
- لا اختبار توافق متصفحات (Browser Compatibility) — غير موجود بأي مكان بالمستودع.

# Future Work
لا شيء موثَّق بخصوص خطة اختبار مستقبلية لطبقة 05_Software تحديداً بأي ملف بالمستودع الحالي (لا `docs/phased-roadmap.md` ولا `03_Hardware/HardwareValidationPlan.md` يذكران اختبار الداشبورد).

# Status
Needs Experimental Validation — لا اختبار واحد منفَّذ فعلياً لهذه الطبقة.

# Repository Traceability
لا سجل لأي اختبار لـ`firmware/data/dashboard.html` بـ`docs/testing-summary.md` — الدليل الوحيد ذو الصلة غير المباشر: `firmware/wokwi-validation/step3_webserver_api.ino` (يختبر بنية مختلفة تماماً)، والنص الصريح بـ`04_Firmware/REST_API.md` بعدم اختبار نقاط الـAPI الحقيقية.

# References
`firmware/data/dashboard.html`, `04_Firmware/REST_API.md`, `05_Software/RealTimeMonitoring.md`, `05_Software/DashboardOverview.md`, `05_Software/Charts.md`, `docs/testing-summary.md`, `06_Testing/IntegrationTesting.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/HardwareValidation.md.
