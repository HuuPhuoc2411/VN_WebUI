#include "VN_WebUI.h"

// =========================================================================
// GIAO DIEN HTML / CSS / JS DAY DU TRONG BO NHO FLASH (PROGMEM)
// =========================================================================
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8">
  <meta http-equiv="Content-Type" content="text/html; charset=UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>VN_WebUI</title>
  <style>
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      font-family: system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial, "Noto Sans", sans-serif;
      user-select: none;
      -webkit-tap-highlight-color: transparent;
    }

    html, body {
      min-height: 100%;
      background: #1a252f;
    }

    body {
      background: radial-gradient(circle at top, #2c3e50, #1a252f);
      display: flex;
      flex-direction: column;
      align-items: center;
      min-height: 100vh;
      padding: 16px;
      overflow-y: auto;
      overflow-x: hidden;
      -webkit-overflow-scrolling: touch;
    }

    #stage {
      position: relative;
      margin: auto 0;
      flex-shrink: 0;
    }

    #canvas {
      position: relative;
      border-radius: 18px;
      box-shadow: 0 16px 40px rgba(0, 0, 0, 0.5);
      overflow: hidden;
      transform-origin: top left;
      transition: background-color 0.25s ease;
    }

    #grid-layer {
      position: absolute;
      top: 0;
      left: 0;
      width: 100%;
      height: 100%;
      pointer-events: none;
      z-index: 1;
    }

    #ui-layer {
      position: relative;
      width: 100%;
      height: 100%;
      z-index: 2;
    }

    .el {
      position: absolute;
      transition: background-color 0.2s ease, border-color 0.2s ease;
    }

    /* 1. Doan chu (addText) */
    .ui-text {
      display: inline-flex;
      align-items: center;
      padding: 4px 8px;
      border-radius: 8px;
      line-height: 1.35;
      word-break: break-word;
    }

    /* 2. Nut nhan (addButton) */
    .ui-btn {
      display: flex;
      justify-content: center;
      align-items: center;
      text-align: center;
      color: #ffffff;
      font-weight: 700;
      letter-spacing: 0.2px;
      cursor: pointer;
      border: none;
      outline: none;
      overflow: hidden;
      transition: transform 0.08s ease, filter 0.15s ease;
    }

    .ui-btn:active {
      transform: scale(0.93);
      filter: brightness(0.9);
    }

    .btn-lbl {
      display: inline-block;
      line-height: 1.24;
      text-align: center;
      word-break: break-word;
    }

    /* 3. Khung hien thi so lieu (addDisplay) */
    .ui-disp {
      display: flex;
      flex-direction: column;
      justify-content: center;
      padding: 10px 14px;
      border-radius: 14px;
    }

    .ui-disp-lbl {
      font-size: 13px;
      font-weight: 600;
      color: #636e72;
      line-height: 1.3;
      margin-bottom: 4px;
    }

    .ui-disp-val-wrap {
      display: flex;
      align-items: baseline;
      gap: 5px;
    }

    .ui-disp-val {
      font-size: 24px;
      font-weight: 700;
      color: #2c3e50;
      line-height: 1.2;
    }

    .ui-disp-unit {
      font-size: 14px;
      font-weight: 600;
      color: #636e72;
    }

    /* 4. Thanh truot (addSlider) */
    .ui-sld {
      display: flex;
      flex-direction: column;
      justify-content: center;
      padding: 8px 14px;
      border-radius: 14px;
      background: rgba(255, 255, 255, 0.88);
    }

    .ui-sld-head {
      display: flex;
      justify-content: space-between;
      font-size: 13px;
      font-weight: 600;
      color: #2c3e50;
      line-height: 1.3;
      margin-bottom: 7px;
    }

    .ui-sld input[type=range] {
      -webkit-appearance: none;
      appearance: none;
      width: 100%;
      height: 8px;
      border-radius: 5px;
      background: #dfe6e9;
      outline: none;
      cursor: pointer;
    }

    .ui-sld input[type=range]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 20px;
      height: 20px;
      border-radius: 50%;
      background: var(--accent, #3498db);
      cursor: pointer;
      box-shadow: 0 2px 6px rgba(0, 0, 0, 0.3);
      border: 2px solid #ffffff;
    }

    .ui-sld input[type=range]::-moz-range-thumb {
      width: 20px;
      height: 20px;
      border-radius: 50%;
      background: var(--accent, #3498db);
      cursor: pointer;
      box-shadow: 0 2px 6px rgba(0, 0, 0, 0.3);
      border: 2px solid #ffffff;
    }

    /* 5. Thanh tien trinh (addProgressBar) */
    .ui-prog {
      display: flex;
      flex-direction: column;
      justify-content: center;
      padding: 8px 14px;
      border-radius: 14px;
      background: rgba(255, 255, 255, 0.88);
    }

    .ui-prog-head {
      display: flex;
      justify-content: space-between;
      font-size: 13px;
      font-weight: 600;
      color: #2c3e50;
      line-height: 1.3;
      margin-bottom: 7px;
    }

    .ui-prog-track {
      width: 100%;
      height: 14px;
      border-radius: 7px;
      overflow: hidden;
      position: relative;
    }

    .ui-prog-fill {
      height: 100%;
      width: 0%;
      border-radius: 7px;
      transition: width 0.22s ease;
    }

    /* 6. Cong tac gat ON/OFF (addSwitch) */
    .ui-sw {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding: 8px 14px;
      border-radius: 14px;
      background: rgba(255, 255, 255, 0.88);
    }

    .ui-sw-lbl {
      font-size: 14px;
      font-weight: 600;
      color: #2c3e50;
      line-height: 1.3;
      padding-right: 10px;
    }

    .switch-box {
      position: relative;
      display: inline-block;
      width: 52px;
      height: 28px;
      flex-shrink: 0;
    }

    .switch-box input {
      opacity: 0;
      width: 0;
      height: 0;
    }

    .slider-round {
      position: absolute;
      cursor: pointer;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      background-color: #bdc3c7;
      transition: 0.25s;
      border-radius: 28px;
    }

    .slider-round:before {
      position: absolute;
      content: "";
      height: 22px;
      width: 22px;
      left: 3px;
      bottom: 3px;
      background-color: #ffffff;
      transition: 0.25s;
      border-radius: 50%;
      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.25);
    }

    input:checked + .slider-round {
      background-color: var(--sw-color, #2ecc71);
    }

    input:checked + .slider-round:before {
      transform: translateX(24px);
    }
  </style>
</head>
<body>
  <div id="stage">
    <div id="canvas">
      <svg id="grid-layer"></svg>
      <div id="ui-layer"></div>
    </div>
  </div>

  <script>
    let built = false;
    let canvasW = 360;
    let canvasH = 640;
    let activeSliderId = null;

    function fitCanvas() {
      const stage = document.getElementById('stage');
      const canvas = document.getElementById('canvas');
      const availW = window.innerWidth - 32;
      const scale = Math.min(1, availW / canvasW);

      stage.style.width = Math.round(canvasW * scale) + 'px';
      stage.style.height = Math.round(canvasH * scale) + 'px';
      canvas.style.transform = `scale(${scale})`;
    }
    window.addEventListener('resize', fitCanvas);

    function sendAction(id, val) {
      fetch('/action?id=' + encodeURIComponent(id) + '&val=' + encodeURIComponent(val)).catch(() => {});
    }

    function drawGrid(w, h, step, color) {
      const svg = document.getElementById('grid-layer');
      svg.setAttribute('viewBox', `0 0 ${w} ${h}`);
      let html = `<text x="4" y="12" fill="${color}" font-size="10" font-family="monospace">0,0</text>`;
      for (let x = step; x < w; x += step) {
        html += `<line x1="${x}" y1="0" x2="${x}" y2="${h}" stroke="${color}" stroke-width="1" stroke-dasharray="3,3"/>`;
        html += `<text x="${x + 2}" y="12" fill="${color}" font-size="10" font-family="monospace">${x}</text>`;
      }
      for (let y = step; y < h; y += step) {
        html += `<line x1="0" y1="${y}" x2="${w}" y2="${y}" stroke="${color}" stroke-width="1" stroke-dasharray="3,3"/>`;
        html += `<text x="3" y="${y - 3}" fill="${color}" font-size="10" font-family="monospace">${y}</text>`;
      }
      svg.innerHTML = html;
    }

    function applyDecor(dom, el, isText) {
      if (el.bT > 0 && el.bC !== 'transparent') {
        dom.style.border = `${el.bT}px solid ${el.bC}`;
      } else {
        dom.style.border = 'none';
      }

      if (el.sB > 0 && el.sC !== 'transparent') {
        if (isText) {
          dom.style.textShadow = `0px 2px ${el.sB}px ${el.sC}`;
        } else {
          dom.style.boxShadow = `0px 4px ${el.sB}px ${el.sC}`;
        }
      }
    }

    function alignElement(dom, w, h) {
      const al = parseInt(dom.dataset.al || '0', 10);
      if (al === 1 || al === 3) {
        dom.style.left = Math.round((w - dom.offsetWidth) / 2) + 'px';
      }
      if (al === 2 || al === 3) {
        dom.style.top = Math.round((h - dom.offsetHeight) / 2) + 'px';
      }
    }

    function fitButtonText(dom, el) {
      const span = dom.querySelector('.btn-lbl');
      if (!span || !el.l) return;

      const bThick = (el.bT > 0 && el.bC !== 'transparent') ? el.bT : 0;
      const pad = Math.max(4, Math.round(Math.min(el.w, el.h) * 0.1));
      dom.style.padding = pad + 'px';

      let availW = Math.max(12, el.w - pad * 2 - bThick * 2);
      let availH = Math.max(12, el.h - pad * 2 - bThick * 2);

      if (el.sh === 1) {
        availW = Math.max(12, availW * 0.76);
        availH = Math.max(12, availH * 0.76);
      }

      const hasSpace = el.l.trim().indexOf(' ') !== -1;
      span.style.whiteSpace = hasSpace ? 'normal' : 'nowrap';
      span.style.maxWidth = availW + 'px';

      let low = 8;
      let high = Math.max(10, Math.min(Math.round(availH * 0.58), 54));
      let best = low;

      while (low <= high) {
        const mid = Math.floor((low + high) / 2);
        span.style.fontSize = mid + 'px';
        if (span.scrollWidth <= availW + 1 && span.scrollHeight <= availH + 1) {
          best = mid;
          low = mid + 1;
        } else {
          high = mid - 1;
        }
      }
      span.style.fontSize = best + 'px';
    }

    function calcPct(num, min, max) {
      if (max <= min) return 0;
      return Math.max(0, Math.min(100, ((num - min) / (max - min)) * 100));
    }

    function buildUI(data) {
      canvasW = data.w;
      const canvas = document.getElementById('canvas');
      canvas.style.width = canvasW + 'px';
      canvas.style.backgroundColor = data.bg;

      const layer = document.getElementById('ui-layer');
      layer.innerHTML = '';

      data.it.forEach(el => {
        const dom = document.createElement('div');
        dom.id = 'el_' + el.id;
        dom.className = 'el';
        dom.dataset.al = el.al || 0;
        dom.style.left = el.x + 'px';
        dom.style.top = el.y + 'px';

        if (el.t === 0) { // TEXT
          dom.classList.add('ui-text');
          dom.style.fontSize = el.fs + 'px';
          dom.style.color = el.c;
          dom.style.fontWeight = el.wt === 1 ? '700' : '400';
          dom.innerText = el.l;
          dom.style.display = el.l === '' ? 'none' : 'inline-flex';
          applyDecor(dom, el, true);
          layer.appendChild(dom);
        }
        else if (el.t === 1) { // BUTTON
          dom.classList.add('ui-btn');
          dom.style.width = el.w + 'px';
          dom.style.height = el.h + 'px';
          dom.style.backgroundColor = el.c;
          dom.style.borderRadius = el.sh === 1 ? '50%' : '12px';

          const span = document.createElement('span');
          span.className = 'btn-lbl';
          span.innerText = el.l;
          dom.appendChild(span);

          dom.onclick = () => sendAction(el.id, 1);
          applyDecor(dom, el, false);
          layer.appendChild(dom);
          fitButtonText(dom, el);
        }
        else if (el.t === 2) { // SLIDER
          dom.classList.add('ui-sld');
          dom.style.width = el.w + 'px';
          dom.style.height = el.h + 'px';
          dom.style.setProperty('--accent', el.c);
          const initVal = Math.round(el.n);
          dom.innerHTML = `
            <div class="ui-sld-head">
              <span>${el.l}</span>
              <span id="val_${el.id}">${initVal}</span>
            </div>
            <input type="range" id="inp_${el.id}" min="${el.mn}" max="${el.mx}" value="${initVal}">
          `;
          const inp = dom.querySelector('input');
          inp.onmousedown = inp.ontouchstart = () => { activeSliderId = el.id; };
          inp.onmouseup = inp.ontouchend = () => { activeSliderId = null; };
          inp.oninput = (e) => {
            document.getElementById('val_' + el.id).innerText = e.target.value;
          };
          inp.onchange = (e) => {
            activeSliderId = null;
            sendAction(el.id, e.target.value);
          };
          applyDecor(dom, el, false);
          layer.appendChild(dom);
        }
        else if (el.t === 3) { // DISPLAY
          dom.classList.add('ui-disp');
          dom.style.width = el.w + 'px';
          dom.style.height = el.h + 'px';
          dom.style.backgroundColor = el.bg;
          dom.innerHTML = `
            <div class="ui-disp-lbl">${el.l}</div>
            <div class="ui-disp-val-wrap">
              <span class="ui-disp-val" id="val_${el.id}">${el.s}</span>
              <span class="ui-disp-unit">${el.u}</span>
            </div>
          `;
          applyDecor(dom, el, false);
          layer.appendChild(dom);
        }
        else if (el.t === 4) { // PROGRESS BAR
          dom.classList.add('ui-prog');
          dom.style.width = el.w + 'px';
          dom.style.height = el.h + 'px';
          const pct = calcPct(el.n, el.mn, el.mx);
          dom.innerHTML = `
            <div class="ui-prog-head">
              <span>${el.l}</span>
              <span id="val_${el.id}">${el.s}</span>
            </div>
            <div class="ui-prog-track" style="background-color:${el.bg}">
              <div class="ui-prog-fill" id="fill_${el.id}" style="width:${pct}%; background-color:${el.c}"></div>
            </div>
          `;
          applyDecor(dom, el, false);
          layer.appendChild(dom);
        }
        else if (el.t === 5) { // SWITCH
          dom.classList.add('ui-sw');
          dom.style.width = el.w + 'px';
          dom.style.height = el.h + 'px';
          dom.style.setProperty('--sw-color', el.c);
          dom.innerHTML = `
            <span class="ui-sw-lbl">${el.l}</span>
            <label class="switch-box">
              <input type="checkbox" id="chk_${el.id}" ${el.b ? 'checked' : ''}>
              <span class="slider-round"></span>
            </label>
          `;
          const chk = dom.querySelector('input');
          chk.onchange = (e) => sendAction(el.id, e.target.checked ? 1 : 0);
          applyDecor(dom, el, false);
          layer.appendChild(dom);
        }
      });

      // Buoc 1: Can giua ngang (setCenterX / setCenter) va tinh chieu cao toi thieu cua trang
      let neededH = data.h;
      Array.from(layer.children).forEach(child => {
        const al = parseInt(child.dataset.al || '0', 10);
        if (al === 1 || al === 3) {
          child.style.left = Math.round((canvasW - child.offsetWidth) / 2) + 'px';
        }
        if (al !== 2 && al !== 3) {
          const bottom = child.offsetTop + child.offsetHeight + 24;
          if (bottom > neededH) neededH = bottom;
        }
      });
      canvasH = neededH;
      canvas.style.height = canvasH + 'px';

      // Buoc 2: Can giua doc (setCenterY / setCenter) sau khi da chot chieu cao canvasH
      Array.from(layer.children).forEach(child => {
        const al = parseInt(child.dataset.al || '0', 10);
        if (al === 2 || al === 3) {
          child.style.top = Math.round((canvasH - child.offsetHeight) / 2) + 'px';
        }
      });

      if (data.g) {
        drawGrid(canvasW, canvasH, data.gs, data.gc);
      }

      fitCanvas();
      built = true;
    }

    function updateUI(data) {
      data.it.forEach(el => {
        const dom = document.getElementById('el_' + el.id);
        if (!dom) return;

        if (el.t === 0) { // TEXT DYNAMIC
          dom.innerText = el.l;
          dom.style.fontSize = el.fs + 'px';
          dom.style.color = el.c;
          dom.style.fontWeight = el.wt === 1 ? '700' : '400';
          dom.style.display = el.l === '' ? 'none' : 'inline-flex';
          alignElement(dom, canvasW, canvasH);
        }
        else if (el.t === 2 && activeSliderId !== el.id) { // SLIDER
          const inp = document.getElementById('inp_' + el.id);
          const val = document.getElementById('val_' + el.id);
          if (inp && val) {
            const v = Math.round(el.n);
            inp.value = v;
            val.innerText = v;
          }
        }
        else if (el.t === 3) { // DISPLAY
          const val = document.getElementById('val_' + el.id);
          if (val) val.innerText = el.s;
        }
        else if (el.t === 4) { // PROGRESS BAR
          const val = document.getElementById('val_' + el.id);
          const fill = document.getElementById('fill_' + el.id);
          if (val && fill) {
            val.innerText = el.s;
            fill.style.width = calcPct(el.n, el.mn, el.mx) + '%';
          }
        }
        else if (el.t === 5) { // SWITCH
          const chk = document.getElementById('chk_' + el.id);
          if (chk) chk.checked = el.b;
        }
      });
    }

    function pollState() {
      fetch('/state')
        .then(r => r.json())
        .then(data => {
          if (!built) buildUI(data);
          else updateUI(data);
        })
        .catch(() => {});
    }

    pollState();
    setInterval(pollState, 250);
  </script>
</body>
</html>
)rawliteral";

