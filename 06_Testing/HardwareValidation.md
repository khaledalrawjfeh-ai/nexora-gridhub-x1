# Purpose
توثيق خطة التحقق من العتاد كما هي موجودة فعلياً بـ`03_Hardware/HardwareValidationPlan.md` — خطة معتمَدة، لم تُنفَّذ أي خطوة منها بعد.

# Overview
`03_Hardware/HardwareValidationPlan.md` يحدّد تسلسل 7 خطوات اختبار عتاد، من الأبسط للأعقد، لكل خطوة تثبت جزءاً واحداً فقط قبل الانتقال للتالي. هذا الملف لا يكرر تلك الخطة بالتفصيل — بل يوثّق حالتها من زاوية "الاختبار" تحديداً، ويحيل للملف الأصلي لكل تفصيل تقني.

# Technical Details
موثَّق بالتفصيل الكامل في `03_Hardware/HardwareValidationPlan.md`. خلاصة التسلسل السبعة (بالترتيب المعتمَد هناك): اختبار بنش العزل لوحده → اختبار AD9833 لوحده → اختبار مرحلة MCP6022 + الفلتر → معايرة ZMPT101B وSCT-013 منفردين → رفع الفيرموير الحقيقي والتأكد من قراءات Serial → اختبار كامل بحمل بسيط معروف → مقارنة بصمة الحمل المعروف مع التوقع النظري.

# Components
كل قطع `03_Hardware/BOM.md` (المكوّنات المطلوبة فعلياً لتنفيذ أي خطوة من الخطة).

# Current Implementation
**لم تُنفَّذ أي خطوة من الخطة حتى الآن** — نص صريح بـ`03_Hardware/HardwareValidationPlan.md` نفسه تحت "القيود": "هذه الخطة نفسها Needs Experimental Validation بطبيعتها — لم تُنفَّذ أي خطوة منها فعلياً بعد".

# Dependencies
`03_Hardware/HardwareValidationPlan.md` (الخطة الكاملة)، `03_Hardware/Isolation.md`، `03_Hardware/CalibrationPoints.md`، `firmware/nexora_poc_firmware.ino` (الخطوة 5 من الخطة)، `docs/testing-summary.md` (الوجهة المقصودة لتسجيل النتائج الفعلية بعد كل خطوة)، `docs/risk-register.md` (مخاطر مرتبطة مباشرة بمرحلة اختبار العتاد، مثل اختراق العزل الجلفاني وتحميل زائد على المحول العازل).

# Limitations
- الخطة بأكملها غير منفَّذة — لا نتيجة حقيقية واحدة لأي خطوة من الخطوات السبع.
- تنفيذ أي خطوة يعتمد على توفر عتاد فعلي مُشترى (موثَّق كشرط بـ`03_Hardware/HardwareValidationPlan.md` نفسه: "لأول مرة تتوفر فيها القطع") — لا جدول زمني لتوفر هذا العتاد موثَّق بأي ملف بالمستودع.
- مخاطر فعلية موثَّقة بـ`docs/risk-register.md` مرتبطة مباشرة بمرحلة هذا الاختبار تحديداً (اختراق العزل الجلفاني بالخطأ، تحميل زائد على المحول العازل، حساس تيار بمدى غير مناسب) — يجب مراعاتها عند التنفيذ الفعلي.

# Future Work
تنفيذ الخطوات السبع بالترتيب المحدَّد بـ`03_Hardware/HardwareValidationPlan.md` عند توفر العتاد، وتحديث `docs/testing-summary.md` بالنتائج الفعلية بعد كل خطوة (نص صريح موجود بذلك الملف).

# Status
Plan defined — execution pending hardware acquisition (نفس الحالة الموثَّقة بـ`03_Hardware/HardwareValidationPlan.md`).

# Repository Traceability
`03_Hardware/HardwareValidationPlan.md` (الخطة الكاملة بسبع خطوات)، `docs/testing-summary.md` (قسم "الاختبارات غير المنفّذة (بانتظار العتاد)")، `docs/risk-register.md`.

# References
`03_Hardware/HardwareValidationPlan.md`, `03_Hardware/BOM.md`, `03_Hardware/Isolation.md`, `03_Hardware/CalibrationPoints.md`, `docs/testing-summary.md`, `docs/risk-register.md`, `06_Testing/TestingStrategy.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/IntegrationTesting.md.
