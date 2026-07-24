# Localization

## Purpose
توثيق الوضع اللغوي الفعلي لـ`dashboard.html` — لغة واتجاه ثابتان بالكود، بدون أي آلية تبديل لغة.

## Overview
الداشبورد مكتوب بلغة واحدة ثابتة بالكود المصدري نفسه (عربية بالسمات، إنجليزية بمعظم النصوص المعروضة فعلياً) — لا نظام توطين (i18n) بالمعنى المعياري (لا ملفات ترجمة منفصلة، لا اكتشاف لغة المتصفح، لا مفتاح تبديل لغة).

## Technical Details
`<html lang="ar" dir="rtl">` — سمتا اللغة والاتجاه مضبوطتان صراحة بالوسم الجذري، ثابتتان بالكود، تنطبقان على الصفحة بالكامل (موثَّق أيضاً بـ`05_Software/UserInterface.md` و`05_Software/DashboardOverview.md` تحت "Accessibility"/"Responsive Behavior"). رغم `lang="ar"`، **معظم النصوص المعروضة فعلياً بالواجهة إنجليزية** (`"SEARCHING"`, `"LIVE"`, `"Impedance spectrum · 10–100 kHz"`, `"Identified device"`, `"Save current reading as reference"`, `"no reading yet"`, `"no references saved yet"`, placeholder الحقل `"e.g. heater, fan, charger"`) — لا نص عربي فعلي بالواجهة سوى الاتجاه البصري RTL نفسه. لا سلسلة نصية واحدة بالكود مأخوذة من قاموس ترجمة أو ملف منفصل — كل النصوص مكتوبة مباشرة (hardcoded) بوسوم HTML أو بجافاسكربت.

## Current Implementation
لغة/اتجاه ثابتان (`ar`/`rtl`) على مستوى الصفحة، بنصوص عرض إنجليزية بالكامل تقريباً، بدون أي مسار لتغيير أي منهما من الواجهة.

## Dependencies
`05_Software/UserInterface.md` (تفاصيل تأثير `dir="rtl"` على التخطيط)، `05_Software/DashboardOverview.md`.

## Limitations
- لا آلية تبديل لغة أو اتجاه من الواجهة.
- تناقض ملحوظ بين سمة `lang="ar"` المضبوطة والنصوص المعروضة فعلياً (إنجليزية بالكامل تقريباً) — حالة واقعية بالكود، غير موثَّقة كقرار مقصود بأي تعليق بالمصدر.
- لا ملفات ترجمة أو بنية دعم لغات متعددة (لا مفاتيح ترجمة، لا قاموس نصوص منفصل عن الكود).

## Status
Not Implemented (بمعنى دعم تعدد اللغات) — الحالة الحالية الثابتة: `lang="ar" dir="rtl"` مع نصوص إنجليزية.

## Repository Traceability
`firmware/data/dashboard.html` (السطر 2: `<html lang="ar" dir="rtl">`؛ وكل النصوص المعروضة بالأسطر 136-321) — لا نتائج عند البحث عن أي بنية i18n أو ملف ترجمة بكامل المستودع، ولا ذكر للتوطين اللغوي بـ`docs/phased-roadmap.md`.

## References
`firmware/data/dashboard.html`, `05_Software/UserInterface.md`, `05_Software/DashboardOverview.md`, `docs/phased-roadmap.md`.

Version: 1.0

Last Updated: بعد اعتماد 05_Software/Settings.md.
