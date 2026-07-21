**Purpose:** فهرس كل قرار معماري موثَّق (ADR) — هذا الملف لا يكرر محتوى أي ADR، بل يوجّه إليه.

**Description:** سجل قرارات معمارية بصيغة Architecture Decision Record.

**Technical Details:**

| رقم | القرار | الحالة | الملف الكامل |
|---|---|---|---|
| ADR-001 | استخدام Gateway (Cloud Function) بدل كتابة مباشرة للأجهزة على قاعدة البيانات | معتمَد (تصميم، غير منفَّذ بعد) | `docs/adr-001-cloud-infrastructure.md` |
| ADR-002 | اختيار Goertzel بدل FFT الكامل لمعالجة إشارة الحقن | معتمَد ومطبَّق | موثَّق بـ`docs/technical-reference.md` §6 |
| ADR-003 | اختيار SCT-013 (كماشة) بدل ACS712 (Hall) للحفاظ على مبدأ non-invasive | معتمَد ومطبَّق | موثَّق بـ`docs/bom-verified.md` §4 |
| ADR-004 | إضافة مرحلة تضخيم (MCP6022) بعد AD9833 | معتمَد ومطبَّق بالتصميم | موثَّق بـ`docs/bom-verified.md` §2 |

**Dependencies:** كل الملفات المذكورة بالجدول أعلاه.

**Limitations:** لا يوجد.

**Notes:** أي قرار معماري جديد مستقبلاً يُضاف كصف جديد بهذا الجدول، مع ملف ADR كامل منفصل — لا يُدمج داخل هذا الفهرس.

**Status:** Up to date with all decisions made through Phase 0.

**Version:** 1.0

**Last Update:** بعد اعتماد ADR-001.

**References:** جميع ملفات `docs/`.
