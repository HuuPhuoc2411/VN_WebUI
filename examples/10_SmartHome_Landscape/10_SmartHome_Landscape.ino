#include <VN_WebUI.h>

#define LED1_PIN 2
#define LED2_PIN 4
#define BTN_PIN  18
#define POT_PIN  34

VN_WebUI web;

int soLanBamNut = 0;
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);
  digitalWrite(LED1_PIN, LOW);
  analogWrite(LED2_PIN, 0);

  WiFi.softAP("VN_WebUI", "12345678");
  Serial.println(WiFi.softAPIP());

  // Khung ngang 800x480 cho may tinh / tablet
  web.setScreen(LANDSCAPE, "#eef2f5");
  // web.showGrid(50, GRAY); // Bo ghi chu neu muon bat luoi toa do

  // --- COT TRAI: DIEU KHIEN THIET BI ---
  web.setPos(25, 20);
  web.addText("txt_left", "ĐIỀU KHIỂN THIẾT BỊ", 22, BLUE, BOLD);
  web.setShadow("txt_left", GRAY, 4);

  web.setPos(25, 65);
  web.addText("txt_hw", "Nút nhấn vật lý: 0 lần", 15, BLACK, NORMAL);
  web.setBorder("txt_hw", BLUE, 1);

  web.setPos(25, 115);
  web.setSize(165, 55);
  web.addButton("btn_on", "BẬT ĐÈN 1", RECT, GREEN, batDen1);

  web.setPos(210, 115);
  web.setSize(165, 55);
  web.addButton("btn_off", "TẮT ĐÈN 1", RECT, RED, tatDen1);

  web.setPos(25, 190);
  web.setSize(350, 58);
  web.addSwitch("sw_led1", "Công tắc đồng bộ Đèn 1", PURPLE, gatDen1);
  web.setBorder("sw_led1", PURPLE, 1);

  web.setPos(25, 268);
  web.setSize(350, 70);
  web.addSlider("sld_led2", "Độ sáng Đèn 2 (PWM)", 0, 255, BLUE, chinhDen2);
  web.setBorder("sld_led2", BLUE, 1);

  web.setPos(25, 358);
  web.setSize(95, 95);
  web.addButton("btn_stop", "TẮT HẾT", CIRCLE, ORANGE, tatTatCa);
  web.setShadow("btn_stop", GRAY, 8);

  // --- COT PHAI: GIAM SAT CAM BIEN ---
  web.setPos(410, 20);
  web.addText("txt_right", "GIÁM SÁT CẢM BIẾN", 22, CYAN, BOLD);

  web.setPos(410, 65);
  web.setSize(365, 75);
  web.addProgressBar("prog_adc", "Giá trị biến trở (ADC)", 0, 4095, GREEN, "#dfe6e9");
  web.setBorder("prog_adc", BLACK, 1);

  web.setPos(410, 165);
  web.setSize(172, 95);
  web.addDisplay("disp_volt", "Điện áp", "V", WHITE);
  web.setBorder("disp_volt", BLUE, 2);
  web.setShadow("disp_volt", GRAY, 6);

  web.setPos(603, 165);
  web.setSize(172, 95);
  web.addDisplay("disp_pct", "Tỷ lệ", "%", WHITE);
  web.setBorder("disp_pct", GREEN, 2);
  web.setShadow("disp_pct", GRAY, 6);

  web.setPos(410, 285);
  web.setSize(365, 95);
  web.addDisplay("disp_state", "Trạng thái hệ thống", "", WHITE);
  web.setBorder("disp_state", ORANGE, 2);
  web.update("disp_state", "BÌNH THƯỜNG");

  web.begin();
}

void loop() {
  web.run();

  // Doc nut nhan vat ly
  if (digitalRead(BTN_PIN) == LOW) {
    delay(40);
    if (digitalRead(BTN_PIN) == LOW) {
      soLanBamNut++;
      web.addText("txt_hw", "Nút nhấn vật lý: " + String(soLanBamNut) + " lần", 15, RED, BOLD);
      while (digitalRead(BTN_PIN) == LOW) web.run();
    }
  }

  // Doc bien tro moi 200ms
  if (millis() - lastRead >= 200) {
    lastRead = millis();
    int adc = analogRead(POT_PIN);
    float volt = (adc * 3.3) / 4095.0;
    int pct = map(adc, 0, 4095, 0, 100);

    web.update("prog_adc", adc);
    web.update("disp_volt", volt);
    web.update("disp_pct", pct);
  }
}

void batDen1() {
  digitalWrite(LED1_PIN, HIGH);
  web.update("sw_led1", true);
  web.update("disp_state", "ĐÈN 1 ĐANG BẬT");
}

void tatDen1() {
  digitalWrite(LED1_PIN, LOW);
  web.update("sw_led1", false);
  web.update("disp_state", "ĐÈN 1 ĐANG TẮT");
}

void gatDen1(bool state) {
  digitalWrite(LED1_PIN, state);
  web.update("disp_state", state ? "ĐÈN 1 ĐANG BẬT" : "ĐÈN 1 ĐANG TẮT");
}

void chinhDen2(int val) {
  analogWrite(LED2_PIN, val);
}

void tatTatCa() {
  digitalWrite(LED1_PIN, LOW);
  web.update("sw_led1", false);
  analogWrite(LED2_PIN, 0);
  web.update("sld_led2", 0);
  web.update("disp_state", "ĐÃ TẮT TOÀN BỘ");
}