// =========================================================================
// HAM KHOI TAO, HUY & CAP PHAT DONG PHAN TU
// =========================================================================

VN_WebUI::VN_WebUI() : _server(80) {
  _elements = nullptr;
  _count = 0;
  _capacity = 0;

  _orientation = PORTRAIT;
  _screenBgColor = 0x00FFFFFFUL;
  _gridEnabled = false;
  _gridStep = 50;
  _gridColor = 0x00BDC3C7UL;

  _curX = 20;
  _curY = 20;
  _curW = 140;
  _curH = 50;
  _hasCustomSize = false;
}

VN_WebUI::~VN_WebUI() {
  if (_elements != nullptr) {
    for (uint8_t i = 0; i < _count; i++) {
      delete _elements[i];
    }
    delete[] _elements;
  }
}

uint32_t VN_WebUI::encodeColor(const String& c) {
  String s = c;
  s.trim();
  if (s.length() == 0 || s.equalsIgnoreCase("transparent") || s.equalsIgnoreCase("none")) {
    return 0xFF000000UL;
  }
  if (s[0] == '#') {
    if (s.length() == 7) {
      return (uint32_t)strtoul(s.c_str() + 1, nullptr, 16) & 0x00FFFFFFUL;
    }
    if (s.length() == 4) {
      uint32_t r = strtoul(String(s[1]).c_str(), nullptr, 16) * 17;
      uint32_t g = strtoul(String(s[2]).c_str(), nullptr, 16) * 17;
      uint32_t b = strtoul(String(s[3]).c_str(), nullptr, 16) * 17;
      return (r << 16) | (g << 8) | b;
    }
  }
  return 0x003498DBUL;
}

