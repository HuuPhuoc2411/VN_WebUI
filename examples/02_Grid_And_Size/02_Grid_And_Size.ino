#include <VN_WebUI.h>

VN_WebUI web;

void setup() {
  Serial.begin(115200);
  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, WHITE);

  // Bat luoi toa do moi 50px de de can vi tri (xoa dong nay khi xong)
  web.showGrid(50, GRAY);

  web.setPos(50, 50);
  web.addText("txt_title", "Lưới tọa độ mỗi 50px", 18, BLUE, BOLD);

  // Dat kich thuoc rong 250px, cao 65px tai toa do (50, 100)
  web.setPos(50, 100);
  web.setSize(250, 65);
  web.addDisplay("box_1", "Khối 250 x 65", "px", "#eef2f5");

  // Hai khoi dat canh nhau tren cung hang y = 200
  web.setPos(50, 200);
  web.setSize(120, 100);
  web.addDisplay("box_2", "Khối trái", "120x100", "#eef2f5");

  web.setPos(200, 200);
  web.setSize(100, 100);
  web.addDisplay("box_3", "Khối phải", "100x100", "#eef2f5");

  web.begin();
}

void loop() {
  web.run();
}