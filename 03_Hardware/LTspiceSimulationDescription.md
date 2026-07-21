**الهدف (Purpose):** وصف محاكاة LTspice مقترحة للدائرة التناظرية — **لم تُنفَّذ أي محاكاة LTspice فعلياً بعد**.

**الوصف (Description):** Specification لتجربة محاكاة مستقبلية اختيارية، تكمّل (لا تُغني عن) الحساب اليدوي الموجود بـ`RCFilter.md` و`InjectionCircuit.md`.

**التصميم (Design):**

لو أُنشئت لاحقاً، يجب أن تغطي المحاكاة:
1. **دائرة التضخيم (MCP6022):** تأكيد Gain=4.3 ومقارنة الخرج الفعلي بالمحاكي مقابل 2.58Vpp المحسوبة يدوياً.
2. **الفلتر RC:** رسم استجابة التردد (Bode plot) للتأكد من انطباق منحنى التخفيف الفعلي مع جدول `RCFilter.md`.
3. **حقن الضجيج:** إضافة مصدر ضجيج بسيط لمحاكاة تأثير spurs الـAD9833 على القراءة النهائية.

**المكونات (Components):** نماذج SPICE لـMCP6022 (متوفرة من Microchip)، AD9833 (قد يحتاج نموذج مبسَّط يدوي إذا لم يتوفر نموذج SPICE رسمي).

**الاعتماديات (Dependencies):** `RCFilter.md`, `InjectionCircuit.md` (القيم المرجعية للمقارنة).

**القيود (Limitations):** **لا ملف .asc موجود بهذا المستودع** — هذا وصف نصي لتجربة مقترحة فقط، وليست أولوية قبل الاختبار الفعلي على عتاد حقيقي (الحساب اليدوي الموجود كافٍ لمرحلة POC حسب `docs/hardware-engineering-review.md`).

**حالة الملف (Status):** Specification only — not performed. Optional, not required before hardware purchase.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `docs/hardware-engineering-review.md`.