void VN_WebUI::colorToStr(char* out, size_t len, uint32_t col) {
  if ((col & 0xFF000000UL) != 0) {
    strncpy(out, "transparent", len);
    out[len - 1] = '\0';
  } else {
    snprintf(out, len, "#%06lx", (unsigned long)(col & 0x00FFFFFFUL));
  }
}

int VN_WebUI::findElementIndex(const String& id) {
  for (uint8_t i = 0; i < _count; i++) {
    if (_elements[i]->id == id) return i;
  }
  return -1;
}

int VN_WebUI::allocateElement(const String& id) {
  int idx = findElementIndex(id);
  if (idx != -1) return idx;
  if (_count >= 250) return -1;

  if (_count >= _capacity) {
    uint8_t newCap = _capacity + 4;
    UIElement** newArr = new UIElement*[newCap];
    if (!newArr) return -1;
    for (uint8_t i = 0; i < _count; i++) {
      newArr[i] = _elements[i];
    }
    delete[] _elements;
    _elements = newArr;
    _capacity = newCap;
  }

  UIElement* el = new UIElement();
  if (!el) return -1;

  el->type = UI_TEXT;
  el->fontSize = 18;
  el->weight = NORMAL;
  el->shape = RECT;
  el->borderThickness = 0;
  el->shadowBlur = 0;
  el->boolValue = false;
  el->align = 0;
  el->x = 0;
  el->y = 0;
  el->width = 140;
  el->height = 50;
  el->minVal = 0;
  el->maxVal = 100;
  el->color = 0x003498DBUL;
  el->bgColor = 0x00FFFFFFUL;
  el->borderColor = 0xFF000000UL;
  el->shadowColor = 0xFF000000UL;
  el->numValue = 0;
  el->id = id;
  el->strValue = "0";
  el->btnCb = nullptr;

  _elements[_count] = el;
  return _count++;
}

