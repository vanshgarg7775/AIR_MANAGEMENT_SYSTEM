/*
  Fan Control Dashboard - ESP32 + 4-wire PWM fan

  WIRING
    Fan red    -> +12V supply (NOT the ESP32)
    Fan black  -> 12V supply GND  AND  ESP32 GND  (common ground)
    Fan blue   -> ESP32 GPIO 18   (PWM, 25 kHz)
    Fan yellow -> ESP32 GPIO 19   (tach) + 10k resistor from GPIO 19 to 3.3V
    ESP32 power: USB 5V or a 12V->5V buck converter. Never feed 12V to the ESP32.

  USE
    1. Upload, then join the WiFi network "PurifierFan" (no password).
    2. Open 192.168.4.1 in a browser.
    To lock the network, set AP_PASS to 8 or more characters.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

// ---------------- Settings ----------------
const char* AP_SSID   = "PurifierFan";
const char* AP_PASS   = "";          // empty = open network

const int FAN_PWM_PIN  = 18;
const int FAN_TACH_PIN = 19;
const int PWM_FREQ     = 25000;   // 25 kHz, standard for 4-wire fans
const int PWM_BITS     = 8;       // duty 0-255
const int PULSES_PER_REV = 2;     // most fans give 2 tach pulses per revolution

// ---------------- PWM (core 2.x / 3.x) ----------------
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #define PWM_SETUP()  ledcAttach(FAN_PWM_PIN, PWM_FREQ, PWM_BITS)
  #define PWM_WRITE(v) ledcWrite(FAN_PWM_PIN, v)
#else
  #define PWM_SETUP()  do { ledcSetup(0, PWM_FREQ, PWM_BITS); ledcAttachPin(FAN_PWM_PIN, 0); } while (0)
  #define PWM_WRITE(v) ledcWrite(0, v)
#endif

// ---------------- State ----------------
WebServer server(80);
Preferences prefs;

volatile uint32_t tachPulses = 0;
volatile uint32_t lastPulseUs = 0;
uint32_t rpm = 0;
uint8_t  dutyPct = 60;
uint32_t kickUntil = 0;
uint32_t lastRpmMs = 0;

void IRAM_ATTR onTach() {
  uint32_t now = micros();
  if (now - lastPulseUs > 1000) {      // ignore glitches closer than 1 ms
    tachPulses++;
    lastPulseUs = now;
  }
}

void applyDuty() {
  // Short 100% burst helps the fan start reliably at low speeds
  uint32_t v = (millis() < kickUntil) ? 255 : (dutyPct * 255UL) / 100;
  PWM_WRITE(v);
}

void setDuty(int pct, bool save) {
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  if (pct > 0 && pct < 35 && rpm < 150) kickUntil = millis() + 1200;
  dutyPct = (uint8_t)pct;
  applyDuty();
  if (save) prefs.putUChar("duty", dutyPct);
}

// ---------------- Web page ----------------
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Purifier fan</title>
<style>
  :root{
    --paper:#EAF1F4; --card:#FFFFFF; --ink:#0F2230; --muted:#5B7080;
    --air:#1F7FB8; --line:#CBD9E1; --warn:#B8741A; --ok:#2E8B57;
  }
  @media (prefers-color-scheme: dark){
    :root{
      --paper:#0C1820; --card:#142431; --ink:#E6EFF4; --muted:#8CA3B3;
      --air:#4DB1E6; --line:#243746; --warn:#E3A53F; --ok:#52C28A;
    }
  }
  *{box-sizing:border-box}
  html,body{margin:0}
  body{
    background:var(--paper); color:var(--ink);
    font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
    min-height:100vh; display:flex; justify-content:center;
    padding:20px 16px 32px;
  }
  main{width:100%; max-width:440px; display:flex; flex-direction:column; gap:16px}
  header{display:flex; justify-content:space-between; align-items:center}
  h1{font-size:18px; font-weight:600; margin:0}
  .status{display:flex; align-items:center; gap:8px; font-size:14px; color:var(--muted)}
  .dot{width:10px; height:10px; border-radius:50%; background:var(--muted)}
  .dot.on{background:var(--ok)}
  .dot.off{background:var(--warn)}
  .card{background:var(--card); border:1px solid var(--line); border-radius:16px; padding:20px}
  .hero{display:flex; flex-direction:column; align-items:center; gap:6px; padding:24px 20px 20px}
  svg.fan{width:168px; height:168px}
  .blades{transform-box:view-box; transform-origin:0 0; animation:spin 2s linear infinite; animation-play-state:paused}
  @keyframes spin{to{transform:rotate(360deg)}}
  @media (prefers-reduced-motion: reduce){ .blades{animation:none} }
  .rpm{font-size:64px; font-weight:600; line-height:1; font-variant-numeric:tabular-nums; letter-spacing:-0.02em}
  .unit{font-size:16px; color:var(--muted)}
  .sub{font-size:14px; color:var(--muted); min-height:20px}
  .sub.warn{color:var(--warn)}
  .row{display:flex; justify-content:space-between; align-items:baseline; margin-bottom:14px}
  .row label{font-size:16px; font-weight:600}
  .row output{font-size:22px; font-weight:600; font-variant-numeric:tabular-nums}
  input[type=range]{
    -webkit-appearance:none; appearance:none; width:100%; height:44px; background:transparent; margin:0;
  }
  input[type=range]::-webkit-slider-runnable-track{height:8px; border-radius:4px; background:var(--line)}
  input[type=range]::-moz-range-track{height:8px; border-radius:4px; background:var(--line)}
  input[type=range]::-webkit-slider-thumb{
    -webkit-appearance:none; width:32px; height:32px; margin-top:-12px; border-radius:50%;
    background:var(--air); border:4px solid var(--card); box-shadow:0 0 0 1px var(--air);
  }
  input[type=range]::-moz-range-thumb{
    width:24px; height:24px; border-radius:50%; background:var(--air); border:4px solid var(--card);
    box-shadow:0 0 0 1px var(--air);
  }
  input[type=range]:focus-visible{outline:2px solid var(--air); outline-offset:4px; border-radius:8px}
  .note{font-size:13px; color:var(--muted); margin:8px 0 0}
  .presets{display:grid; grid-template-columns:repeat(3,1fr); gap:10px; margin-top:16px}
  button{
    font:inherit; font-size:15px; font-weight:600; color:var(--ink); background:transparent;
    border:1px solid var(--line); border-radius:12px; padding:12px 8px; min-height:48px; cursor:pointer;
  }
  button span{display:block; font-weight:400; font-size:13px; color:var(--muted)}
  button:hover{border-color:var(--air)}
  button:focus-visible{outline:2px solid var(--air); outline-offset:2px}
  button.active{border-color:var(--air); background:color-mix(in srgb, var(--air) 12%, transparent)}
  canvas{width:100%; height:110px; display:block}
  .cap{font-size:13px; color:var(--muted); margin:0 0 8px}
</style>
</head>
<body>
<main>
  <header>
    <h1>Purifier fan</h1>
    <div class="status"><span id="dot" class="dot"></span><span id="stat">Connecting</span></div>
  </header>

  <section class="card hero" aria-live="polite">
    <svg class="fan" viewBox="-100 -100 200 200" aria-hidden="true">
      <defs>
        <path id="b" d="M0 0 C 20 -8, 46 -22, 52 -70 C 26 -60, 6 -38, 0 0Z"/>
      </defs>
      <circle r="92" fill="none" stroke="var(--line)" stroke-width="2"/>
      <g id="fan" class="blades" fill="var(--air)">
        <use href="#b"/>
        <use href="#b" transform="rotate(60)"/>
        <use href="#b" transform="rotate(120)"/>
        <use href="#b" transform="rotate(180)"/>
        <use href="#b" transform="rotate(240)"/>
        <use href="#b" transform="rotate(300)"/>
        <circle r="12" fill="var(--card)" stroke="var(--air)" stroke-width="3"/>
      </g>
    </svg>
    <div><span id="rpm" class="rpm">0</span> <span class="unit">rpm</span></div>
    <div id="sub" class="sub">&nbsp;</div>
  </section>

  <section class="card">
    <div class="row">
      <label for="duty">Fan speed</label>
      <output id="dutyOut" for="duty">60%</output>
    </div>
    <input id="duty" type="range" min="0" max="100" step="1" value="60">
    <p class="note">At 0% some fans keep spinning at their lowest speed instead of stopping.</p>
    <div class="presets">
      <button data-v="30">Night<span>30%</span></button>
      <button data-v="60">Day<span>60%</span></button>
      <button data-v="100">Max<span>100%</span></button>
    </div>
  </section>

  <section class="card">
    <p class="cap">RPM, last 2 minutes</p>
    <canvas id="chart"></canvas>
  </section>
</main>

<script>
const $ = id => document.getElementById(id);
const slider = $('duty'), dutyOut = $('dutyOut'), rpmEl = $('rpm'), fan = $('fan');
const stat = $('stat'), dot = $('dot'), sub = $('sub'), canvas = $('chart');
const buttons = document.querySelectorAll('.presets button');
const MAX_POINTS = 120;
let hist = [], dragging = false, sendTimer = null;

function markPreset(v){
  buttons.forEach(b => b.classList.toggle('active', Number(b.dataset.v) === Number(v)));
}

function show(d){
  rpmEl.textContent = d.rpm.toLocaleString();
  if (!dragging){
    slider.value = d.duty;
    dutyOut.textContent = d.duty + '%';
    markPreset(d.duty);
  }
  if (d.kick){ sub.textContent = 'Starting up at full power'; sub.className = 'sub warn'; }
  else if (d.rpm < 30 && d.duty > 0){ sub.textContent = 'No tach signal. Check the yellow wire.'; sub.className = 'sub warn'; }
  else { sub.innerHTML = '&nbsp;'; sub.className = 'sub'; }

  // blade animation is scaled for visibility, not real speed
  if (d.rpm < 30){ fan.style.animationPlayState = 'paused'; }
  else {
    const sec = Math.min(6, Math.max(0.2, 4000 / d.rpm));
    fan.style.animationDuration = sec.toFixed(2) + 's';
    fan.style.animationPlayState = 'running';
  }
  stat.textContent = 'Connected';
  dot.className = 'dot on';
  hist.push(d.rpm);
  if (hist.length > MAX_POINTS) hist.shift();
  draw();
}

function offline(){
  stat.textContent = 'Not connected';
  dot.className = 'dot off';
  fan.style.animationPlayState = 'paused';
}

async function poll(){
  try {
    const r = await fetch('/api/status', {cache:'no-store'});
    show(await r.json());
  } catch (e) { offline(); }
}

async function send(v){
  try {
    const r = await fetch('/api/set?duty=' + v, {cache:'no-store'});
    show(await r.json());
  } catch (e) { offline(); }
}

slider.addEventListener('pointerdown', () => { dragging = true; });
slider.addEventListener('pointerup',   () => { dragging = false; });
slider.addEventListener('input', () => {
  dutyOut.textContent = slider.value + '%';
  markPreset(slider.value);
  clearTimeout(sendTimer);
  sendTimer = setTimeout(() => send(slider.value), 200);
});
slider.addEventListener('change', () => { clearTimeout(sendTimer); send(slider.value); dragging = false; });

buttons.forEach(b => b.addEventListener('click', () => {
  slider.value = b.dataset.v;
  dutyOut.textContent = b.dataset.v + '%';
  markPreset(b.dataset.v);
  send(b.dataset.v);
}));

function draw(){
  const dpr = window.devicePixelRatio || 1;
  const w = canvas.clientWidth, h = canvas.clientHeight;
  canvas.width = w * dpr; canvas.height = h * dpr;
  const c = canvas.getContext('2d');
  c.scale(dpr, dpr);
  c.clearRect(0, 0, w, h);
  const css = getComputedStyle(document.documentElement);
  const line = css.getPropertyValue('--line').trim();
  const air = css.getPropertyValue('--air').trim();
  const muted = css.getPropertyValue('--muted').trim();
  const top = Math.max(1000, Math.ceil(Math.max(...hist, 0) / 500) * 500);

  c.strokeStyle = line; c.lineWidth = 1;
  c.beginPath(); c.moveTo(0, h - 0.5); c.lineTo(w, h - 0.5); c.stroke();
  c.fillStyle = muted; c.font = '12px system-ui, sans-serif';
  c.fillText(top + '', 0, 12);

  if (hist.length < 2) return;
  c.strokeStyle = air; c.lineWidth = 2; c.lineJoin = 'round';
  c.beginPath();
  hist.forEach((v, i) => {
    const x = (i / (MAX_POINTS - 1)) * w;
    const y = h - (v / top) * (h - 18) - 2;
    i ? c.lineTo(x, y) : c.moveTo(x, y);
  });
  c.stroke();
}

window.addEventListener('resize', draw);
poll();
setInterval(poll, 1000);
</script>
</body>
</html>
)rawliteral";

// ---------------- Handlers ----------------
void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html", INDEX_HTML);
}

void handleStatus() {
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"rpm\":%u,\"duty\":%u,\"kick\":%s}",
           (unsigned)rpm, (unsigned)dutyPct, (millis() < kickUntil) ? "true" : "false");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", buf);
}

void handleSet() {
  if (!server.hasArg("duty")) {
    server.send(400, "application/json", "{\"error\":\"missing duty\"}");
    return;
  }
  setDuty(server.arg("duty").toInt(), true);
  handleStatus();
}

// ---------------- Setup / loop ----------------
void startWiFi() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP(AP_SSID, AP_PASS, 6);   // channel 6
  WiFi.setTxPower(WIFI_POWER_8_5dBm);           // lower power draw
  Serial.println(ok ? "\nNetwork started." : "\nNetwork FAILED to start.");
  Serial.print("Join \"");
  Serial.print(AP_SSID);
  Serial.print("\" and open http://");
  Serial.println(WiFi.softAPIP());
}

void setup() {
  Serial.begin(115200);
  delay(500);
  prefs.begin("fan", false);
  dutyPct = prefs.getUChar("duty", 60);

  PWM_SETUP();
  pinMode(FAN_TACH_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FAN_TACH_PIN), onTach, FALLING);
  setDuty(dutyPct, false);

  startWiFi();

  server.on("/", handleRoot);
  server.on("/api/status", handleStatus);
  server.on("/api/set", handleSet);
  server.begin();
  lastRpmMs = millis();
}

void loop() {
  server.handleClient();

  uint32_t now = millis();
  if (now - lastRpmMs >= 1000) {
    noInterrupts();
    uint32_t p = tachPulses;
    tachPulses = 0;
    interrupts();
    uint32_t dt = now - lastRpmMs;
    lastRpmMs = now;
    rpm = (uint32_t)(((uint64_t)p * 60000ULL) / ((uint64_t)dt * PULSES_PER_REV));
    applyDuty();   // also ends the start-up burst
  }
}
