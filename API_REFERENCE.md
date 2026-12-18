# VN_WebUI — API Reference (AI/LLM Context Guide)

> **Purpose**: This document is a structured, machine-readable API reference for the `VN_WebUI` Arduino library (ESP32 / ESP8266). It enables AI coding assistants and LLMs to generate accurate, bug-free sketches without needing to read HTML/CSS/JS internals.

---

## 1. Overview & Architecture

- **Library Name**: `VN_WebUI`
- **Target Hardware**: ESP32, ESP8266 (native Wi-Fi & WebServer handling; **do NOT** `#include <WiFi.h>` or `<ESP8266WiFi.h>` manually in user sketches).
- **Paradigm**: Coordinate-based `(x, y)` UI builder (similar to TFT/LCD libraries). Zero HTML/CSS/JS required in user code.
- **Memory & Transport**:
  - Frontend HTML/CSS/JS is stored in `PROGMEM` (Flash).
  - Real-time state updates use **Chunked HTTP Streaming JSON** (polled every `250 ms` by the browser).
  - Full **UTF-8 Vietnamese** support.

---

## 2. Constants & Macros

| Group | Constant | Value | Meaning |
| :--- | :--- | :--- | :--- |
| **Orientation** | `PORTRAIT` | `0` | Vertical canvas: `360 × 640 px` (mobile standard) |
| | `LANDSCAPE` | `1` | Horizontal canvas: `800 × 480 px` (tablet/desktop standard) |
| **Button Shape** | `RECT` | `0` | Rounded rectangle / square button |
| | `CIRCLE` | `1` | Circular button |
| **Font Weight** | `NORMAL` | `0` | Normal text weight |
| | `BOLD` | `1` | Bold text weight |
| **Colors** | `RED`, `GREEN`, `BLUE`, `YELLOW`, `ORANGE`, `PURPLE`, `CYAN`, `BLACK`, `WHITE`, `GRAY` | Hex strings | Predefined standard colors (any valid Hex string like `"#eef2f5"` is also accepted) |
| | `NONE` | `"transparent"` | Transparent / disable background, border, or shadow |

---

## 3. Critical Rules & Constraints for Code Generation

1. **Always call `web.begin()`** at the end of `setup()`, *after* Wi-Fi setup and *after* adding all UI elements.
2. **Always call `web.run()`** inside `loop()` (preferably at the top). Avoid long blocking `delay()` calls.
3. **Unique IDs**: Every UI element requires a unique `String id` (e.g., `"btn_led"`, `"disp_temp"`).
4. **Coordinate State (`setPos`)**: `setPos(x, y)` sets a persistent cursor `(x, y)` for all subsequent `add*()` calls until changed. Default is `(20, 20)`. Origin `(0, 0)` is top-left.
5. **Size State (`setSize`)**: `setSize(w, h)` applies **only once** to the very next `add*()` call, then automatically resets to element defaults. **Does NOT apply to `addText()`**.
6. **Alignment Ordering**: `setCenterX(id)`, `setCenterY(id)`, and `setCenter(id)` **must** be called *after* the element with `id` has been created.
7. **Styling Ordering**: `setBorder(id, ...)` and `setShadow(id, ...)` **must** be called *after* the element with `id` has been created.
8. **Callback Signatures**:
   - `addButton`: `void callbackName()`
   - `addSlider`: `void callbackName(int val)`
   - `addSwitch`: `void callbackName(bool state)`
9. **ESP32 ADC Note**: When using Wi-Fi on ESP32, use ADC1 pins (e.g., `GPIO 32–39`, like `34`) for `analogRead()`.

---

## 4. Complete API Reference (18 Functions)

### Group 1: Screen Setup & WebServer Lifecycle

#### 1. `setScreen()`
- **Signature**: `void setScreen(int orientation, String bgColor = WHITE);`
- **Description**: Sets the canvas orientation and background color. The canvas auto-expands vertically if elements exceed the minimum height (`640 px` for `PORTRAIT`, `480 px` for `LANDSCAPE`).
- **Parameters**:
  - `orientation`: `PORTRAIT` (`0`) or `LANDSCAPE` (`1`).
  - `bgColor` *(optional, default `WHITE`)*: Predefined color constant or Hex string.

#### 2. `begin()`
- **Signature**: `void begin();`
- **Description**: Starts the HTTP WebServer on port `80` and initializes client-server data endpoints.
- **Parameters**: None.

---

### Group 2: Positioning, Sizing & Alignment

