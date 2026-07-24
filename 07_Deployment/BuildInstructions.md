# Purpose
توثيق إعدادات البناء الفعلية للمشروع عبر Arduino IDE وPlatformIO، بما في ذلك تناقض فعلي مكتشَف بين `platformio.ini` وكود الفيرموير الحقيقي.

# Overview
لا سكربت بناء موحَّد أو Makefile بالمستودع — بيئتا بناء منفصلتان موثَّقتان جزئياً: Arduino IDE (بدون ملف إعداد منفصل، يعتمد على Library Manager يدوياً) وPlatformIO (ملف إعداد واحد `platformio.ini`).

# Prerequisites
نفس المتطلبات الموثَّقة بـ`07_Deployment/FlashingGuide.md` تحت "Prerequisites" — لا تُكرَّر هنا.

# Technical Details

**بيئة Arduino IDE:** لا ملف إعداد بناء منفصل — الاعتماد كامل على تركيب "ESP32 by Espressif Systems" عبر Boards Manager، واختيار لوحة "ESP32S3 Dev Module"، مع تركيب مكتبة `ArduinoJson` يدوياً عبر Library Manager (موثَّق بـ`firmware/README.md`).

**بيئة PlatformIO (`platformio.ini` الفعلي):**
```
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
monitor_speed = 115200
lib_deps =
build_flags =
    -D CORE_DEBUG_LEVEL=1
```
حقل `lib_deps` **فارغ فعلياً بالملف**، مصحوباً بتعليق بالمصدر يقول: *"no external libraries required — the firmware intentionally avoids third-party dependencies... ArduinoJson was dropped in favor of manual JSON building"*.

**تناقض فعلي مكتشَف (Repository Contradiction):**
هذا التعليق بـ`platformio.ini` **يتعارض مباشرة مع كود الفيرموير الفعلي**: `firmware/nexora_poc_firmware.ino` يحتوي `#include <ArduinoJson.h>` (السطر 46) ويستخدم `DynamicJsonDocument` بثلاثة مواضع فعلية (الأسطر 249، 285، 302 — موثَّقة بـ`04_Firmware/MemoryManagement.md` و`04_Firmware/REST_API.md`). كذلك `firmware/README.md` نفسه يذكر صراحة: *"مكتبة وحيدة خارجية لازم تركّبها يدوياً: ArduinoJson"*. أي أن **تعليق `platformio.ini` غير مطابق للواقع الفعلي للكود والتوثيق الآخر بالمستودع** — لا دليل على "التخلي عن ArduinoJson لصالح بناء JSON يدوي" بأي مكان من الكود الفعلي.

**الأثر العملي:** بما أن `lib_deps` فارغ، فإن بناء المشروع عبر PlatformIO **كما هو مكتوب اليوم لن يجد مكتبة `ArduinoJson` تلقائياً** — يتطلب إضافتها يدوياً لـ`lib_deps` قبل أي محاولة بناء فعلية عبر PlatformIO، رغم أن الملف لا يذكر ذلك.

# Current Implementation
إعداد PlatformIO موجود لكنه غير متسق مع الكود الفعلي كما هو موضَّح أعلاه — لا دليل على تجربة بناء ناجحة فعلية عبر PlatformIO بهذا المستودع.

# Dependencies
`platformio.ini`, `firmware/nexora_poc_firmware.ino`, `firmware/README.md`, `04_Firmware/MemoryManagement.md`, `04_Firmware/REST_API.md`.

# Limitations
- **`lib_deps` الفارغ بـ`platformio.ini` لا يعكس الاعتماد الفعلي على `ArduinoJson`** — أي محاولة بناء عبر PlatformIO بالإعداد الحالي دون إضافة يدوية للمكتبة ستفشل على الأرجح — **Needs Experimental Validation** لتأكيد الفشل فعلياً (لم يُختبَر البناء عبر PlatformIO فعلياً بهذا المستودع).
- لا دليل استخدام خطوة بخطوة لأوامر PlatformIO الفعلية (`pio run`, `pio run -t upload`, إلخ) بأي مكان بالمستودع — فقط ملف الإعداد.
- `build_flags` يحتوي `-D CORE_DEBUG_LEVEL=1` فقط — لا تأثير هذا الإعداد موثَّق أو مُختبَر فعلياً على سلوك التسجيل (`04_Firmware/Logging.md` يوثّق `Serial.print` فقط، بدون ربط بمستوى `CORE_DEBUG_LEVEL`).

# Future Work
لا شيء موثَّق بخصوص تحديث `platformio.ini` أو إضافة دليل PlatformIO مفصَّل بأي ملف بالمستودع الحالي، بما في ذلك `docs/phased-roadmap.md`.

# Status
Not Implemented (بمعنى دليل بناء PlatformIO كامل ومتسق) — إعداد PlatformIO موجود لكن يحتوي تناقضاً فعلياً غير محلول مع الكود.

# Repository Traceability
`platformio.ini` (كامل المحتوى)، `firmware/nexora_poc_firmware.ino` (السطر 46: `#include <ArduinoJson.h>`؛ الأسطر 249، 285، 302: `DynamicJsonDocument`)، `firmware/README.md` (قسم "شو لازم تركّب").

# References
`platformio.ini`, `firmware/nexora_poc_firmware.ino`, `firmware/README.md`, `04_Firmware/MemoryManagement.md`, `04_Firmware/REST_API.md`, `07_Deployment/FlashingGuide.md`.

Version: 1.0

Last Updated: بعد اعتماد 07_Deployment/FlashingGuide.md.
