# Notifications

## Purpose
توضيح صريح: **لا يوجد أي نظام إشعارات مطبَّق** بـ`dashboard.html` أو بأي جزء آخر من المستودع الحالي — لا تُخترع أي آلية إشعار غير موجودة.

## Overview
الداشبورد لا يستخدم `Notification API` الخاص بالمتصفح، ولا أي شكل آخر من التنبيه الفعّال (Push، Toast، Banner، صوت، اهتزاز). كل "تغذية راجعة" موجودة هي تغيّر لوني/نصي سلبي داخل الصفحة نفسها (موثَّق بـ`05_Software/UserInterface.md` تحت "Visual Feedback")، وليست إشعاراً بالمعنى المستقل عن تركيز المستخدم على الصفحة.

## Technical Details
لا استيراد أو استدعاء لأي من التالي بكامل كود `dashboard.html`: `Notification`, `ServiceWorker`, `PushManager`, أي مكتبة Toast خارجية. المؤشرات الوحيدة الموجودة فعلياً (حالة الاتصال `connText`/`connDot`، حالة الهوية `idDot`/`idName`) تتطلب أن يكون المستخدم ناظراً فعلياً للصفحة ليلاحظها — لا شيء يُنبّه المستخدم لو كانت الصفحة بخلفية تبويب آخر أو نافذة مصغَّرة.

## Current Implementation
غير مطبَّق. الحالة الوحيدة الأقرب لمفهوم "تنبيه" هي تغيّر لون نقطة الاتصال لأصفر (`warn`) عند فشل استعلام — وهذا موثَّق بالتفصيل بـ`05_Software/RealTimeMonitoring.md` تحت "Connection Status Updates"، وليس نظام إشعارات مستقلاً.

## Dependencies
لا شيء بهذا المجلد يعتمد على هذا الملف حالياً — يوثَّق لأغراض الاكتمال الهيكلي فقط.

## Limitations
- لا تنبيه للمستخدم عند اكتشاف جهاز جديد لأول مرة.
- لا تنبيه عند فقدان الاتصال لفترة طويلة (يبقى فقط لون أصفر بالـTop Bar، بدون أي تصعيد بصري إضافي بمرور الوقت).
- لا تنبيه عند اقتراب الوصول للحد الأقصى لعدد المراجع المحفوظة (8 حسب `04_Firmware/MemoryManagement.md`).

## Future Work
حسب `docs/phased-roadmap.md` — Phase 1 (Planned، غير منفَّذ إطلاقاً بهذا المستودع حتى الآن): إشعارات فورية عبر Firebase Cloud Messaging ضمن تطبيق Flutter مستقبلي منفصل تماماً عن `dashboard.html` الحالي. لا تصميم تفصيلي لهذه الإشعارات موجود بأي ملف بالمستودع بعد.

## Status
Not Implemented — Future Work only.

## Repository Traceability
لا وجود لهذه الميزة بـ`firmware/data/dashboard.html` — التحقق ممكن بالبحث عن `Notification` بالملف (لا نتائج).

## References
`firmware/data/dashboard.html`, `05_Software/RealTimeMonitoring.md`, `05_Software/UserInterface.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/DeviceCards.md.
