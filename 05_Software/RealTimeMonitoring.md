# Real-Time Monitoring

## Purpose
توثيق آلية "المراقبة الحية" الفعلية بين الداشبورد والفيرموير — بروتوكول Polling عبر HTTP فقط، بدون أي بروتوكول آخر.

## Overview
"المراقبة الحية" هنا تعني استعلاماً متكرراً (Polling) من المتصفح لنقطة `/api/spectrum` كل 1600 مللي ثانية، وليس اتصالاً دائماً أو بثاً من الجهاز نفسه. الجهاز (ESP32-S3) لا يبادر بإرسال أي بيانات من تلقاء نفسه — كل تحديث يبدأه طلب صريح من المتصفح.

## Monitoring Pipeline
```
[متصفح: setTimeout loop كل 1600ms]
        │
        ▼
GET /api/spectrum ──────────────────────────► [ESP32-S3: handleSpectrum()]
        │                                              │
        │                                              ▼
        │                                        runSweep() (سويب 10 ترددات كامل، متزامن)
        │                                              │
        ▼                                              ▼
   JSON response  ◄───────────────────────── identifyDevice() + بناء JSON
        │
        ▼
render() + تحديث DOM (رسم، اسم الجهاز، شريط الثقة، حالة الاتصال)
```

## Data Acquisition
البيانات نفسها لا تُقاس بشكل مستمر بالخلفية — **كل طلب `/api/spectrum` يُشغّل قياساً جديداً بالكامل** (`runSweep()`: سويب 10 ترددات، أخذ 200 عينة V/I لكل تردد، Goertzel، حساب الممانعة) وقت وصول الطلب نفسه، وليس قراءة من مخزن قياسات دوري مستقل. لا حلقة أخذ عينات مستمرة تعمل بالخلفية بين الطلبات.

## Polling Mechanism
دالة `pollSpectrum()` بجافاسكربت: طلب `fetch('/api/spectrum')`، ثم بغضّ النظر عن النجاح أو الفشل (كتلة `finally`)، جدولة استدعاء ذاتها من جديد عبر `setTimeout(pollSpectrum, 1600)` — طالما `polling` (متغيّر بولياني بجافاسكربت) لا يزال `true`. لا حدّ أقصى لعدد المحاولات، ولا توقف تلقائي بعد فشل متكرر.

## Refresh Interval
**1600 مللي ثانية بالضبط** — ثابت مكتوب مباشرة بجافاسكربت الداشبورد (`setTimeout(pollSpectrum, 1600)`)، غير قابل للتعديل من الواجهة، ولا علاقة له بأي إعداد على جهة الفيرموير.

## REST API Data Flow
نقطة النهاية الوحيدة المستخدَمة للمراقبة الحية: `GET /api/spectrum` (موثَّقة كاملة بـ`04_Firmware/REST_API.md`). الاستجابة JSON تحتوي: `frequencies[]`, `magnitude[]` (خام، غير مطبَّع), `phase[]`, `identified`, `distance`. لا نقطة نهاية أخرى تُستهلَك ضمن دورة المراقبة الحية نفسها (نقاط `/api/devices` و`/api/device` تُستدعى فقط عند تفاعل مستخدم صريح مع المراجع المحفوظة، وليست جزءاً من دورة الـPolling).

## Live Spectrum Updates
عند كل استجابة ناجحة، تُحفَظ `frequencies`/`magnitude`/`phase` بمتغيّر `history` بجافاسكربت، ثم تُستدعى `render()` لإعادة رسم خطّي المقدار والطور بالكامل فوق `#scopeSvg` — إعادة رسم كاملة (Full Redraw)، وليس تحديثاً جزئياً (Incremental Update) للخطوط.

## Device Identification Updates
حقلا `identified` و`distance` من نفس استجابة `/api/spectrum` يحدّثان `#idName` ولون `#idDot` مباشرة بكل دورة — التعرّف على الجهاز يُعاد حسابه بالكامل من جهة الفيرموير (`identifyDevice()`) بكل طلب، وليس بمنطق تراكمي بجهة العميل.

## Confidence Updates
نسبة الثقة المعروضة (`#confFill`, `#confLabel`) تُحسَب بجهة العميل من قيمة `distance` المرسَلة، عبر الصيغة: `conf = round((1 - min(distance, 1)) * 100)`، محدودة بين 0 و100 (`Math.max(0, Math.min(100, ...))`). هذا **حساب عرضي بجهة العميل فقط** — الفيرموير لا يرسل نسبة ثقة جاهزة، بل مسافة خام فقط.

## Connection Status Updates
دالة `setConn(state)` تُستدعى بنتيجة كل محاولة: `'good'` عند نجاح `/api/spectrum` (نص `"LIVE"`)، أو ضمنياً `'warn'` عند فشلها (نص `"RETRYING"`، ضبط داخل كتلة `catch`). الحالة الابتدائية قبل أي طلب هي `"SEARCHING"` (نص ثابت بالـHTML قبل تشغيل أي جافاسكربت).

