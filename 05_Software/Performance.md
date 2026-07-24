# Performance

## Purpose
توثيق كل ما هو معروف فعلياً عن أداء طبقة البرمجيات (`dashboard.html` + دورة `/api/spectrum`) من قراءة الكود المصدري فقط — بدون أي رقم قياس فعلي غير موجود بالمستودع.

## Overview
**لا يوجد أي قياس أداء فعلي موثَّق بالمستودع** لهذه الطبقة (لا زمن استجابة مقاس، لا معدل استهلاك بيانات مقاس، لا نتائج Lighthouse/Profiler). كل ما بهذا الملف استنتاجات مبنية على قراءة الكود مباشرة، وكل رقم غير مؤكَّد تجريبياً موسوم صراحة "Needs Experimental Validation".

## Technical Details

**حجم الصفحة:** ملف واحد `dashboard.html` بحجم نصّي يقارب 340 سطر (HTML+CSS+JS مدمَجة بملف واحد) — لا حجم بايت مقاس فعلياً بالمستودع.

**اعتماديات الشبكة:** لا طلبات خارجية إطلاقاً — لا CDN، لا خط مستورَد، لا مكتبة JS خارجية (موثَّق بـ`05_Software/SoftwareArchitecture.md`). كل الأصول تُبثّ من نفس اللوحة عبر LittleFS.

**تكرار الشبكة أثناء التشغيل:** طلب `GET /api/spectrum` واحد كل 1600ms بشكل دائم طالما الصفحة مفتوحة (موثَّق بـ`05_Software/RealTimeMonitoring.md`) — أي حِمل شبكة **متكرر ومستمر**، وليس لمرة واحدة عند التحميل.

**زمن الاستجابة المتوقَّع (من الكود، غير مقاس):** كل طلب `/api/spectrum` يُشغّل `runSweep()` كاملاً بجهة الفيرموير — سويب 10 ترددات، كل تردد يتضمّن ضبط AD9833 + `SETTLING_MS` (2ms) تأخير + أخذ 200×2 عينة ADC. **المجموع الفعلي بالمللي ثانية غير محسوب أو مقاس بأي مكان بالمستودع** — يعتمد على زمن تنفيذ `analogRead()` الفعلي غير المضبوط بمؤقّت صارم (موثَّق كقيد بـ`04_Firmware/ADC.md`).

**حجم استجابة JSON:** محدود بحجم `DynamicJsonDocument` الثابت المخصَّص لكل نقطة (1536 بايت لـ`/api/spectrum`، موثَّق بـ`04_Firmware/MemoryManagement.md`) — لا قياس فعلي لحجم الاستجابة الحقيقي الناتج بالبايت عبر الشبكة.

**إعادة الرسم (Rendering):** `render()` يعيد بناء `#scopeSvg` بالكامل (`innerHTML`) بكل دورة تحديث (موثَّق بـ`05_Software/Charts.md`) — إعادة بناء DOM كاملة للرسم كل 1600ms تقريباً، وليس تحديثاً جزئياً لعناصر SVG موجودة.

## Current Implementation
لا كود مخصَّص لقياس الأداء (لا `performance.now()`، لا `console.time`) بأي مكان من `dashboard.html`.

## Dependencies
`05_Software/RealTimeMonitoring.md` (تكرار وتوقيت الطلبات)، `05_Software/Charts.md` (إعادة الرسم الكاملة)، `04_Firmware/Scheduler.md` (الحجب المتزامن أثناء السويب)، `04_Firmware/ADC.md` (عدم ضمان معدل عينات ثابت)، `04_Firmware/MemoryManagement.md` (حدود حجم JSON).

## Limitations
- **الحجب المتزامن أثناء السويب** (موثَّق بـ`04_Firmware/Scheduler.md`) يعني أن أي بطء بجهة الفيرموير ينعكس مباشرة كتأخير بالاستجابة لكل طلب `/api/spectrum` — لا معالجة غير متزامنة تخفّف هذا الأثر بجهة العميل.
- إعادة بناء DOM كاملة للرسم كل دورة (بدل تحديث جزئي) قد يكون أثقل من اللازم على أجهزة ضعيفة، لكن **لا دليل قياس فعلي يؤكد أو ينفي وجود مشكلة حقيقية**.
- لا تخزين مؤقت (Caching) لاستجابات `/api/devices` أو `/api/device` — كل تفاعل مستخدم (فتح chip) يُطلق طلب شبكة جديد كامل، حتى لو تكرّر نفس الطلب بفارق ثوانٍ.
- لا آلية لتقليل تكرار الطلبات عند عدم نشاط المستخدم (مثل إيقاف الـPolling عند إخفاء التبويب عبر `document.visibilityState`) — الـPolling يستمر بنفس الوتيرة سواء كانت الصفحة مرئية أو بخلفية تبويب آخر.

## Future Work
لا شيء موثَّق بخصوص تحسينات أداء مخطَّطة لهذه الطبقة تحديداً بأي ملف بالمستودع الحالي.

## Status
Needs Experimental Validation — لا رقم أداء واحد بهذا الملف مقاس فعلياً؛ كل ما هو مذكور استنتاج من قراءة الكود المصدري فقط.

## Repository Traceability
`firmware/data/dashboard.html` (`pollSpectrum`, `render`)، `firmware/nexora_poc_firmware.ino` (`runSweep`, `handleSpectrum`)، `04_Firmware/Scheduler.md`, `04_Firmware/ADC.md`, `04_Firmware/MemoryManagement.md`.

## References
`firmware/data/dashboard.html`, `firmware/nexora_poc_firmware.ino`, `04_Firmware/Scheduler.md`, `04_Firmware/ADC.md`, `04_Firmware/MemoryManagement.md`, `05_Software/RealTimeMonitoring.md`, `05_Software/Charts.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Notifications.md.
