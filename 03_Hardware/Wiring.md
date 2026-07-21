**الهدف (Purpose):** تعليمات توصيل فعلية خطوة بخطوة بين القطع، للتنفيذ على البروتوبورد.

**الوصف (Description):** توصيل تسلسلي حسب سلسلة الإشارة، من مصدر الإشارة وحتى الـADC.

**التصميم (Design):**

1. **تغذية عامة:** وصّل 3.3V وGND من الـESP32-S3 لخط تغذية مشترك على البروتوبورد (نقطة تجميع واحدة — Star Ground، انظر `Isolation.md`).
2. **AD9833 → ESP32-S3:** SPI (CS, SCK, MOSI) — أرقام البنات بالتحديد بـ`PinMapping.md`.
3. **خرج AD9833 → مدخل MCP6022 (non-inverting):** مباشرة، بدون مكوّنات بينهما.
4. **مخرج MCP6022 → RC Filter:** انظر `RCFilter.md` للقيم.
5. **مخرج الفلتر → Injection Resistor → نقطة الحقن بالدائرة تحت الاختبار.**
6. **ZMPT101B:** طرفا AC للمصدر المعزول المنخفض الفولتية (انظر `Isolation.md`)، وOUT إلى قناة ADC1 بالـESP32.
7. **SCT-013:** يُلَف حول أحد أسلاك الحمل تحت الاختبار (بدون قطع)، وخرجه (مع دائرة bias) إلى قناة ADC1 ثانية.

**المكونات (Components):** جميع قطع `BOM.md`.

**الاعتماديات (Dependencies):** `PinMapping.md` للأرقام الدقيقة، `Isolation.md` لتفاصيل البنش المعزول قبل أي توصيل فعلي.

**القيود (Limitations):** هذه التعليمات نصية — لا يوجد رسم PCB أو Fritzing فعلي بعد (انظر `PCBPreparation.md`).

**حالة الملف (Status):** Verified by Mathematics/Datasheet — Needs Experimental Validation للتنفيذ الفعلي.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد اكتمال تصميم دائرة الحقن.

**المراجع (References):** `docs/bom-verified.md`, `02_Architecture/BlockDiagram.md`.