## Error Handling
فشل `fetch('/api/spectrum')` (استثناء شبكة، أو `!res.ok`) يُمسَك بكتلة `try/catch` واحدة: يُستدعى `setConn('warn')` فقط — لا رسالة خطأ تفصيلية للمستخدم، لا سجل بالمتصفح يُعرَض بالواجهة (قد يظهر بـconsole المتصفح فقط لو حدث Exception غير مُعالَج، لكن هذا غير موثَّق بالكود صراحة كسلوك مقصود).

## Recovery Behavior
الاسترجاع تلقائي بالكامل: بما أن `finally` تُعيد جدولة `pollSpectrum` بغضّ النظر عن نجاح أو فشل المحاولة السابقة، فإن أول طلب ناجح بعد انقطاع مؤقت يعيد الحالة لـ`"LIVE"` تلقائياً بدون أي إجراء من المستخدم أو إعادة تحميل للصفحة.

## Performance Characteristics
لا قياس أداء فعلي موثَّق بالمستودع لزمن استجابة `/api/spectrum` أو حمل الشبكة الناتج عن Polling كل 1600ms — **Needs Experimental Validation**. من ناحية الكود فقط: كل طلب يُشغّل سويباً كاملاً (10 ترددات × إعداد AD9833 + `SETTLING_MS` تأخير + 200×2 عينة ADC لكل تردد)، أي أن **زمن الاستجابة الفعلي لكل طلب مرتبط مباشرة بمدة السويب نفسها** (موثَّقة بـ`04_Firmware/Scheduler.md`)، وهذا الزمن **غير مقاس تجريبياً بعد**.

## Timing Characteristics
- فاصل الجدولة الثابت بجهة العميل: 1600ms بين نهاية استجابة وبداية الطلب التالي (وليس 1600ms بين بدايتي طلبين — أي أن الفاصل الفعلي = 1600ms + زمن تنفيذ السويب فعلياً).
- لا مزامنة زمنية (Timestamp) مرسَلة ضمن استجابة `/api/spectrum` — لا الفيرموير ولا الداشبورد يسجّلان "متى" أُخذت القراءة فعلياً، فقط "ماذا" كانت نتيجتها.

## Current Implementation
كل ما هو موثَّق أعلاه مطبَّق فعلياً وقابل للتحقق مباشرة من `firmware/data/dashboard.html` و`firmware/nexora_poc_firmware.ino`.

## Dependencies
`firmware/data/dashboard.html` (منطق `pollSpectrum`/`setConn`/`render`), `firmware/nexora_poc_firmware.ino` (`handleSpectrum`, `runSweep`), `04_Firmware/REST_API.md`, `04_Firmware/Scheduler.md` (طبيعة الحجب المتزامن أثناء السويب).

## Limitations
- **الحجب المتزامن:** بما أن `runSweep()` يُنفَّذ كاملاً داخل `handleSpectrum()` نفسها (موثَّق بـ`04_Firmware/Scheduler.md`)، فإن السيرفر لا يقدر يخدم أي طلب آخر (بما فيه طلبات مستخدمين آخرين لو وُجدوا) أثناء تنفيذ السويب.
- لا WebSocket، لا Server-Sent Events، لا MQTT — Polling عبر HTTP فقط، مما يعني حمل شبكة متكرر (طلب/استجابة كامل كل 1600ms) بدل اتصال دائم أخفّ.
- لا تخزين تاريخي للقراءات بجهة العميل أو الخادم — فقط آخر قراءة (`history`) محفوظة بالذاكرة، تُستبدَل بالكامل بكل دورة.
- لا آلية Backoff تصاعدي عند فشل متكرر — نفس فاصل 1600ms الثابت يتكرر بغضّ النظر عن عدد مرات الفشل المتتالية.

## Future Work
لا شيء موثَّق بشكل محدَّد بخصوص هذه الآلية تحديداً بأي ملف بالمستودع الحالي (`docs/phased-roadmap.md` يذكر لاحقاً استبدال طبقة المراقبة بالكامل عبر Firebase Realtime Database بمرحلة Phase 1، لكن هذا يخص تطبيق مستقبلي منفصل تماماً، غير مصمَّم كاستبدال لآلية Polling الحالية بذات الداشبورد).

## Status
Complete for Phase 0 scope — يعكس الكود الفعلي بدقة 100%. الأداء الزمني الفعلي **Needs Experimental Validation**.

## Repository Traceability
`firmware/data/dashboard.html` (دالتا `pollSpectrum` و`setConn`، الأسطر ~256-283)، `firmware/nexora_poc_firmware.ino` (`handleSpectrum`، الأسطر 244-264؛ `runSweep`، الأسطر 203-230).

## References
`firmware/data/dashboard.html`, `firmware/nexora_poc_firmware.ino`, `04_Firmware/REST_API.md`, `04_Firmware/Scheduler.md`, `05_Software/SoftwareArchitecture.md`, `05_Software/DashboardOverview.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/UserExperience.md.