#### 3. `setPos()`
- **Signature**: `void setPos(int x, int y);`
- **Description**: Sets the `(x, y)` coordinate cursor in pixels for subsequent elements. Persists until updated.
- **Parameters**:
  - `x`: Distance from left edge in `px` (default `20`).
  - `y`: Distance from top edge in `px` (default `20`).

#### 4. `setSize()`
- **Signature**: `void setSize(int width, int height);`
- **Description**: Overrides default dimensions for the **next single** element created (resets to default afterward). Not applicable to `addText()`.
- **Parameters**:
  - `width`: Element width in `px`.
  - `height`: Element height in `px`.

#### 5. `setCenterX()`
- **Signature**: `void setCenterX(String id);`
- **Description**: Centers an existing element horizontally (X-axis) while preserving its `y` coordinate. Dynamically re-centers `addText()` elements if their text length changes in `loop()`.
- **Parameters**:
  - `id`: Existing element identifier.

#### 6. `setCenterY()`
- **Signature**: `void setCenterY(String id);`
- **Description**: Centers an existing element vertically (Y-axis) while preserving its `x` coordinate.
- **Parameters**:
  - `id`: Existing element identifier.

#### 7. `setCenter()`
- **Signature**: `void setCenter(String id);`
- **Description**: Centers an existing element both horizontally and vertically (dead center of the canvas), overriding previously set `(x, y)`.
- **Parameters**:
  - `id`: Existing element identifier.

---

### Group 3: UI Components

#### 8. `addText()`
- **Signature**: `void addText(String id, String content, int fontSize = 18, String color = BLACK, int weight = NORMAL);`
- **Description**: Displays a UTF-8 text label. Can be called again in `loop()` with the same `id` to update content, size, color, or weight. Pass `""` as `content` to hide the text.
- **Parameters**:
  - `id`: Unique identifier.
  - `content`: Text string (`""` to hide).
  - `fontSize` *(optional, default `18`)*: Font size in `px`.
  - `color` *(optional, default `BLACK`)*: Text color.
  - `weight` *(optional, default `NORMAL`)*: `NORMAL` or `BOLD`.

#### 9. `addButton()`
- **Signature**: `void addButton(String id, String label, int shape, String color, void (*callback)());`
- **Description**: Creates an interactive button that triggers `callback` on click/tap. Button label auto-scales to fit.
- **Default Sizes**: `RECT` = `140 × 50 px`, `CIRCLE` = `80 × 80 px`.
- **Parameters**:
  - `id`: Unique identifier.
  - `label`: Text inside the button.
  - `shape`: `RECT` or `CIRCLE`.
  - `color`: Background color.
  - `callback`: Function pointer `void fn()`.

#### 10. `addSlider()`
- **Signature**: `void addSlider(String id, String label, int minVal, int maxVal, String color, void (*callback)(int));`
- **Description**: Creates a range slider (e.g., PWM, servo angle, speed). Sends integer value to `callback` when adjusted.
- **Parameters**:
  - `id`: Unique identifier.
  - `label`: Top-left title.
  - `minVal`: Minimum integer value.
  - `maxVal`: Maximum integer value.
  - `color`: Slider thumb color.
  - `callback`: Function pointer `void fn(int val)`.

#### 11. `addDisplay()`
- **Signature**: `void addDisplay(String id, String label, String unit = "", String bgColor = WHITE);`
- **Description**: Creates a metric card to display sensor readings or status values with an optional unit. Updated via `web.update()`.
- **Parameters**:
  - `id`: Unique identifier.
  - `label`: Card title.
  - `unit` *(optional, default `""`)*: Unit suffix (e.g., `"°C"`, `"%"`, `"V"`).
  - `bgColor` *(optional, default `WHITE`)*: Card background color.

#### 12. `addProgressBar()`
- **Signature**: `void addProgressBar(String id, String label, int minVal, int maxVal, String barColor, String bgColor = "#e0e6ed");`
- **Description**: Creates a visual percentage/level bar scaled between `minVal` and `maxVal`. Updated via `web.update()`.
- **Parameters**:
  - `id`: Unique identifier.
  - `label`: Top-left title.
  - `minVal`: Value corresponding to `0%`.
  - `maxVal`: Value corresponding to `100%`.
  - `barColor`: Active fill color.
  - `bgColor` *(optional, default `"#e0e6ed"`)*: Track background color.

#### 13. `addSwitch()`
- **Signature**: `void addSwitch(String id, String label, String color, void (*callback)(bool));`
- **Description**: Creates a toggle switch (`ON`/`OFF`). Sends `true`/`false` to `callback` on toggle. State can be synced from hardware via `web.update(id, bool)`.
- **Parameters**:
  - `id`: Unique identifier.
  - `label`: Left-side description.
  - `color`: Active (`ON`) background color.
  - `callback`: Function pointer `void fn(bool state)`.

