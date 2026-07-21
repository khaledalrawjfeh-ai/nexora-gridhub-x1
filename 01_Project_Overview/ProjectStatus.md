**Purpose:** لقطة حالة حيّة للمشروع، مصمَّمة لتُحدَّث بشكل دوري مع كل إنجاز فعلي — بعكس الملفات الأخرى بهذا المجلد التي تبقى ثابتة نسبياً.

**Description:** جدول حالة مباشر، تاريخ آخر تحديث يهم هنا أكثر من أي ملف آخر بالمجلد.

**Main Content:**

| المحور | الحالة | آخر دليل |
|---|---|---|
| التصميم الهندسي (دائرة + قطع) | ✅ Complete | `docs/bom-verified.md` |
| الفيرموير | ✅ Complete (غير مختبر على عتاد حقيقي) | `firmware/nexora_poc_firmware.ino` |
| اختبارات المحاكاة (Wokwi) | ✅ 3/3 نجحت | `docs/testing-summary.md` |
| شراء القطع | ⏳ لم يتم بعد | — |
| التجميع الفعلي | ⏳ لم يبدأ | — |
| إثبات تمييز الأجهزة | ⏳ Needs Experimental Validation | — |

**آخر حدث فعلي موثّق:** اكتمال تصميم الدائرة التناظرية (op-amp، فلتر، دائرة الحقن) بأرقام محسوبة من datasheets حقيقية.

**الحدث التالي المتوقع:** شراء قائمة القطع (`docs/bom-verified.md`) عند توفر الميزانية (~28.5 دينار).

**Notes:** هذا الملف هو المرجع الوحيد بالمجلد الذي يُتوقَّع تعديله بشكل متكرر — باقي ملفات هذا المجلد (Vision, Scope, Abstract...) أكثر ثباتاً بطبيعتها.

**Dependencies:** يعتمد على كل ملف بـ`docs/` كمصدر حقيقة.

**Status:** Current as of last update below.

**Version:** 1.0

**Last Update:** بعد نجاح آخر اختبار Wokwi (step3_webserver_api).

**References:** `docs/testing-summary.md`, `docs/phased-roadmap.md`.
