# User Interface

## Purpose
توثيق تفصيلي للعناصر المرئية الفعلية بـ`dashboard.html` — الألوان، الخطوط، المكوّنات، وأنماط التفاعل كما هي مكتوبة بالـCSS/HTML، بدون أي وصف لتصميم مستقبلي.

## UI Design Philosophy
لا يوجد ملف تصميم أو مبادئ تصميم موثَّقة بالمستودع لهذه الواجهة تحديداً — القيم أدناه مستخلصة من الكود نفسه فقط (متغيرات CSS بـ`:root`)، وليست فلسفة تصميم مكتوبة أو مبرَّرة نصياً بالمصدر. النمط العام: ثيم داكن (Dark Theme) واحد ثابت، لا خيار لثيم فاتح، لا تبديل ثيم من الواجهة.

## Visual Hierarchy
- Hero Panel (الرسم الحي) هو أكبر عنصر مساحةً وأول عنصر محتوى بعد الـTop Bar — يحمل الأولوية البصرية الأعلى.
- الصف الثاني (`.row`) يقسّم الاهتمام لعمودين متساويين تقريباً (`1.15fr 1fr`): التعرف على الجهاز يساراً (بحسب اتجاه RTL: أولاً)، والمعايرة يميناً.
- التسلسل الهرمي النصّي: `panel-label` (خط صغير 10px، uppercase، رمادي باهت) كعنوان فرعي لكل لوحة، فوق محتوى اللوحة الفعلي الأكبر خطاً.

## Layout Structure
حاوية رئيسية واحدة `.wrap` (`max-width:760px`, `display:flex; flex-direction:column; gap:14px`) تحتوي بالترتيب: `.topbar` → `.panel.hero` → `.row` (يحتوي لوحتين `.panel`). تفاصيل كل قسم موثَّقة بـ`05_Software/DashboardOverview.md` تحت "Dashboard Layout" — هذا الملف لا يكرر ذلك الترتيب، بل يوثّق الخصائص المرئية لكل عنصر.

## Panels
كل لوحة (`.panel`) تشترك بنفس الأسلوب الأساسي: خلفية تدرّج (`linear-gradient(180deg, var(--bg-panel), var(--bg-panel-2))`)، حدّ رفيع بلون `--grid-line`، زوايا دائرية `border-radius:8px` (متغيّر `--radius`)، حشوة داخلية `padding:16px`. لوحة الـHero تحديداً (`.hero`) تختلف بحشوة مخصَّصة (`14px 10px 10px`) و`overflow:hidden` و`position:relative` لدعم تأثير الوميض الحدّي عند التحديث.

## Typography
عائلتا خط فقط، معرَّفتان كمتغيرين:
- `--mono`: `ui-monospace, "SF Mono", "IBM Plex Mono", Menlo, Consolas, "Roboto Mono", monospace` — تُستخدم لكل النصوص التقنية/الرقمية: نص الـTop Bar، عناوين `panel-label`، تسميات محور الرسم، قراءة اسم الجهاز (`identity-readout`، 22px، وزن 600)، نص الثقة، ونص الـchips.
- `--sans`: `-apple-system, "Segoe UI", system-ui, Roboto, "Helvetica Neue", Arial, sans-serif` — تُستخدم لجسم الصفحة العام، حقل الإدخال، وأزرار.
لا خط مخصَّص مستورَد (لا `@font-face`، لا Google Fonts) — الاعتماد الكامل على خطوط النظام.

## Color Palette
كل الألوان معرَّفة كمتغيرات CSS بـ`:root`:

| المتغيّر | القيمة | الاستخدام |
|---|---|---|
| `--bg-deep` | `#0B1420` | خلفية الصفحة العامة |
| `--bg-panel` | `#121D2E` | بداية تدرّج خلفية اللوحات |
| `--bg-panel-2` | `#0E1A28` | نهاية تدرّج خلفية اللوحات |
| `--grid-line` | `#1E2E44` | حدود اللوحات وخطوط شبكة الرسم |
| `--trace-mag` | `#E8935A` | لون خط المقدار `\|Z(f)\|` |
| `--trace-mag-dim` | `#8A5A38` | نسخة معتمة من لون المقدار (معرَّفة، غير مستخدَمة صراحة بأي عنصر بالكود الحالي) |
| `--trace-phase` | `#4FA8E0` | لون خط الطور `∠Z(f)`، ولون `:focus-visible` outline |
| `--trace-phase-dim` | `#325B78` | نسخة معتمة من لون الطور (معرَّفة، غير مستخدَمة صراحة بأي عنصر بالكود الحالي) |
| `--text-primary` | `#E7EDF5` | لون النص الأساسي |
| `--text-secondary` | `#7C8AA0` | نص ثانوي (Legend، إلخ) |
| `--text-faint` | `#4C5A70` | نص باهت جداً (تسميات المحور، حالة idle، لون الخط الشبح) |
| `--signal-good` | `#45C48A` | أخضر — حالة "جيدة" (LIVE، تطابق ناجح) |
| `--signal-warn` | `#E0A83E` | أصفر — حالة "تحذير" (RETRYING، لا تطابق) |
| `--signal-idle` | `#4C5A70` | رمادي — حالة خاملة (نفس قيمة `--text-faint`) |

## Icons and Indicators
لا أيقونات رسومية خارجية (لا SVG icon set، لا مكتبة أيقونات، لا صور). كل "الأيقونات" عناصر CSS بسيطة:
- نقاط دائرية ملوَّنة (`.dot`، 7px بالـTop Bar، 9px بالـidentity-readout) لحالات idle/good/warn.
- خطوط أفقية ملوَّنة صغيرة (`.legend i`، 14px عرض × 2px ارتفاع) كمفتاح ألوان (Legend swatches) لخطوط المقدار/الطور/الشبح.

