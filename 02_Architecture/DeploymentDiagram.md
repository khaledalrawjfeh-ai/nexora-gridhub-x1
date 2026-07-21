**Purpose:** توضيح النشر الفيزيائي الحالي (Phase 0) والمخطَّط (لاحقاً)، بفصل واضح بين الاثنين.

**Description:** Deployment Diagram — أين تعيش كل قطعة من النظام فعلياً.

**Technical Details:**

**النشر الحالي (Phase 0 — ما هو حقيقي):**
```mermaid
graph TD
    A[ESP32-S3 + دائرة AIS<br/>على بروتوبورد] -->|WiFi محلي| B[راوتر المنزل]
    B --> C[هاتف/لابتوب<br/>يفتح الداشبورد مباشرة]
```
لا سحابة، لا خادم خارجي — كل شيء محلي على شبكة WiFi واحدة.

**النشر المخطَّط (لاحقاً — Needs Experimental Validation، غير منشور):**
```mermaid
graph TD
    A2[ESP32-S3] -->|HTTPS| B2[Cloud Function - Gateway]
    B2 --> C2[Firestore + Realtime DB]
    C2 --> D2[تطبيق/داشبورد سحابي]
```

**Dependencies:** `firmware/README.md` (النشر الحالي)، `docs/adr-001-cloud-infrastructure.md` (النشر المخطَّط).

**Limitations:** النشر السحابي **غير منفَّذ إطلاقاً حالياً** — مجرد تصميم على الورق.

**Notes:** لا يُبنى النشر السحابي قبل نجاح Phase 0 فعلياً على عتاد حقيقي، حسب `docs/phased-roadmap.md`.

**Status:** Local deployment: Implemented. Cloud deployment: Designed only, not built.

**Version:** 1.0

**Last Update:** بعد ADR-001.

**References:** `docs/adr-001-cloud-infrastructure.md`.
