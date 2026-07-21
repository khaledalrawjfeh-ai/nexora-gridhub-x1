**الهدف (Purpose):** قيود العتاد تحديداً — يكمّل `02_Architecture/Limitations.md` (الأعم) بتفاصيل فيزيائية بحتة.

**الوصف (Description):** كل قيد هنا فيزيائي/تناظري، لا برمجي.

**التصميم (Design):**

| القيد | التفصيل |
|---|---|
| دقة ADC الداخلي محدودة (~250mV خطأ محتمل) | `docs/hardware-engineering-review.md` — سبب استخدام ADS131M08 خارجي بالتصميم التجاري النهائي، غير مطبَّق بـPOC |
| فلتر أحادي القطب فقط | تخفيف محدود لتوافقيات AD9833 العالية — مقبول حسابياً حتى 100kHz (`RCFilter.md`) |
| لا LDO منفصل للقسم التناظري | احتمال تداخل ضجيج بسيط بين الرقمي والتناظري — غير مؤكَّد بعد |
| معايرة ZMPT101B تعتمد على العيّنة | لا رقم ثابت — كل وحدة تحتاج ضبط بوتنشيومتر يدوي منفصل |
| قناة استشعار واحدة فقط | لا حماية من تداخل قنوات متعددة (Cross-talk) — غير ذي صلة بمرحلة قناة واحدة |

**المكونات (Components):** —

**الاعتماديات (Dependencies):** `docs/hardware-engineering-review.md`, `RCFilter.md`, `PowerDesign.md`, `CalibrationPoints.md`.

**القيود (Limitations):** —

**حالة الملف (Status):** Complete list as of design phase; may expand after hardware testing.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد المراجعة الهندسية الأخيرة للعتاد.

**المراجع (References):** `docs/hardware-engineering-review.md`.
