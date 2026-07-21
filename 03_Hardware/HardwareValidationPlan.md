**الهدف (Purpose):** خطة التحقق الفعلية بالترتيب، لأول مرة تتوفر فيها القطع.

**الوصف (Description):** تسلسل اختبار منطقي، من الأبسط للأعقد، كل خطوة تثبت جزءاً واحداً فقط.

**التصميم (Design):**

1. **اختبار بنش العزل لوحده** (بدون أي إلكترونيات) — تأكيد الخرج 12-24V AC وسلامة الفيوز.
2. **اختبار AD9833 لوحده** — قياس الخرج الخام (~0.6Vpp) بملتيميتر/أوسيلوسكوب عند عدة ترددات.
3. **اختبار مرحلة MCP6022 + الفلتر** — قياس الخرج بعد التضخيم، مقارنة مع `RCFilter.md` (~2.58Vpp).
4. **معايرة ZMPT101B وSCT-013 منفردين** — حسب `CalibrationPoints.md`، بدون حقن إشارة بعد.
5. **رفع الفيرموير الحقيقي** (`firmware/nexora_poc_firmware.ino`) على العتاد، والتأكد من قراءات Serial منطقية.
6. **اختبار كامل بحمل بسيط معروف** (مقاومة/محرك صغير) على البنش المعزول — أول قراءة AIS حقيقية.
7. **مقارنة بصمة الحمل المعروف** مع التوقع النظري (مقاومة صرفة = طور قريب من صفر، إلخ).

**المكونات (Components):** كل قطع `BOM.md`.

**الاعتماديات (Dependencies):** `Isolation.md`, `CalibrationPoints.md`, `firmware/nexora_poc_firmware.ino`, `docs/testing-summary.md` (لتحديث النتائج الفعلية هناك بعد كل خطوة).

**القيود (Limitations):** هذه الخطة نفسها **Needs Experimental Validation** بطبيعتها — لم تُنفَّذ أي خطوة منها فعلياً بعد.

**حالة الملف (Status):** Plan defined — execution pending hardware acquisition.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `docs/testing-summary.md`, `docs/risk-register.md`.
