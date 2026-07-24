# Purpose
توضيح صريح: **لا يوجد نظام ترقيم إصدارات (Versioning) مطبَّق على مستوى المشروع أو الكود نفسه** — لا تُخترع أي مخطط ترقيم غير موجود.

# Overview
لا ثابت إصدار (`VERSION`, `FW_VERSION`, أو ما يماثل) مكتوب بأي مكان من `firmware/nexora_poc_firmware.ino` أو `firmware/data/dashboard.html`. حقول "Version: 1.0" الظاهرة بملفات التوثيق (01 إلى 07) هي **ترقيم لملفات التوثيق نفسها فقط**، وليست ترقيماً لإصدارات الكود أو المشروع ككل — لا علاقة تقنية مباشرة بينهما.

# Prerequisites
لا يوجد — الملف يوثّق غياب الميزة.

# Technical Details
لا مخطط Semantic Versioning (SemVer) أو أي مخطط ترقيم آخر مذكور أو مطبَّق بأي مكان بالمستودع لمنتج الكود نفسه (الفيرموير أو الداشبورد). لا وسم Git (Tag) بصيغة `vX.Y.Z` موثَّق أو مُشار إليه بأي ملف. لا رقم إصدار يظهر للمستخدم عند تشغيل الفيرموير (لا برسائل Serial حسب `04_Firmware/Logging.md`، ولا بواجهة الداشبورد حسب `05_Software/DashboardOverview.md`).

# Current Implementation
غير مطبَّق على مستوى الكود/المنتج. الموجود فعلياً فقط: ترقيم مستقل لكل ملف توثيق (`Version: 1.0` بكل ملف بمجلدات 01 إلى 07)، وهو نظام توثيق داخلي وليس نظام إصدار للمشروع.

# Dependencies
`07_Deployment/ReleaseProcess.md` (غياب مرتبط مباشرة — لا عملية إصدار تحتاج ترقيماً أصلاً)، `04_Firmware/Logging.md` (تأكيد عدم وجود رسالة إصدار ضمن مخرجات Serial).

# Limitations
- لا طريقة لمستخدم أو مطوّر لمعرفة "أي إصدار" من الكود يعمل فعلياً على جهاز مرفوع مسبقاً دون مقارنة الملف المصدري نفسه يدوياً.
- ترقيم ملفات التوثيق (`Version: 1.0`) لكل ملف مستقل عن الآخر — لا رقم إصدار موحَّد يجمع المستودع بالكامل (لا نسخة "0.1.0" أو ما شابه مطبَّقة فعلياً على مستوى الجذر).
- لا علاقة موثَّقة بين تحديث ملف توثيق (تغيّر رقم إصداره الداخلي) وأي تغيّر فعلي بالكود نفسه.

# Future Work
لا شيء موثَّق بخصوص نظام ترقيم إصدارات مستقبلي للكود أو المشروع بأي ملف بالمستودع الحالي، بما في ذلك `docs/phased-roadmap.md`.

# Status
Not Implemented (على مستوى الكود/المشروع) — موجود جزئياً فقط كترقيم داخلي مستقل لكل ملف توثيق.

# Repository Traceability
لا نتائج عند البحث عن `VERSION`, `FW_VERSION`, أو أي وسم ترقيم بصيغة `vX.Y.Z` بـ`firmware/nexora_poc_firmware.ino` أو `firmware/data/dashboard.html` — الدليل الوحيد الموجود: حقول `Version: 1.0` المستقلة بكل ملف توثيق بمجلدات 01-07.

# References
`firmware/nexora_poc_firmware.ino`, `firmware/data/dashboard.html`, `04_Firmware/Logging.md`, `05_Software/DashboardOverview.md`, `07_Deployment/ReleaseProcess.md`.

Version: 1.0

Last Updated: بعد اعتماد 07_Deployment/ReleaseProcess.md.
