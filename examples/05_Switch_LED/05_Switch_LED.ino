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
  web.addText("txt_title", "CÔNG TẮC GẠT ON/OFF", 20, PURPLE, BOLD);

  // Tao cong tac gat 2 trang thai
  web.setPos(30, 90);
  web.setSize(300, 60);
  web.addSwitch("sw_led", "Đèn phòng khách", GREEN, xuLyCongTac);
  web.setBorder("sw_led", GREEN, 2);

  // Nut phu de minh hoa dong bo lai trang thai cong tac ve OFF
  web.setPos(30, 180);
  web.setSize(150, 50);
  web.addButton("btn_off", "TẮT KHẨN CẤP", RECT, RED, tatKhanCap);

  web.begin();
}

void loop() {
  web.run();
}

void xuLyCongTac(bool state) {
  digitalWrite(LED_PIN, state);
}

void tatKhanCap() {
  digitalWrite(LED_PIN, LOW);
  web.update("sw_led", false); // Gat cong tac tren Web ve OFF
}