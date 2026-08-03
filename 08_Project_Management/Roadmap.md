# Purpose
تلخيص خطة المراحل الفعلية الموثَّقة بـ[docs/phased-roadmap.md](../docs/phased-roadmap.md) من زاوية إدارة المشروع — دون تكرار النص الكامل.

# Overview
7 مراحل (0 إلى 6) بترتيب صارم، كل مرحلة لها "بوابة انتقال" (Transition Gate) واضحة لا يجوز تجاوز المرحلة التالية قبل تحقّقها فعلياً — موثَّقة بالكامل بـ[docs/phased-roadmap.md](../docs/phased-roadmap.md).

# Technical Details

| المرحلة | الهدف | بوابة الانتقال | الحالة الحالية |
|---|---|---|---|
| 0 | تثبيت العتاد فعلياً (قناة واحدة، AIS، Goertzel) | تمييز ثابت بين 2-3 أجهزة لمدة أسبوع تجربة على الأقل | ⏳ جارية — لم تجتز البوابة بعد (0 اختبار عتاد حقيقي منفَّذ، حسب [06_Testing/TestStatus.md](../06_Testing/TestStatus.md)) |
| 1 | تطبيق مراقبة عن بعد أساسي (Flutter + Firebase Spark) | استخدام يومي فعلي أسبوعين بدون أعطال | ❌ لم تبدأ — التصميم فقط ([docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md))، لا كود |
| 2 | توسيع الحساسات ومشاركة العائلة (Firestore) | استقرار عبر فصول مختلفة + استخدام فرد عائلة فعلي | ❌ لم تبدأ |
| 3 | كاميرا + Tailscale VPN | استخدام فعلي للكاميرا عن بعد لأسابيع | ❌ لم تبدأ |
| 4 | أتمتة بقواعد بسيطة (Cloud Functions) | 3-4 سيناريوهات مستخدمة يومياً فعلياً | ❌ لم تبدأ |
| 5 | ذكاء اصطناعي (نماذج جاهزة أولاً) | بيانات استخدام حقيقية كافية متوفرة | ❌ لم تبدأ |
| 6 | مستوى Enterprise (RBAC، 2FA، Audit Logs) | مستخدمون حقيقيون متعددون وتمويل حقيقي | ❌ لم تبدأ — يحتاج تمويلاً وفريقاً حقيقياً حسب النص الصريح |

**القرار الوحيد المتّخذ مسبقاً لمرحلة لاحقة (استثناء موثَّق):** نمط Gateway عبر Cloud Function لـPhase 1 (بدل الكتابة المباشرة) — قرار تصميمي فقط، بدون كود، موثَّق بـ[docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md).

# Components
لا يوجد — ملف تلخيصي.

# Current Implementation
Phase 0 فقط قيد التنفيذ الفعلي؛ لا سطر كود واحد مكتوب لأي مرحلة 1 فما فوق — فقط تحليل وتصميم (ADR-001).

# Dependencies
[docs/phased-roadmap.md](../docs/phased-roadmap.md) (النص الكامل)، [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md) (تصميم Phase 1)، [06_Testing/TestStatus.md](../06_Testing/TestStatus.md) (حالة بوابة Phase 0 الفعلية).

# Limitations
- بوابة Phase 0 لم تُجتَز بعد — أي عمل على Phase 1 فما فوق يُعتبر سابقاً لأوانه حسب القاعدة الصريحة بـ[docs/phased-roadmap.md](../docs/phased-roadmap.md): "ما ننتقل للمرحلة 1 قبل ما هاي تشتغل بثبات".
- تكاليف الخدمات السحابية المذكورة بجدول Phase 1-6 (Firebase Spark/Blaze) عرضة للتغيّر — الملف الأصلي نفسه يحذّر من ذلك صراحة ("Firebase نفسه غيّر سياسته 3 مرات مؤخراً").
- Phase 6 تحديداً موسومة صراحة بالمصدر بأنها **تحتاج تمويلاً وفريقاً حقيقياً** — غير قابلة للتحقيق بالوضع الحالي (مطوّر واحد، بدون تمويل موثَّق).

# Future Work
كل المراحل 1 إلى 6 هي "Future Work" بحد ذاتها، موثَّقة بالتفصيل الكامل بـ[docs/phased-roadmap.md](../docs/phased-roadmap.md) — لا تفصيل إضافي يُخترَع هنا.

# Status
Phase 0 in progress — لم تجتز بوابتها بعد. المراحل 1-6: Planned فقط (تصميم Phase 1 موجود جزئياً بـADR-001، بدون كود).

# Repository Traceability
[docs/phased-roadmap.md](../docs/phased-roadmap.md) (الجدول الكامل والمراحل السبع)، [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md)، [06_Testing/TestStatus.md](../06_Testing/TestStatus.md).

# References
[docs/phased-roadmap.md](../docs/phased-roadmap.md), [docs/adr-001-cloud-infrastructure.md](../docs/adr-001-cloud-infrastructure.md), [06_Testing/TestStatus.md](../06_Testing/TestStatus.md), [01_Project_Overview/Scope.md](../01_Project_Overview/Scope.md).

Version: 1.0

Last Updated: بعد اعتماد 08_Project_Management/README.md.
