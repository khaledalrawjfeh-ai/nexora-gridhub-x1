**Purpose:** تتبّع مسار البيانات (لا الإشارة الكهربائية) من لحظة القراءة وحتى ظهورها بالداشبورد.

**Description:** Data Flow Diagram منطقي، يكمّل BlockDiagram.md (اللي بيغطي الإشارة التناظرية) من زاوية البيانات الرقمية.

**Technical Details:**

```mermaid
flowchart LR
    A[ADC raw samples V و I] --> B[إزالة DC bias]
    B --> C[Goertzel لكل تردد بالـsweep]
    C --> D[قسمة مركّبة]
    D --> E[مصفوفة البصمة]
    E --> F{مطابقة مع مراجع محفوظة}
    F -->|تطابق| G[identified: اسم الجهاز]
    F -->|لا تطابق| H[identified: unknown]
    G --> I[JSON عبر status]
    H --> I
    I --> J[Dashboard عرض حي]
```

**Dependencies:** `firmware/nexora_poc_firmware.ino` (دوال runSweep, identifyDevice, handleSpectrum)، `docs/technical-reference.md` (قسم 8).

**Limitations:** مطابقة البصمات حالياً nearest-neighbor بسيط (مسافة إقليدية)، وليست شبكة عصبية مدرَّبة — قرار مقصود لمرحلة POC، موثّق بـ`docs/technical-reference.md`.

**Notes:** تخزين المراجع بالذاكرة RAM فقط حالياً — يُفقد عند إعادة التشغيل (موثّق كقيد بـ`firmware/README.md`).

**Status:** Implemented and simulated (Wokwi) — not yet run on real sensor data.

**Version:** 1.0

**Last Update:** بعد اختبار Wokwi step3.

**References:** `docs/technical-reference.md`.
