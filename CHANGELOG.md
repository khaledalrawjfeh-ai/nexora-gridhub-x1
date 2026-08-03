# Changelog

كل التغييرات الملحوظة لهذا المشروع موثَّقة بهذا الملف.

التنسيق مبني على [Keep a Changelog](https://keepachangelog.com/), والمشروع يتّبع [Semantic Versioning](https://semver.org/) بدءاً من هذا الإصدار (لم يكن هناك نظام ترقيم رسمي قبله — راجع `07_Deployment/Versioning.md`).

## [0.1.0] — Phase 0 Documentation & Design Freeze

### Added
- توثيق هندسي كامل لـ8 مجلدات (01_Project_Overview حتى 08_Project_Management، 114 ملف Markdown).
- فيرموير ESP32-S3 كامل (`firmware/nexora_poc_firmware.ino`): حقن إشارة عبر AD9833، DSP بخوارزمية Goertzel، حساب ممانعة مركّبة، مطابقة بصمات Nearest-Neighbor، REST API (5 نقاط)، وداشبورد HTML/JS حي.
- داشبورد ويب (`firmware/data/dashboard.html`): عرض حي لطيف الممانعة، تعرّف على الأجهزة، حفظ ومقارنة مراجع.
- 3 اختبارات محاكاة Wokwi ناجحة (DSP، WiFi، WebServer/API) — موثَّقة بـ`docs/testing-summary.md`.
- قائمة قطع محقَّقة (BOM) بتكلفة ~28.5 دينار أردني — `docs/bom-verified.md`.
- خطة تحقق عتاد من 7 خطوات (غير منفَّذة بعد) — `03_Hardware/HardwareValidationPlan.md`.
- خطة مراحل كاملة من Phase 0 حتى Phase 6 — `docs/phased-roadmap.md`.
- سجل مخاطر شامل (سلامة كهربائية، عتاد، برمجيات، مشروع) — `docs/risk-register.md`.
- إعداد بناء بديل عبر PlatformIO (`platformio.ini`) بجانب Arduino IDE.

### Fixed
- تصحيح تناقض بين `platformio.ini`/`02_Architecture/TechnologyStack.md` والكود الفعلي بخصوص استخدام مكتبة ArduinoJson.
- تصحيح ادّعاء اختبار REST API الحقيقي عبر Wokwi بملفات `02_Architecture/CommunicationProtocols.md`, `SequenceDiagram.md`, `DataFlow.md` — الاختبار الفعلي استخدم مسارات محاكاة مختلفة، وليس نقاط REST الحقيقية.
- توحيد رقم الميزانية (~28.5 دينار) عبر كل ملفات المستودع، بعد تفاوت سابق بين 27 و28.5 دينار.
- تصحيح عدد ملفات موثَّق خطأً (17/17 بدل 16/16) بـ`06_Testing/README.md`.

### Known Limitations (not fixed — by design, Phase 0 scope)
- لا اختبار واحد على عتاد حقيقي (0/7 خطوات بـ`03_Hardware/HardwareValidationPlan.md`).
- الهدف الأساسي للمشروع (تمييز أجهزة كهربائية حقيقية) غير مُختبَر بعد.
- نقاط REST API الحقيقية (`/api/spectrum`, `/api/calibrate`, `/api/devices`, `/api/device`) مطبَّقة بالكود لكن غير مُختبَرة تجريبياً.
- لا مصادقة على أي نقطة API، لا تحديث لاسلكي (OTA)، لا حفظ دائم للبصمات — كلها موثَّقة كقرارات Phase 0 مقصودة بـ`04_Firmware/`.
