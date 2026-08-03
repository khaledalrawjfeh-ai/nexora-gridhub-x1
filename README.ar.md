# Nexora GridHub X1

**[🇬🇧 English version →](README.md)** | النسخة العربية الكاملة (الأصلية) لهذا الملف — بدون أي تغيير بالمحتوى.


[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
![Status: Phase 0 POC](https://img.shields.io/badge/Status-Phase%200%20%E2%80%94%20Hardware%20POC-orange)

**نموذج إثبات مفهوم (Proof of Concept) لجهاز مراقبة استهلاك كهرباء غير تلامسي، يعتمد على تحليل طيف الممانعة النشط (Active Impedance Spectroscopy - AIS) للتعرف على الأجهزة الكهربائية.**

---

## الرؤية (Vision)

تمكين أصحاب المنازل من فهم استهلاكهم الكهربائي على مستوى كل جهاز، بدون الحاجة لاستبدال لوحة الكهرباء أو قطع أي سلك — عبر جهاز واحد يُركَّب خارجياً ويحقن إشارة اختبار نشطة (بدل الانتظار السلبي لأحداث التشغيل) لقراءة "بصمة" كهربائية مميزة لكل جهاز.

## الهدف والنطاق (Objectives & Scope)

**نطاق هذا المستودع تحديداً: Phase 0 — إثبات المفهوم بقناة استشعار واحدة.**

هذا **ليس** نطاق منصة تجارية كاملة (لا كاميرات، لا AI متقدم، لا تطبيق Flutter، لا آلاف المستخدمين) — تلك مراحل لاحقة موثقة بـ[docs/phased-roadmap.md](docs/phased-roadmap.md)، ومشروطة صراحة بنجاح هذا الإثبات أولاً. الهدف الوحيد لهذه المرحلة: الإجابة على سؤال واحد بعتاد حقيقي — **هل تُميّز الدائرة المصمَّمة بين أجهزة كهربائية مختلفة فعلياً؟**

## حالة المشروع (Status)

**Phase 0 — Hardware Proof of Concept، قيد التنفيذ.**

| المكوّن | الحالة |
|---|---|
| التصميم والمعمارية | ✅ Verified by Mathematics / Datasheet |
| منطق DSP (Goertzel + القسمة المركّبة) | ✅ Verified by Simulation (Wokwi، 3/3 حالات اختبار) |
| WiFi + Web Server + REST API + Dashboard | ✅ Verified by Simulation (Wokwi) |
| قائمة القطع (BOM) والدائرة التناظرية | ✅ Verified by Datasheet + Mathematics |
| **هل النظام يميّز أجهزة كهربائية حقيقية فعلياً** | ⏳ **Needs Experimental Validation** — بانتظار توفر العتاد |

> السؤال الأخير هو صلب المشروع، ولا يمكن الإجابة عليه إلا بالتجربة الفعلية على عتاد حقيقي — هذا حدّ طبيعي لأي نظام قياس فيزيائي، وليس نقصاً بالتخطيط.

## خريطة التوثيق (Documentation Map)

| المجلد | يغطي | نقطة الدخول |
|---|---|---|
| [`01_Project_Overview/`](01_Project_Overview/README.md) | الرؤية، الأهداف، النطاق، ملخص تنفيذي | [README.md](README.md) |
| [`02_Architecture/`](02_Architecture/README.md) | البنية المعمارية، تدفق البيانات، قرارات التصميم | [README.md](README.md) |
| [`03_Hardware/`](03_Hardware/HardwareDesign.md) | التصميم التناظري، BOM، خطة التحقق من العتاد | [HardwareDesign.md](03_Hardware/HardwareDesign.md) |
| [`04_Firmware/`](04_Firmware/FirmwareArchitecture.md) | فيرموير ESP32-S3 الكامل (DSP، Drivers، REST API) | [FirmwareArchitecture.md](04_Firmware/FirmwareArchitecture.md) |
| [`05_Software/`](05_Software/README.md) | الداشبورد (dashboard.html) — واجهة، تجربة، مراقبة حية | [README.md](README.md) |
| [`06_Testing/`](06_Testing/README.md) | استراتيجية الاختبار، حالات الاختبار الفعلية، الحالة الحية | [README.md](README.md) |
| [`07_Deployment/`](07_Deployment/README.md) | الرفع، البناء، عملية الإصدار | [README.md](README.md) |
| [`08_Project_Management/`](08_Project_Management/README.md) | خطة المراحل، المخاطر، الديون التقنية، الحالة التجميعية | [README.md](README.md) |

للقطة حالة شاملة لكل المجلدات معاً، راجع [08_Project_Management/ProjectStatus.md](08_Project_Management/ProjectStatus.md).

**قبل المساهمة:** [CONTRIBUTING.md](CONTRIBUTING.md) · [SECURITY.md](SECURITY.md) · [SUPPORT.md](SUPPORT.md)

## بنية المستودع

```
nexora-gridhub-x1/
├── README.md                          هذا الملف
├── LICENSE
├── .gitignore
├── platformio.ini                     إعداد PlatformIO (بديل اختياري لـArduino IDE)
│
├── docs/
│   ├── phased-roadmap.md              خطة المراحل من POC إلى منصة كاملة (0 ميزانية)
│   ├── bom-verified.md                قائمة القطع + الدائرة التناظرية الكاملة (محقّقة من datasheets)
│   ├── hardware-engineering-review.md مراجعة هندسية للعتاد والفيرموير الفعليين
│   ├── risk-register.md               سجل المخاطر (سلامة كهربائية، عتاد، برمجيات، مشروع)
│   ├── adr-001-cloud-infrastructure.md قرار معماري: بنية السحابة لمرحلة لاحقة
│   ├── testing-summary.md             نتائج كل اختبار Wokwi تم تنفيذه فعلياً، بتواريخه ونتائجه الحقيقية
│   └── technical-reference.md         دليل مرجعي شامل لكل قرار تقني (AIS، Goertzel، القسمة المركّبة...)
│
├── future-business/                   قوالب لمرحلة لاحقة — بنية فقط، بدون أي بيانات مخترعة
│   ├── GrantProposal.md
│   ├── BusinessModelCanvas.md
│   ├── MarketAnalysis.md
│   ├── Budget.md
│   ├── Presentation.md
│   ├── Research.md                    (الملف الوحيد المملوء فعلياً — مراجع حقيقية استُخدمت بالتصميم)
│   ├── Legal.md
│   └── Manufacturing.md
│
└── firmware/
    ├── nexora_poc_firmware.ino        الفيرموير الكامل (يحتاج عتاد حقيقي ليعمل)
    ├── data/dashboard.html            لوحة التحكم الحية (تُرفع عبر LittleFS)
    ├── README.md                      تعليمات التركيب والتشغيل على عتاد حقيقي
    └── wokwi-validation/              اختبارات منطق منفصلة، نجحت فعلياً على محاكي Wokwi
        ├── step1_dsp_selftest.ino     يثبت صحة رياضيات Goertzel/الممانعة (بدون عتاد)
        ├── step2_wifi_test.ino        يثبت اتصال WiFi
        └── step3_webserver_api.ino    يثبت السيرفر + REST API + الداشبورد (بيانات محاكاة)
```

## البدء السريع

1. اقرأ [docs/phased-roadmap.md](docs/phased-roadmap.md) لفهم المراحل والتكلفة (~28.5 دينار أردني بالكامل).
2. اقرأ [docs/bom-verified.md](docs/bom-verified.md) لقائمة القطع الدقيقة والدائرة.
3. جرّب ملفات `firmware/wokwi-validation/` على [Wokwi](https://wokwi.com/projects/new/esp32-s3) قبل شراء أي قطعة — كلها نجحت فعلياً ومُثبتة.
4. بعد توفر العتاد، اتبع [firmware/README.md](firmware/README.md) للتركيب والرفع الفعلي.

## ما هو غير مثبت بعد (بوضوح تام)

- دقة تمييز AIS بين أجهزة كهربائية حقيقية متشابهة — **Needs Experimental Validation**
- سلوك دائرة الحقن والتضخيم (MCP6022) على عتاد فعلي وليس حسابياً فقط — **Needs Experimental Validation**
- معايرة ZMPT101B وSCT-013 الفعلية لأي عيّنة يتم شراؤها — **Needs Experimental Validation**

## الترخيص

انظر `LICENSE`.
