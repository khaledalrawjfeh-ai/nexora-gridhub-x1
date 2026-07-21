**الهدف (Purpose):** أرقام GPIO الدقيقة، مطابقة تماماً لما هو مكتوب فعلياً بالفيرموير — لا أرقام جديدة.

**الوصف (Description):** جدول تخصيص البنات، مصدره الوحيد `firmware/nexora_poc_firmware.ino`.

**التصميم (Design):**

| الوظيفة | GPIO | من الكود | ملاحظة |
|---|---|---|---|
| AD9833 Chip Select | GPIO 5 | `PIN_AD9833_CS` | أي GPIO حر — قابل للتغيير |
| AD9833 SCK/MOSI | افتراضي SPI للوحة | — | راجع مخطط لوحتك بالتحديد |
| ZMPT101B خرج (Voltage ADC) | GPIO 1 | `PIN_ADC_VOLTAGE` | يجب أن يكون ADC1 (وليس ADC2 — تعارض مع WiFi) |
| SCT-013 خرج (Current ADC) | GPIO 2 | `PIN_ADC_CURRENT` | يجب أن يكون ADC1 |

**المكونات (Components):** ESP32-S3، AD9833، ZMPT101B، SCT-013.

**الاعتماديات (Dependencies):** `firmware/nexora_poc_firmware.ino` — أي تعديل هنا يجب أن يُطابق تعديلاً بالكود، والعكس.

**القيود (Limitations):** أرقام SPI (SCK/MOSI) الافتراضية تختلف حسب بائع لوحة ESP32-S3 المحدد — يجب التحقق من مخطط اللوحة الفعلية قبل التوصيل (مذكور كتحذير أيضاً بـ`firmware/README.md`).

**حالة الملف (Status):** Matches current firmware exactly.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** مطابق لآخر نسخة من الفيرموير.

**المراجع (References):** `firmware/nexora_poc_firmware.ino`.
