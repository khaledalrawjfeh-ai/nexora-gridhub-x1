**Purpose:** المخطط الكتلي الفعلي لسلسلة الإشارة التناظرية — نفس الدائرة المحسوبة والموثّقة بـ`docs/bom-verified.md`.

**Description:** تدفّق الإشارة من توليد إشارة الاختبار وحتى حساب الممانعة، بكتل حقيقية لا افتراضية.

**Technical Details:**

```mermaid
graph TD
    A[AD9833<br/>يولّد 0.6Vpp @ 10-100kHz] --> B[MCP6022 + RC Filter<br/>تضخيم x4.3 + تنقية]
    B --> C[Injection Resistor<br/>يحدّ التيار الأقصى]
    C --> D[Circuit Under Test<br/>السلك أو الجهاز]
    D --> E[ZMPT101B<br/>قراءة الفولت]
    D --> F[SCT-013 + Bias Network<br/>قراءة التيار]
    E --> G[ESP32-S3 ADC]
    F --> G
    G --> H[Goertzel + القسمة المركّبة<br/>حساب Z]
```

كل قيمة مكوّن (Gain، Cutoff Frequency، قيمة المقاومة/الكباسيتور) محسوبة ومبرَّرة بالكامل في `docs/bom-verified.md` — هذا الملف يعرض البنية الكتلية فقط، لا الحسابات.

**Dependencies:** `docs/bom-verified.md`, `docs/hardware-engineering-review.md`.

**Limitations:** الدائرة محسوبة رياضياً (Verified by Mathematics/Datasheet) لكنها **Needs Experimental Validation** على عتاد فعلي.

**Notes:** لا تُعدَّل قيم أي كتلة هنا بدون تحديث `docs/bom-verified.md` أولاً — هذا الملف تابع له، لا مصدر مستقل.

**Status:** Design complete, hardware validation pending.

**Version:** 1.0

**Last Update:** بعد اكتمال حساب دائرة الـop-amp والفلتر.

**References:** `docs/bom-verified.md`.
