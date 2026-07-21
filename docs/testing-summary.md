# Testing Summary — Nexora GridHub X1

توثيق حقيقي لكل اختبار تم تنفيذه فعلياً (مش خطة اختبار نظرية). كل نتيجة هون فعلياً حصلت، بتاريخها.

## الاختبارات المنفّذة فعلياً (Wokwi Simulation)

| # | الاختبار | الملف | النتيجة الفعلية | الحالة |
|---|---|---|---|---|
| 1 | DSP Self-Test (Goertzel + القسمة المركّبة) | `firmware/wokwi-validation/step1_dsp_selftest.ino` | 3/3 حالات ناجحة: مقاوم (0.0°)، حثي (89.1° بدل 90.0°)، سعوي (-90.9° بدل -90.0°) — انحراف ضمن هامش scalloping loss المتوقع | ✅ Verified by Simulation |
| 2 | WiFi Connection | `firmware/wokwi-validation/step2_wifi_test.ino` | اتصال ناجح، IP وRSSI ظهروا صح | ✅ Verified by Simulation |
| 3 | Web Server + REST API + Dashboard | `firmware/wokwi-validation/step3_webserver_api.ino` | WiFi اتصل (`10.10.0.2`)، كل المسارات (`/`, `/style.css`, `/app.js`, `/status`) سجّلت وشغّلت بدون أعطال | ✅ Verified by Simulation |

## الاختبارات غير المنفّذة (بانتظار العتاد)

| الاختبار | ليش ما ينفّذ بمحاكاة | الحالة |
|---|---|---|
| دائرة AD9833 + MCP6022 + الفلتر على عتاد فعلي | Wokwi ما بيدعم محاكاة فيزيائية حقيقية لهاي الشرائح | Needs Experimental Validation |
| معايرة ZMPT101B / SCT-013 الفعلية | تعتمد على العيّنة الفعلية المُشتراة | Needs Experimental Validation |
| تمييز AIS لأجهزة كهربائية حقيقية (الهدف الأساسي للمشروع) | يحتاج حقن إشارة فعلي على حمل كهربائي حقيقي | Needs Experimental Validation |

## كيف تُعيد تشغيل الاختبارات

كل ملف بـ`firmware/wokwi-validation/` مستقل وقابل للتشغيل مباشرة — افتح https://wokwi.com/projects/new/esp32-s3، الصق أي ملف، شغّل، وقارن ناتجك مع العمود "النتيجة الفعلية" فوق.
