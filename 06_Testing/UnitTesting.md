# Purpose
توضيح صريح: **لا يوجد إطار اختبار وحدة (Unit Testing) مطبَّق** بأي جزء من المستودع — لا تُخترع أي بنية اختبار وحدة غير موجودة.

# Overview
الاختبارات الثلاثة الموجودة فعلياً بالمستودع (`firmware/wokwi-validation/`) هي ملفات محاكاة يدوية مستقلة تُشغَّل على منصة Wokwi الخارجية — وليست اختبارات وحدة بالمعنى المعياري (لا تأكيدات `assert` مؤتمتة، لا إطار تشغيل، لا تقرير نجاح/فشل آلي).

# Technical Details
لا استيراد أو استخدام لأي من التالي بكامل المستودع: PlatformIO Unit Testing (`test/` directory بمعنى PlatformIO الرسمي)، Unity Test Framework، Google Test، أو أي مكتبة تأكيد (assertion) مخصَّصة. ملف `step1_dsp_selftest.ino` هو الأقرب مفاهيمياً لفكرة اختبار وحدة (يختبر دالتي `goertzel()` و`complexDivide()` بمعزل عن باقي النظام)، لكنه مكتوب كـ`.ino` عادي يطبع نتائجه عبر `Serial.print` للمراجعة اليدوية من قِبل المطوّر، وليس كملف اختبار يُدمَج بعملية بناء آلية أو يُنتج تقرير Pass/Fail قياسي.

# Components
لا يوجد.

# Current Implementation
غير مطبَّق كإطار عمل. الأقرب له فعلياً: `firmware/wokwi-validation/step1_dsp_selftest.ino` — يختبر منطق DSP (Goertzel + القسمة المركّبة) بـ3 حالات (مقاوم، حثي، سعوي)، بمراجعة يدوية للنتائج المطبوعة بـSerial مقابل القيم المتوقَّعة، وليس بتأكيد آلي داخل الكود نفسه.

# Dependencies
`firmware/wokwi-validation/step1_dsp_selftest.ino`، `docs/testing-summary.md` (النتائج الفعلية المسجَّلة لهذا الاختبار).

# Limitations
- لا تأكيدات (assertions) آلية بالكود — النجاح/الفشل يُحدَّد بمراجعة بشرية للأرقام المطبوعة مقابل جدول `docs/testing-summary.md`.
- لا تغطية اختبار وحدة لأي دالة أخرى بالفيرموير (`ad9833SetFrequency`, `sampleVI`, `identifyDevice`, `normalizeVector`, إلخ) — فقط Goertzel والقسمة المركّبة مُختبَرتان بمعزل.
- لا اختبار وحدة لأي جزء من `firmware/data/dashboard.html` (لا اختبار لدوال `scaleSeries()`, `pathFor()`, `render()` بمعزل عن الصفحة الكاملة).
- لا تشغيل آلي (لا يُنفَّذ عند كل Commit أو قبل الدمج) — تشغيل يدوي بحت على منصة خارجية.

# Future Work
لا شيء موثَّق بخصوص إضافة إطار اختبار وحدة رسمي بأي ملف بالمستودع الحالي (لا `docs/phased-roadmap.md` ولا `03_Hardware/HardwareValidationPlan.md` يذكران ذلك).

# Status
Not Implemented (كإطار عمل رسمي).

# Repository Traceability
لا نتائج عند البحث عن `test/`, `Unity.h`, `gtest`, أو أي بنية اختبار وحدة قياسية بكامل المستودع — الدليل الوحيد ذو الصلة: `firmware/wokwi-validation/step1_dsp_selftest.ino` و`docs/testing-summary.md`.

# References
`firmware/wokwi-validation/step1_dsp_selftest.ino`, `docs/testing-summary.md`, `06_Testing/TestingStrategy.md`.

Version: 1.0

Last Updated: بعد اعتماد 06_Testing/TestingStrategy.md.
