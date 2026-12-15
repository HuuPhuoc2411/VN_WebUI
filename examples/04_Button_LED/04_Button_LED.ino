#include <VN_WebUI.h>

#define LED_PIN 2

VN_WebUI web;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#eef2f5");

  web.setPos(30, 30);
  web.addText("txt_title", "ĐIỀU KHIỂN ĐÈN LED", 20, BLUE, BOLD);

  // Hai nut hinh chu nhat (RECT)
  web.setPos(30, 90);
  web.setSize(140, 60);
  web.addButton("btn_on", "BẬT ĐÈN", RECT, GREEN, batDen);

  web.setPos(190, 90);
  web.setSize(140, 60);
  web.addButton("btn_off", "TẮT ĐÈN", RECT, RED, tatDen);

  // Nut hinh tron (CIRCLE): width = height
  web.setPos(130, 185);
  web.setSize(100, 100);
  web.addButton("btn_toggle", "ĐẢO TRẠNG THÁI", CIRCLE, ORANGE, daoTrangThaiDen);

  web.begin();
}

void loop() {
  web.run();
}

void batDen() {
  digitalWrite(LED_PIN, HIGH);
}

void tatDen() {
  digitalWrite(LED_PIN, LOW);
}

void daoTrangThaiDen() {
  digitalWrite(LED_PIN, !digitalRead(LED_PIN));
}