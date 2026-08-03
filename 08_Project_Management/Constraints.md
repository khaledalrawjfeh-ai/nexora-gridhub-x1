# Purpose
تجميع القيود الفعلية الموثَّقة صراحة بالمستودع (ميزانية، نطاق، قاعدة تسلسل المراحل) — دون افتراض أي قيد غير مذكور.

# Overview
القيود هنا من ثلاثة مصادر فقط: [docs/phased-roadmap.md](../docs/phased-roadmap.md) (القاعدة الذهبية لتسلسل المراحل)، [docs/risk-register.md](../docs/risk-register.md) (قيد الميزانية)، و[01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md) (حدود النطاق الصريحة).

# Technical Details

**القيد الأهم — تسلسل المراحل الصارم ([docs/phased-roadmap.md](../docs/phased-roadmap.md)):**
"ما ننتقل للمرحلة 1 قبل ما هاي [Phase 0] تشتغل بثبات" — نص صريح وحرفي. أي عمل على البنية السحابية أو التطبيق (Phase 1+) خارج التحليل/التصميم النظري (كما بـADR-001) يُعتبر مخالفاً لهذا القيد قبل اجتياز بوابة Phase 0.

**قيد الميزانية ([docs/bom-verified.md](../docs/bom-verified.md)، المصدر الأصلي لرقم القطع):**
ميزانية صغيرة موثَّقة صراحة: **~28.5 دينار** (القيمة المحدَّثة حسب [docs/bom-verified.md](../docs/bom-verified.md): "المجموع المحدّث ~28.5 دينار بدل 27") — رقم متسق الآن بين [docs/risk-register.md](../docs/risk-register.md) و[01_Project_Overview/ProjectStatus.md](../01_Project_Overview/ProjectStatus.md). أي قطعة إضافية "احتياط" خارج قائمة [docs/bom-verified.md](../docs/bom-verified.md) تتجاوز هذا القيد ما لم تثبت حاجتها فعلياً بعد تجربة.

**قيود النطاق ([01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md)):**
خارج النطاق حالياً وبشكل صريح: دعم أجهزة/غرف متعددة، الكاميرات، تطبيق Flutter/تطوير سحابي منشور فعلياً، الذكاء الاصطناعي المدرَّب، وأي بنية Enterprise (RBAC، 2FA، آلاف المستخدمين). أي طلب لإضافة ميزة من خارج هذا النطاق يجب تقييمه أولاً مقابل تحقّق الهدف السادس بـ[Objectives.md](../01_Project_Overview/Objectives.md).

**قيد الموارد البشرية (مُستنتَج من [docs/risk-register.md](../docs/risk-register.md) القسم د حصراً، وليس مذكوراً كقيد منفصل بأي مكان آخر):**
مخاطرة "الشعور بالوحدة تقنياً بدون مجتمع دعم" مذكورة صراحة — يشير هذا لكون المشروع بلا فريق موثَّق، لكن لا نص صريح آخر بالمستودع يُقرّ هذا كـ"قيد" رسمي منفصل عن كونه مخاطرة.

# Components
لا يوجد — ملف تلخيصي.

# Current Implementation
كل القيود أعلاه مأخوذة حرفياً من نصوص موجودة مسبقاً — لا قيد افتُرض من خارج هذه المصادر الثلاثة.

# Dependencies
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/risk-register.md](../docs/risk-register.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md), [01_Project_Overview/Objectives.md](../01_Project_Overview/Objectives.md), [docs/bom-verified.md](../docs/bom-verified.md).

# Limitations
- قيد تسلسل المراحل يعتمد بالكامل على تعريف ذاتي لـ"يشتغل بثبات" (بوابة Phase 0: تمييز 2-3 أجهزة لمدة أسبوع) — لا معيار قياس آلي أو مستقل يؤكد اجتياز هذه البوابة، فقط ملاحظة يدوية متوقَّعة.
- لا قيد زمني (Deadline) صريح موثَّق لإنجاز Phase 0 أو أي مرحلة أخرى بأي ملف بالمستودع.

# Future Work
لا شيء موثَّق بخصوص قيود مستقبلية جديدة بأي ملف بالمستودع الحالي.

# Status
Reflects documented constraints as committed.

# Repository Traceability
[docs/phased-roadmap.md](../docs/phased-roadmap.md) (قسم Phase 0)، [docs/risk-register.md](../docs/risk-register.md) (القسم د، بعد تصحيح رقم الميزانية)، [docs/bom-verified.md](../docs/bom-verified.md) (المصدر الأصلي للرقم المحدَّث)، [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md)، [01_Project_Overview/ProjectStatus.md](../01_Project_Overview/ProjectStatus.md).

# References
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/risk-register.md](../docs/risk-register.md), [docs/bom-verified.md](../docs/bom-verified.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md), [01_Project_Overview/Objectives.md](../01_Project_Overview/Objectives.md), [01_Project_Overview/ProjectStatus.md](../01_Project_Overview/ProjectStatus.md).

Version: 1.1

Last Updated: بعد توحيد رقم الميزانية (~28.5 دينار) بين [docs/risk-register.md](../docs/risk-register.md) و[01_Project_Overview/ProjectStatus.md](../01_Project_Overview/ProjectStatus.md).