// =========================================================================
// NHOM 1: KHOI TAO KHUNG GIAO DIEN VA KICH HOAT WEBSERVER
// =========================================================================

void VN_WebUI::setScreen(int orientation, String bgColor) {
  _orientation = (uint8_t)orientation;
  _screenBgColor = encodeColor(bgColor);
}

void VN_WebUI::begin() {
  _server.on("/", HTTP_GET, [this]() { this->handleRoot(); });
  _server.on("/state", HTTP_GET, [this]() { this->handleState(); });
  _server.on("/action", HTTP_GET, [this]() { this->handleAction(); });
  _server.begin();
}

// =========================================================================
// NHOM 2: DINH VI TOA DO, KICH THUOC VA CAN GIUA PHAN TU
// =========================================================================

void VN_WebUI::setPos(int x, int y) {
  _curX = (int16_t)x;
  _curY = (int16_t)y;
}

void VN_WebUI::setSize(int width, int height) {
  _curW = (int16_t)width;
  _curH = (int16_t)height;
  _hasCustomSize = true;
}

void VN_WebUI::setCenterX(String id) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->align |= 1;
}

void VN_WebUI::setCenterY(String id) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->align |= 2;
}

void VN_WebUI::setCenter(String id) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->align = 3;
}

// =========================================================================
// NHOM 3: TAO CAC THANH PHAN GIAO DIEN TREN WEB
// =========================================================================

