#include <VN_WebUI.h>

#define BTN_PIN 18

VN_WebUI web;
int trangThai = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP); // Bam nut = LOW

  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  web.setScreen(PORTRAIT, "#eef2f5");

  web.setPos(30, 30);
  web.addText("txt_title", "ĐỌC NÚT NHẤN VẬT LÝ", 20, BLUE, BOLD);

  web.setPos(30, 90);
  web.addText("txt_status", "Hãy bấm nút trên mạch ESP32!", 16, BLACK, NORMAL);

  web.begin();
}

void loop() {
  web.run();

  // Phat hien nhan nut va chong doi don gian
  if (digitalRead(BTN_PIN) == LOW) {
    delay(40);
    if (digitalRead(BTN_PIN) == LOW) {
      trangThai = (trangThai + 1) % 4;

      if (trangThai == 1) {
        web.addText("txt_status", "Chế độ 1: Hệ thống AN TOÀN", 16, GREEN, BOLD);
      } else if (trangThai == 2) {
        web.addText("txt_status", "Chế độ 2: CẢNH BÁO ĐỎ!", 16, RED, BOLD);
      } else if (trangThai == 3) {
        web.addText("txt_status", "", 16, BLACK, NORMAL); // Truyen "" de an dong chu
      } else {
        web.addText("txt_status", "Đã hiện lại dòng chữ!", 16, BLUE, NORMAL);
      }

      while (digitalRead(BTN_PIN) == LOW) {
        web.run(); // Giu WebServer van chay trong luc cho nha nut
      }
    }
  }
}