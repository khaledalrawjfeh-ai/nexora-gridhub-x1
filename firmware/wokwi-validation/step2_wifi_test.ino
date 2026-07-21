/*
  Nexora GridHub X1 — Component Test 2: WiFi Only
  ================================================================
  اختبار الاتصال بالواي فاي لحاله، بمعزل عن باقي الفيرموير.
  يستخدم شبكة Wokwi الخاصة بالمحاكاة (Wokwi-GUEST) — غيّرها لشبكتك
  الحقيقية بس وقت الرفع على عتاد حقيقي فعلي.
*/

#include <WiFi.h>

const char* WIFI_SSID = "Wokwi-GUEST";  // شبكة المحاكاة فقط
const char* WIFI_PASS = "";

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("جاري الاتصال بـ WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int attempts = 0;
  const int MAX_ATTEMPTS = 20; // 10 ثواني كحد أقصى (20 × 500ms)

  while (WiFi.status() != WL_CONNECTED && attempts < MAX_ATTEMPTS) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ متصل بنجاح!");
    Serial.print("عنوان IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("قوة الإشارة (RSSI): ");
    Serial.println(WiFi.RSSI());
    Serial.print("عنوان MAC: ");
    Serial.println(WiFi.macAddress());
  } else {
    Serial.println("\n❌ فشل الاتصال خلال 10 ثواني — راجع اسم الشبكة بالكود");
  }
}

void loop() {
  // مافي شي هون — الاختبار بيصير مرة وحدة بالـsetup()
}
