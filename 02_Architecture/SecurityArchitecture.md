**Purpose:** فصل صريح بين الأمان المطبَّق فعلياً (لا شيء تقريباً بعد، وهذا مقصود) والأمان المخطَّط.

**Description:** لا تُخترع أي ادعاءات أمان غير مطبَّقة.

**Technical Details:**

**الحالي (Phase 0):**
- لا مصادقة (Authentication) على REST API المحلي — أي جهاز على نفس شبكة WiFi المنزلية يقدر يوصل للداشبورد.
- لا تشفير TLS — HTTP عادي على الشبكة المحلية.
- **التبرير:** خطر منخفض جداً بمرحلة اختبار على بنش معزول بشبكة منزل واحد، مستخدم واحد. أي إضافة أمان هنا "بناء مبكر" غير مبرَّر حسب `DesignPrinciples.md`.

**المخطَّط (عند الانتقال لـPhase 1+، حسب ADR-001):**
- Custom Auth Token لكل جهاز (يُمنح عبر Firebase Admin SDK).
- التحقق من الهوية عبر طبقة Gateway قبل أي كتابة لقاعدة البيانات.
- Rate Limiting مركزي بالـGateway.
- RBAC — مؤجَّل لـPhase 6 (Enterprise)، غير مطبَّق ولا مخطَّط بتفصيل بعد.

**Dependencies:** `docs/adr-001-cloud-infrastructure.md`, `docs/risk-register.md` (المخاطر الكهربائية منفصلة تماماً عن الأمان الرقمي هنا).

**Limitations:** أي كود أمان مذكور فوق كـ"مخطَّط" **غير موجود بالفيرموير الحالي** — لا تفترض وجوده.

**Notes:** —

**Status:** No digital security implemented by design (POC stage). Planned security documented, not built.

**Version:** 1.0

**Last Update:** بعد ADR-001.

**References:** `docs/adr-001-cloud-infrastructure.md`.
