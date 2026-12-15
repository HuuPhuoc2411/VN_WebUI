#ifndef VN_WEBUI_H
#define VN_WEBUI_H

#include <Arduino.h>

#if defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <ESP8266WebServer.h>
  typedef ESP8266WebServer WebServerClass;
#elif defined(ESP32)
  #include <WiFi.h>
  #include <WebServer.h>
  typedef WebServer WebServerClass;
#else
  #error "Thu vien VN_WebUI chi ho tro dong chip ESP32 va ESP8266!"
#endif

// =========================================================================
// I. QUY UOC CAC HANG SO TIENG ANH DUNG CHUNG TRONG THU VIEN
// =========================================================================

// Huong khung trang (orientation)
#define PORTRAIT  0   // Khung doc 360x640px cho dien thoai
#define LANDSCAPE 1   // Khung ngang 800x480px cho may tinh / tablet

// Hinh dang nut nhan (shape)
#define RECT      0   // Hinh chu nhat bo goc hoac hinh vuong
#define CIRCLE    1   // Hinh tron

// Kieu chu (weight)
#define NORMAL    0   // Chu net thuong
#define BOLD      1   // Chu in dam

// Bang mau sac chuan (hoac truyen truc tiep chuoi ma Hex "#RRGGBB")
#define RED       "#e74c3c"
#define GREEN     "#2ecc71"
#define BLUE      "#3498db"
#define YELLOW    "#f1c40f"
#define ORANGE    "#e67e22"
#define PURPLE    "#9b59b6"
#define CYAN      "#1abc9c"
#define BLACK     "#2c3e50"
#define WHITE     "#ffffff"
#define GRAY      "#95a5a6"
#define NONE      "transparent"

// =========================================================================
// II. CAU TRUC DU LIEU & CON TRO HAM SU KIEN (CALLBACK)
// =========================================================================

typedef void (*ButtonCallback)();
typedef void (*SliderCallback)(int);
typedef void (*SwitchCallback)(bool);

// Phan loai thanh phan giao dien
enum UIElementType : uint8_t {
  UI_TEXT     = 0,
  UI_BUTTON   = 1,
  UI_SLIDER   = 2,
  UI_DISPLAY  = 3,
  UI_PROGRESS = 4,
  UI_SWITCH   = 5
};

// Cau truc du lieu toi uu bo nho cho tung phan tu tren trang Web
struct UIElement {
  UIElementType type;
  uint8_t fontSize;
  uint8_t weight;
  uint8_t shape;
  uint8_t borderThickness;
  uint8_t shadowBlur;
  bool boolValue;
  uint8_t align; // 0: mac dinh, 1: can giua X, 2: can giua Y, 3: can giua XY

  int16_t x;
  int16_t y;
  int16_t width;
  int16_t height;
  int16_t minVal;
  int16_t maxVal;

  // Mau ma hoa 32-bit (0xFF000000 = transparent, 0x00RRGGBB = ma Hex)
  uint32_t color;
  uint32_t bgColor;
  uint32_t borderColor;
  uint32_t shadowColor;

  float numValue;

  String id;
  String label;
  String unit;
  String strValue;

  // Dung chung 1 vung nho 4 byte cho ca 3 loai ham Callback
  union {
    ButtonCallback btnCb;
    SliderCallback sldCb;
    SwitchCallback swCb;
  };
};

// =========================================================================
// III. LOP CHINH VN_WebUI (18 HAM API)
// =========================================================================

class VN_WebUI {
public:
  VN_WebUI();
  ~VN_WebUI();

  // Nhom 1: Khoi tao khung giao dien va kich hoat WebServer
  void setScreen(int orientation, String bgColor = WHITE);
  void begin();

  // Nhom 2: Dinh vi toa do, kich thuoc va can giua phan tu
  void setPos(int x, int y);
  void setSize(int width, int height);
  void setCenterX(String id);
  void setCenterY(String id);
  void setCenter(String id);

  // Nhom 3: Tao cac thanh phan giao dien tren Web
  void addText(String id, String content, int fontSize = 18, String color = BLACK, int weight = NORMAL);
  void addButton(String id, String label, int shape, String color, ButtonCallback callback);
  void addSlider(String id, String label, int minVal, int maxVal, String color, SliderCallback callback);
  void addDisplay(String id, String label, String unit = "", String bgColor = WHITE);
  void addProgressBar(String id, String label, int minVal, int maxVal, String barColor, String bgColor = "#e0e6ed");
  void addSwitch(String id, String label, String color, SwitchCallback callback);

  // Nhom 4: Can thiep vien, do bong va luoi toa do
  void setBorder(String id, String borderColor, int thickness = 2);
  void setShadow(String id, String shadowColor, int blur = 8);
  void showGrid(int step = 50, String lineColor = "#bdc3c7");

  // Nhom 5: Van hanh va cap nhat du lieu thoi gian thuc
  void run();
  void update(String id, int value);
  void update(String id, long value);
  void update(String id, float value);
  void update(String id, double value);
  void update(String id, const char* value);
  void update(String id, String value);
  void update(String id, bool value);

private:
  WebServerClass _server;
  UIElement** _elements;
  uint8_t _count;
  uint8_t _capacity;

  // Cau hinh khung trang
  uint8_t _orientation;
  uint32_t _screenBgColor;

  // Luoi toa do
  bool _gridEnabled;
  uint16_t _gridStep;
  uint32_t _gridColor;

  // Bien tam toa do & kich thuoc cho phan tu ke tiep
  int16_t _curX;
  int16_t _curY;
  int16_t _curW;
  int16_t _curH;
  bool _hasCustomSize;

  // Cac ham quan ly bo nho & mau sac noi bo
  int findElementIndex(const String& id);
  int allocateElement(const String& id);
  uint32_t encodeColor(const String& c);
  void colorToStr(char* out, size_t len, uint32_t col);
  void appendEscapedJson(String& dst, const String& src);

  // Cac ham xu ly HTTP Request
  void handleRoot();
  void handleState();
  void handleAction();
};

#endif