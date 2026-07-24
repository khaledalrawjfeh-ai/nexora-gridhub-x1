# Dashboard Overview

## Purpose
توثيق واجهة `dashboard.html` كما هي موجودة فعلياً بالمستودع اليوم، من الأعلى للأسفل، بدون أي وصف لأي واجهة مستقبلية أو مخطَّطة.

## Overview
الداشبورد صفحة واحدة (`firmware/data/dashboard.html`، 340 سطر)، عربية RTL بثيم داكن، تُبثّ مباشرة من ESP32-S3 عبر `GET /` (موثَّق بـ`04_Firmware/REST_API.md`). لا صفحات أخرى، لا توجيه (routing)، لا قائمة تنقّل — كل شيء بصفحة واحدة (`<div class="wrap">`).

## Dashboard Layout
بترتيب الظهور الفعلي بالكود المصدري، من الأعلى للأسفل:

**1. Top Bar (`.topbar`):**
عنصران متقابلان: يساراً نقطة حالة اتصال (`connDot`) بجانب نص حالة (`connText`) يبدأ بقيمة `"SEARCHING"`؛ يميناً نص ثابت `"NEXORA · GRIDHUB X1 · CH-1"` (`ipText`) — رغم اسم المتغيّر `ipText`، القيمة المعروضة فعلياً بالكود نص ثابت وليس عنوان IP حقيقياً.

**2. Connection Status:**
جزء من الـTop Bar نفسها — نقطة ملوَّنة (`.dot`) بثلاث حالات ممكنة بالـCSS: idle (رمادي، افتراضي)، good (أخضر مع توهّج)، warn (أصفر مع توهّج). النص المرافق يتغيّر بين `"SEARCHING"` / `"LIVE"` / `"RETRYING"` حسب دالة `setConn()`.

**3. Hero Panel (`.panel.hero`, `id="heroPanel"`):**
يحتوي عنوان فرعي ثابت `"Impedance spectrum · 10–100 kHz"`، ومفتاح ألوان (Legend) لثلاثة خطوط محتملة: `|Z(f)|` (المقدار)، `∠Z(f)` (الطور)، وعنصر "ghost" مخفي افتراضياً (`display:none`) يظهر فقط عند اختيار مرجع محفوظ.

**4. Spectrum Visualization:**
عنصر `<svg id="scopeSvg" viewBox="0 0 680 260">` — شبكة خلفية (10 خطوط رأسية للترددات، 5 خطوط أفقية)، مع تسميات محور تردد كل 3 نقاط (`10k`, `40k`, `70k`, `100k`). يُرسَم خطّان حيّان فعلياً عند توفر بيانات: مقدار الممانعة المطبَّع (`--trace-mag`) وطورها (`--trace-phase`)، بالإضافة لخط متقطّع رمادي شبح (`--text-faint`, dashed) عند اختيار مرجع محفوظ للمقارنة.

**5. Device Identification + Confidence Indicator (أول لوحة بالصف الثاني):**
عنوان فرعي `"Identified device"`، نقطة حالة (`idDot`، تبدأ `idle`)، اسم الجهاز المكتشَف (`idName`، يبدأ `"—"`)، شريط ثقة مرئي (`confidence-track` / `confidence-fill`)، ونص توضيحي (`confLabel`، يبدأ `"no reading yet"`).

**6. Reference Devices + Calibration Section (ثاني لوحة بالصف الثاني):**
عنوان فرعي `"Save current reading as reference"`، حقل نص لاسم الجهاز (`devName`، حد أقصى 20 حرفاً)، زر `"Save"` (`calBtn`)، وقائمة مراجع محفوظة (`refsList`) تبدأ بنص `"no references saved yet"` وتتحول لاحقاً لـ"chips" قابلة للضغط.

**Footer:** لا يوجد — لا عنصر تذييل (footer) بأي مكان من الكود المصدري.

## User Workflow

**1. فتح الصفحة:** يُنفَّذ `render()` فوراً (رسم شبكة فارغة بدون خطوط بيانات)، ثم `loadDevices()` و`pollSpectrum()` يبدآن تلقائياً (آخر سطرين بالسكربت) — لا حاجة لأي إجراء من المستخدم.

**2. انتظار التحديث الحي:** كل 1600ms (`setTimeout(pollSpectrum, 1600)`)، تُستدعى `/api/spectrum` من جديد؛ عند النجاح تتحدث حالة الاتصال لـ`LIVE`، يُعاد رسم الخطوط، وتومض لوحة الطيف (`pulse()` — إضافة/إزالة صنف CSS `pulse` مؤقتاً)، وتتحدث نتيجة التعرف على الجهاز وشريط الثقة.

**3. اختيار مرجع محفوظ:** الضغط على "chip" باسم جهاز محفوظ يستدعي `/api/device?id=...`، يعرض بياناته كخط شبح متقطّع فوق الرسم الحي، ويُظهر Legend الشبح باسم الجهاز. ضغطة ثانية على نفس الـchip تخفي الشبح (سلوك toggle).

**4. حفظ معايرة جديدة:** كتابة اسم بحقل `devName` والضغط `Save` يعطّل الزر مؤقتاً (نص "Saving…")، يستدعي `/api/calibrate?name=...`، يفرّغ الحقل، يعيد تحميل قائمة المراجع (`loadDevices()`)، ثم يعيد تفعيل الزر.

**5. فقدان الاتصال:** فشل أي استدعاء لـ`/api/spectrum` (استثناء بـ`catch`) يغيّر حالة الاتصال لـ`RETRYING` فقط — **الـPolling يستمر بدون توقف** (لا حاجة لإعادة تحميل الصفحة). فشل `/api/devices` يُتجاهَل بصمت (تعليق صريح بالكود: "keep previous list on transient failure") — تبقى القائمة القديمة معروضة كما هي.

