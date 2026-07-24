# Purpose
تجميع كل انحراف أو مشكلة مُلاحَظة فعلياً وموثَّقة بملف آخر بالمستودع — بدون اختراع أي مشكلة جديدة، وبدون اقتراح حلول.

# Overview
هذا الملف لا يحتوي أي ملاحظة جديدة — كل سطر هنا مُحال لملف موجود يوثّقه بالتفصيل، وفقاً لقاعدة "موثّق بالتفصيل في ..." المتّبَعة بالمشروع.

# Technical Details

**من نتائج الاختبار الفعلية (`docs/testing-summary.md`):**
- انحراف قياس الطور بحالتي الحثي والسعوي (89.1° بدل 90.0°، و-90.9° بدل -90.0°) أثناء `step1_dsp_selftest.ino` — موسوم بالمصدر نفسه كـ"ضمن هامش scalloping loss المتوقع". موثّق بالتفصيل في `06_Testing/TestCases.md`.

**من `04_Firmware/`:**
- ثابت `AD9833_MCLK_HZ` غير مؤكَّد على العتاد الفعلي ("confirm on the PCB" بتعليق المصدر). موثّق بالتفصيل في `04_Firmware/Drivers.md`.
- `ADC_SAMPLE_RATE` رقم تقريبي غير مضمون بمؤقّت صارم. موثّق بالتفصيل في `04_Firmware/ADC.md`.
- لا مصادقة على أي نقطة REST API، بما فيها `/api/calibrate` التي تغيّر حالة الجهاز. موثّق بالتفصيل في `04_Firmware/Security.md`.
- بيانات دخول WiFi مكتوبة كنص صريح بالكود المصدري. موثّق بالتفصيل في `04_Firmware/WiFi.md` و`04_Firmware/Security.md`.
- `/api/calibrate` مُعرَّضة عبر GET رغم كونها تُغيّر حالة النظام (state-mutating) — قرار تصميمي مقصود لبساطة POC، وليس خطأً. موثّق بالتفصيل في `04_Firmware/REST_API.md`.
- لا حفظ دائم للبصمات (`devices[]` بالذاكرة RAM فقط) — تُفقد عند إعادة الإقلاع. موثّق بالتفصيل في `04_Firmware/MemoryManagement.md`.

**من `05_Software/`:**
- تناقض واقعي: `lang="ar"` مضبوطة لكن كل النصوص المعروضة فعلياً إنجليزية تقريباً. موثّق بالتفصيل في `05_Software/Localization.md`.
- ثابت `FREQS=10` بجافاسكربت الداشبورد منفصل تماماً وغير مرتبط برمجياً بثابت `N_FREQS` بالفيرموير — تطابقهما يدوي وغير مضمون هيكلياً. موثّق بالتفصيل في `05_Software/DashboardOverview.md` (قسم Known Constraints).
- خط الشبح بالرسم الحي يعرض مقدار المرجع فقط وليس طوره، دون تعليق صريح بالكود يبرر ذلك كقرار مقصود. موثّق بالتفصيل في `05_Software/Charts.md`.
- متغيّر `ipText` بالداشبورد يعرض نصاً ثابتاً وليس عنوان IP حقيقياً رغم اسمه. موثّق بالتفصيل في `05_Software/DashboardOverview.md` (قسم Not Implemented).
- لا تخصيص واحد بالـ`DynamicJsonDocument` (1536/512/1024 بايت) اختُبِر فعلياً ضد الحجم الأقصى الممكن للاستجابة. موثّق بالتفصيل في `04_Firmware/MemoryManagement.md`.
- لا تفريق بصري بين "بيانات حية" و"آخر بيانات معروفة قبل انقطاع الاتصال" بالداشبورد. موثّق بالتفصيل في `05_Software/OfflineMode.md`.

**من `06_Testing/` (هذا المجلد):**
- نصف حالات الاختبار الموثَّقة (3 من 6) غير منفَّذة، وتشمل الهدف الأساسي للمشروع (تمييز AIS حقيقي). موثّق بالتفصيل في `06_Testing/TestCases.md` و`06_Testing/SystemValidation.md`.
- لا اختبار واحد يغطي الـREST API الفعلي أو الداشبورد الحقيقي (لا محاكاة ولا عتاد). موثّق بالتفصيل في `06_Testing/SoftwareValidation.md`.

# Components
لا يوجد — ملف تجميعي فقط.

# Current Implementation
غير قابل للتطبيق — هذا الملف توثيقي بحت.

# Dependencies
كل الملفات المُحالة أعلاه بالأقسام الأربعة.

# Limitations
هذا الملف يعكس فقط ما هو موثَّق صراحة بملفات أخرى وقت كتابته — أي انحراف أو مشكلة تُكتشَف لاحقاً بأي ملف جديد يجب إضافتها هنا عند اكتشافها، وليس استنتاجها هنا مسبقاً.

# Future Work
لا حل مقترح لأي بند أعلاه بهذا الملف (بحسب قاعدة عدم اقتراح حلول ضمن Limitations/Known Issues) — أي حل موثَّق فعلياً بـ`docs/phased-roadmap.md` أو `03_Hardware/HardwareValidationPlan.md` مذكور بالفعل ضمن قسم Future Work بالملف الأصلي المُحال إليه أعلاه، وليس هنا.

# Status
Current as of files referenced above — قائمة تجميعية، تُحدَّث عند إضافة أي ملاحظة جديدة موثَّقة بمكان آخر بالمستودع.

# Repository Traceability
كل بند أعلاه قابل للتتبّع المباشر للملف المذكور بجانبه.

# References
`docs/testing-summary.md`, `04_Firmware/Drivers.md`, `04_Firmware/ADC.md`, `04_Firmware/Security.md`, `04_Firmware/WiFi.md`, `04_Firmware/REST_API.md`, `04_Firmware/MemoryManagement.md`, `05_Software/Localization.md`, `05_Software/DashboardOverview.md`, `05_Software/Charts.md`, `05_Software/OfflineMode.md`, `06_Testing/TestCases.md`, `06_Testing/SystemValidation.md`, `06_Testing/SoftwareValidation.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/TestCases.md.
