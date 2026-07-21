**Purpose:** أهداف محددة وقابلة للقياس لمرحلة Phase 0 تحديداً — لا رؤية عامة، بل بنود يمكن وضع علامة ✅ أو ⏳ أمامها.

**Description:** قائمة أهداف تنفيذية، كل بند مرتبط بدليل حقيقي موجود بالمستودع.

**Main Content:**

| الهدف | الحالة | الدليل |
|---|---|---|
| إثبات صحة رياضيات Goertzel والقسمة المركّبة | ✅ محقَّق | `docs/testing-summary.md` — 3/3 حالات |
| إثبات عمل WiFi + REST API + Dashboard منطقياً | ✅ محقَّق | `docs/testing-summary.md` |
| تحديد قائمة قطع كاملة ومبررة بـdatasheets | ✅ محقَّق | `docs/bom-verified.md` |
| تصميم دائرة تناظرية محسوبة (تضخيم، فلترة، حقن) | ✅ محقَّق | `docs/bom-verified.md` |
| بناء فيرموير كامل جاهز للرفع على عتاد حقيقي | ✅ محقَّق | `firmware/nexora_poc_firmware.ino` |
| **تمييز جهاز كهربائي حقيقي واحد عن آخر فعلياً** | ⏳ Needs Experimental Validation | لا يوجد دليل بعد — الهدف النهائي لهذه المرحلة |

**Notes:** هذه الأهداف خاصة بـPhase 0 حصراً. أهداف المراحل اللاحقة (كاميرا، AI، تطبيق) موثّقة بـ`docs/phased-roadmap.md` وليست جزءاً من نطاق هذا الملف عمداً.

**Dependencies:** `docs/bom-verified.md`, `docs/testing-summary.md`, `firmware/`.

**Status:** 5 من 6 أهداف محقَّقة؛ الهدف السادس بانتظار العتاد.

**Version:** 1.0

**Last Update:** بعد اكتمال آخر اختبار Wokwi موثّق.

**References:** `docs/testing-summary.md`.