void VN_WebUI::addText(String id, String content, int fontSize, String color, int weight) {
  int idx = findElementIndex(id);
  if (idx != -1) {
    _elements[idx]->label = content;
    _elements[idx]->fontSize = (uint8_t)fontSize;
    _elements[idx]->color = encodeColor(color);
    _elements[idx]->weight = (uint8_t)weight;
    _hasCustomSize = false;
    return;
  }

  idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_TEXT;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->label = content;
  _elements[idx]->fontSize = (uint8_t)fontSize;
  _elements[idx]->color = encodeColor(color);
  _elements[idx]->weight = (uint8_t)weight;
  _hasCustomSize = false;
}

void VN_WebUI::addButton(String id, String label, int shape, String color, ButtonCallback callback) {
  int idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_BUTTON;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->width = _hasCustomSize ? _curW : (shape == CIRCLE ? 80 : 140);
  _elements[idx]->height = _hasCustomSize ? _curH : (shape == CIRCLE ? 80 : 50);
  _elements[idx]->label = label;
  _elements[idx]->shape = (uint8_t)shape;
  _elements[idx]->color = encodeColor(color);
  _elements[idx]->btnCb = callback;
  _hasCustomSize = false;
}

void VN_WebUI::addSlider(String id, String label, int minVal, int maxVal, String color, SliderCallback callback) {
  int idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_SLIDER;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->width = _hasCustomSize ? _curW : 280;
  _elements[idx]->height = _hasCustomSize ? _curH : 65;
  _elements[idx]->label = label;
  _elements[idx]->minVal = (int16_t)minVal;
  _elements[idx]->maxVal = (int16_t)maxVal;
  _elements[idx]->numValue = minVal;
  _elements[idx]->strValue = String(minVal);
  _elements[idx]->color = encodeColor(color);
  _elements[idx]->sldCb = callback;
  _hasCustomSize = false;
}

