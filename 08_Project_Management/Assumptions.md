# Purpose
تجميع الافتراضات الهندسية الفعلية المتّخذة بالمشروع كما هي موثَّقة بملفات القرار الموجودة — دون افتراض أي شيء جديد غير مذكور صراحة.

# Overview
كل افتراض هنا مأخوذ حرفياً من [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md) أو [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md) — لا افتراض مُضاف من خارج هذين المصدرين.

# Technical Details

**افتراضات من [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md):**
- افتراض أن نمط Gateway (Cloud Function كوسيط) مبرَّر رغم تعقيده الإضافي البسيط، لأن "تكلفة بنائه الآن بسيطة، وتكلفة تأجيله لاحقاً عالية" — عكس مبدأ عدم البناء المبكر المعتاد، وموسوم صراحة كاستثناء مبرَّر.
- افتراض أن مخطط البيانات (`homeId`/`deviceId` من البداية) يجب أن يُصمَّم قابلاً للتوسع لبيوت/أجهزة متعددة **دون بناء تلك الميزات فعلياً الآن** — تمييز صريح بين "تصميم يستوعب المستقبل" و"بناء المستقبل الآن".
- افتراض أن Phase 1 (تطبيق مراقبة أساسي) لن يحتاج بطاقة ائتمان (خطة Firebase Spark) — مبني على حدود الخطة المجانية وقت كتابة الملف، وموسوم صراحة بالمصدر بأنه عرضة للتغيّر.

**افتراضات من [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md):**
- افتراض "آخر لحظة مسؤولة" (Last Responsible Moment): لا تُتَّخذ قرارات مكلفة التراجع قبل الحاجة الفعلية — مثاله المذكور: تأجيل البنية السحابية حتى ثبوت المفهوم فيزيائياً.
- افتراض أن قناة استشعار واحدة كافية لإثبات المفهوم بمرحلة POC، بدل 12 قناة.
- افتراض أن أي مبدأ من هذه المبادئ **قابل للكسر بمبرر هندسي موثَّق** — وليس قاعدة جامدة (نص صريح بالمصدر).

# Components
لا يوجد — ملف تلخيصي.

# Current Implementation
كل الافتراضات أعلاه مرتبطة بقرارات تصميم فعلية موثَّقة ([docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md))، وليست افتراضات نظرية غير مربوطة بقرار حقيقي.

# Dependencies
[docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md).

# Limitations
- افتراض تكلفة Firebase Spark (0 دينار) عرضة للتغيّر — الملف الأصلي نفسه يحذّر: "Firebase غيّر سياسته 3 مرات مؤخراً".
- افتراض أن بوابة Phase 0 (تمييز ثابت لـ2-3 أجهزة لمدة أسبوع) ستتحقق فعلياً — **لم يُختبَر بعد**، حسب [06_Testing/TestStatus.md](../06_Testing/TestStatus.md) (0 اختبار عتاد حقيقي منفَّذ حتى تاريخه).
- افتراض "التصميم للتوسع دون بناء التوسع" يعتمد بالكامل على أن مخطط البيانات المقترح بـADR-001 صحيح فعلياً لاحتياجات Phase 2+ — لم يُختبَر بأي بيانات حقيقية بعد لأنه تصميم فقط، بدون كود.

# Future Work
لا شيء إضافي — كل افتراض هنا يخص قراراً موثَّقاً بالفعل بـADR-001، وأي تحديث مستقبلي له يجب أن يحدث بذلك الملف نفسه أولاً.

# Status
Reflects documented assumptions as committed — لا افتراض واحد بهذا الملف غير موجود بمصدره الأصلي.

# Repository Traceability
[docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md) (الأقسام 1، 3، 5)، [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md) (المبادئ 1-5).

# References
[docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [02_Architecture/DesignPrinciples.md](../02_Architecture/DesignPrinciples.md), [06_Testing/TestStatus.md](../06_Testing/TestStatus.md), [08_Project_Management/Roadmap.md](Roadmap.md).

Version: 1.0

Last Updated: بعد اعتماد 08_Project_Management/RiskManagement.md.
