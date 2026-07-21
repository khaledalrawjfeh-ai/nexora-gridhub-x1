**Purpose:** توثيق كل بروتوكول اتصال مستخدَم بالمشروع، حقيقي أو مخطَّط.

**Description:** جدول بروتوكولات مع الطبقة والحالة.

**Technical Details:**

| البروتوكول | الاستخدام | الحالة |
|---|---|---|
| SPI | التحكم بـAD9833 (كتابة سجل التردد) | ✅ مصمَّم بالكود (`ad9833WriteRegister`)، Needs Experimental Validation على عتاد حقيقي |
| Analog (ADC) | قراءة ZMPT101B وSCT-013 | ✅ مصمَّم، Needs Experimental Validation |
| HTTP/REST | التواصل بين الداشبورد والـESP32 (`/`, `/api/*`) | ✅ مطبَّق ومختبَر (Wokwi) |
| WiFi (802.11) | الاتصال بالشبكة المحلية | ✅ مطبَّق ومختبَر (Wokwi) |
| MQTT | تواصل أجهزة متعددة (Gateway) | 📝 مذكور بـADR-001 كخيار مستقبلي فقط — غير مطبَّق |
| HTTPS (Gateway→Cloud) | نقل بيانات لسحابة مستقبلية | 📝 مصمَّم بـADR-001 — غير مطبَّق |

**Dependencies:** `firmware/nexora_poc_firmware.ino`, `docs/adr-001-cloud-infrastructure.md`.

**Limitations:** لا تشفير TLS مطبَّق حالياً على REST API المحلي (Phase 0 — شبكة منزلية مغلقة، خطر منخفض). هذا قرار مقصود لمرحلة POC فقط، وليس توصية للنشر الفعلي — انظر `SecurityArchitecture.md`.

**Notes:** —

**Status:** Accurate as of Phase 0.

**Version:** 1.0

**Last Update:** بعد اختبار Wokwi step3.

**References:** `docs/adr-001-cloud-infrastructure.md`.
