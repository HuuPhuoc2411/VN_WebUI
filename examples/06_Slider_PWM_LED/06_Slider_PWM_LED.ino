#include <VN_WebUI.h>

#define LED_PIN 4

VN_WebUI web;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);

  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#eef2f5");

  web.setPos(30, 30);
  web.addText("txt_title", "CHỈNH ĐỘ SÁNG LED", 20, BLUE, BOLD);

  // Thanh truot gia tri tu 0 den 255
  web.setPos(30, 90);
  web.setSize(300, 75);
  web.addSlider("sld_led", "Độ sáng đèn (0 - 255)", 0, 255, BLUE, chinhDoSang);
  web.setBorder("sld_led", BLUE, 2);

  web.begin();
}

void loop() {
  web.run();
}

void chinhDoSang(int val) {
  analogWrite(LED_PIN, val);
}