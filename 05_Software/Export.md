# Export

## Purpose
توضيح صريح: **لا يوجد أي وظيفة تصدير بيانات مطبَّقة** بـ`dashboard.html` أو بأي جزء آخر من المستودع الحالي.

## Overview
لا زر، لا رابط، ولا وظيفة بجافاسكربت الداشبورد تُنتج ملف بيانات قابلاً للتنزيل (CSV، JSON، PDF، أو أي صيغة أخرى) لأي من: القراءة الحية، سجل المراجع المحفوظة، أو أي بصمة جهاز فردية.

## Technical Details
كل البيانات المعروضة بالداشبورد تُستهلَك مباشرة من استجابات `/api/spectrum`, `/api/devices`, `/api/device` (موثَّقة بـ`04_Firmware/REST_API.md`) وتُعرَض بالـDOM فقط — لا معالجة إضافية لتحويلها لصيغة ملف، ولا استدعاء لأي واجهة تنزيل بالمتصفح (لا `Blob`، لا `URL.createObjectURL`، لا وسم `<a download>`) بأي مكان من الكود المصدري.

## Current Implementation
غير مطبَّق.

## Dependencies
`04_Firmware/REST_API.md` (البيانات الخام المتاحة نظرياً كمصدر لأي تصدير مستقبلي، غير مستهلَكة لهذا الغرض اليوم).

## Limitations
- لا طريقة لحفظ أي قراءة أو بصمة خارج الذاكرة الداخلية للجهاز (`devices[]` بالفيرموير) — لا نسخة احتياطية يقدر المستخدم أخذها بنفسه.
- فقدان الطاقة يعني فقدان كل البصمات المحفوظة (موثَّق بـ`04_Firmware/MemoryManagement.md`) بدون أي إمكانية استرجاع عبر تصدير مسبق، لأن التصدير نفسه غير موجود.

## Status
Not Implemented.

## Repository Traceability
لا وجود لهذه الميزة بـ`firmware/data/dashboard.html` ولا بـ`firmware/nexora_poc_firmware.ino` — لا نتائج عند البحث عن أي دالة أو مسار يحمل دلالة "export"، "download"، أو "csv" بكامل المستودع، ولا ذكر لها بـ`docs/phased-roadmap.md`.

## References
`firmware/data/dashboard.html`, `firmware/nexora_poc_firmware.ino`, `04_Firmware/REST_API.md`, `04_Firmware/MemoryManagement.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Reports.md.
