**الهدف (Purpose):** توثيق استخدام SPI الفعلي — حصراً للتواصل مع AD9833.

**الوصف (Description):** SPI مستخدَم لغرض واحد فقط بالكود الحالي: كتابة سجلات AD9833. لا جهاز SPI آخر متصل أو مذكور.

**التصميم (Design):**

**التهيئة:** `SPI.begin()` بدون تحديد أرجل صريحة — يستخدم أرجل SPI الافتراضية (Hardware SPI) للوحة ESP32-S3 المستخدَمة. تعليق صريح بالمصدر: "SPI SCK/MOSI use the board's default hardware SPI pins (see your board's pinout)" — أي **الأرجل الفعلية غير مثبَّتة برقم صريح بالكود**، وتعتمد على لوحة التطوير المحدَّدة.

**Chip Select:** `PIN_AD9833_CS = 5` — رقم GPIO حر، active-low، يُدار يدوياً (`digitalWrite(LOW)` قبل كل نقل، `HIGH` بعده) — ليس عبر آلية CS الآلية لمكتبة SPI.

**نمط النقل:** `SPI.transfer16(value)` — نقل 16-bit واحد لكل استدعاء لـ`ad9833WriteRegister()`. كل عملية ضبط تردد (`ad9833SetFrequency`) تنفّذ **4 عمليات نقل 16-bit متتالية**: control (reset+select) → LSB → MSB → control (تفعيل الخرج).

**سجلات AD9833 المكتوبة فعلياً بالكود:**
- `0x2100` — control register: reset=1، اختيار FREQ0، تحميل 14-bit
- `lsb` — أدنى 14 بت من سجل التردد 28-bit، مع علامة `0x4000` (تحديد FREQ0)
- `msb` — أعلى 14 بت، نفس العلامة
- `0x2000` — control register: reset=0، تفعيل خرج الموجة الجيبية

لا إعدادات SPI Mode/Clock Speed محدَّدة صراحة بالكود (لا `SPI.beginTransaction()` ولا `SPISettings`) — يعتمد على إعدادات `SPI.begin()` الافتراضية لمكتبة ESP32 Arduino.

**المكونات (Components):** SPI hardware بمعالج ESP32-S3، شريحة AD9833.

**الاعتماديات (Dependencies):** `Drivers.md` (منطق الدوال)، `03_Hardware/PinMapping.md` (تخصيص الأرجل الفعلي على اللوحة الحقيقية).

**القيود (Limitations):** عدم تحديد `SPISettings` صراحة (سرعة الساعة، القطبية، الطور) يعني الاعتماد الكامل على افتراضيات المكتبة — **لم يُختبر تطابق هذه الافتراضيات مع أقصى سرعة SPI مدعومة فعلياً من AD9833 حسب الـdatasheet** → Needs Experimental Validation. لا معالجة لفشل النقل (لا رجوع/retry).

**حالة الملف (Status):** الكود مكتوب ومنطقي حسب مواصفات AD9833 المعروفة — التوافق الفعلي مع العتاد **Needs Experimental Validation**.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** —

**المراجع (References):** `firmware/nexora_poc_firmware.ino` (الأسطر 43-103).
