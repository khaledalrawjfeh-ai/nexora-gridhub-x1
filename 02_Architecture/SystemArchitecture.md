**Purpose:** وصف الطبقات المعمارية الأربع للنظام الكامل (وليس فقط Phase 0).

**Description:** معمارية طبقية: Edge → Gateway → Cloud → Application، موروثة من `docs/adr-001-cloud-infrastructure.md`.

**Technical Details:**

```mermaid
graph TD
    A[Edge Layer<br/>ESP32-S3 + AIS Circuit] -->|HTTPS/local| B[Gateway Layer<br/>Cloud Function - مخطَّط]
    B --> C[Cloud Layer<br/>Firestore + Realtime DB - مخطَّط]
    C --> D[Application Layer<br/>Dashboard - مطبَّق محلياً بـPhase 0]
```

- **Edge Layer:** مطبَّق فعلياً — `firmware/nexora_poc_firmware.ino`. لا وصول مباشر لأي قاعدة بيانات خارجية بهذه المرحلة (الداشبورد تُقرأ محلياً من الجهاز نفسه).
- **Gateway Layer:** مصمَّم على الورق بـ`docs/adr-001-cloud-infrastructure.md` — غير مطبَّق بعد (Needs Experimental Validation بعد التوسع لأكثر من جهاز).
- **Cloud Layer:** مصمَّم (Firestore للبيانات الدائمة، Realtime DB للحظية) — غير منشور فعلياً.
- **Application Layer:** حالياً = الداشبورد المحلي المُخدَّم من نفس الـESP32 (`firmware/data/dashboard.html`)، وليس تطبيق سحابي.

**Dependencies:** `docs/adr-001-cloud-infrastructure.md`.

**Limitations:** الطبقات الثلاث الأخيرة (Gateway/Cloud) تصميم نظري لم يُختبر بعد — منطقياً لأن Phase 0 لا يحتاجها (جهاز واحد، مستخدم واحد).

**Notes:** لا تُبنى الطبقات المخطَّطة الآن — فقط عند الانتقال الفعلي لـPhase 1+ حسب `docs/phased-roadmap.md`.

**Status:** Edge Layer: Implemented. Gateway/Cloud: Designed only.

**Version:** 1.0

**Last Update:** بعد اعتماد ADR-001.

**References:** `docs/adr-001-cloud-infrastructure.md`.
