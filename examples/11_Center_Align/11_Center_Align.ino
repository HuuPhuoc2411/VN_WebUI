#include <VN_WebUI.h>

#define LED_PIN 2

VN_WebUI web;
bool trangThai = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.softAP("VN_WebUI_11", "12345678");
  Serial.print("IP truy cap: ");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#eef2f5");
  web.showGrid(50, GRAY); // Hien thi luoi toa do de kiem tra vi tri can giua

  // 1. setCenterX(): Can giua theo chieu ngang (truc X), giu nguyen Y = 35
  web.setPos(0, 35);
  web.addText("txt_title", "CĂN GIỮA PHẦN TỬ", 22, BLUE, BOLD);
  web.setCenterX("txt_title");

  // 2. setCenterY(): Giu nguyen X = 20 (sat mep trai), can giua theo chieu doc (truc Y)
  web.setPos(20, 0);
  web.setSize(75, 75);
  web.addButton("btn_left", "ĐẢO ĐÈN", RECT, ORANGE, daoTrangThai);
  web.setCenterY("btn_left");

  // 3. setCenter(): Nam chinh giua ca chieu ngang lan chieu doc (tam khung trang)
  web.setSize(130, 130);
  web.addButton("btn_center", "BẬT / TẮT", CIRCLE, GREEN, daoTrangThai);
  web.setCenter("btn_center");

  // 4. setCenterX(): Dong trang thai phia duoi (Y = 540), tu can lai giua khi doi chu
  web.setPos(0, 540);
  web.addText("txt_status", "TRẠNG THÁI: ĐANG TẮT", 16, RED, BOLD);
  web.setCenterX("txt_status");

  web.begin();
}

void loop() {
  web.run();
}

void daoTrangThai() {
  trangThai = !trangThai;
  digitalWrite(LED_PIN, trangThai);

  if (trangThai) {
    web.addText("txt_status", "TRẠNG THÁI: ĐANG BẬT", 16, GREEN, BOLD);
  } else {
    web.addText("txt_status", "TRẠNG THÁI: ĐANG TẮT", 16, RED, BOLD);
  }
}