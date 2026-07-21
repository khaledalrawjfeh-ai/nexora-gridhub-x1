**الهدف (Purpose):** نظرة عامة على التصميم الهندسي الكامل للعتاد، وربط كل ملفات هذا المجلد ببعضها.

**الوصف (Description):** هذا الملف نقطة الدخول لمجلد 03_Hardware — يوجّه القارئ لأي ملف تفصيلي حسب حاجته، ولا يكرر محتواها.

**التصميم (Design):**

```mermaid
graph TD
    A[AD9833] --> B[MCP6022 + RC Filter]
    B --> C[Injection Circuit]
    C --> D[Circuit Under Test]
    D --> E[ZMPT101B]
    D --> F[SCT-013 + Bias]
    E --> G[ESP32-S3 ADC]
    F --> G
```

راجع `02_Architecture/BlockDiagram.md` للنسخة الكاملة من هذا المخطط بمستوى المعمارية العام.

**المكونات (Components):** انظر `BOM.md` للقائمة الكاملة بأرقام الموديلات.

**الاعتماديات (Dependencies):**
| الجانب | الملف |
|---|---|
| قائمة القطع | `BOM.md` |
| التوصيل | `Wiring.md`, `PinMapping.md` |
| الواجهة التناظرية | `AnalogFrontEnd.md` |
| دائرة الحقن | `InjectionCircuit.md` |
| الفلتر | `RCFilter.md` |
| التغذية | `PowerDesign.md` |
| الحماية | `ProtectionCircuit.md`, `Isolation.md` |
| المعايرة | `CalibrationPoints.md` |
| التصنيع المستقبلي | `PCBPreparation.md`, `KiCadProjectStructure.md`, `LTspiceSimulationDescription.md` |
| القيود والخطة | `HardwareLimitations.md`, `HardwareValidationPlan.md` |

**القيود (Limitations):** كل تصميم بهذا المجلد Verified by Mathematics/Datasheet وليس Verified by Hardware — انظر `HardwareValidationPlan.md`.

**حالة الملف (Status):** Complete.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد اكتمال حساب دائرة الـop-amp والفلتر.

**المراجع (References):** `docs/bom-verified.md`, `docs/hardware-engineering-review.md`.