void VN_WebUI::addDisplay(String id, String label, String unit, String bgColor) {
  int idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_DISPLAY;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->width = _hasCustomSize ? _curW : 160;
  _elements[idx]->height = _hasCustomSize ? _curH : 80;
  _elements[idx]->label = label;
  _elements[idx]->unit = unit;
  _elements[idx]->bgColor = encodeColor(bgColor);
  _elements[idx]->strValue = "0";
  _hasCustomSize = false;
}

void VN_WebUI::addProgressBar(String id, String label, int minVal, int maxVal, String barColor, String bgColor) {
  int idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_PROGRESS;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->width = _hasCustomSize ? _curW : 280;
  _elements[idx]->height = _hasCustomSize ? _curH : 60;
  _elements[idx]->label = label;
  _elements[idx]->minVal = (int16_t)minVal;
  _elements[idx]->maxVal = (int16_t)maxVal;
  _elements[idx]->numValue = minVal;
  _elements[idx]->strValue = String(minVal);
  _elements[idx]->color = encodeColor(barColor);
  _elements[idx]->bgColor = encodeColor(bgColor);
  _hasCustomSize = false;
}

void VN_WebUI::addSwitch(String id, String label, String color, SwitchCallback callback) {
  int idx = allocateElement(id);
  if (idx == -1) return;

  _elements[idx]->type = UI_SWITCH;
  _elements[idx]->x = _curX;
  _elements[idx]->y = _curY;
  _elements[idx]->width = _hasCustomSize ? _curW : 260;
  _elements[idx]->height = _hasCustomSize ? _curH : 55;
  _elements[idx]->label = label;
  _elements[idx]->color = encodeColor(color);
  _elements[idx]->boolValue = false;
  _elements[idx]->strValue = "OFF";
  _elements[idx]->swCb = callback;
  _hasCustomSize = false;
}

