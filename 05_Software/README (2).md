# 05_Software — README

## Purpose
نقطة الدخول لمجلد 05_Software — يوجّه القارئ لأي ملف تفصيلي حسب حاجته، ويوضّح حدود هذا المجلد مقابل 04_Firmware.

## Overview
هذا المجلد يوثّق طبقة "البرمجيات/الواجهة" لمشروع Nexora GridHub X1 — أي كل ما يراه المستخدم ويتفاعل معه، بعكس 04_Firmware الذي يوثّق الكود المدمج (Embedded) داخل معالج ESP32-S3 نفسه.

**الحقيقة المرجعية الوحيدة لهذا المجلد اليوم:** ملف واحد فعلي هو `firmware/data/dashboard.html` (340 سطر، صفحة HTML/CSS/JS واحدة self-contained، RTL بلغة عربية، ثيم داكن). لا يوجد أي تطبيق منفصل (لا موبايل، لا ويب منفصل عن هذا الملف، لا backend سحابي) — كل "البرمجية" اليوم هي هذه الصفحة الواحدة التي يبثّها الفيرموير نفسه عبر `handleRoot()` (موثَّق بـ`04_Firmware/REST_API.md`).

## Technical Description
`dashboard.html` صفحة واحدة (Single-File Page)، بدون أي إطار عمل (framework) — HTML عادي + CSS متغيرات (`:root` custom properties) + JavaScript خام (Vanilla JS) بدون مكتبات خارجية. تتواصل مع الفيرموير عبر 4 نداءات `fetch()` فعلية:
- `fetch('/api/spectrum')`
- `fetch('/api/devices')`
- `fetch('/api/device?id=...')`
- `fetch('/api/calibrate?name=...')`

هذه هي كل نقاط النهاية التي تستهلكها الواجهة فعلياً — أي نقطة أخرى غير موجودة بـ`04_Firmware/REST_API.md` غير مستهلَكة هنا أيضاً.

## Components
| الملف بهذا المجلد | يغطي |
|---|---|
| SoftwareArchitecture.md | البنية التقنية العامة لطبقة البرمجيات (صفحة واحدة، لا خادم منفصل) |
| DashboardOverview.md | جولة عامة على لوحة `dashboard.html` كما هي موجودة فعلياً |
| UserInterface.md | العناصر المرئية الفعلية بالصفحة (Topbar، Hero Panel، Identity Readout، إلخ) |
| UserExperience.md | تدفّق استخدام المستخدم الفعلي بالصفحة الحالية |
| Authentication.md | لا يوجد مصادقة — موثَّق كـ"Future Work" |
| FloorPlan.md | لا يوجد مخطط طابق بالواجهة الحالية — موثَّق كـ"Future Work" |
| RealTimeMonitoring.md | آلية التحديث الحي الفعلية (Polling عبر `fetch`) |
| Charts.md | رسم SVG الحي الفعلي (`scopeSvg`) لمقدار وطور الممانعة |
| DeviceCards.md | عرض الأجهزة المرجعية المحفوظة (`refsList` chips) كما هو فعلياً |
| Notifications.md | لا يوجد نظام إشعارات — موثَّق كـ"Future Work" |
| Reports.md | لا يوجد نظام تقارير بهذه الطبقة — موثَّق كـ"Future Work" |
| Export.md | لا يوجد تصدير بيانات بالواجهة الحالية — موثَّق كـ"Future Work" |
| Settings.md | لا توجد صفحة إعدادات بالواجهة الحالية — موثَّق كـ"Future Work" |
| Localization.md | الواقع الحالي: عربي/RTL ثابت بالكود، لا تبديل لغة |
| OfflineMode.md | لا يوجد وضع عمل بدون اتصال — موثَّق كـ"Future Work" |
| Performance.md | ملاحظات أداء الصفحة كما هي مكتوبة، بدون قياس فعلي |
| SoftwareStatus.md | لقطة حالة حيّة لكل ما هو مطبَّق فعلياً مقابل مخطَّط فقط |

## Dependencies
`firmware/data/dashboard.html` (المصدر الوحيد للحقيقة), `04_Firmware/REST_API.md` (نقاط النهاية المستهلَكة), `04_Firmware/README.md` (كيفية رفع هذا الملف عبر LittleFS Data Upload).

## Current Implementation
صفحة واحدة فقط، مبثوثة محلياً من نفس لوحة ESP32-S3 عبر WiFi المنزلي — لا استضافة سحابية، لا نطاق (domain)، لا تطبيق موبايل.

## Planned Features
كل ما هو مذكور بجدول "Components" أعلاه بوصف "Future Work" مخطَّط له نظرياً فقط ضمن مراحل لاحقة من المشروع (حسب `docs/phased-roadmap.md`)، ولم يُصمَّم بتفصيل تقني بعد على مستوى هذا المجلد.

## Limitations
هذا المجلد يوثّق واجهة Phase 0 لقناة استشعار واحدة (Single-Channel POC) — لا يفترض وجود أي قدرة برمجية غير موجودة فعلياً بـ`dashboard.html` المذكور أعلاه.

## Future Work
توسيع الواجهة لدعم قنوات متعددة، مصادقة، تقارير، وضع عدم اتصال — كل هذا مؤجَّل لحين قرار معماري لاحق (راجع `docs/phased-roadmap.md` و`02_Architecture/ArchitectureDecisionRecords.md`).

## Status
Complete for Phase 0 scope — يعكس البرمجية كما هي موجودة فعلياً بالمستودع (ملف واحد).

## References
`firmware/data/dashboard.html`, `04_Firmware/REST_API.md`, `04_Firmware/README.md`.

Version: 1.0