## Live Data
| العنصر المعروض | مصدره |
|---|---|
| خط المقدار/الطور بالرسم الحي | `GET /api/spectrum` → `magnitude[]`, `phase[]` |
| اسم الجهاز المتعرَّف عليه + نسبة الثقة | `GET /api/spectrum` → `identified`, `distance` |
| قائمة الـchips بالمراجع | `GET /api/devices` → `devices[]` |
| الخط الشبح عند اختيار مرجع | `GET /api/device?id=` → `magnitude[]`, `phase[]` |
| حفظ مرجع جديد | `GET /api/calibrate?name=` |

## Current Features
- عرض حي لطيف الممانعة (مقدار وطور) عبر Polling كل 1600ms.
- تعرّف تلقائي على أقرب جهاز محفوظ مع نسبة ثقة مرئية.
- حفظ مرجع جديد باسم مخصَّص من المستخدم.
- عرض ومقارنة بصرية (Ghost Overlay) لأي مرجع محفوظ مقابل القراءة الحية.
- مؤشر حالة اتصال (SEARCHING / LIVE / RETRYING).

## Not Implemented
- تسجيل دخول/مصادقة مستخدم — Future Work.
- صفحات متعددة أو تنقّل (routing) — Future Work.
- حذف أو تعديل مرجع محفوظ من الواجهة — Future Work.
- تصدير البيانات (CSV/PDF) من الواجهة — Future Work.
- إشعارات (Notifications) — Future Work.
- وضع عمل بدون اتصال (Offline Mode) — Future Work.
- تبديل لغة الواجهة (الواجهة عربية RTL ثابتة بالكود) — Future Work.
- عرض عنوان IP حقيقي بمكان `ipText` (القيمة اليوم نص ثابت غير ديناميكي) — Needs Experimental Validation لمعرفة ما إذا كان هذا سلوكاً مقصوداً أم فجوة بسيطة.

## Responsive Behavior
- `<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">` مضبوط فعلياً بالكود.
- الحاوية الرئيسية `.wrap` محدودة بـ`max-width:760px` وتتوسّط الصفحة تلقائياً.
- نقطة كسر واحدة فعلية بالكود: `@media (max-width:620px){.row{grid-template-columns:1fr;}}` — تتحول لوحتا "Identified device" و"Save current reading as reference" من عمودين (`1.15fr 1fr`) لعمود واحد تحت 620px عرض.
- لا نقاط كسر إضافية أخرى بالكود لأي عنصر غير `.row` (الـHero Panel وTop Bar لا تتغيّر بنيتهما عبر Media Queries).

## Accessibility
- `<html lang="ar" dir="rtl">` — لغة واتجاه الصفحة مضبوطان صراحة.
- عنصر الرسم الحي الوحيد يحمل سمتي وصول: `role="img"` و`aria-label="Live impedance magnitude and phase across the frequency sweep"` على `#scopeSvg`.
- `:focus-visible{outline:2px solid var(--trace-phase);outline-offset:2px;}` — مؤشر تركيز مرئي فعلي عند التنقّل بلوحة المفاتيح، لكل العناصر القابلة للتركيز.
- `@media (prefers-reduced-motion:no-preference){.panel.pulse{animation:pulseBorder 1.1s ease-out;}}` — حركة الوميض (pulse) عند كل قراءة حية **لا تُفعَّل إطلاقاً** لو المستخدم مفعِّل "تقليل الحركة" بنظام التشغيل/المتصفح.
- لا سمات `aria-*` أو `alt` أخرى بأي عنصر غير `#scopeSvg` المذكور أعلاه — لا تفترض تغطية Accessibility أشمل من ذلك.

## Known Constraints
- ثابت `const FREQS = 10;` مكتوب مباشرة بجافاسكربت الداشبورد، **منفصل تماماً وغير مرتبط برمجياً** بثابت `N_FREQS = 10` بالفيرموير (`firmware/nexora_poc_firmware.ino`) — تطابق القيمتين اليوم يدوي وليس مضموناً هيكلياً؛ أي تغيير مستقبلي لعدد نقاط السويب بالفيرموير يتطلب تعديل هذا الثابت يدوياً بالداشبورد أيضاً.
- رسم الشبكة والتسميات (`buildGrid()`) مبني على افتراض صريح بأن `FREQS=10` بمدى 10–100 كيلوهرتز بخطوات متساوية — لا يتكيّف تلقائياً مع أي مدى تردد مختلف يُرسَل من `/api/spectrum` مستقبلاً.

## Limitations
- الفاصل الزمني للـPolling (1600ms) ثابت بالكود، غير قابل للتعديل من الواجهة.
- لا مؤشر رقمي لعدد المراجع المتبقية قبل الوصول للحد الأقصى (8 حسب `04_Firmware/MemoryManagement.md`).
- فشل صامت لـ`loadDevices()` قد يخفي على المستخدم أن هناك مشكلة اتصال فعلية طالما `/api/spectrum` لا يزال ناجحاً.
- لا مؤشر تحميل (loading state) أثناء انتظار أول استجابة عند فتح الصفحة، غير حالة "SEARCHING" العامة بالـTop Bar.

## Status
Complete for Phase 0 scope.

## References
`firmware/data/dashboard.html` (الأسطر 136-340), `04_Firmware/REST_API.md`, `05_Software/README.md`, `05_Software/SoftwareArchitecture.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/SoftwareArchitecture.md.
