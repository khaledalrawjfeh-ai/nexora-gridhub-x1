**الهدف (Purpose):** الوضع الأمني الفعلي **على مستوى تنفيذ الفيرموير تحديداً** — يكمّل ولا يكرر `02_Architecture/SecurityArchitecture.md` (الذي يغطي الصورة المعمارية الأشمل).

**الوصف (Description):** لا تُخترع أي ادعاءات أمان غير موجودة بالكود — هذا الملف يسرد فقط ما هو مكتوب فعلياً بـ`nexora_poc_firmware.ino`.

**التصميم (Design):**

**الوضع الفعلي الحالي (Phase 0 — بالكود):**
- **بيانات دخول WiFi مكتوبة كنص صريح (cleartext) بالكود المصدري نفسه** (`WIFI_SSID`, `WIFI_PASS`) — راجع `WiFi.md`/`Configuration.md`. القيمة الحالية بالمستودع placeholder غير حقيقية، لكن أي استخدام فعلي يتطلب كتابة بيانات حقيقية بنفس الملف الذي يُرفع لاحقاً لمستودع Git — **خطر عملي محدَّد: لو استُبدلت القيم بأخرى حقيقية ثم رُفع الملف لـGit، ستُحفظ بيانات الدخول الحقيقية بتاريخ Git بشكل دائم.**
- **لا مصادقة على أي نقطة REST API** (`/api/spectrum`, `/api/calibrate`, `/api/devices`, `/api/device`) — أي جهاز على نفس شبكة WiFi يقدر يستدعيها كلها بدون قيد، بما فيها `/api/calibrate` التي تكتب بيانات جديدة.
- **لا HTTPS/TLS** — `WebServer server(80)` بروتوكول HTTP عادي فقط.
- **لا تشفير لبيانات البصمات المخزَّنة** بالذاكرة (`devices[]`) — نص/أرقام عادية بالـRAM.
- **لا آلية تحديث آمنة** لأنه لا يوجد OTA أصلاً (راجع `OTA.md`) — لا خطر تحديث مزيَّف عن بُعد بهذه المرحلة تحديداً، لكن هذا غياب قدرة وليس ميزة أمان.

**التبرير الهندسي (نفس منطق `SecurityArchitecture.md`):** خطر منخفض جداً بمرحلة اختبار على بنش معزول، شبكة منزل واحدة، مستخدم واحد — أي إضافة أمان هنا الآن تُعتبر "بناء مبكر" غير مبرَّر حسب `02_Architecture/DesignPrinciples.md`.

**المكونات (Components):** لا شيء إضافي.

**الاعتماديات (Dependencies):** `02_Architecture/SecurityArchitecture.md` (الصورة الأشمل والمخطَّط لـPhase 1+)، `WiFi.md`, `REST_API.md`, `OTA.md`, `Configuration.md`.

**القيود (Limitations):** كل ما هو "مخطَّط" بـ`02_Architecture/SecurityArchitecture.md` (Auth Token لكل جهاز، Gateway، Rate Limiting، RBAC) **غير موجود بالفيرموير الحالي إطلاقاً** — لا تفترض تطبيق أي منها بهذا المستوى (Edge/Firmware) حتى لو نُفِّذ لاحقاً على مستوى الـGateway السحابي.

**حالة الملف (Status):** No digital security implemented by design at firmware level (POC stage) — مطابق تماماً لما يذكره `02_Architecture/SecurityArchitecture.md`، من منظور الفيرموير حصراً.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino` (الأسطر 53-54، 235-346)، `02_Architecture/SecurityArchitecture.md`.
