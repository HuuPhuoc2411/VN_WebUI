#include <VN_WebUI.h>

VN_WebUI web;

void setup() {
  Serial.begin(115200);
  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#f4f6f9");

  // Do bong cho chu
  web.setPos(30, 30);
  web.addText("txt_head", "Trang trí Viền & Đổ bóng", 22, PURPLE, BOLD);
  web.setShadow("txt_head", GRAY, 6);

  // Khung co vien xanh va do bong
  web.setPos(30, 90);
  web.setSize(300, 80);
  web.addDisplay("card_1", "Viền xanh dày 3px + Bóng mờ 10px", "", WHITE);
  web.setBorder("card_1", BLUE, 3);
  web.setShadow("card_1", GRAY, 10);

  // Khung phoi mau bang ma Hex tuy chinh
  web.setPos(30, 200);
  web.setSize(300, 80);
  web.addDisplay("card_2", "Phối màu Hex tùy chỉnh", "", "#fff8e7");
  web.setBorder("card_2", "#e67e22", 2);
  web.setShadow("card_2", "#d35400", 8);

  // Khung tat vien bang NONE
  web.setPos(30, 310);
  web.setSize(300, 80);
  web.addDisplay("card_3", "Đã tắt viền (NONE)", "", WHITE);
  web.setBorder("card_3", NONE, 0);
  web.setShadow("card_3", GRAY, 6);

  web.begin();
}

void loop() {
  web.run();
}