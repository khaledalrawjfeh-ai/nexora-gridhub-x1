**الهدف (Purpose):** مبادئ تحضيرية لتصميم PCB مستقبلي — **لا يوجد PCB فعلي حالياً**، هذه مبادئ تطبَّق حتى على البروتوبورد الحالي.

**الوصف (Description):** توصيات DFM (Design for Manufacturing) مبكرة، من مراجعة هندسية سابقة.

**التصميم (Design):**

- **فصل تناظري/رقمي:** ضع قسم AD9833+MCP6022+ZMPT101B+SCT-013 فيزيائياً بعيداً عن قسم ESP32-S3 الرقمي/WiFi على البروتوبورد نفسه.
- **مسارات SPI قصيرة:** بين ESP32 وAD9833 — أسلاك مباشرة وقصيرة قدر الإمكان.
- **Decoupling قريب:** كباسيتورات 100nF ملاصقة فعلياً لأرجل كل IC، لا على بعد سنتيمترات.
- **نقاط اختبار مخصَّصة:** خصّص صفوف بروتوبورد فاضية كنقاط اختبار يمكن توصيل ملتيميتر/أوسيلوسكوب عليها مباشرة (مطابقة لـ`CalibrationPoints.md`).
- **Star Ground:** كل الأرضيات (تناظرية ورقمية) ترجع لنقطة مركزية واحدة عند GND بالـESP32، بأسلاك منفصلة لا سلسلة متتالية.

**المكونات (Components):** لا قطع إضافية.

**الاعتماديات (Dependencies):** `Wiring.md`, `PowerDesign.md`.

**القيود (Limitations):** **لا ملف PCB فعلي (Gerber/KiCad) موجود** — انظر `KiCadProjectStructure.md` لما هو مطلوب مستقبلاً دون اختراعه الآن.

**حالة الملف (Status):** Principles documented — actual PCB design not started (premature before breadboard validation).

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد المراجعة الهندسية للعتاد.

**المراجع (References):** `docs/hardware-engineering-review.md`.
