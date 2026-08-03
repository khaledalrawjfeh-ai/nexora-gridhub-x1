# Purpose
تجميع كل بند "Future Work" موثَّق فعلياً بملف آخر بالمستودع بمكان واحد — بدون اختراع أي بند غير موثَّق مسبقاً.

# Overview
هذا الملف يجمّع Future Work **المتناثر بملفات فردية** فقط (04_Firmware، 05_Software، 06_Testing، 07_Deployment) — أما Future Work على مستوى المشروع ككل (المراحل 1-6) فمصدره الوحيد [08_Project_Management/Roadmap.md](Roadmap.md)، ولا يُعاد سرده هنا لتفادي ازدواجية المصدر.

# Technical Details

**Future Work بمستوى المشروع:** كل تفاصيل Phase 1 حتى Phase 6 (Flutter+Firebase، Firestore، الكاميرا، الأتمتة، الذكاء الاصطناعي، Enterprise) موثَّقة بالكامل وبشكل واحد فقط بـ[08_Project_Management/Roadmap.md](Roadmap.md) — لا تُعاد هنا لتفادي وجود مصدرين لنفس المعلومة. هذا القسم يجمّع فقط Future Work **الموزَّع على ملفات فردية أخرى** (تحت):

**Future Work موثَّق بملفات 04_Firmware/05_Software (لا شيء منها، بشكل صريح):**
- [04_Firmware/OTA.md](../04_Firmware/OTA.md), [04_Firmware/Scheduler.md](../04_Firmware/Scheduler.md), [04_Firmware/Tasks.md](../04_Firmware/Tasks.md), [04_Firmware/Interrupts.md](../04_Firmware/Interrupts.md): كل الاقتراحات المذكورة (Tasks منفصلة، OTA، Timer-driven ADC) مذكورة بصيغة "تصميم مقترح غير منفَّذ"، وليست Future Work موثَّقاً بمصدر خارجي (لا [docs/phased-roadmap.md](../docs/phased-roadmap.md) يذكرها) — موثَّقة بالتفصيل في تلك الملفات نفسها.
- [05_Software/Reports.md](../05_Software/Reports.md), [Export.md](../05_Software/Export.md), [Settings.md](../05_Software/Settings.md), [OfflineMode.md](../05_Software/OfflineMode.md), [Notifications.md](../05_Software/Notifications.md) (باستثناء Notifications): لا Future Work موثَّق لمعظمها سوى Notifications.md التي تحيل لتطبيق Phase 1 المستقبلي (FCM).

**Future Work موثَّق بملفات 06_Testing/07_Deployment:**
- [06_Testing/HardwareValidation.md](../06_Testing/HardwareValidation.md): تنفيذ الخطوات السبع بـ[03_Hardware/HardwareValidationPlan.md](../03_Hardware/HardwareValidationPlan.md) عند توفر العتاد.
- `07_Deployment/`: لا Future Work موثَّق (ReleaseProcess.md وVersioning.md كلاهما Not Implemented بدون خطة مستقبلية مذكورة).

# Components
لا يوجد — ملف تجميعي.

# Current Implementation
غير قابل للتطبيق — ملف توثيقي بحت.

# Dependencies
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [08_Project_Management/Roadmap.md](Roadmap.md), [06_Testing/HardwareValidation.md](../06_Testing/HardwareValidation.md), [05_Software/Notifications.md](../05_Software/Notifications.md).

# Limitations
معظم بنود Future Work بالمستودع (Phase 1-6) مشروطة ببوابة انتقال لم تتحقق بعد (بوابة Phase 0) — لا واحد منها قابل للبدء فعلياً بالوضع الحالي حسب القاعدة الصريحة بـ[docs/phased-roadmap.md](../docs/phased-roadmap.md).

# Future Work
هذا الملف نفسه هو تجميع Future Work — لا بند إضافي يُضاف هنا مباشرة، فقط إحالة لمصادره.

# Status
Current as of files referenced above.

# Repository Traceability
كل بند أعلاه قابل للتتبّع المباشر لملفه المصدري.

# References
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [08_Project_Management/Roadmap.md](Roadmap.md), [04_Firmware/OTA.md](../04_Firmware/OTA.md), [04_Firmware/Scheduler.md](../04_Firmware/Scheduler.md), [04_Firmware/Tasks.md](../04_Firmware/Tasks.md), [04_Firmware/Interrupts.md](../04_Firmware/Interrupts.md), [05_Software/Notifications.md](../05_Software/Notifications.md), [06_Testing/HardwareValidation.md](../06_Testing/HardwareValidation.md), [07_Deployment/ReleaseProcess.md](../07_Deployment/ReleaseProcess.md), [07_Deployment/Versioning.md](../07_Deployment/Versioning.md).

Version: 1.1

Last Updated: بعد تبسيط التداخل مع 08_Project_Management/Roadmap.md (تحسين تنظيمي، بدون تغيير بالمحتوى التقني).
