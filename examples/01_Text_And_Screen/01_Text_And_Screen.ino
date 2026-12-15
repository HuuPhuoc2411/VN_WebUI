#include <VN_WebUI.h>

VN_WebUI web;

void setup() {
  Serial.begin(115200);

  // Phat Wi-Fi tu ESP32
  WiFi.softAP("VN_WebUI", "12345678");
  Serial.print("IP truy cap: ");
  Serial.println(WiFi.softAPIP());

  // Khoi tao khung doc (360x640) voi nen xam nhat
  web.setScreen(PORTRAIT, "#eef2f5");

  // Viet cac dong chu tieng Viet theo toa do (x, y)
  web.setPos(30, 40);
  web.addText("txt_1", "XIN CHÀO VN_WebUI", 22, BLUE, BOLD);

  web.setPos(30, 90);
  web.addText("txt_2", "Thiết kế Web theo tọa độ (x, y)", 16, BLACK, NORMAL);

  web.setPos(30, 140);
  web.addText("txt_3", "Hỗ trợ tiếng Việt có dấu UTF-8", 16, GREEN, BOLD);

  web.setPos(30, 190);
  web.addText("txt_4", "Chữ cảnh báo màu đỏ", 16, RED, NORMAL);

  // Kich hoat WebServer
  web.begin();
}

void loop() {
  web.run();
}