## Controls
عنصرا تحكّم فعليان فقط بكامل الصفحة: حقل نصي واحد (`input[type=text]#devName`) وزر واحد (`button#calBtn`). عناصر "chips" (`.chip`) قابلة للضغط (تفاعل عبر `cursor:pointer` وmعالج `click` بجافاسكربت) لكنها ليست عناصر form قياسية (هي `<span>`).

## Input Components
حقل `devName`: نصّي (`type=text`)، حد أقصى 20 حرفاً (`maxlength="20"`)، نص توضيحي داخل الحقل (placeholder) `"e.g. heater, fan, charger"`. لا حقول إدخال أخرى بكامل الصفحة (لا قوائم منسدلة، لا مربعات اختيار، لا أزرار راديو).

## Output Components
- الرسم الحي `#scopeSvg` (SVG مبني ديناميكياً بجافاسكربت).
- قراءة نصية لاسم الجهاز المتعرَّف عليه (`#idName`).
- شريط تقدّم مرئي للثقة (`.confidence-track`/`.confidence-fill`، عرض متحرّك عبر `transition:width .4s ease`).
- نص توضيحي للثقة (`#confLabel`).
- قائمة chips للمراجع المحفوظة (`#refsList`).

## Status Indicators
ثلاث حالات مرئية متكررة بنفس النمط اللوني (idle/good/warn) بمكانين: نقطة اتصال Top Bar، ونقطة هوية الجهاز بلوحة "Identified device" — كل واحدة مستقلة ولا تتبادل التأثير مباشرة (حالة الاتصال لا تغيّر لون نقطة الهوية والعكس).

## Interaction Patterns
- **Toggle:** ضغط chip مرجع يُفعّله (يُظهر شبح المقارنة)، ضغطة ثانية تُلغي التفعيل.
- **Disable-during-action:** زر `Save` يتعطّل (`disabled`, opacity 0.5 حسب `button:disabled`) ونصه يتغيّر لـ"Saving…" أثناء انتظار الشبكة.
- **Auto-refresh بدون تدخّل المستخدم:** الرسم الحي وقراءة الهوية تتحدّث تلقائياً كل 1600ms، بدون أي زر "تحديث" يدوي.

## Visual Feedback
- وميض حدّي (`pulse` class، `animation:pulseBorder 1.1s ease-out`) على لوحة الـHero عند كل قراءة حية ناجحة، بشرط عدم تفعيل "تقليل الحركة".
- تغيّر لون/نص نقطة الاتصال والهوية فورياً حسب الحالة (idle/good/warn).
- توهّج مرئي (`box-shadow`) حول النقاط الملوَّنة بحالتي good/warn لزيادة الوضوح.
- الخطوط الحية بالرسم تحمل تأثير `drop-shadow` خفيف (`.trace-glow`) لإبرازها عن الشبكة الخلفية.

## Responsive Behavior
موثَّق بالتفصيل بـ`05_Software/DashboardOverview.md` تحت نفس العنوان — خلاصته هنا: نقطة كسر واحدة عند `620px` تحوّل `.row` من عمودين لعمود واحد؛ لا نقاط كسر أخرى بأي عنصر آخر.

## Accessibility
موثَّق بالتفصيل بـ`05_Software/DashboardOverview.md` تحت نفس العنوان — خلاصته هنا: `lang="ar" dir="rtl"`، `role="img"`/`aria-label` على الرسم الحي فقط، `:focus-visible` outline عام، واحترام `prefers-reduced-motion` لتعطيل الوميض.

## UI Constraints
- لا نظام Design Tokens منفصل عن الكود (المتغيرات كلها داخل نفس ملف الـHTML بوسم `<style>`، لا ملف CSS خارجي).
- لا مكوّنات UI قابلة لإعادة الاستخدام كوحدات منفصلة (لا Component Library) — كل شيء عناصر HTML/CSS مباشرة داخل ملف واحد.
- الثيم الداكن ثابت وغير قابل للتبديل من أي مكان بالواجهة.

## Current Implementation
كل ما هو موثَّق أعلاه مطبَّق فعلياً وقابل للتحقق مباشرة من الكود المصدري لـ`firmware/data/dashboard.html`.

## Limitations
- لا اختبار فعلي لتباين الألوان (Color Contrast) مقابل معايير WCAG — Needs Experimental Validation.
- لا اختبار فعلي على متصفحات متعددة أو أحجام شاشات متعددة (Needs Experimental Validation) — الكود يفترض دعم متصفح حديث لـ`fetch`, CSS Grid, CSS Custom Properties، بدون أي fallback أو polyfill مكتوب.
- الألوان `--trace-mag-dim` و`--trace-phase-dim` معرَّفة بالمتغيرات لكن غير مستخدَمة فعلياً بأي عنصر — احتمال أنها بقايا تصميم سابق أو إعداد مستقبلي غير مفعَّل، لا يوجد دليل بالكود يحسم أياً منهما.

## Status
Complete for Phase 0 scope — يعكس الكود الفعلي بدقة 100%.

## Repository Traceability
كل قيمة لون/خط/سلوك مذكورة أعلاه قابلة للتتبّع المباشر داخل `firmware/data/dashboard.html`، ضمن وسم `<style>` (الأسطر 7-135 تقريباً) والعلامات المرئية بجسم الصفحة (الأسطر 136-181).

## References
`firmware/data/dashboard.html`, `05_Software/README.md`, `05_Software/SoftwareArchitecture.md`, `05_Software/DashboardOverview.md`.

Version: 1.0

Last Updated: بعد المراجعة الهندسية لـ05_Software/DashboardOverview.md.
