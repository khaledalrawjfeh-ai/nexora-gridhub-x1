# Purpose
تجميع كل دين تقني فعلي موثَّق بملف آخر بالمستودع بمكان واحد — بدون تكرار المحتوى أو اختراع دين جديد.

# Overview
هذا الملف لا يحتوي أي ملاحظة جديدة — كل بند مُحال لملف موجود يوثّقه بالتفصيل، بنفس نمط [06_Testing/KnownIssues.md](../06_Testing/KnownIssues.md).

# Technical Details

**من `04_Firmware/`:**
- بيانات دخول WiFi كنص صريح بالكود المصدري، بدون NVS أو ملف إعداد منفصل. موثّق بالتفصيل في [04_Firmware/WiFi.md](../04_Firmware/WiFi.md) و[04_Firmware/Configuration.md](../04_Firmware/Configuration.md).
- لا مصادقة على أي نقطة REST API. موثّق بالتفصيل في [04_Firmware/Security.md](../04_Firmware/Security.md).
- لا حفظ دائم للبصمات (RAM فقط، تُفقد عند إعادة الإقلاع). موثّق بالتفصيل في [04_Firmware/MemoryManagement.md](../04_Firmware/MemoryManagement.md).
- لا Watchdog Timer، لا سجل أخطاء دائم. موثّق بالتفصيل في [04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md).
- `AD9833_MCLK_HZ` غير مؤكَّد على عتاد فعلي. موثّق بالتفصيل في [04_Firmware/Drivers.md](../04_Firmware/Drivers.md).
- `ADC_SAMPLE_RATE` تقريبي غير مضمون بمؤقّت صارم. موثّق بالتفصيل في [04_Firmware/ADC.md](../04_Firmware/ADC.md).
- `/api/calibrate` state-mutating عبر GET بدل POST (قرار مقصود، وليس خطأً، لكنه دين معماري بحد ذاته). موثّق بالتفصيل في [04_Firmware/REST_API.md](../04_Firmware/REST_API.md).

**من `05_Software/`:**
- ثابت `FREQS=10` بجافاسكربت منفصل تماماً وغير مرتبط برمجياً بـ`N_FREQS` بالفيرموير. موثّق بالتفصيل في [05_Software/DashboardOverview.md](../05_Software/DashboardOverview.md).
- تناقض `lang="ar"` مع نصوص إنجليزية بالكامل تقريباً. موثّق بالتفصيل في [05_Software/Localization.md](../05_Software/Localization.md).
- خط الشبح يعرض مقدار المرجع فقط دون طوره، بدون تبرير موثَّق. موثّق بالتفصيل في [05_Software/Charts.md](../05_Software/Charts.md).
- `ipText` يعرض نصاً ثابتاً وليس عنوان IP حقيقياً. موثّق بالتفصيل في [05_Software/DashboardOverview.md](../05_Software/DashboardOverview.md).

**من `06_Testing/`:**
- لا إطار اختبار وحدة رسمي، لا CI/CD. موثّق بالتفصيل في [06_Testing/UnitTesting.md](../06_Testing/UnitTesting.md).
- لا اختبار واحد للـREST API الحقيقي أو الداشبورد الحقيقي. موثّق بالتفصيل في [06_Testing/SoftwareValidation.md](../06_Testing/SoftwareValidation.md).

**من `07_Deployment/`:**
- لا عملية إصدار رسمية، لا نظام ترقيم إصدارات للكود. موثّق بالتفصيل في [07_Deployment/ReleaseProcess.md](../07_Deployment/ReleaseProcess.md) و[07_Deployment/Versioning.md](../07_Deployment/Versioning.md).

