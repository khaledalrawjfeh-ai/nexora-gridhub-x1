**الهدف (Purpose):** لقطة حالة حيّة لمجلد 04_Firmware تحديداً — تُحدَّث مع كل تطبيق فعلي جديد بالكود.

**الوصف (Description):** يكمّل `01_Project_Overview/ProjectStatus.md` و`02_Architecture/ArchitectureStatus.md` من زاوية الفيرموير الفعلي حصراً.

**التصميم (Design):**

| الوحدة/الميزة | الحالة |
|---|---|
| AD9833 Driver (SPI DDS) | ✅ مطبَّق بالكود، Needs Experimental Validation على شريحة حقيقية |
| ADC Sampling (V/I round-robin) | ✅ مطبَّق بالكود، معدل العينات الفعلي Needs Experimental Validation |
| Goertzel DSP + Complex Impedance | ✅ مطبَّق ومنطقي، مُختبَر رياضياً فقط عبر `wokwi-validation/step1` بإشارات اصطناعية |
| Fingerprint Matching (Nearest-Neighbour) | ✅ مطبَّق بالكود، غير مُختبَر بأجهزة حقيقية |
| WiFi Station Mode | ✅ مطبَّق بالكود، غير مُختبَر بشبكة حقيقية بهذا المستودع |
| REST API (5 نقاط) | ✅ مطبَّقة بالكود، غير مُختبَرة بطلبات HTTP حقيقية |
| Scheduler / Tasks منفصلة | ❌ غير مطبَّق — `loop()` بسيط بلا جدولة (مقصود بهذه المرحلة) |
| Interrupts | ❌ غير مستخدَمة إطلاقاً |
| OTA | ❌ غير مطبَّق — رفع USB يدوي فقط |
| نظام إعداد قابل لإعادة الضبط بدون رفع | ❌ غير مطبَّق — ثوابت بالكود المصدري فقط |
| نظام تسجيل (Logging) منظَّم | ❌ غير موجود — `Serial.print` فقط |
| الأمان الرقمي على مستوى الفيرموير | ❌ غير مطبَّق عمداً بهذه المرحلة (مطابق لـ`SecurityArchitecture.md`) |
| حفظ دائم للبصمات (خارج RAM) | ❌ غير مطبَّق — تُفقد عند إعادة الإقلاع |

**القرار البرمجي التالي المتوقَّع:** لا شيء — لا تعديل جوهري على الفيرموير مطلوب قبل نتائج تجربة فعلية على عتاد حقيقي (AD9833 + ZMPT101B فعليين).

**المكونات (Components):** —

**الاعتماديات (Dependencies):** يجمع حالة كل ملف بهذا المجلد.

**القيود (Limitations):** —

**الملاحظات (Notes):** هذا الملف، مثل `ProjectStatus.md` و`ArchitectureStatus.md`، الأكثر ترجّحاً للتحديث المتكرر بعد أي اختبار فعلي على عتاد حقيقي.

**حالة الملف (Status):** Current as of firmware code as committed — لا اختبار عتاد حقيقي حتى الآن.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد اكتمال ملفات 04_Firmware.

**المراجع (References):** كل ملفات هذا المجلد، `firmware/nexora_poc_firmware.ino`.
