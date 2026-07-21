**الهدف (Purpose):** الحسابات الكاملة والمُتحقَّق منها لدائرتي التضخيم والفلترة.

**الوصف (Description):** المرحلة بين خرج AD9833 الخام (0.6Vpp) ومقاومة الحقن.

**التصميم (Design):**

**مرحلة التضخيم (MCP6022، non-inverting amplifier):**
```
Gain = 1 + Rf/Rin
Rin = 10kΩ, Rf = 33kΩ → Gain = 1 + 3.3 = 4.3
خرج متوقَّع: 0.6Vpp × 4.3 ≈ 2.58Vpp
```

**فلتر RC أحادي القطب (بعد التضخيم مباشرة):**
```
R = 1kΩ, C = 1nF
fc = 1/(2π×R×C) = 1/(2π×1000×1e-9) ≈ 159.2 kHz
```

**جدول التخفيف (Verified by Mathematics):**
| التردد | Attenuation |
|---|---|
| 10 kHz | -0.017 dB (مهمل) |
| 50 kHz | -0.41 dB (مهمل) |
| 100 kHz | -1.44 dB (~16% نقص سعة، مقبول) |

**القرار:** فلتر أحادي القطب كافٍ — لا حاجة لفلتر درجة ثانية (Sallen-Key)، محسوب ومبرَّر رياضياً بـ`docs/hardware-engineering-review.md`.

**المكونات (Components):** MCP6022، مقاومات (10kΩ, 33kΩ, 1kΩ)، كباسيتور 1nF.

**الاعتماديات (Dependencies):** يغذّي `InjectionCircuit.md` مباشرة.

**القيود (Limitations):** الحساب يفترض قيم مكونات مثالية — تسامح المكونات الفعلي (عادة ±5% للمقاومات القياسية) قد يزيح fc قليلاً؛ الأثر متوقَّع أن يكون طفيفاً.

**حالة الملف (Status):** Verified by Mathematics.

**الإصدار (Version):** 1.0

**آخر تحديث (Last Updated):** بعد المراجعة الهندسية للدائرة.

**المراجع (References):** `docs/hardware-engineering-review.md`, `docs/bom-verified.md`.
