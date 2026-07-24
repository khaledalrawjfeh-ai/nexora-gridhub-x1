# Settings

## Purpose
توضيح صريح: **لا يوجد أي صفحة أو قسم إعدادات مطبَّق** بـ`dashboard.html` — لا واجهة لتعديل أي سلوك من المستخدم أثناء التشغيل.

## Overview
كل ما هو قابل للتخصيص فعلياً بالمشروع اليوم (WiFi، أرقام البنات، ترددات السويب، فاصل الـPolling، إلخ) ثوابت مكتوبة مباشرة بالكود المصدري (موثَّقة بـ`04_Firmware/Configuration.md`)، وتتطلب تعديلاً يدوياً وإعادة رفع/تحديث الملف — لا توجد أي واجهة إعدادات تفاعلية بالداشبورد نفسه.

## Technical Details
لا وسم `<input>` أو عنصر تحكّم بجافاسكربت الداشبورد مخصَّص لتعديل إعداد عام (لا اسم شبكة، لا فاصل تحديث، لا نطاق ترددات) — العنصر النصّي الوحيد الموجود فعلياً (`#devName`) مخصَّص فقط لاسم مرجع جديد أثناء المعايرة (موثَّق بـ`05_Software/DashboardOverview.md`)، وليس إعداداً عاماً للنظام.

## Current Implementation
غير مطبَّق.

## Dependencies
`04_Firmware/Configuration.md` (كل نقاط الإعداد الفعلية، وجميعها بجهة الفيرموير فقط، لا الواجهة).

## Limitations
- أي تغيير لإعداد (شبكة WiFi، فاصل الـPolling 1600ms، نطاق الترددات) يتطلب تعديل الكود المصدري وإعادة رفعه — لا مسار تعديل من الواجهة إطلاقاً.
- لا حفظ لتفضيلات مستخدم محلية (لا `localStorage` مستخدَم بالكود) — لا شيء "يتذكّر" اختيارات المستخدم بين الجلسات لأنه لا توجد إعدادات أصلاً لحفظها.

## Status
Not Implemented.

## Repository Traceability
لا وجود لهذه الميزة بـ`firmware/data/dashboard.html` — لا نتائج عند البحث عن أي عنصر أو دالة تحمل دلالة "settings" أو "إعدادات" بكامل الملف، ولا ذكر لها بـ`docs/phased-roadmap.md`.

## References
`firmware/data/dashboard.html`, `04_Firmware/Configuration.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Export.md.
