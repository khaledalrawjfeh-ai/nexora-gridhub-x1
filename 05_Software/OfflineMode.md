# Offline Mode

## Purpose
توضيح صريح: **لا يوجد أي وضع عمل بدون اتصال مطبَّق** بـ`dashboard.html` — الصفحة تعتمد كلياً على اتصال حي مع الفيرموير عبر WiFi.

## Overview
لا Service Worker، لا Cache API، لا تخزين محلي (`localStorage`/`IndexedDB`) بأي مكان من كود الداشبورد. فقدان الاتصال بالشبكة أو باللوحة نفسها يعني توقّف كل تحديث حي دون أي بديل محلي معروض للمستخدم.

## Technical Details
الصفحة نفسها (`dashboard.html`) تُبثّ من نفس اللوحة عبر `GET /` (موثَّق بـ`04_Firmware/REST_API.md`) — أي أن **فتح الصفحة أصلاً يتطلب اتصالاً حياً باللوحة**، وليس فقط تحديث البيانات لاحقاً. عند انقطاع الاتصال بعد فتح الصفحة بنجاح، يستمر تنفيذ جافاسكربت بالمتصفح (الصفحة نفسها محمَّلة بالذاكرة)، لكن كل استعلام لاحق لـ`/api/spectrum` يفشل، وتتحول حالة الاتصال لـ`"RETRYING"` (موثَّق بالتفصيل بـ`05_Software/RealTimeMonitoring.md` تحت "Recovery Behavior") — لا وضع بديل، فقط استمرار محاولة الاتصال.

## Current Implementation
غير مطبَّق. آخر بيانات معروضة (`history` بجافاسكربت) تبقى ظاهرة على الشاشة أثناء الانقطاع لأن `render()` لا يُستدعى إلا عند نجاح طلب جديد — لكن هذا **بقاء عرضي لآخر حالة بالذاكرة**، وليس آلية "وضع عدم اتصال" مصمَّمة أو موثَّقة كميزة.

## Dependencies
`05_Software/RealTimeMonitoring.md` (سلوك الفشل والاسترجاع التلقائي عند انقطاع الاتصال).

## Limitations
- فتح الصفحة نفسها غير ممكن بدون اتصال حي باللوحة أصلاً (لا نسخة مخزَّنة مسبقاً بالمتصفح).
- لا تمييز بصري واضح للمستخدم بين "البيانات المعروضة حالياً حية" و"البيانات المعروضة قديمة من آخر اتصال ناجح" — كلاهما يظهران بنفس الشكل بالضبط على الرسم، والفرق الوحيد هو تغيّر لون نقطة الاتصال.
- لا طابع زمني (Timestamp) مرفق بآخر قراءة ناجحة يوضّح للمستخدم منذ متى توقّف التحديث الفعلي.

## Status
Not Implemented.

## Repository Traceability
لا وجود لهذه الميزة بـ`firmware/data/dashboard.html` — لا نتائج عند البحث عن `ServiceWorker`, `caches`, `localStorage`, أو `IndexedDB` بكامل الملف، ولا ذكر لوضع عدم الاتصال بـ`docs/phased-roadmap.md`.

## References
`firmware/data/dashboard.html`, `04_Firmware/REST_API.md`, `05_Software/RealTimeMonitoring.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Localization.md.
