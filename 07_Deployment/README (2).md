# Purpose
نقطة الدخول لمجلد 07_Deployment — يوجّه القارئ لأي ملف تفصيلي حسب حاجته، ويحدّد مصادر الحقيقة الفعلية للنشر/الرفع.

# Overview
"النشر" هنا يعني حصراً رفع الفيرموير وملف الداشبورد لعتاد ESP32-S3 فعلي عبر USB — لا نشر سحابي، لا متجر تطبيقات، لا CI/CD. مصادر الحقيقة الوحيدة: `firmware/README.md` (تعليمات Arduino IDE الفعلية)، `platformio.ini` (إعداد بديل عبر PlatformIO)، والملف الجذر `README.md`.

# Technical Details
المستودع يوفّر مسارين بديلين موثَّقين فعلياً للرفع: Arduino IDE (موثَّق بالتفصيل الكامل بـ`firmware/README.md`) أو PlatformIO (إعداد واحد بـ`platformio.ini` لبيئة `esp32-s3-devkitc-1`). لا سكربت نشر آلي، لا Makefile، لا GitHub Actions لبناء الفيرموير — كل خطوة يدوية.

# Components
| الملف بهذا المجلد | يغطي |
|---|---|
| FlashingGuide.md | خطوات الرفع الفعلية خطوة بخطوة كما هي بـ`firmware/README.md` |
| BuildInstructions.md | إعداد البناء عبر Arduino IDE وPlatformIO، بما فيها تناقض فعلي مكتشَف بين `platformio.ini` والكود |
| ReleaseProcess.md | لا عملية إصدار رسمية موثَّقة — موثَّق كغياب |
| Versioning.md | لا نظام ترقيم إصدارات (Semantic Versioning أو غيره) مطبَّق على مستوى المستودع أو الكود |
| DeploymentStatus.md | لقطة حالة حيّة لكل ما هو موثَّق بهذا المجلد |

# Current Implementation
مساران فعليان موثَّقان للرفع اليدوي (Arduino IDE، PlatformIO) — كلاهما موثَّقان بالتفصيل بملفات موجودة مسبقاً بالمستودع.

# Dependencies
`firmware/README.md`, `platformio.ini`, `README.md` (الجذر), `04_Firmware/OTA.md` (تأكيد غياب أي تحديث لاسلكي).

# Limitations
- لا نشر آلي (CI/CD) — كل رفع يدوي بالكامل عبر USB.
- لا نظام إصدارات موثَّق (راجع `Versioning.md`).
- تناقض فعلي مكتشَف بين `platformio.ini` (يدّعي عدم وجود اعتماديات خارجية) وكود الفيرموير الفعلي (يستورد ويستخدم `ArduinoJson` فعلياً) — موثَّق بالتفصيل بـ`BuildInstructions.md`.

# Future Work
لا شيء موثَّق بخصوص نشر آلي أو نظام إصدارات مستقبلي بأي ملف بالمستودع الحالي (لا `docs/phased-roadmap.md` يذكر ذلك لمرحلة Phase 0).

# Status
Reflects repository as committed.

# Repository Traceability
`firmware/README.md`, `platformio.ini`, `README.md`, `firmware/nexora_poc_firmware.ino`.

# References
`firmware/README.md`, `platformio.ini`, `README.md`, `04_Firmware/OTA.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing بالكامل (10/10 ملفات).
