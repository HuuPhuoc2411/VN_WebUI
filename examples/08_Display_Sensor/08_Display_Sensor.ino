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
  web.addText("txt_title", "HIỂN THỊ DỮ LIỆU ĐO", 20, BLUE, BOLD);

  // Khung hien thi so thuc kem don vi V
  web.setPos(30, 90);
  web.setSize(145, 85);
  web.addDisplay("disp_volt", "Điện áp", "V", WHITE);
  web.setBorder("disp_volt", BLUE, 2);

  // Khung hien thi trang thai dang chu
  web.setPos(185, 90);
  web.setSize(145, 85);
  web.addDisplay("disp_level", "Mức tín hiệu", "", WHITE);
  web.setBorder("disp_level", ORANGE, 2);

  web.begin();
}

void loop() {
  web.run();

  if (millis() - lastRead >= 200) {
    lastRead = millis();

    int adc = analogRead(POT_PIN);
    float dienAp = (adc * 3.3) / 4095.0;

    web.update("disp_volt", dienAp);
    web.update("disp_level", dienAp > 1.65 ? "CAO" : "THẤP");
  }
}