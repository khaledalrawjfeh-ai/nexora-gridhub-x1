# Nexora GridHub X1

**نموذج إثبات مفهوم (Proof of Concept) لجهاز مراقبة استهلاك كهرباء غير تلامسي، يعتمد على تحليل طيف الممانعة النشط (Active Impedance Spectroscopy - AIS) للتعرف على الأجهزة الكهربائية.**

---

## الرؤية (Vision)

تمكين أصحاب المنازل من فهم استهلاكهم الكهربائي على مستوى كل جهاز، بدون الحاجة لاستبدال لوحة الكهرباء أو قطع أي سلك — عبر جهاز واحد يُركَّب خارجياً ويحقن إشارة اختبار نشطة (بدل الانتظار السلبي لأحداث التشغيل) لقراءة "بصمة" كهربائية مميزة لكل جهاز.

## الهدف والنطاق (Objectives & Scope)

**نطاق هذا المستودع تحديداً: Phase 0 — إثبات المفهوم بقناة استشعار واحدة.**

هذا **ليس** نطاق منصة تجارية كاملة (لا كاميرات، لا AI متقدم، لا تطبيق Flutter، لا آلاف المستخدمين) — تلك مراحل لاحقة موثقة بـ`docs/phased-roadmap.md`، ومشروطة صراحة بنجاح هذا الإثبات أولاً. الهدف الوحيد لهذه المرحلة: الإجابة على سؤال واحد بعتاد حقيقي — **هل تُميّز الدائرة المصمَّمة بين أجهزة كهربائية مختلفة فعلياً؟**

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

1. اقرأ `docs/phased-roadmap.md` لفهم المراحل والتكلفة (~28.5 دينار أردني بالكامل).
2. اقرأ `docs/bom-verified.md` لقائمة القطع الدقيقة والدائرة.
3. جرّب ملفات `firmware/wokwi-validation/` على [Wokwi](https://wokwi.com/projects/new/esp32-s3) قبل شراء أي قطعة — كلها نجحت فعلياً ومُثبتة.
4. بعد توفر العتاد، اتبع `firmware/README.md` للتركيب والرفع الفعلي.

## ما هو غير مثبت بعد (بوضوح تام)

- دقة تمييز AIS بين أجهزة كهربائية حقيقية متشابهة — **Needs Experimental Validation**
- سلوك دائرة الحقن والتضخيم (MCP6022) على عتاد فعلي وليس حسابياً فقط — **Needs Experimental Validation**
- معايرة ZMPT101B وSCT-013 الفعلية لأي عيّنة يتم شراؤها — **Needs Experimental Validation**

## الترخيص

انظر `LICENSE`.
