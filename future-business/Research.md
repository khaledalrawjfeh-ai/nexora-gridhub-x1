# Research & References — Nexora GridHub X1

> **حالة الملف:** هذا الملف الوحيد بمجلد `future-business/` المملوء فعلياً بمحتوى حقيقي — لأنه فهرس مراجع حقيقية استُخدمت فعلاً أثناء تصميم المشروع، مش تخمين مستقبلي.

## Datasheets ومصادر تقنية أساسية
- **Espressif Systems** — توثيق رسمي حول دقة ADC الداخلي لـESP32-S3 وحدوده (خطأ يصل لـ250mV حتى بعد المعايرة)
- **Analog Devices** — AD9833 datasheet (خرج 0.6Vpp، الحاجة لتضخيم خارجي)
- **Microchip** — MCP6022 datasheet (Slew Rate ~7V/µs، rail-to-rail، توافق 3.3V)
- **Texas Instruments** — TLV2462 datasheet (بديل مدروس، Slew Rate 1.6V/µs، حدّي عند 100kHz)
- **مجتمع ZMPT101B / Arduino Forum** — تحذيرات حول اختلاف النسخ (clones) وحدود التشغيل عند 3.3V

## دراسات مقارنة حساسات
- مقارنات مستقلة بين SCT-013 (كماشة، non-invasive) وACS712 (Hall، invasive) من حيث الدقة وسهولة التركيب

## منهجية NILM / AIS
- مجتمع **OpenEnergyMonitor** (learn.openenergymonitor.org) — منهجية دوائر bias للحساسات غير التلامسية
- المفهوم العام لـ Active Impedance Spectroscopy كأسلوب تعرّف نشط بدل الانتظار السلبي لأحداث تشغيل الأجهزة

## بنية تحتية سحابية
- **Firebase (Google)** — التوثيق الرسمي لحدود الطبقة المجانية (Spark plan) وتغييرات السياسة الأخيرة (تحديداً: Cloud Storage صار يحتاج خطة Blaze من فبراير 2026)
- **Tailscale** — سياسة الخطة الشخصية المجانية المحدّثة (أبريل 2026): حتى 6 مستخدمين، أجهزة غير محدودة

## أدوات محاكاة
- **Wokwi** (wokwi.com) — محاكي ESP32، حدود دعم القطع المتخصصة (تأكيد عدم توفر ZMPT101B/ACS712/AD9833 كقطع رسمية عبر طلب ميزة مفتوح على GitHub الخاص بـWokwi)

## ملاحظة منهجية
كل مصدر أعلاه استُخدم فعلياً لاتخاذ قرار هندسي حقيقي موثّق بـ`docs/bom-verified.md` أو `docs/hardware-engineering-review.md` — هذا ليس فهرساً نظرياً لمراجع "يجب قراءتها لاحقاً".
