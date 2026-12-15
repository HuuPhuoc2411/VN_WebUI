[![Arduino Library](https://www.ardu-badge.com/badge/VN_WebUI.svg)](https://www.ardu-badge.com/VN_WebUI)

# VN_WebUI

**VN_WebUI** là thư viện Arduino dành cho **ESP32** và **ESP8266**, giúp lập trình viên thiết kế giao diện điều khiển và giám sát trên trình duyệt Web bằng tư duy tọa độ trực quan `(x, y)` (tương tự lập trình màn hình TFT/LCD) mà không cần viết mã HTML, CSS hay JavaScript. Thư viện hỗ trợ đầy đủ tiếng Việt có dấu (UTF-8), tối ưu bộ nhớ RAM/Flash và hoạt động mượt mà trên cả điện thoại (`PORTRAIT`) lẫn máy tính (`LANDSCAPE`).

### Các hàm hỗ trợ

* **Khởi tạo & Vận hành:**
  * `setScreen(orientation, bgColor)` — Chọn khung dọc (`PORTRAIT` 360×640) hoặc ngang (`LANDSCAPE` 800×480) và màu nền.
  * `begin()` — Khởi động WebServer trên cổng 80.
  * `run()` — Duy trì kết nối và đồng bộ dữ liệu thời gian thực trong `loop()`.
* **Định vị & Trang trí:**
  * `setPos(x, y)` — Đặt tọa độ `(x, y)` cho phần tử tiếp theo.
  * `setSize(width, height)` — Tùy chỉnh kích thước rộng × cao cho phần tử kế tiếp.
  * `setBorder(id, borderColor, thickness)` — Thêm hoặc xóa (`NONE`) đường viền.
  * `setShadow(id, shadowColor, blur)` — Tạo hiệu ứng đổ bóng cho khối hoặc chữ.
  * `showGrid(step, lineColor)` — Bật lưới tọa độ pixel hỗ trợ căn chỉnh giao diện.
* **Thành phần giao diện & Cập nhật dữ liệu:**
  * `addText(id, content, fontSize, color, weight)` — Hiển thị hoặc thay đổi nội dung chữ.
  * `addButton(id, label, shape, color, callback)` — Tạo nút bấm hình chữ nhật (`RECT`) hoặc hình tròn (`CIRCLE`).
  * `addSwitch(id, label, color, callback)` — Tạo công tắc gạt 2 trạng thái ON/OFF.
  * `addSlider(id, label, minVal, maxVal, color, callback)` — Tạo thanh trượt điều chỉnh giá trị liên tục.
  * `addDisplay(id, label, unit, bgColor)` — Tạo thẻ hiển thị số liệu cảm biến kèm đơn vị.
  * `addProgressBar(id, label, minVal, maxVal, barColor, bgColor)` — Tạo thanh tiến trình trực quan.
  * `update(id, value)` — Cập nhật giá trị (`int`, `long`, `float`, `double`, `String`, `bool`) lên Web theo thời gian thực.

---

# VN_WebUI (English)

**VN_WebUI** is a lightweight Arduino library for **ESP32** and **ESP8266** that lets developers build Web-based control and monitoring interfaces using an intuitive `(x, y)` coordinate system (similar to TFT/LCD programming) without writing a single line of HTML, CSS, or JavaScript. It natively supports UTF-8 text, features a low memory footprint, and automatically scales for both mobile (`PORTRAIT`) and desktop (`LANDSCAPE`) screens.

### Supported API Functions

* **Initialization & Execution:**
  * `setScreen(orientation, bgColor)` — Set screen orientation (`PORTRAIT` 360×640 or `LANDSCAPE` 800×480) and background color.
  * `begin()` — Start the built-in WebServer on port 80.
  * `run()` — Handle client requests and synchronize real-time data inside `loop()`.
* **Positioning & Styling:**
  * `setPos(x, y)` — Set the `(x, y)` coordinates for subsequent elements.
  * `setSize(width, height)` — Set custom width and height for the next element.
  * `setBorder(id, borderColor, thickness)` — Add or remove (`NONE`) an element's border.
  * `setShadow(id, shadowColor, blur)` — Apply box-shadow or text-shadow effects.
  * `showGrid(step, lineColor)` — Display a pixel coordinate grid to assist with UI layout.
* **UI Components & Real-time Updates:**
  * `addText(id, content, fontSize, color, weight)` — Render or dynamically update text labels.
  * `addButton(id, label, shape, color, callback)` — Create a rectangular (`RECT`) or circular (`CIRCLE`) push button.
  * `addSwitch(id, label, color, callback)` — Create a two-state ON/OFF toggle switch.
  * `addSlider(id, label, minVal, maxVal, color, callback)` — Create a continuous range slider.
  * `addDisplay(id, label, unit, bgColor)` — Create a sensor value card with a unit label.
  * `addProgressBar(id, label, minVal, maxVal, barColor, bgColor)` — Create a visual progress bar.
  * `update(id, value)` — Push real-time values (`int`, `long`, `float`, `double`, `String`, `bool`) from the MCU to the Web UI.
