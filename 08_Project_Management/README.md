# Purpose
نقطة الدخول لمجلد 08_Project_Management — يجمع إدارة المشروع (مخاطر، افتراضات، قيود، ديون تقنية، خطة مستقبلية، سجل تغييرات، حالة عامة) من مصادر موجودة مسبقاً بالمستودع، دون تكرارها.

# Overview
هذا المجلد لا يقدّم معلومة تقنية جديدة — كل ملف هنا يجمّع أو يحيل لمصادر حقيقة موجودة فعلياً بمجلدات أخرى: [docs/phased-roadmap.md](../docs/phased-roadmap.md)، [docs/risk-register.md](../docs/risk-register.md)، [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md)، [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md)، [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md).

# Technical Details
لا مصدر جديد يُنشأ بهذا المجلد — الدور الوحيد هو إعادة تنظيم معلومات إدارة مشروع موجودة أصلاً، بنفس أسلوب "موثّق بالتفصيل في ..." المتّبَع بباقي المشروع.

# Components
| الملف بهذا المجلد | يغطي | المصدر الأساسي |
|---|---|---|
| [Roadmap.md](Roadmap.md) | خطة المراحل السبع (0-6) | [docs/phased-roadmap.md](../docs/phased-roadmap.md) |
| [RiskManagement.md](RiskManagement.md) | سجل المخاطر الكامل (سلامة، عتاد، برمجيات، مشروع) | [docs/risk-register.md](../docs/risk-register.md) |
| [Assumptions.md](Assumptions.md) | الافتراضات الفعلية المتّخذة (Gateway، تصميم للتوسع، بوابات الانتقال) | [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md) |
| [Constraints.md](Constraints.md) | قيود الميزانية، النطاق، والقاعدة الذهبية (Phase 0 قبل أي كود سحابي) | [docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/risk-register.md](../docs/risk-register.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md) |
| [TechnicalDebt.md](TechnicalDebt.md) | تجميع الديون التقنية الفعلية الموثَّقة بملفات أخرى | [06_Testing/KnownIssues.md](../06_Testing/KnownIssues.md), [07_Deployment/BuildInstructions.md](../07_Deployment/BuildInstructions.md), وملفات 04/05 |
| [FutureWork.md](FutureWork.md) | تجميع كل "Future Work" الموثَّق فعلياً عبر المشروع بمكان واحد | [docs/phased-roadmap.md](../docs/phased-roadmap.md) وكل ملفات المشروع ذات القسم |
| [ChangeLog.md](ChangeLog.md) | لا يوجد سجل تغييرات رسمي — موثَّق كغياب | — |
| [ProjectStatus.md](ProjectStatus.md) | لقطة حالة تجميعية لكل مجلدات المستودع (01-07) | كل ملفات *Status.md الموجودة |

# Current Implementation
كل المصادر المذكورة أعلاه موجودة فعلياً بالمستودع قبل إنشاء هذا المجلد.

# Dependencies
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/risk-register.md](../docs/risk-register.md), [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md), وكل ملفات *Status.md بمجلدات 01-07.

# Limitations
هذا المجلد تجميعي بطبيعته — أي تحديث بالمصدر الأصلي (مثلاً [docs/risk-register.md](../docs/risk-register.md)) يجب أن ينعكس هنا يدوياً؛ لا رابط آلي أو مزامنة بين الملفات.

# Future Work
لا شيء موثَّق بخصوص أتمتة تجميع هذا المجلد بأي ملف بالمستودع الحالي.

# Status
Reflects repository as committed.

# Repository Traceability
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/risk-register.md](../docs/risk-register.md), [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md).

# References
كل ملفات هذا المجلد، والمصادر المذكورة أعلاه.

Version: 1.0

Last Updated: بعد اعتماد 07_Deployment بالكامل (6/6 ملفات).
