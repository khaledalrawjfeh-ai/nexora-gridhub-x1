# Software Status

## Purpose
لقطة حالة حيّة لمجلد 05_Software بالكامل — تُحدَّث مع كل تطبيق فعلي جديد بالكود أو إضافة ملف توثيق جديد.

## Overview
يكمّل `01_Project_Overview/ProjectStatus.md`، `02_Architecture/ArchitectureStatus.md`، و`04_Firmware/FirmwareStatus.md` من زاوية طبقة البرمجيات/الواجهة (`dashboard.html`) حصراً.

## Technical Details

**حالة ميزات الواجهة الفعلية:**

| الميزة | الحالة |
|---|---|
| عرض حي لطيف الممانعة (مقدار/طور) | ✅ مطبَّق فعلياً — `05_Software/Charts.md` |
| تعرّف تلقائي على أقرب جهاز محفوظ + نسبة ثقة | ✅ مطبَّق فعلياً — `05_Software/RealTimeMonitoring.md` |
| حفظ مرجع جديد باسم مخصَّص | ✅ مطبَّق فعلياً — `05_Software/DashboardOverview.md` |
| عرض ومقارنة مرجع محفوظ (Ghost Overlay) | ✅ مطبَّق فعلياً — `05_Software/DeviceCards.md`, `05_Software/Charts.md` |
| مؤشر حالة اتصال (SEARCHING/LIVE/RETRYING) | ✅ مطبَّق فعلياً — `05_Software/RealTimeMonitoring.md` |
| استجابة تخطيط لعرض شاشة أصغر (Responsive) | ✅ مطبَّق فعلياً (نقطة كسر واحدة 620px) — `05_Software/UserInterface.md` |
| اعتبارات وصول أساسية (focus-visible، prefers-reduced-motion) | ✅ مطبَّق فعلياً جزئياً — `05_Software/UserInterface.md` |
| مصادقة/تسجيل دخول | ❌ غير مطبَّق — Future Work (Phase 1، Flutter) |
| حذف/تعديل مرجع محفوظ | ❌ غير مطبَّق — Future Work |
| تصدير بيانات (CSV/PDF) | ❌ غير مطبَّق — Future Work |
| إشعارات | ❌ غير مطبَّق — `05_Software/Notifications.md` (Future Work) |
| وضع عمل بدون اتصال (Offline Mode) | ❌ غير مطبَّق |
| تعدد لغات (Localization) | ❌ غير مطبَّق — عربي/RTL ثابت بالكود فقط |
| صفحة إعدادات | ❌ غير مطبَّق |
| تقارير (Reports) | ❌ غير مطبَّق |
| بروتوكول بث حي (WebSocket/SSE/MQTT) | ❌ غير مطبَّق — Polling عبر HTTP فقط |

**حالة ملفات التوثيق بمجلد 05_Software:**

| الملف | الحالة |
|---|---|
| README.md | ✅ مكتمل |
| SoftwareArchitecture.md | ✅ مكتمل |
| DashboardOverview.md | ✅ مكتمل (بعد مراجعة هندسية وإضافات) |
| UserInterface.md | ✅ مكتمل |
| UserExperience.md | ✅ مكتمل |
| RealTimeMonitoring.md | ✅ مكتمل |
| Charts.md | ✅ مكتمل |
| DeviceCards.md | ✅ مكتمل |
| Notifications.md | ✅ مكتمل (يوثّق غياب الميزة) |
| Reports.md | ⏳ لم يُنشأ بعد |
| Export.md | ⏳ لم يُنشأ بعد |
| Settings.md | ⏳ لم يُنشأ بعد |
| Localization.md | ⏳ لم يُنشأ بعد |
| OfflineMode.md | ⏳ لم يُنشأ بعد |
| Performance.md | ✅ مكتمل (Needs Experimental Validation للأرقام) |
| SoftwareStatus.md | ✅ هذا الملف |

## Current Implementation
كل ما هو ✅ أعلاه موجود ومطابق حرفياً لـ`firmware/data/dashboard.html` كما هو بالمستودع اليوم.

## Dependencies
يجمع حالة كل ملف موجود بهذا المجلد، بالإضافة لـ`04_Firmware/FirmwareStatus.md` (الحدود التي تفرضها طبقة الفيرموير على الواجهة، مثل الحجب المتزامن أثناء السويب).

## Limitations
لا قياس أداء فعلي لأي ميزة مطبَّقة (راجع `Performance.md`) — كل "✅ مطبَّق" أعلاه يعني تطابقاً مع الكود المصدري، وليس تحققاً من الأداء أو الموثوقية بعتاد حقيقي.

## Future Work
الملفات المتبقية غير المُنشأة بعد (Reports, Export, Settings, Localization, OfflineMode) ستوثّق جميعها غياب الميزة المقابلة بنفس نمط `Notifications.md`، ما لم يظهر دليل مغاير بالمستودع عند إنشائها.

## Status
Current as of files listed above — سيُحدَّث هذا الجدول عند إضافة أي ملف جديد لهذا المجلد أو أي تغيير فعلي بـ`dashboard.html`.

## Repository Traceability
كل صف بالجدولين أعلاه قابل للتتبّع المباشر لملف توثيق محدَّد بهذا المجلد أو لغياب أي دليل مقابل بـ`firmware/data/dashboard.html`.

## References
كل ملفات 05_Software الحالية، `firmware/data/dashboard.html`, `04_Firmware/FirmwareStatus.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Performance.md.
