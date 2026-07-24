**الهدف (Purpose):** توضيح صريح: **لا توجد أي مقاطعات (Interrupts) مستخدَمة بالكود الحالي** — كل شيء بالفيرموير polling-based.

**الوصف (Description):** لا يوجد أي استدعاء لـ`attachInterrupt()` أو معالِج مقاطعة (ISR) بأي مكان من `nexora_poc_firmware.ino`.

**التصميم (Design):**

**كل عمليات القراءة الحالية polling صرفة:**
- قراءة ADC (`analogRead` بـ`sampleVI()`): استدعاء مباشر متكرر بحلقة `for`، بدون مؤقّت (timer) أو مقاطعة تُطلق العينة.
- قراءة حالة WiFi (`WiFi.status()`): فحص متكرر بحلقة `while` أثناء `setup()` فقط.
- خدمة HTTP (`server.handleClient()`): فحص متكرر بكل تكرار `loop()` لمعرفة وجود طلب جديد.

**نقل SPI (`SPI.transfer16()`):** استدعاء متزامن (blocking/synchronous) — الكود ينتظر انتهاء النقل قبل المتابعة، بدون معالج مقاطعة لإتمام النقل.

**المكونات (Components):** لا شيء.

**الاعتماديات (Dependencies):** `ADC.md` (يوضّح أثر غياب مؤقّت-مبني-على-مقاطعة على دقة `ADC_SAMPLE_RATE`)، `Scheduler.md`.

**القيود (Limitations):** غياب أخذ عينات مبني على Timer/Interrupt هو السبب المباشر وراء كون `ADC_SAMPLE_RATE = 400000.0` **رقماً تقريبياً غير مضمون** (موثَّق بـ`ADC.md`) — معدل العينات الفعلي يعتمد بالكامل على زمن تنفيذ الكود بلا أي ضبط زمني صارم. **أي تصميم لاستخدام Timer/Interrupt-driven ADC (مثل `esp_timer` أو DMA) لتثبيت معدل عينات دقيق هو تصميم مقترح لمرحلة لاحقة، غير منفَّذ الآن.**

**حالة الملف (Status):** يعكس الكود الفعلي بدقة 100% — لا مقاطعات موجودة.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino` (الملف كاملاً — لا استدعاءات `attachInterrupt` به).
