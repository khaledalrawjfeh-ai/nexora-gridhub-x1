# Purpose
تلخيص سجل المخاطر الكامل الموثَّق بـ[docs/risk-register.md](../docs/risk-register.md) من زاوية إدارة المشروع — دون تكرار الجداول الكاملة.

# Overview
سجل المخاطر الأصلي مقسَّم لأربعة أقسام: (أ) سلامة كهربائية، (ب) عتاد/مكونات، (ج) برمجيات/فيرموير، (د) مخاطر المشروع نفسه (غير تقنية). القسمان (أ) و(د) هما الأهم من زاوية إدارة المشروع تحديداً.

# Technical Details

**أعلى 3 مخاطر سلامة (🔴، حسب خلاصة [docs/risk-register.md](../docs/risk-register.md) نفسها):**
1. اختراق العزل الجلفاني بالخطأ (جسر مع مرجع أرضي 220 فولت عبر جهاز آخر).
2. عدم فصل التيار قبل أي تعديل بالتوصيل.
3. تجاوز تصنيف المحول العازل (VA rating) عند التحميل.

**مخاطر المشروع نفسه (القسم د — الأهم لإدارة المشروع، وموسومة صراحة "عشناها فعلياً"):**
| المخاطرة | الاحتمالية | الحالة الفعلية |
|---|---|---|
| توسّع النطاق (Scope Creep) | عالي | **صار فعلياً** — طلب "منصة enterprise" قبل عمل حساس واحد، حسب النص الصريح بالمصدر |
| شلل التحليل (Analysis Paralysis) | عالي | **صار فعلياً** — كتابة وثائق بدل كود فعلي، حسب النص الصريح بالمصدر |
| نفاد الحماس بعد أول عائق تقني | متوسط | لم يُذكَر وقوعه فعلياً بالمصدر |
| تجاوز الميزانية الصغيرة (~28.5 دينار) | متوسط | لم يُذكَر وقوعه فعلياً بالمصدر |
| الشعور بالوحدة تقنياً بدون مجتمع دعم | متوسط | لم يُذكَر وقوعه فعلياً بالمصدر |

**مخاطر برمجية/فيرموير ذات صلة مباشرة بملفات موجودة:**
- خطأ تزامن العينات (phase error) — معالَج فعلياً بالكود، موثَّق بالتفصيل بـ[04_Firmware/ADC.md](../04_Firmware/ADC.md).
- فشل تحميل LittleFS — معالَج فعلياً بالكود (رسالة Serial)، موثَّق بـ[04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md).
- WiFi ينقطع وما يعيد الاتصال تلقائياً — **لم يُعالَج بالكود بعد**، موثَّق كقيد فعلي بـ[04_Firmware/WiFi.md](../04_Firmware/WiFi.md).

# Components
لا يوجد — ملف تلخيصي.

# Current Implementation
سجل المخاطر بالكامل موجود مسبقاً بـ[docs/risk-register.md](../docs/risk-register.md) — هذا الملف لا يضيف مخاطرة جديدة، فقط يعيد ترتيب ما هو موجود من زاوية إدارة المشروع.

# Dependencies
[docs/risk-register.md](../docs/risk-register.md) (المصدر الكامل)، [04_Firmware/ADC.md](../04_Firmware/ADC.md), [04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md), [04_Firmware/WiFi.md](../04_Firmware/WiFi.md) (المخاطر البرمجية المرتبطة مباشرة بكود موثَّق).

# Limitations
- التصنيفات (احتمالية/خطورة) بالسجل الأصلي **هندسية تقديرية وليست إحصائية دقيقة** — نص صريح بمقدمة [docs/risk-register.md](../docs/risk-register.md) نفسه.
- مخاطرتا "توسّع النطاق" و"شلل التحليل" مسجَّلتان كواقعتين فعلياً — لا خطة تخفيف مطبَّقة فعلياً بالكود لهما (فقط توصية سلوكية بالمصدر: "ارجع دايماً لسؤال: هل هاد ضروري").
- خطر "WiFi ما بيعيد الاتصال تلقائياً" لا يزال قائماً فعلياً بالكود حتى تاريخه (موثَّق بـ[04_Firmware/WiFi.md](../04_Firmware/WiFi.md)).

# Future Work
لا شيء موثَّق بخصوص خطة تخفيف مخاطر مستقبلية رسمية بأي ملف بالمستودع الحالي، بما في ذلك [docs/phased-roadmap.md](../docs/phased-roadmap.md) — فقط الملاحظات التوجيهية العامة الموجودة بـ[docs/risk-register.md](../docs/risk-register.md) نفسه (مثل "حد أقصى وثيقة وحدة صفحة قبل أي مرحلة برمجية جديدة" لمخاطرة شلل التحليل).

# Status
Current as of docs/risk-register.md as committed — سجل شامل، تصنيف هندسي غير مقاس إحصائياً.

# Repository Traceability
[docs/risk-register.md](../docs/risk-register.md) (الأقسام أ، ب، ج، د كاملة)، [04_Firmware/ADC.md](../04_Firmware/ADC.md), [04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md), [04_Firmware/WiFi.md](../04_Firmware/WiFi.md).

# References
[docs/risk-register.md](../docs/risk-register.md), [docs/bom-verified.md](../docs/bom-verified.md), [04_Firmware/ADC.md](../04_Firmware/ADC.md), [04_Firmware/ErrorHandling.md](../04_Firmware/ErrorHandling.md), [04_Firmware/WiFi.md](../04_Firmware/WiFi.md), [08_Project_Management/Roadmap.md](Roadmap.md).

Version: 1.1

Last Updated: بعد تصحيح رقم الميزانية (~28.5 دينار).
