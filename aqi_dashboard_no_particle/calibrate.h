#ifndef CALIBRATE_H
#define CALIBRATE_H

// Button injected into the sidebar of the main dashboard (see "/" handler in the .ino)
const char NAV_CAL_BUTTON[] PROGMEM =
  "<button onclick=\"location.href='/calibrate'\">&#127919; Calibrate SCD40</button>";

const char CALIBRATE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>SCD40 Calibration</title>
<style>
*{box-sizing:border-box}
body{margin:0;font-family:Arial,Helvetica,sans-serif;color:#172033;
  background:linear-gradient(135deg,#f0f9ff,#f8fafc 45%,#ecfdf5);min-height:100vh;padding:20px}
.wrap{max-width:560px;margin:0 auto}
a.back{display:inline-block;margin-bottom:16px;color:#2563eb;font-weight:800;text-decoration:none}
.card{background:white;border-radius:24px;padding:24px;margin-bottom:18px;
  box-shadow:0 18px 45px rgba(15,23,42,.10);border:1px solid #e5e7eb}
h1{margin:0 0 6px;font-size:26px;letter-spacing:-.03em}
p.sub{margin:0;color:#667085;line-height:1.5}
.live{text-align:center}
.live .lbl{color:#667085;font-size:12px;font-weight:900;letter-spacing:.1em;text-transform:uppercase}
.live .val{font-size:64px;font-weight:950;letter-spacing:-.06em;margin:6px 0}
.live .unit{font-size:18px;color:#475569;font-weight:900}
.warn{background:#fef3c7;color:#92400e;border-radius:16px;padding:14px 16px;line-height:1.55;font-size:14px}
.steps{margin:14px 0 0;padding-left:20px;line-height:1.8;color:#334155;font-size:14px}
label{display:block;font-size:12px;font-weight:900;color:#475569;margin-bottom:8px}
input{width:100%;border:1px solid #e5e7eb;border-radius:12px;padding:12px;font-size:16px;font-weight:800}
button{width:100%;border:0;border-radius:14px;padding:15px;font-size:16px;font-weight:900;
  cursor:pointer;margin-top:14px}
.btn-timer{background:#dbeafe;color:#1d4ed8}
.btn-cal{background:linear-gradient(135deg,#f97316,#ef4444);color:white}
button:disabled{opacity:.55;cursor:not-allowed}
#timer{text-align:center;font-weight:900;font-size:15px;margin-top:12px;color:#475569}
#result{display:none;margin-top:14px;padding:14px 16px;border-radius:16px;font-weight:800;line-height:1.5}
#result.ok{display:block;background:#dcfce7;color:#166534}
#result.err{display:block;background:#fee2e2;color:#991b1b}
</style>
</head>
<body>
<div class="wrap">
  <a class="back" href="/">&larr; Back to dashboard</a>

  <div class="card">
    <h1>SCD40 Calibration</h1>
    <p class="sub">Forced recalibration against fresh outdoor air.</p>
  </div>

  <div class="card live">
    <div class="lbl">Live CO2</div>
    <div class="val" id="liveCo2">--</div>
    <div class="unit">ppm</div>
  </div>

  <div class="card">
    <div class="warn">
      <strong>Only calibrate in fresh outdoor air.</strong> If you press the button indoors
      (high CO2), the sensor will read too low afterwards.
    </div>
    <ol class="steps">
      <li>Take the device outside, in open air, out of direct sun and away from your breath.</li>
      <li>Tap <b>Start 3-minute timer</b> and wait. Watch the live CO2 value settle (about 400&ndash;450 ppm outdoors).</li>
      <li>When the timer ends, tap <b>Calibrate now</b>.</li>
      <li>Wait about 5 seconds, then check that the live reading is near the reference value.</li>
    </ol>
    <button class="btn-timer" id="timerBtn" onclick="startTimer()">Start 3-minute timer</button>
    <div id="timer"></div>
  </div>

  <div class="card">
    <label for="refPpm">Reference CO2 (ppm) &mdash; outdoor air is usually about 420</label>
    <input id="refPpm" type="number" min="400" max="2000" value="420">
    <button class="btn-cal" id="calBtn" onclick="calibrate()" disabled>Calibrate now</button>
    <div id="result"></div>
  </div>
</div>

<script>
let timerId=null;

async function poll(){
  try{
    const r=await fetch("/api/readings");
    const d=await r.json();
    document.getElementById("liveCo2").textContent=Number(d.co2).toFixed(0);
  }catch(e){
    document.getElementById("liveCo2").textContent="--";
  }
}
setInterval(poll,2000);
poll();

function startTimer(){
  if(timerId)clearInterval(timerId);
  let left=180;
  const t=document.getElementById("timer");
  const cal=document.getElementById("calBtn");
  cal.disabled=true;
  const tick=()=>{
    if(left<=0){
      clearInterval(timerId);
      timerId=null;
      t.textContent="Ready. You can calibrate now.";
      cal.disabled=false;
      return;
    }
    const m=Math.floor(left/60), s=String(left%60).padStart(2,"0");
    t.textContent="Settling... "+m+":"+s;
    left--;
  };
  tick();
  timerId=setInterval(tick,1000);
}

async function calibrate(){
  const ref=Number(document.getElementById("refPpm").value);
  const res=document.getElementById("result");
  const btn=document.getElementById("calBtn");

  if(!(ref>=400 && ref<=2000)){
    res.className="err";
    res.textContent="Reference must be between 400 and 2000 ppm.";
    return;
  }
  if(!confirm("Are you sure the device is in fresh outdoor air at about "+ref+" ppm?")){
    return;
  }

  btn.disabled=true;
  res.className="";
  res.style.display="block";
  res.style.background="#e0f2fe";
  res.style.color="#075985";
  res.textContent="Calibrating... please wait (about 2 seconds).";

  try{
    const r=await fetch("/api/calibrate?ref="+ref,{method:"POST"});
    const d=await r.json();
    res.removeAttribute("style");
    if(d.ok){
      res.className="ok";
      res.textContent="Calibration done. Correction applied: "+d.correction+" ppm. New readings appear in a few seconds.";
    }else{
      res.className="err";
      res.textContent="Calibration failed: "+(d.error||"unknown error");
    }
  }catch(e){
    res.removeAttribute("style");
    res.className="err";
    res.textContent="Could not reach the device. Check your connection and try again.";
  }
  btn.disabled=false;
}
</script>
</body>
</html>
)rawliteral";

#endif