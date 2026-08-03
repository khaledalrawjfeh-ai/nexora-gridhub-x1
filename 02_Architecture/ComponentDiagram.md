**Purpose:** عرض وحدات الفيرموير البرمجية الفعلية وعلاقاتها — لا الدائرة، بل الكود.

**Description:** Component Diagram لملف [firmware/nexora_poc_firmware.ino](../firmware/nexora_poc_firmware.ino) الحقيقي.

**Technical Details:**

```mermaid
graph TD
    A[WiFi Manager<br/>connectWiFi] --> B[WebServer<br/>routes: / , /api/*]
    B --> C[Sweep Engine<br/>runSweep]
    C --> D[AD9833 Driver<br/>ad9833SetFrequency]
    C --> E[ADC Sampler<br/>sampleVI]
    C --> F[Goertzel Module]
    F --> G[Complex Division]
    G --> H[Fingerprint Matcher<br/>identifyDevice]
    H --> I[Device Storage<br/>RAM array]
    B --> J[JSON Builder<br/>ArduinoJson / DynamicJsonDocument]
```

كل وحدة أعلاه = دالة أو مجموعة دوال حقيقية موجودة بـ[firmware/nexora_poc_firmware.ino](../firmware/nexora_poc_firmware.ino) — لا وحدة افتراضية.

**Dependencies:** [firmware/nexora_poc_firmware.ino](../firmware/nexora_poc_firmware.ino).

**Limitations:** لا فصل ملفات فعلي بين الوحدات (كل شي بملف .ino واحد) — قرار مقصود لتبسيط الرفع على Wokwi/Arduino IDE، موثّق بـ[02_Architecture/DesignPrinciples.md](DesignPrinciples.md).

**Notes:** لو انتقل المشروع لـPlatformIO بجدية أكبر لاحقاً، هذا التقسيم المنطقي جاهز ليصير تقسيم ملفات فعلي (.h/.cpp منفصلة).

**Status:** Implemented as a single-file structure with logical separation.

**Version:** 1.0

**Last Update:** بعد نسخة الفيرموير الحقيقية النهائية.

**References:** [firmware/nexora_poc_firmware.ino](../firmware/nexora_poc_firmware.ino).
