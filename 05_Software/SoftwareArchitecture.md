# SoftwareArchitecture

## Purpose
توثيق البنية التقنية العامة لطبقة البرمجيات/الواجهة بمشروع Nexora GridHub X1 كما هي موجودة فعلياً — ملف واحد self-contained، بدون أي خدمة خلفية منفصلة عن الفيرموير نفسه.

## Overview
لا توجد "طبقة برمجيات" منفصلة بالمعنى التقليدي (لا خادم تطبيق، لا قاعدة بيانات مستقلة، لا حزمة نشر Build منفصلة). كل ما هو موجود اليوم هو ملف واحد: `firmware/data/dashboard.html` (340 سطر)، يُرفع يدوياً إلى LittleFS على نفس لوحة ESP32-S3، ويُبثّ للمتصفح عبر نقطة `GET /` الموثَّقة بـ`04_Firmware/REST_API.md`.

## Architecture Overview
```
[متصفح المستخدم] <—HTTP (WiFi محلي)—> [ESP32-S3: WebServer:80]
                                            │
                                            ├─ GET /            → يبثّ dashboard.html من LittleFS
                                            ├─ GET /api/spectrum   → بيانات حية
                                            ├─ GET /api/devices    → قائمة مرجعية
                                            ├─ GET /api/device?id= → تفاصيل مرجع واحد
                                            └─ GET /api/calibrate?name= → حفظ مرجع جديد
```
لا طبقة Gateway، لا طبقة سحابية، لا قاعدة بيانات — كل التبادل مباشر بين المتصفح ونفس اللوحة عبر شبكة WiFi المحلية. الطبقة السحابية المذكورة بـ`docs/adr-001-cloud-infrastructure.md` **مخطَّطة فقط (Planned)** ولا علاقة لها بهذا الملف اليوم.

## Current Software Components
| المكوّن | الوصف | الحالة |
|---|---|---|
| `dashboard.html` | صفحة واحدة HTML/CSS/JS خام (Vanilla JS، بدون أي إطار عمل أو مكتبة خارجية) | مطبَّق فعلياً |
| Hero Panel + SVG Scope (`scopeSvg`) | رسم حي لمقدار وطور الممانعة عبر السويب | مطبَّق فعلياً — تفاصيل بـ`Charts.md` |
| Identity Readout (`idDot`, `idName`, `confFill`, `confLabel`) | عرض أقرب جهاز مطابق ونسبة الثقة | مطبَّق فعلياً |
| Calibration Row (`devName`, `calBtn`, `refsList`) | حفظ مرجع جديد وعرض المراجع المحفوظة كـchips | مطبَّق فعلياً — تفاصيل بـ`DeviceCards.md` |

## Communication Flow
- **التحديث الحي:** دالة `pollSpectrum()` تستدعي `/api/spectrum` ثم تعيد استدعاء نفسها عبر `setTimeout(pollSpectrum, 1600)` — أي **Polling كل 1600 مللي ثانية بالضبط**، وليس WebSocket أو Server-Sent Events. عند فشل الطلب (`catch`)، تتحول حالة الاتصال لـ`warn` لكن الـPolling يستمر (لا توقف كامل).
- **تحميل المراجع:** `loadDevices()` يُستدعى مرة واحدة عند تحميل الصفحة (`loadDevices(); pollSpectrum();` بنهاية السكربت) — لا يُعاد استدعاؤه تلقائياً إلا بعد عملية حفظ جديدة (`calBtn` click) عبر `await loadDevices()` بداخل معالج الزر.
- **معاينة مرجع (Ghost Overlay):** ضغط على أي "chip" بقائمة المراجع يستدعي `/api/device?id=...` ويعرض بياناته كطبقة "شبح" (`ghost`) فوق الرسم الحي للمقارنة البصرية — تبديل (toggle): ضغطة ثانية على نفس الـchip يخفي الطبقة.
- **الحفظ:** ضغط زر `Save` يستدعي `/api/calibrate?name=...` (GET، وليس POST — موثَّق كخيار تصميمي بـ`04_Firmware/REST_API.md`)، يُعطّل الزر ويغيّر نصه لـ"Saving…" أثناء الانتظار، ثم يعيد تحميل قائمة المراجع.

## UI Layer
تفاصيل العناصر المرئية كاملة موثَّقة بـ`UserInterface.md` — هذا الملف يغطي فقط تدفّق الاتصال بالـAPI.

## REST API Consumption
كل نقاط النهاية الأربع المستهلَكة فعلياً من `dashboard.html` مطابقة تماماً لما هو موثَّق بـ`04_Firmware/REST_API.md`:
`GET /api/spectrum`, `GET /api/devices`, `GET /api/device?id=`, `GET /api/calibrate?name=`.
لا نقطة نهاية أخرى مستهلَكة، ولا أي نداء API غير موجود بذلك الملف.

## Dependencies
`firmware/data/dashboard.html`, `04_Firmware/REST_API.md`, `04_Firmware/README.md` (آلية الرفع عبر LittleFS Data Upload).

## Current Implementation
صفحة واحدة، بدون بناء (build step)، بدون Bundler، بدون Package Manager — تُعدَّل وتُرفع كملف HTML خام مباشرة.

## Planned Architecture
أي تطبيق موبايل، أي خدمة خلفية سحابية، أي قاعدة بيانات منفصلة عن الفيرموير — **Planned فقط** حسب `docs/adr-001-cloud-infrastructure.md` و`docs/phased-roadmap.md`، ولا تصميم تقني تفصيلي لها ضمن هذا المجلد اليوم.

## Limitations
- لا مصادقة على أي طلب (راجع `04_Firmware/Security.md`).
- لا معالجة لفقدان الاتصال الطويل غير تغيير لون نقطة الحالة (`connDot`) — لا إعادة محاولة اتصال ذكية، ولا تخزين محلي للبيانات القديمة (Offline Mode غير موجود — راجع `OfflineMode.md`).
- الفاصل الزمني للـPolling (1600ms) ثابت بالكود، غير قابل للتعديل من الواجهة نفسها.

## Future Work
فصل الواجهة لملفات منفصلة (HTML/CSS/JS)، استبدال Polling بـWebSocket، إضافة طبقة خلفية سحابية — كلها **Future Work**، غير مصمَّمة بتفصيل تقني بعد.

## Status
Complete for Phase 0 scope — يعكس الكود الفعلي بـ`dashboard.html` بدقة 100%.

## References
`firmware/data/dashboard.html` (الأسطر 136-340), `04_Firmware/REST_API.md`, `docs/adr-001-cloud-infrastructure.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/README.md.