// =========================================================================
// NHOM 4: CAN THIEP VIEN, DO BONG VA LUOI TOA DO
// =========================================================================

void VN_WebUI::setBorder(String id, String borderColor, int thickness) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->borderColor = encodeColor(borderColor);
  _elements[idx]->borderThickness = (uint8_t)thickness;
}

void VN_WebUI::setShadow(String id, String shadowColor, int blur) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->shadowColor = encodeColor(shadowColor);
  _elements[idx]->shadowBlur = (uint8_t)blur;
}

void VN_WebUI::showGrid(int step, String lineColor) {
  _gridEnabled = true;
  _gridStep = (step > 5) ? (uint16_t)step : 50;
  _gridColor = encodeColor(lineColor);
}

// =========================================================================
// NHOM 5: VAN HANH VA CAP NHAT DU LIEU THOI GIAN THUC
// =========================================================================

void VN_WebUI::run() {
  _server.handleClient();
}

void VN_WebUI::update(String id, int value) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->numValue = value;
  _elements[idx]->strValue = String(value);
  if (_elements[idx]->type == UI_TEXT) {
    _elements[idx]->label = _elements[idx]->strValue;
  }
}

void VN_WebUI::update(String id, long value) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->numValue = (float)value;
  _elements[idx]->strValue = String(value);
  if (_elements[idx]->type == UI_TEXT) {
    _elements[idx]->label = _elements[idx]->strValue;
  }
}

void VN_WebUI::update(String id, float value) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->numValue = value;
  _elements[idx]->strValue = String(value, 1);
  if (_elements[idx]->type == UI_TEXT) {
    _elements[idx]->label = _elements[idx]->strValue;
  }
}

void VN_WebUI::update(String id, double value) {
  update(id, (float)value);
}

void VN_WebUI::update(String id, const char* value) {
  update(id, String(value));
}

void VN_WebUI::update(String id, String value) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->strValue = value;
  if (_elements[idx]->type == UI_TEXT) {
    _elements[idx]->label = value;
  }
}

void VN_WebUI::update(String id, bool value) {
  int idx = findElementIndex(id);
  if (idx == -1) return;
  _elements[idx]->boolValue = value;
  _elements[idx]->strValue = value ? "ON" : "OFF";
}

// =========================================================================
// TRUYEN DU LIEU JSON DANG LUONG (CHUNKED STREAMING - TIET KIEM HEAP)
// =========================================================================

void VN_WebUI::appendEscapedJson(String& dst, const String& src) {
  for (unsigned int i = 0; i < src.length(); i++) {
    uint8_t c = (uint8_t)src[i];
    if (c == '"') dst += "\\\"";
    else if (c == '\\') dst += "\\\\";
    else if (c == '\n') dst += "\\n";
    else if (c == '\r' || c < 0x20) continue;
    else dst += (char)c;
  }
}

void VN_WebUI::handleRoot() {
  _server.send_P(200, PSTR("text/html; charset=utf-8"), INDEX_HTML);
}

