**الهدف (Purpose):** وصف الواجهة التناظرية كاملة كوحدة واحدة (حقن + استشعار)، رابطاً بين الملفات التفصيلية.

**الوصف (Description):** الواجهة التناظرية = كل ما هو "قبل" الـADC الرقمي: توليد الإشارة، تضخيمها، حقنها، وقراءة استجابتها.

**التصميم (Design):**

```mermaid
graph LR
    subgraph "توليد وحقن"
    A[AD9833] --> B[MCP6022]
    B --> C[RC Filter]
    C --> D[Injection R]
    end
    D --> E[الحمل تحت الاختبار]
    subgraph "استشعار"
    E --> F[ZMPT101B]
    E --> G[SCT-013]
    end
```

**تفاصيل كل قسم موثَّقة بملف منفصل:**
- التضخيم والفلترة: `RCFilter.md`
- الحقن والحماية: `InjectionCircuit.md`
- الاستشعار: انظر `docs/bom-verified.md` §3-4 للتفاصيل الفيزيائية الكاملة عن ZMPT101B وSCT-013

**المكونات (Components):** AD9833, MCP6022, ZMPT101B, SCT-013.

**الاعتماديات (Dependencies):** `RCFilter.md`, `InjectionCircuit.md`, `docs/bom-verified.md`.

**القيود (Limitations):** كامل هذا القسم Needs Experimental Validation — لم يُختبر على عتاد حقيقي.

**حالة الملف (Status):** Design complete.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد اكتمال حساب MCP6022 والفلتر.

**المراجع (References):** `docs/bom-verified.md`.
