**Purpose:** قائمة التقنيات المستخدمة فعلياً بالمشروع — لا قائمة أمنيات.

**Description:** لكل تقنية، الحالة الفعلية (مستخدمة الآن، أم مخطَّطة فقط).

**Technical Details:**

| التقنية | الطبقة | الحالة |
|---|---|---|
| ESP32-S3 (Arduino framework) | Edge | ✅ مستخدَم فعلياً |
| AD9833 | Analog | ✅ مصمَّم، Needs Experimental Validation |
| MCP6022 | Analog | ✅ مصمَّم، Needs Experimental Validation |
| ZMPT101B / SCT-013 | Analog | ✅ مصمَّم، Needs Experimental Validation |
| WebServer.h (مدمجة) | Firmware | ✅ مستخدَمة فعلياً ومختبَرة (Wokwi) |
| JSON (بناء يدوي، بدون مكتبة) | Firmware | ✅ مستخدَم فعلياً — قرار مقصود (انظر `firmware/README.md`) |
| HTML/CSS/JS (مدمجة بالفيرموير) | Application | ✅ مستخدَمة فعلياً |
| Wokwi | Simulation | ✅ مستخدَم فعلياً للتحقق المنطقي |
| Firebase (Auth/Firestore/RTDB/Functions) | Cloud | 📝 مصمَّم فقط بـADR-001 — غير مطبَّق |
| Flutter | Application (مستقبلي) | 📝 مذكور بخطة المراحل فقط — غير مطبَّق |
| MQTT | Communication (مستقبلي) | 📝 مذكور كخيار مستقبلي — غير مطبَّق |

**Dependencies:** `docs/bom-verified.md`, `firmware/README.md`, `docs/adr-001-cloud-infrastructure.md`.

**Limitations:** أي تقنية مذكورة بعمود "الحالة" كـ"مصمَّم فقط" **لا تُستخدم للادعاء بأنها منجزة** بأي وثيقة أخرى بالمستودع.

**Notes:** تم تعمّد استبعاد ArduinoJson (رغم شيوعها) لتفادي مشاكل تثبيت مكتبات واجهت أثناء التطوير على Wokwi — موثَّق بـ`docs/testing-summary.md`.

**Status:** Accurate as of Phase 0.

**Version:** 1.0

**Last Update:** بعد التخلي عن ArduinoJson.

**References:** `docs/testing-summary.md`.