void VN_WebUI::handleState() {
  int w = (_orientation == LANDSCAPE) ? 800 : 360;
  int h = (_orientation == LANDSCAPE) ? 480 : 640;

  char cScreen[14], cGrid[14], cMain[14], cBg[14], cBord[14], cShad[14];
  colorToStr(cScreen, sizeof(cScreen), _screenBgColor);
  colorToStr(cGrid, sizeof(cGrid), _gridColor);

  _server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  _server.send(200, "application/json; charset=utf-8", "");

  String chunk;
  chunk.reserve(256);

  chunk = "{\"w\":";
  chunk += String(w);
  chunk += ",\"h\":";
  chunk += String(h);
  chunk += ",\"bg\":\"";
  chunk += cScreen;
  chunk += "\",\"g\":";
  chunk += (_gridEnabled ? "true" : "false");
  chunk += ",\"gs\":";
  chunk += String(_gridStep);
  chunk += ",\"gc\":\"";
  chunk += cGrid;
  chunk += "\",\"it\":[";
  _server.sendContent(chunk);

  for (uint8_t i = 0; i < _count; i++) {
    UIElement* el = _elements[i];
    colorToStr(cMain, sizeof(cMain), el->color);
    colorToStr(cBg, sizeof(cBg), el->bgColor);
    colorToStr(cBord, sizeof(cBord), el->borderColor);
    colorToStr(cShad, sizeof(cShad), el->shadowColor);

    chunk = (i > 0) ? ",{\"id\":\"" : "{\"id\":\"";
    appendEscapedJson(chunk, el->id);
    chunk += "\",\"t\":";
    chunk += String((int)el->type);
    chunk += ",\"x\":";
    chunk += String(el->x);
    chunk += ",\"y\":";
    chunk += String(el->y);
    chunk += ",\"w\":";
    chunk += String(el->width);
    chunk += ",\"h\":";
    chunk += String(el->height);
    chunk += ",\"l\":\"";
    appendEscapedJson(chunk, el->label);
    chunk += "\",\"u\":\"";
    appendEscapedJson(chunk, el->unit);
    chunk += "\",\"fs\":";
    chunk += String(el->fontSize);
    chunk += ",\"wt\":";
    chunk += String(el->weight);
    chunk += ",\"sh\":";
    chunk += String(el->shape);
    chunk += ",\"mn\":";
    chunk += String(el->minVal);
    chunk += ",\"mx\":";
    chunk += String(el->maxVal);
    chunk += ",\"c\":\"";
    chunk += cMain;
    chunk += "\",\"bg\":\"";
    chunk += cBg;
    chunk += "\",\"bC\":\"";
    chunk += cBord;
    chunk += "\",\"bT\":";
    chunk += String(el->borderThickness);
    chunk += ",\"sC\":\"";
    chunk += cShad;
    chunk += "\",\"sB\":";
    chunk += String(el->shadowBlur);
    chunk += ",\"s\":\"";
    appendEscapedJson(chunk, el->strValue);
    chunk += "\",\"n\":";
    chunk += String(el->numValue, 1);
    chunk += ",\"b\":";
    chunk += (el->boolValue ? "true" : "false");
    chunk += ",\"al\":";
    chunk += String(el->align);
    chunk += "}";

    _server.sendContent(chunk);
  }

  _server.sendContent("]}");
  _server.sendContent("");
}

void VN_WebUI::handleAction() {
  if (!_server.hasArg("id")) {
    _server.send(400, "text/plain; charset=utf-8", "Missing id");
    return;
  }

  String id = _server.arg("id");
  String valStr = _server.hasArg("val") ? _server.arg("val") : "";
  int idx = findElementIndex(id);

  if (idx != -1) {
    UIElement* el = _elements[idx];
    if (el->type == UI_BUTTON) {
      if (el->btnCb != nullptr) {
        el->btnCb();
      }
    }
    else if (el->type == UI_SLIDER) {
      int v = valStr.toInt();
      if (v < el->minVal) v = el->minVal;
      if (v > el->maxVal) v = el->maxVal;
      el->numValue = v;
      el->strValue = String(v);
      if (el->sldCb != nullptr) {
        el->sldCb(v);
      }
    }
    else if (el->type == UI_SWITCH) {
      bool st = (valStr == "1" || valStr == "true");
      el->boolValue = st;
      el->strValue = st ? "ON" : "OFF";
      if (el->swCb != nullptr) {
        el->swCb(st);
      }
    }
  }

  _server.send(200, "text/plain; charset=utf-8", "OK");
}