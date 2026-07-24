**الهدف (Purpose):** توصيف التقسيم المنطقي الداخلي لملف `nexora_poc_firmware.ino` الواحد — لا يوجد ملفات/وحدات منفصلة فعلياً.

**الوصف (Description):** الكود مقسَّم داخلياً بتعليقات فاصلة (`// ---`) لثمانية أقسام منطقية متتالية، بنفس ترتيب ظهورها بالملف.

**التصميم (Design):**

| # | القسم المنطقي | السطور التقريبية | الوظيفة |
|---|---|---|---|
| 1 | Configuration | ~50-76 | كل الثوابت القابلة للتعديل (WiFi، أرقام البنات، السويب، إلخ) — تفاصيل بـ`Configuration.md` |
| 2 | AD9833 Driver | ~78-103 | `ad9833WriteRegister`, `ad9833SetFrequency`, `ad9833Init` — تفاصيل بـ`Drivers.md` و`SPI.md` |
| 3 | Goertzel (DSP) | ~106-122 | دالة `goertzel()` — تستخرج مركّبة تردد واحد معروف من نافذة عينات |
| 4 | Sampling | ~125-147 | `sampleVI()` — قراءة متتابعة (round-robin) لقناتي الجهد والتيار، مع إزالة DC bias — تفاصيل بـ`ADC.md` |
| 5 | Complex Impedance | ~150-157 | `complexDivide()` — حساب Z = V/I بالأعداد المركّبة، مع حماية من قسمة على صفر (epsilon 1e-6) |
| 6 | Fingerprint Storage + Matching | ~160-194 | `struct DeviceProfile`, `normalizeVector()`, `identifyDevice()` (Nearest-Neighbour على مسافة إقليدية) |
| 7 | Sweep Orchestration | ~197-230 | `runSweep()` — يمشي على 10 ترددات، يصحّح فرق الطور الثابت بين عينة V وI، يبني البصمة |
| 8 | Web Server + REST API | ~233-346 | `WebServer server(80)` وكل `handle*()` — تفاصيل كاملة بـ`REST_API.md` |
| — | Setup / Loop | ~318-351 | `setup()`: تهيئة LittleFS/AD9833/WiFi/السيرفر. `loop()`: `server.handleClient()` فقط — لا شيء آخر |

**المكونات (Components):** لا يوجد ملفات `.h`/`.cpp` منفصلة، ولا namespaces، ولا classes بمعنى OOP — دوال عامة (global functions) ومتغيرات ثابتة (`static`) على مستوى الملف بالكامل.

**الاعتماديات (Dependencies):** `FirmwareArchitecture.md` (يشرح لماذا هذا التقسيم منطقي لا فعلي).

**القيود (Limitations):** تقسيم هذا الكود الواحد لملفات `.h`/`.cpp` منفصلة (مثلاً `ad9833_driver.h`, `dsp.h`, `web_api.h`) هو **تصميم مقترح لمرحلة لاحقة، غير منفَّذ الآن** — لا فائدة هندسية منه بحجم 351 سطر بمرحلة POC حسب `02_Architecture/DesignPrinciples.md` (لا بناء مبكر).

**حالة الملف (Status):** Complete — يعكس الكود الفعلي حرفياً.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino`.
