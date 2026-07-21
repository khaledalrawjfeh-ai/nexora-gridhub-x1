**الهدف (Purpose):** توصيف البنية المطلوبة لمشروع KiCad مستقبلي — **لا ملفات KiCad فعلية موجودة حالياً**.

**الوصف (Description):** هذا الملف Specification لما يجب إنشاؤه لاحقاً، وليس أرشيف لملفات موجودة.

**التصميم (Design):**

البنية المتوقَّعة عند بدء تصميم PCB فعلي:
```
nexora-kicad/
├── nexora.kicad_pro          ملف المشروع الرئيسي
├── nexora.kicad_sch          المخطط الكهربائي (Schematic)
├── nexora.kicad_pcb          تخطيط الـPCB
├── nexora.kicad_prl          إعدادات محلية
└── libraries/                مكتبات رموز/بصمات القطع (AD9833, MCP6022, ESP32-S3 module)
```

**متى يُنشأ فعلياً:** بعد نجاح Phase 0 على بروتوبورد حقيقي (`docs/phased-roadmap.md`) — إنشاء PCB قبل ذلك سابق لأوانه.

**المكونات (Components):** لا شيء بعد.

**الاعتماديات (Dependencies):** `Wiring.md`, `PCBPreparation.md` كمدخلات مستقبلية للمخطط الكهربائي.

**القيود (Limitations):** **لا تفترض وجود أي ملف KiCad فعلي بهذا المستودع** — هذا الملف توصيف فقط.

**حالة الملف (Status):** Specification only — not started.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `03_Hardware/PCBPreparation.md`.