**بنود محلولة (Resolved) — أُبقيت للسجل التاريخي:**
- ~~تناقض [platformio.ini](../platformio.ini) (يدّعي عدم الحاجة لـArduinoJson) مع الكود الفعلي~~ — تم تصحيح `lib_deps` بإضافة `bblanchon/ArduinoJson`، وتصحيح [02_Architecture/TechnologyStack.md](../02_Architecture/TechnologyStack.md) (كان يحمل نفس الادّعاء بالخطأ). موثّق بالتفصيل في [07_Deployment/BuildInstructions.md](../07_Deployment/BuildInstructions.md).
- ~~تفاوت رقم الميزانية بين ملفين (27 مقابل ~28.5 دينار)~~ — تم توحيد الرقم على ~28.5 دينار (القيمة المحدَّثة حسب [docs/bom-verified.md](../docs/bom-verified.md)) بتصحيح [docs/risk-register.md](../docs/risk-register.md). موثّق بالتفصيل في [08_Project_Management/Constraints.md](Constraints.md).
- ~~ادّعاء اختبار REST API الحقيقي عبر Wokwi بـ[02_Architecture/CommunicationProtocols.md](../02_Architecture/CommunicationProtocols.md) و[SequenceDiagram.md](../02_Architecture/SequenceDiagram.md)~~ — صيغة الحالة صُحِّحت إلى "Implemented in source code, but not experimentally validated through the real REST API endpoints"، مطابقة لـ[06_Testing/IntegrationTesting.md](../06_Testing/IntegrationTesting.md).

# Components
لا يوجد — ملف تجميعي فقط.

# Current Implementation
غير قابل للتطبيق — ملف توثيقي بحت.

# Dependencies
كل الملفات المُحالة أعلاه.

# Limitations
هذا الملف يعكس فقط الديون التقنية الموثَّقة صراحة وقت كتابته — أي دين جديد يُكتشَف لاحقاً يجب توثيقه أولاً بملفه المصدري المناسب، ثم إضافته هنا.

# Future Work
لا حل مقترح لأي بند أعلاه بهذا الملف (بحسب قاعدة عدم اقتراح حلول). أي حل موثَّق فعلياً بملف آخر (مثل Future Work بـ[06_Testing/HardwareValidation.md](../06_Testing/HardwareValidation.md)) يبقى هناك، وليس هنا.

# Status
Current as of files referenced above — قائمة تجميعية تتوسع مع اكتشاف أي دين جديد.

# Repository Traceability
كل بند أعلاه قابل للتتبّع المباشر للملف المذكور بجانبه.

# References
[04_Firmware/WiFi.md](../04_Firmware/WiFi.md), [04_Firmware/Security.md](../04_Firmware/Security.md), [04_Firmware/MemoryManagement.md](../04_Firmware/MemoryManagement.md), [04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md), [04_Firmware/Drivers.md](../04_Firmware/Drivers.md), [04_Firmware/ADC.md](../04_Firmware/ADC.md), [04_Firmware/REST_API.md](../04_Firmware/REST_API.md), [04_Firmware/Configuration.md](../04_Firmware/Configuration.md), [05_Software/DashboardOverview.md](../05_Software/DashboardOverview.md), [05_Software/Localization.md](../05_Software/Localization.md), [05_Software/Charts.md](../05_Software/Charts.md), [06_Testing/UnitTesting.md](../06_Testing/UnitTesting.md), [06_Testing/SoftwareValidation.md](../06_Testing/SoftwareValidation.md), [06_Testing/KnownIssues.md](../06_Testing/KnownIssues.md), [06_Testing/IntegrationTesting.md](../06_Testing/IntegrationTesting.md), [07_Deployment/BuildInstructions.md](../07_Deployment/BuildInstructions.md), [07_Deployment/ReleaseProcess.md](../07_Deployment/ReleaseProcess.md), [07_Deployment/Versioning.md](../07_Deployment/Versioning.md), [08_Project_Management/Constraints.md](Constraints.md), [docs/bom-verified.md](../docs/bom-verified.md).

Version: 1.1

Last Updated: بعد إصلاح الاتساق الشامل (ArduinoJson، ادّعاء اختبار REST API، رقم الميزانية).
