# Contributing

هذا مشروع فردي بمرحلة Phase 0 (راجع [`docs/risk-register.md`](docs/risk-register.md): "الشعور بالوحدة تقنياً" موثَّق كمخاطرة فعلية). لا عملية مراجعة رسمية (formal review process) موجودة بعد — هذا الملف يوضّح الحد الأدنى فقط.

## أهم قاعدة قبل أي مساهمة
هذا المشروع يتبع تسلسل مراحل صارم موثَّق بـ[`docs/phased-roadmap.md`](docs/phased-roadmap.md):

> "ما ننتقل للمرحلة 1 قبل ما هاي [Phase 0] تشتغل بثبات."

بوابة الانتقال (تمييز ثابت لـ2-3 أجهزة كهربائية حقيقية لمدة أسبوع) **لم تُجتَز بعد** حسب [`06_Testing/TestStatus.md`](06_Testing/TestStatus.md). أي مساهمة على مستوى Phase 1+ (تطبيق موبايل، سحابة، إلخ) قبل اجتياز هذه البوابة ستُرفض على الأرجح — راجع [`08_Project_Management/Constraints.md`](08_Project_Management/Constraints.md).

## المساهمة الأكثر قيمة حالياً
تنفيذ أي خطوة من [`03_Hardware/HardwareValidationPlan.md`](03_Hardware/HardwareValidationPlan.md) على عتاد حقيقي وتقرير النتيجة (استخدم قالب [Hardware Validation Report](.github/ISSUE_TEMPLATE/hardware_validation_report.md)) — هذا هو العائق الفعلي الوحيد أمام المشروع حالياً.

## أخطاء وتوثيق
افتح Issue أو PR عادي، مستنداً لقالب [Bug Report](.github/ISSUE_TEMPLATE/bug_report.md) أو [Pull Request](.github/PULL_REQUEST_TEMPLATE.md).

## القاعدة الذهبية للتوثيق
أي إضافة توثيقية يجب أن تكون قابلة للتتبّع (Repository Traceability) لملف كود أو دليل فعلي — بدون ادّعاءات أو ميزات غير موجودة، بنفس المنهجية المتّبَعة بكل ملفات 01-08.
