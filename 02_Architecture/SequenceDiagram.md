**Purpose:** توثيق تسلسل زمني حقيقي لعملية واحدة: حفظ جهاز جديد كمرجع عبر الداشبورد.

**Description:** Sequence Diagram لتفاعل حقيقي موجود بالكود فعلاً (`/api/calibrate` بالفيرموير الأصلي، أو زر Save بداشبورد الاختبار).

**Technical Details:**

```mermaid
sequenceDiagram
    participant U as المستخدم
    participant D as Dashboard
    participant E as ESP32-S3
    participant S as الحساسات

    U->>D: يكتب اسم الجهاز ويضغط Save
    D->>E: GET /api/calibrate?name=...
    E->>S: تشغيل runSweep() عبر كل ترددات الـsweep
    S-->>E: قراءات V/I خام لكل تردد
    E->>E: Goertzel + قسمة مركّبة + تطبيع
    E->>E: تخزين البصمة بمصفوفة devices[] (RAM)
    E-->>D: 200 OK "saved"
    D-->>U: تحديث قائمة الأجهزة المرجعية
```

**Dependencies:** `firmware/nexora_poc_firmware.ino` (`handleCalibrate`)، `firmware/data/dashboard.html`.

**Limitations:** هذا التسلسل مُختبر منطقياً (Wokwi، بيانات محاكاة) — لم يُختبر بعد بقراءات حساسات حقيقية.

**Notes:** أي تسلسل زمني إضافي (مثال: OTA update sequence) غير موجود حالياً — لا يُضاف إلا عند تطبيقه فعلياً بالكود.

**Status:** Implemented and simulated.

**Version:** 1.0

**Last Update:** بعد اختبار Wokwi step3.

**References:** `firmware/nexora_poc_firmware.ino`.
