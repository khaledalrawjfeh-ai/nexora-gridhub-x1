# README

## Purpose
نقطة الدخول لمجلد 06_Testing — يوجّه القارئ لأي ملف تفصيلي حسب حاجته، ويحدّد بوضوح ما هو "مُختبَر فعلياً" مقابل "بانتظار العتاد".

## Overview
كل الاختبارات الموثَّقة بهذا المجلد تعتمد حصراً على مصدر حقيقة واحد موجود مسبقاً بالمستودع: `docs/testing-summary.md` — وهو سجل حقيقي لاختبارات **نُفِّذت فعلياً** (محاكاة Wokwi)، وليس خطة نظرية. يضاف له `03_Hardware/HardwareValidationPlan.md` كخطة اختبار عتاد **لم تُنفَّذ أي خطوة منها بعد**.

**التمييز الجوهري لهذا المجلد بالكامل:**
- **مُختبَر فعلياً (✅ Verified by Simulation):** 3 اختبارات محاكاة على Wokwi فقط (DSP، WiFi، Web Server/API) — موثَّقة بـ`docs/testing-summary.md`.
- **غير مُختبَر بعد (Needs Experimental Validation):** كل ما يتعلق بعتاد حقيقي (AD9833، MCP6022، الفلتر، ZMPT101B، SCT-013، تمييز أجهزة حقيقية) — لا نتيجة واحدة حقيقية موجودة بالمستودع لأي منها.
- **لا اختبارات وحدة (Unit Tests) بالمعنى التقليدي** (لا إطار اختبار مثل PlatformIO Unit Testing أو Google Test مستخدَم) — كل ما هو موجود اختبارات محاكاة يدوية على منصة Wokwi.

## Technical Details
لا يوجد مجلد `test/` منفصل بالمستودع (لا PlatformIO test runner، لا CI/CD لتشغيل اختبارات تلقائياً — موثَّق كغياب أيضاً بـ`04_Firmware/OTA.md` وما يماثله من غياب أتمتة). الاختبارات الثلاثة الموجودة فعلياً هي ملفات `.ino` مستقلة بمجلد `firmware/wokwi-validation/`، تُشغَّل يدوياً بلصقها على محاكي Wokwi أونلاين، وليست جزءاً من عملية بناء آلية.

## Components
| الملف بهذا المجلد | يغطي |
|---|---|
| TestingStrategy.md | المنهجية العامة للاختبار بالمشروع (محاكاة أولاً، عتاد لاحقاً) |
| UnitTesting.md | لا يوجد اختبار وحدة تقليدي — موثَّق كغياب |
| IntegrationTesting.md | الاختبار الوحيد للتكامل الفعلي (step3: WiFi + WebServer + API + Dashboard) |
| HardwareValidation.md | خطة `03_Hardware/HardwareValidationPlan.md` كما هي — لم تُنفَّذ بعد |
| SoftwareValidation.md | ما هو مختبَر فعلياً من طبقة 05_Software (لا شيء مباشر — الداشبورد لم يُختبَر بمحاكاة Wokwi) |
| SystemValidation.md | التحقق من النظام الكامل end-to-end — لم يحدث بعد (يتطلب عتاداً حقيقياً) |
| TestCases.md | تفاصيل الحالات الثلاث الفعلية المُختبَرة بـ`docs/testing-summary.md` |
| KnownIssues.md | الانحرافات الفعلية المُلاحَظة أثناء الاختبار (مثل انحراف Goertzel scalloping loss) |
| TestStatus.md | لقطة حالة حيّة لكل اختبار (منفَّذ/غير منفَّذ) |

## Current Implementation
3 اختبارات محاكاة منفَّذة فعلياً وموثَّقة بنتائجها الحقيقية بـ`docs/testing-summary.md`. لا اختبار واحد نُفِّذ على عتاد فعلي حتى الآن.

## Dependencies
`docs/testing-summary.md` (المصدر الأساسي)، `03_Hardware/HardwareValidationPlan.md`، `firmware/wokwi-validation/` (الملفات الثلاثة القابلة للتشغيل)، `docs/risk-register.md` (مخاطر مرتبطة بمرحلة اختبار العتاد الفعلي).

## Limitations
- لا اختبار آلي (لا CI، لا اختبار عند كل Commit) — كل اختبار موجود يُشغَّل يدوياً.
- لا اختبار واحد على عتاد حقيقي حتى تاريخه — كل النتائج الموجودة من محاكاة Wokwi فقط.
- الاختبارات الثلاثة الموجودة تغطي مكوّنات منفصلة (DSP، WiFi، WebServer) وليس تكاملاً كاملاً للفيرموير الرئيسي (`firmware/nexora_poc_firmware.ino`) بحد ذاته — بل ملفات محاكاة منفصلة مبكرة (موثَّق أيضاً كتحفّظ بـ`04_Firmware/REST_API.md`).

## Future Work
حسب `03_Hardware/HardwareValidationPlan.md`: تنفيذ 7 خطوات اختبار متسلسلة على عتاد فعلي بعد توفر القطع — موثَّقة بالتفصيل بـ`HardwareValidation.md`.

## Status
Reflects repository as committed — 3/3 اختبارات محاكاة موثَّقة، 0 اختبارات عتاد حقيقي منفَّذة.

## Repository Traceability
`docs/testing-summary.md`, `firmware/wokwi-validation/step1_dsp_selftest.ino`, `firmware/wokwi-validation/step2_wifi_test.ino`, `firmware/wokwi-validation/step3_webserver_api.ino`, `03_Hardware/HardwareValidationPlan.md`.

## References
`docs/testing-summary.md`, `03_Hardware/HardwareValidationPlan.md`, `docs/risk-register.md`, `firmware/wokwi-validation/`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software بالكامل (17/17 ملف).
