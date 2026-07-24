# Device Cards

## Purpose
توثيق آلية عرض الأجهزة المرجعية المحفوظة (`refsList`) كما هي مبرمَجة فعلياً — عناصر "chip" نصية بسيطة، وليست بطاقات مرئية غنية بالمعنى الشائع للمصطلح.

## Overview
لا "بطاقات" (Cards) بالمعنى التقليدي (لا صورة، لا أيقونة مخصَّصة لكل جهاز، لا حاوية مربّعة منفصلة) — العنصر الفعلي بالكود هو "chip": وسم `<span>` نصي صغير مستدير الحواف، يعرض اسم الجهاز فقط، وينتمي لقائمة أفقية قابلة للف (`flex-wrap:wrap`). هذا الملف يوثّق هذا العنصر تحديداً تحت الاسم المطلوب "Device Cards" لأنه المكوّن الوحيد بالمستودع الذي يمثّل هذا المفهوم.

## Technical Details

**الحاوية:** `<div class="refs" id="refsList">` — `display:flex; flex-wrap:wrap; gap:8px;`، حاوية أفقية مرنة تلتف تلقائياً لسطر جديد عند الحاجة.

**الحالة الفارغة:** عند عدم وجود أي مرجع محفوظ، تُعرَض `<span class="empty-note">no references saved yet</span>` بدل أي chip — نص واحد ثابت، بدون رسم توضيحي أو أيقونة.

**بناء الـchips (`loadDevices()`):**
لكل جهاز بمصفوفة `devices` (المُستلَمة من `/api/devices`)، يُبنى:
```
<span class="chip" data-id="{id}">{name}</span>
```
عبر `Array.map().join('')` ثم حقنها دفعة واحدة بـ`refsList.innerHTML` — **إعادة بناء كاملة للقائمة بكل استدعاء لـ`loadDevices()`**، وليس إضافة/إزالة عناصر فردية.

**التنسيق المرئي (CSS):**
`.chip{font-family:var(--mono);font-size:11px;padding:6px 10px;border-radius:20px;background:var(--bg-deep);border:1px solid var(--grid-line);color:var(--text-secondary);cursor:pointer;user-select:none;}` — شكل "Pill" كامل الاستدارة (`border-radius:20px`)، خط مونو صغير، لون نص ثانوي باهت بالحالة العادية.

**حالة "نشِط" (`.chip.active`):**
`border-color:var(--text-faint); color:var(--text-primary); background:#18263a;` — عند التفعيل، حدّ أوضح، نص أساسي أفتح، وخلفية أدكن قليلاً مميَّزة (لون `#18263a` مكتوب مباشرة، وليس عبر متغيّر CSS).

**التفاعل (Toggle):**
كل chip يحصل على معالج `click` عبر `querySelectorAll('.chip').forEach(...)` بعد كل إعادة بناء للقائمة. الضغط:
1. يفحص إن كان الـchip المضغوط نشِطاً حالياً مسبقاً (`active`).
2. يزيل صنف `active` عن **كل** الـchips (`forEach(c=>c.classList.remove('active'))`) — أي **chip واحد فقط يمكن أن يكون نشِطاً بأي لحظة**.
3. يخفي Legend الشبح ويصفّر متغيّر `ghost`.
4. لو الـchip لم يكن نشِطاً قبل الضغط: يُفعَّل (`classList.add('active')`)، يُستدعى `/api/device?id=` لجلب بياناته، يُخزَّن بـ`ghost`، ويُظهَر Legend الشبح باسم الجهاز.
5. لو كان نشِطاً بالفعل: الضغط يُلغي تفعيله فقط (سلوك toggle كامل — ضغطة ثانية على نفس الـchip تُخفي الشبح).
6. `render()` يُستدعى بكل الحالتين لتحديث الرسم.

## Components
- `#refsList` — الحاوية.
- `.chip` — العنصر الفردي (اسم فقط، بدون معلومات إضافية معروضة).
- `.chip.active` — حالة التفعيل المرئية.
- `.empty-note` — نص الحالة الفارغة.

## Current Implementation
كل chip يعرض **اسم الجهاز فقط** — لا تاريخ حفظ، لا عدد مرات استخدام كمرجع، لا معاينة مصغَّرة لشكل البصمة، لا زر حذف أو تعديل مرفق بالـchip نفسه.

## Dependencies
`firmware/data/dashboard.html` (الأسطر ~172-173، ~289-321)، `04_Firmware/REST_API.md` (`GET /api/devices`, `GET /api/device?id=`)، `05_Software/Charts.md` (الرسم المتأثر بتفعيل/إلغاء chip)، `05_Software/RealTimeMonitoring.md` (لا علاقة مباشرة بدورة الـPolling الحية — التحديث هنا مرتبط بتفاعل مستخدم أو بعملية حفظ فقط، وليس دورياً).

## Limitations
- **لا حذف أو تعديل** لمرجع محفوظ من الواجهة — الإجراء الوحيد الممكن على أي chip هو تفعيل/إلغاء تفعيل عرض الشبح، وليس أي تغيير على البيانات نفسها (موثَّق أيضاً كفجوة عامة بـ`05_Software/DashboardOverview.md` تحت "Not Implemented").
- **لا مؤشر عدد** — لا نص يوضّح للمستخدم "6 من 8 مراجع محفوظة" مثلاً، رغم وجود حدّ أقصى فعلي (`N_DEVICES_MAX=8`) موثَّق بـ`04_Firmware/MemoryManagement.md`.
- **لا ترتيب واضح** — الأجهزة تُعرَض بنفس ترتيب استلامها من `/api/devices` (أي بترتيب `id` تصاعدياً كما تُخزَّن بمصفوفة `devices[]` بالفيرموير)، لا فرز أبجدي ولا حسب آخر استخدام.
- إعادة بناء القائمة بالكامل (`innerHTML`) بكل `loadDevices()` تعني فقدان أي حالة `active` سابقة تلقائياً عند إعادة التحميل (مثلاً بعد حفظ مرجع جديد) — وهذا بالفعل السلوك المبرمَج صراحة بمعالج الضغط على "Save" (`document.getElementById('ghostLegend').style.display` لا يُعاد ضبطه صراحة هناك، لكن `loadDevices()` تُعيد بناء كل الـchips بدون صنف `active` لأي منها بشكل طبيعي).

## Future Work
لا شيء موثَّق بخصوص تحسينات مستقبلية لهذا المكوّن تحديداً (حذف، تعديل، معاينة مصغَّرة) بأي ملف بالمستودع الحالي.

## Status
Complete for Phase 0 scope — يعكس الكود الفعلي بدقة 100%.

## Repository Traceability
`firmware/data/dashboard.html`: العرض (السطر ~172-173)، `loadDevices()` وحلقة معالجات الضغط (الأسطر ~289-321).

## References
`firmware/data/dashboard.html`, `04_Firmware/REST_API.md`, `04_Firmware/MemoryManagement.md`, `05_Software/Charts.md`, `05_Software/RealTimeMonitoring.md`, `05_Software/DashboardOverview.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Charts.md.
