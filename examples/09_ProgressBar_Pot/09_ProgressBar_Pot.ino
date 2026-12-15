#include <VN_WebUI.h>

#define POT_PIN 34

VN_WebUI web;
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#eef2f5");

  web.setPos(30, 30);
  web.addText("txt_title", "THANH TIẾN TRÌNH ADC", 20, GREEN, BOLD);

  // Thanh tien trinh tu 0 den 4095
  web.setPos(30, 90);
  web.setSize(300, 70);
  web.addProgressBar("prog_pot", "Giá trị biến trở", 0, 4095, GREEN, "#dfe6e9");
  web.setBorder("prog_pot", BLACK, 2);

  web.begin();
}

void loop() {
  web.run();

  if (millis() - lastRead >= 150) {
    lastRead = millis();
    int adc = analogRead(POT_PIN);
    web.update("prog_pot", adc);
  }
}