---

### Group 4: Visual Styling & Debug Grid

#### 14. `setBorder()`
- **Signature**: `void setBorder(String id, String borderColor, int thickness = 2);`
- **Description**: Adds or removes a border around an existing element.
- **Parameters**:
  - `id`: Existing element identifier.
  - `borderColor`: Color constant/Hex, or `NONE` to remove border.
  - `thickness` *(optional, default `2`)*: Border width in `px`.

#### 15. `setShadow()`
- **Signature**: `void setShadow(String id, String shadowColor, int blur = 8);`
- **Description**: Adds a box shadow (or text shadow for `addText`) to an existing element.
- **Parameters**:
  - `id`: Existing element identifier.
  - `shadowColor`: Color constant/Hex (e.g., `GRAY`), or `NONE` to remove shadow.
  - `blur` *(optional, default `8`)*: Blur radius in `px`.

#### 16. `showGrid()`
- **Signature**: `void showGrid(int step = 50, String lineColor = "#bdc3c7");`
- **Description**: Overlays a dashed coordinate grid with pixel labels `(0,0, 50, 100...)` on the canvas to assist layout positioning during development.
- **Parameters**:
  - `step` *(optional, default `50`)*: Grid spacing in `px`.
  - `lineColor` *(optional, default `"#bdc3c7"`)*: Grid line and label color.

---

### Group 5: Runtime & Real-Time Updates

#### 17. `run()`
- **Signature**: `void run();`
- **Description**: Handles incoming WebServer requests, triggers callbacks, and serves real-time state updates (polled every `250 ms`). Must be placed in `loop()`.
- **Parameters**: None.

#### 18. `update()`
- **Signature**: Overloaded `void update(String id, T value);`
- **Description**: Pushes new values or states to existing UI elements without reloading the page.
- **Supported Types (`T`)**:
  - `int` / `long`: Updates integer values (`addDisplay`, `addProgressBar`, `addText`, `addSlider`).
  - `float` / `double`: Updates floating-point values, auto-rounded to **1 decimal place** (`addDisplay`, `addText`).
  - `String` / `const char*`: Updates text strings (`addDisplay`, `addText`).
  - `bool`: Updates toggle state `true` (`ON`) / `false` (`OFF`) (`addSwitch`).

---

## 5. Standard Boilerplate & Usage Example

```cpp
#include <VN_WebUI.h>

#define LED_PIN 2
#define ADC_PIN 34

VN_WebUI web;
unsigned long lastRead = 0;

void onSwitchPump(bool state) {
  digitalWrite(LED_PIN, state);
}

void onReset() {
  digitalWrite(LED_PIN, LOW);
  web.update("sw_pump", false);
  web.update("disp_volt", 0.0f);
  web.update("prog_adc", 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // 1. Setup Wi-Fi (SoftAP or STA)
  WiFi.softAP("VN_WebUI_ESP32", "12345678");

  // 2. Configure canvas
  web.setScreen(PORTRAIT, "#eef2f5");

  // 3. Build UI elements
  web.setPos(0, 25);
  web.addText("txt_title", "HỆ THỐNG GIÁM SÁT", 20, BLUE, BOLD);
  web.setCenterX("txt_title");

  web.setPos(30, 75);
  web.setSize(300, 85);
  web.addDisplay("disp_volt", "Điện áp", "V", WHITE);
  web.setBorder("disp_volt", BLUE, 2);
  web.setShadow("disp_volt", GRAY, 8);

  web.setPos(30, 180);
  web.setSize(300, 65);
  web.addProgressBar("prog_adc", "Mức tín hiệu ADC", 0, 4095, GREEN, "#dfe6e9");

  web.setPos(30, 265);
  web.setSize(300, 58);
  web.addSwitch("sw_pump", "Máy bơm", PURPLE, onSwitchPump);

  web.setPos(0, 345);
  web.setSize(200, 50);
  web.addButton("btn_reset", "ĐẶT LẠI", RECT, ORANGE, onReset);
  web.setCenterX("btn_reset");

  // 4. Start WebServer
  web.begin();
}

void loop() {
  // 5. Maintain server & real-time sync
  web.run();

  if (millis() - lastRead >= 300) {
    lastRead = millis();
    int adc = analogRead(ADC_PIN);
    float volt = (adc * 3.3f) / 4095.0f;
    web.update("disp_volt", volt);
    web.update("prog_adc", adc);
  }
}
```