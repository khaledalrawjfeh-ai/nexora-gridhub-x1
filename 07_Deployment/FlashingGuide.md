# Purpose
تلخيص خطوات الرفع الفعلية لملف الفيرموير وملف الداشبورد على عتاد ESP32-S3، بالإحالة لـ`firmware/README.md` كمصدر الحقيقة الكامل، دون تكرار محتواه بالكامل.

# Overview
الرفع الفعلي يشمل عمليتين منفصلتين وإلزاميتين بالترتيب: رفع مجلد `data/` (يحتوي `dashboard.html`) عبر أداة LittleFS Upload **أولاً**، ثم رفع الكود نفسه (`nexora_poc_firmware.ino`) عبر Arduino IDE **ثانياً** — هذا الترتيب موثَّق صراحة بـ`firmware/README.md` تحت "خطوات التشغيل بالترتيب" (الخطوتان 4 و5).

# Prerequisites
حسب `firmware/README.md`:
- **Board support:** ESP32 by Espressif Systems (عبر Boards Manager)، اختيار لوحة "ESP32S3 Dev Module" أو المطابقة تماماً للوحة الفعلية.
- **مكتبة خارجية واحدة يجب تركيبها يدوياً:** `ArduinoJson` (إصدار 6.x أو 7.x، كلاهما يعمل حسب النص الصريح).
- باقي المكتبات (`WiFi`, `WebServer`, `LittleFS`, `SPI`) مرفقة أصلاً مع دعم لوحة ESP32.
- **أداة رفع LittleFS منفصلة:** "ESP32 Sketch Data Upload" (أو الإصدار المتوافق مع Arduino IDE 2.x) — ضرورية لرفع مجلد `data/` تحديداً، وهي أداة مختلفة عن رفع الكود العادي.
- تعديل يدوي مسبق مطلوب: `WIFI_SSID` و`WIFI_PASS` بأول ملف الكود (موثَّق أيضاً بـ`04_Firmware/Configuration.md`)، والتحقق من تطابق `PIN_AD9833_CS`, `PIN_ADC_VOLTAGE`, `PIN_ADC_CURRENT` مع مخطط اللوحة الفعلية بالضبط.

# Flashing Methods

**الطريقة الأولى — Arduino IDE (الطريقة الموثَّقة بالتفصيل الكامل):**
موثَّقة خطوة بخطوة بـ`firmware/README.md` تحت "خطوات التشغيل بالترتيب" (7 خطوات: فتح الملف، تعديل بيانات WiFi، التحقق من الأرقام، رفع `data/` عبر LittleFS، رفع الكود، فتح Serial Monitor بسرعة 115200، فتح عنوان IP الظاهر من متصفح على نفس الشبكة). هذا الملف لا يكرر النص الحرفي لهذه الخطوات — راجع `firmware/README.md` مباشرة لتفاصيلها الكاملة.

**الطريقة الثانية — PlatformIO:**
إعداد واحد فعلي موجود بـ`platformio.ini`: بيئة `[env:esp32-s3-devkitc-1]`، لوحة `esp32-s3-devkitc-1`، إطار `arduino`، سرعة مراقبة `115200`. **لا خطوات رفع مفصَّلة موثَّقة لمسار PlatformIO تحديداً بأي ملف بالمستودع** — الملف يقدّم الإعداد فقط (`platformio.ini`)، دون دليل استخدام خطوة بخطوة موازٍ لدليل Arduino IDE. تفاصيل تناقض `lib_deps` الفارغ مقابل استخدام `ArduinoJson` الفعلي بالكود موثَّقة بـ`BuildInstructions.md`، وليس هنا.

# Current Implementation
مساران بديلان موثَّقان جزئياً: Arduino IDE (دليل كامل خطوة بخطوة) وPlatformIO (إعداد بناء فقط، بدون دليل استخدام مكتوب). كلاهما يفترضان رفعاً يدوياً عبر USB — لا رفع لاسلكي بأي طريقة (موثَّق بـ`04_Firmware/OTA.md`: Not Implemented).

# Dependencies
`firmware/README.md` (الدليل الكامل)، `platformio.ini` (إعداد PlatformIO)، `04_Firmware/Configuration.md` (الثوابت الواجب تعديلها قبل الرفع)، `04_Firmware/OTA.md` (تأكيد غياب أي بديل لاسلكي).

# Limitations
- لا دليل خطوة بخطوة لمسار PlatformIO تحديداً — فقط ملف الإعداد نفسه.
- الرفع يتطلب وصولاً فيزيائياً مباشراً عبر USB لكل جهاز على حدة — لا رفع جماعي أو عن بُعد بأي طريقة (نفس القيد الموثَّق بـ`04_Firmware/OTA.md`).
- ترتيب رفع `data/` قبل الكود إلزامي حسب `firmware/README.md`، لكن لا آلية تحقق آلية تمنع رفع الكود أولاً بالخطأ — الاعتماد كامل على اتّباع المستخدم للترتيب الموثَّق يدوياً.
- لا توثيق لسلوك الرفع عند فشل منتصف العملية (مثلاً انقطاع USB أثناء رفع `data/`) — **Needs Experimental Validation**.

# Future Work
لا شيء موثَّق بخصوص تحسين عملية الرفع (مثل دمج الخطوتين، أو إضافة تحقق آلي من الترتيب) بأي ملف بالمستودع الحالي، بما في ذلك `docs/phased-roadmap.md`.

# Status
Reflects repository as committed — الطريقتان (Arduino IDE، PlatformIO) موثَّقتان بمستويات تفصيل مختلفة كما هو موضَّح أعلاه.

# Repository Traceability
`firmware/README.md` (قسما "شو لازم تركّب" و"خطوات التشغيل بالترتيب")، `platformio.ini` (بيئة `esp32-s3-devkitc-1`)، `04_Firmware/Configuration.md`، `04_Firmware/OTA.md`.

# References
`firmware/README.md`, `platformio.ini`, `04_Firmware/Configuration.md`, `04_Firmware/OTA.md`, `07_Deployment/README.md`.

Version: 1.0

Last Updated: بعد اعتماد 07_Deployment/README.md.
