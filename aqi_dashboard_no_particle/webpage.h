#ifndef WEBPAGE_H
#define WEBPAGE_H

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>AeroSense IoT</title>

<style>
:root{
  --dark:#0f172a;
  --dark2:#111827;
  --text:#172033;
  --muted:#667085;
  --line:#e5e7eb;
  --blue:#2563eb;
  --cyan:#06b6d4;
  --green:#16a34a;
  --orange:#f97316;
  --red:#ef4444;
  --purple:#7c3aed;
  --yellow:#eab308;
  --shadow:0 18px 45px rgba(15,23,42,.10);
  --radius:24px;
}

*{
  box-sizing:border-box;
}

body{
  margin:0;
  font-family:Arial,Helvetica,sans-serif;
  color:var(--text);
  background:
    radial-gradient(circle at top left,rgba(6,182,212,.18),transparent 30%),
    radial-gradient(circle at top right,rgba(37,99,235,.14),transparent 30%),
    linear-gradient(135deg,#f0f9ff,#f8fafc 45%,#ecfdf5);
}

.app{
  display:grid;
  grid-template-columns:280px 1fr;
  min-height:100vh;
}

.sidebar{
  position:sticky;
  top:0;
  height:100vh;
  padding:24px 20px;
  background:
    radial-gradient(circle at 20% 0%,rgba(6,182,212,.24),transparent 30%),
    linear-gradient(180deg,var(--dark),var(--dark2));
  color:white;
}

.brand{
  display:flex;
  align-items:center;
  gap:14px;
  margin-bottom:34px;
}

.brand-icon{
  width:52px;
  height:52px;
  border-radius:18px;
  display:grid;
  place-items:center;
  background:linear-gradient(135deg,#22d3ee,#2563eb,#16a34a);
  font-size:25px;
  box-shadow:0 16px 36px rgba(6,182,212,.25);
}

.brand h1{
  margin:0;
  font-size:19px;
  line-height:1.1;
}

.brand p{
  margin:5px 0 0;
  color:#94a3b8;
  font-size:12px;
}

.nav-title{
  margin:22px 8px 10px;
  color:#64748b;
  font-size:11px;
  font-weight:800;
  letter-spacing:.12em;
  text-transform:uppercase;
}

.nav button{
  width:100%;
  display:flex;
  align-items:center;
  gap:12px;
  padding:13px 14px;
  margin:7px 0;
  color:#cbd5e1;
  background:transparent;
  border:0;
  text-align:left;
  border-radius:16px;
  font-size:14px;
  cursor:pointer;
  transition:.2s;
}

.nav button:hover,
.nav button.active{
  color:white;
  background:rgba(255,255,255,.10);
  transform:translateX(4px);
}

.sidebar-footer{
  position:absolute;
  left:20px;
  right:20px;
  bottom:24px;
  padding:16px;
  border-radius:20px;
  background:rgba(255,255,255,.08);
  border:1px solid rgba(255,255,255,.12);
}

.online{
  display:flex;
  align-items:center;
  gap:8px;
  color:#bbf7d0;
  font-weight:800;
  font-size:13px;
  margin-bottom:8px;
}

.dot{
  width:10px;
  height:10px;
  border-radius:50%;
  background:#22c55e;
  box-shadow:0 0 0 6px rgba(34,197,94,.16);
}

.sidebar-footer strong{
  display:block;
  font-size:16px;
  margin-bottom:5px;
}

.sidebar-footer span{
  color:#94a3b8;
  font-size:12px;
  line-height:1.5;
}

.content{
  padding:28px;
  min-width:0;
}

.page{
  display:none;
  animation:fadeIn .22s ease;
}

.page.active{
  display:block;
}

@keyframes fadeIn{
  from{
    opacity:0;
    transform:translateY(8px);
  }
  to{
    opacity:1;
    transform:translateY(0);
  }
}

.topbar{
  display:flex;
  justify-content:space-between;
  align-items:center;
  gap:18px;
  margin-bottom:22px;
}

.topbar h2{
  margin:0;
  font-size:clamp(26px,3vw,38px);
  letter-spacing:-.04em;
  color:#0f172a;
}

.topbar p{
  margin:8px 0 0;
  color:var(--muted);
}

.btn{
  border:0;
  border-radius:14px;
  padding:12px 15px;
  font-weight:800;
  box-shadow:var(--shadow);
  background:white;
  color:var(--text);
  cursor:pointer;
}

.btn-primary{
  background:linear-gradient(135deg,var(--cyan),var(--blue));
  color:white;
}

.btn-dark{
  background:#0f172a;
  color:white;
}

.btn-success{
  background:#dcfce7;
  color:#166534;
  box-shadow:none;
}

.btn-danger{
  background:#fee2e2;
  color:#991b1b;
  box-shadow:none;
}

/* ================= FIRST DASHBOARD PAGE ================= */

.dashboard-hero{
  display:grid;
  grid-template-columns:360px 1fr;
  gap:22px;
  margin-bottom:22px;
}

.iaq-priority-card{
  min-height:420px;
  border-radius:34px;
  padding:28px;
  color:white;
  background:
    radial-gradient(circle at 80% 15%,rgba(34,211,238,.38),transparent 34%),
    linear-gradient(135deg,#0f172a,#1e3a8a);
  box-shadow:var(--shadow);
  position:relative;
  overflow:hidden;
}

.iaq-priority-card::after{
  content:"";
  position:absolute;
  width:220px;
  height:220px;
  border-radius:50%;
  right:-80px;
  bottom:-80px;
  background:rgba(255,255,255,.08);
}

.iaq-label{
  color:#bae6fd;
  font-size:13px;
  font-weight:900;
  letter-spacing:.14em;
  text-transform:uppercase;
}

.iaq-gauge-wrap{
  display:flex;
  justify-content:center;
  align-items:center;
  margin:26px 0 18px;
}

.iaq-gauge{
  width:210px;
  height:210px;
  border-radius:50%;
  display:grid;
  place-items:center;
  position:relative;
  background:conic-gradient(#16a34a 0deg,#1e293b 0deg);
  box-shadow:
    0 22px 50px rgba(0,0,0,.22),
    inset 0 0 0 1px rgba(255,255,255,.12);
}

.iaq-gauge::before{
  content:"";
  position:absolute;
  inset:18px;
  border-radius:50%;
  background:
    radial-gradient(circle at 30% 20%,rgba(255,255,255,.12),transparent 34%),
    #172554;
  box-shadow:inset 0 0 0 1px rgba(255,255,255,.08);
}

.iaq-gauge-center{
  position:relative;
  z-index:1;
  text-align:center;
}

.iaq-number{
  font-size:58px;
  line-height:.9;
  letter-spacing:-.08em;
  font-weight:950;
}

.iaq-unit{
  margin-top:6px;
  color:#bae6fd;
  font-size:13px;
  font-weight:900;
  letter-spacing:.16em;
}

.iaq-status-main{
  text-align:center;
  font-size:28px;
  font-weight:900;
  letter-spacing:-.04em;
  margin-bottom:12px;
}

.iaq-desc{
  color:#dbeafe;
  line-height:1.6;
  font-size:14px;
  max-width:280px;
  margin:0 auto;
  text-align:center;
}

.iaq-badge{
  display:flex;
  align-items:center;
  justify-content:center;
  gap:8px;
  margin:22px auto 0;
  width:max-content;
  padding:11px 14px;
  border-radius:999px;
  background:rgba(255,255,255,.12);
  border:1px solid rgba(255,255,255,.16);
  color:#e0f2fe;
  font-size:13px;
  font-weight:900;
}

.dashboard-readings-wrap{
  display:grid;
  gap:18px;
}

.dashboard-row{
  display:grid;
  gap:18px;
}

.dashboard-row.pm-row{
  grid-template-columns:repeat(3,1fr);
}

.dashboard-row.env-row{
  grid-template-columns:repeat(2,1fr);
}

.reading-tile{
  background:
    radial-gradient(circle at 92% 0%,color-mix(in srgb,var(--accent) 18%,transparent) 0 66px,transparent 68px),
    linear-gradient(180deg,rgba(255,255,255,.98),rgba(251,252,253,.94));
  border-radius:26px;
  padding:22px;
  box-shadow:0 22px 55px rgba(15,23,42,.10),inset 0 1px 0 rgba(255,255,255,.85);
  border:1px solid rgba(255,255,255,.92);
  min-height:201px;
  position:relative;
  overflow:hidden;
}

.tile-icon{
  width:50px;
  height:50px;
  border-radius:17px;
  display:grid;
  place-items:center;
  background:linear-gradient(180deg,rgba(255,255,255,.96),rgba(245,248,252,.90));
  color:var(--accent);
  font-weight:950;
  border:1px solid color-mix(in srgb,var(--accent) 20%,rgba(255,255,255,.8));
  box-shadow:0 10px 24px rgba(15,23,42,.08),inset 0 1px 0 rgba(255,255,255,.95);
  margin-bottom:16px;
}

.tile-title{
  color:#50627a;
  font-size:16px;
  font-weight:900;
  margin-bottom:10px;
}

.tile-value-row{
  display:flex;
  align-items:flex-end;
  gap:8px;
  flex-wrap:wrap;
}

.tile-value{
  font-size:42px;
  line-height:.92;
  letter-spacing:-.08em;
  color:#020617;
  font-weight:950;
}

.tile-unit{
  font-size:14px;
  color:#475569;
  font-weight:900;
  line-height:1.1;
  margin-bottom:4px;
  white-space:nowrap;
}

.tile-badge{
  display:inline-flex;
  margin-top:14px;
  padding:8px 13px;
  border-radius:999px;
  font-size:13px;
  font-weight:900;
}

.good{
  background:#dcfce7;
  color:#166534;
}

.moderate{
  background:#fef3c7;
  color:#92400e;
}

.danger{
  background:#fee2e2;
  color:#991b1b;
}

.summary-strip{
  margin-top:22px;
  display:grid;
  grid-template-columns:repeat(4,1fr);
  gap:16px;
}

.summary-box{
  background:white;
  border-radius:20px;
  padding:16px 18px;
  box-shadow:var(--shadow);
  border:1px solid rgba(229,231,235,.85);
}

.summary-box span{
  display:block;
  color:var(--muted);
  font-size:12px;
  font-weight:900;
  text-transform:uppercase;
  letter-spacing:.06em;
  margin-bottom:8px;
}

.summary-box strong{
  color:#0f172a;
  font-size:20px;
}

/* ================= ICONS ================= */

.pm-icon svg,
.air-icon svg{
  width:28px;
  height:28px;
  stroke:currentColor;
  stroke-width:2.35;
  fill:none;
  stroke-linecap:round;
  stroke-linejoin:round;
}

.wide-icon.pm-icon svg{
  width:36px;
  height:36px;
}

/* ================= SHARED PAGES ================= */

.panel{
  background:white;
  border-radius:var(--radius);
  box-shadow:var(--shadow);
  border:1px solid rgba(229,231,235,.85);
  overflow:hidden;
}

.panel-header{
  padding:20px 22px;
  border-bottom:1px solid var(--line);
  display:flex;
  justify-content:space-between;
  align-items:center;
  gap:14px;
  flex-wrap:wrap;
}

.panel-header h3{
  margin:0;
  font-size:19px;
  color:#0f172a;
}

.panel-header p{
  margin:5px 0 0;
  color:var(--muted);
  font-size:13px;
}

.pm-reading-cards,
.environment-reading-cards{
  display:grid;
  grid-template-columns:repeat(2,1fr);
  gap:24px;
  margin-bottom:22px;
  width:100%;
}

.environment-reading-cards{
  grid-template-columns:repeat(3,1fr);
  padding:20px;
}

.wide-card{
  background:
    radial-gradient(circle at 88% 0%,color-mix(in srgb,var(--accent) 20%,transparent) 0 70px,transparent 72px),
    linear-gradient(180deg,rgba(255,255,255,.98),rgba(251,252,253,.94));
  border-radius:26px;
  padding:28px 30px;
  min-height:205px;
  display:grid;
  grid-template-columns:78px 1fr auto;
  align-items:center;
  column-gap:20px;
  box-shadow:var(--shadow);
  border:1px solid rgba(255,255,255,.92);
  overflow:hidden;
}

.wide-icon{
  width:74px;
  height:74px;
  border-radius:24px;
  display:grid;
  place-items:center;
  background:white;
  color:var(--accent);
  font-weight:950;
  font-size:22px;
  border:1px solid color-mix(in srgb,var(--accent) 20%,rgba(255,255,255,.8));
}

.wide-main p{
  margin:0 0 12px;
  font-size:20px;
  color:#50627a;
  font-weight:900;
}

.wide-reading-row{
  display:flex;
  align-items:flex-end;
  gap:10px;
  flex-wrap:wrap;
}

.wide-value{
  font-size:50px;
  line-height:.92;
  letter-spacing:-.08em;
  color:#020617;
  font-weight:950;
}

.wide-unit{
  font-size:18px;
  color:#475569;
  font-weight:900;
  line-height:1.05;
  margin-bottom:5px;
  white-space:nowrap;
}

.wide-main h3{
  margin:0;
  font-size:50px;
  line-height:1;
  letter-spacing:-.08em;
  color:#020617;
}

.wide-main .unit{
  font-size:20px;
  color:#475569;
  font-weight:900;
  margin-left:6px;
}

.wide-badge{
  align-self:end;
  justify-self:end;
  padding:11px 18px;
  border-radius:999px;
  font-size:16px;
  font-weight:900;
  white-space:nowrap;
}

.chart{
  height:430px;
  margin:22px;
  border-radius:20px;
  border:1px solid var(--line);
  background:
    linear-gradient(to top,rgba(148,163,184,.18) 1px,transparent 1px),
    linear-gradient(to right,rgba(148,163,184,.12) 1px,transparent 1px);
  background-size:100% 72px,78px 100%;
  overflow:hidden;
}

.chart svg{
  width:100%;
  height:100%;
  display:block;
}

.legend{
  display:flex;
  gap:14px;
  flex-wrap:wrap;
  padding:0 22px 22px;
}

.legend span{
  display:flex;
  align-items:center;
  gap:8px;
  color:var(--muted);
  font-weight:800;
  font-size:13px;
}

.legend i{
  width:10px;
  height:10px;
  border-radius:50%;
  background:var(--c);
}

.range-controls{
  display:flex;
  gap:8px;
  flex-wrap:wrap;
}

.range-btn{
  border:1px solid var(--line);
  background:white;
  color:#475569;
  padding:9px 12px;
  border-radius:999px;
  font-size:12px;
  font-weight:900;
  cursor:pointer;
}

.range-btn.active,
.range-btn:hover{
  background:linear-gradient(135deg,var(--cyan),var(--blue));
  color:white;
  border-color:transparent;
}

.interactive-chart{
  position:relative;
}

.chart-tooltip{
  position:absolute;
  min-width:178px;
  padding:12px 13px;
  border-radius:14px;
  background:#0f172a;
  color:white;
  box-shadow:0 18px 40px rgba(15,23,42,.26);
  pointer-events:none;
  opacity:0;
  transform:translate(-50%,-110%);
  z-index:5;
  font-size:12px;
}

.chart-tooltip.show{
  opacity:1;
}

.chart-tooltip strong{
  display:block;
  font-size:13px;
  margin-bottom:8px;
  color:#e0f2fe;
}

.tooltip-row{
  display:flex;
  align-items:center;
  justify-content:space-between;
  gap:18px;
  margin:5px 0;
}

.tooltip-label{
  display:inline-flex;
  align-items:center;
  gap:6px;
  color:#cbd5e1;
}

.tooltip-dot{
  width:8px;
  height:8px;
  border-radius:50%;
  background:var(--dot);
}

.hover-line{
  stroke:#0f172a;
  stroke-width:1.5;
  stroke-dasharray:5 5;
  opacity:0;
  pointer-events:none;
}

.hover-point{
  opacity:0;
  pointer-events:none;
  stroke:white;
  stroke-width:3;
}

.interactive-chart.active-hover .hover-line,
.interactive-chart.active-hover .hover-point{
  opacity:1;
}

.comfort{
  padding:26px;
}

.comfort-layout{
  display:grid;
  grid-template-columns:320px 1fr;
  gap:24px;
  align-items:center;
}

.comfort-left{
  display:flex;
  flex-direction:column;
  align-items:center;
  justify-content:center;
  text-align:center;
  padding:6px 10px;
}

.comfort-meter{
  width:200px;
  height:200px;
  margin:0 0 20px;
  border-radius:50%;
  display:grid;
  place-items:center;
  background:conic-gradient(#16a34a 0 260deg,#e5e7eb 260deg 360deg);
  position:relative;
}

.comfort-meter::before{
  content:"";
  position:absolute;
  inset:16px;
  background:white;
  border-radius:50%;
}

.comfort-meter strong{
  position:relative;
  z-index:1;
  font-size:44px;
  letter-spacing:-.05em;
}

.comfort h4{
  text-align:center;
  margin:0 0 10px;
  font-size:23px;
}

.comfort p{
  text-align:center;
  margin:0;
  color:var(--muted);
  line-height:1.6;
  font-size:15px;
  max-width:260px;
}

.mini-grid{
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:16px;
}

.mini{
  min-height:112px;
  padding:18px;
  border-radius:18px;
  background:#f8fafc;
  border:1px solid var(--line);
  display:flex;
  flex-direction:column;
  justify-content:center;
}

.mini span{
  color:var(--muted);
  font-size:12px;
  font-weight:900;
}

.mini strong{
  display:block;
  margin-top:10px;
  font-size:24px;
  color:#0f172a;
}

.table-wrap{
  overflow-x:auto;
}

table{
  width:100%;
  border-collapse:collapse;
  min-width:680px;
}

th,td{
  padding:15px 22px;
  text-align:left;
  border-bottom:1px solid var(--line);
  font-size:14px;
}

th{
  background:#f8fafc;
  color:var(--muted);
  font-size:11px;
  text-transform:uppercase;
  letter-spacing:.08em;
}

.logger-toolbar{
  display:grid;
  grid-template-columns:repeat(4,minmax(160px,1fr));
  gap:14px;
  padding:20px;
  border-bottom:1px solid var(--line);
  background:#f8fafc;
}

.logger-control{
  background:white;
  border:1px solid var(--line);
  border-radius:18px;
  padding:14px;
}

.logger-control span{
  display:block;
  color:var(--muted);
  font-size:12px;
  font-weight:900;
  margin-bottom:8px;
}

.logger-control select,
.logger-control input{
  width:100%;
  box-shadow:none;
  border:1px solid var(--line);
  padding:10px;
  border-radius:12px;
  background:white;
  font-weight:800;
}

.logger-actions{
  display:flex;
  gap:10px;
  flex-wrap:wrap;
}

.logger-status{
  display:inline-flex;
  align-items:center;
  gap:8px;
  padding:9px 12px;
  border-radius:999px;
  font-size:13px;
  font-weight:900;
  background:#fee2e2;
  color:#991b1b;
}

.logger-status.running{
  background:#dcfce7;
  color:#166534;
}

.logger-dot{
  width:9px;
  height:9px;
  border-radius:50%;
  background:currentColor;
}

/* ================= ALERTS PAGE ================= */

.alert-dashboard-grid{
  display:grid;
  grid-template-columns:1.1fr .9fr;
  gap:20px;
}

.alerts{
  display:grid;
  gap:14px;
  padding:20px;
}

.alert{
  display:grid;
  grid-template-columns:46px 1fr auto;
  gap:14px;
  padding:16px;
  border-radius:20px;
  background:#f8fafc;
  border:1px solid var(--line);
  align-items:center;
}

.alert-icon{
  width:46px;
  height:46px;
  border-radius:16px;
  display:grid;
  place-items:center;
  background:#fef3c7;
  color:#92400e;
  font-size:20px;
}

.alert strong{
  display:block;
  margin-bottom:4px;
  color:#0f172a;
}

.alert span{
  color:var(--muted);
  font-size:13px;
  line-height:1.5;
}

.alert-level{
  padding:8px 12px;
  border-radius:999px;
  font-size:12px;
  font-weight:900;
  white-space:nowrap;
}

.level-info{
  background:#dbeafe;
  color:#1d4ed8;
}

.level-warning{
  background:#fef3c7;
  color:#92400e;
}

.level-danger{
  background:#fee2e2;
  color:#991b1b;
}

.level-good{
  background:#dcfce7;
  color:#166534;
}

.alert-settings{
  padding:20px;
  display:grid;
  gap:14px;
}

.settings-grid{
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:14px;
}

.setting-card{
  padding:14px;
  border-radius:18px;
  background:#f8fafc;
  border:1px solid var(--line);
}

.setting-card label{
  display:block;
  color:#475569;
  font-size:12px;
  font-weight:900;
  margin-bottom:8px;
}

.setting-card input{
  width:100%;
  border:1px solid var(--line);
  border-radius:12px;
  padding:10px;
  font-size:14px;
  font-weight:800;
  outline:none;
}

.alert-summary{
  display:grid;
  grid-template-columns:repeat(3,1fr);
  gap:14px;
  margin-bottom:20px;
}

.alert-metric{
  background:white;
  border:1px solid var(--line);
  box-shadow:var(--shadow);
  border-radius:22px;
  padding:18px;
}

.alert-metric span{
  color:var(--muted);
  font-size:12px;
  font-weight:900;
  text-transform:uppercase;
  letter-spacing:.06em;
}

.alert-metric strong{
  display:block;
  margin-top:8px;
  font-size:26px;
  color:#0f172a;
}

@media(max-width:1250px){
  .dashboard-hero{
    grid-template-columns:1fr;
  }

  .dashboard-row.pm-row,
  .dashboard-row.env-row{
    grid-template-columns:repeat(2,1fr);
  }

  .summary-strip,
  .alert-summary{
    grid-template-columns:repeat(2,1fr);
  }

  .pm-reading-cards,
  .environment-reading-cards{
    grid-template-columns:1fr;
  }

  .wide-card{
    grid-template-columns:70px 1fr;
    row-gap:16px;
  }

  .wide-badge{
    grid-column:1/-1;
    justify-self:start;
  }

  .comfort-layout{
    grid-template-columns:1fr;
  }

  .logger-toolbar,
  .settings-grid{
    grid-template-columns:repeat(2,1fr);
  }

  .alert-dashboard-grid{
    grid-template-columns:1fr;
  }
}

@media(max-width:900px){
  .app{
    grid-template-columns:1fr;
  }

  .sidebar{
    position:static;
    height:auto;
  }

  .sidebar-footer{
    position:static;
    margin-top:24px;
  }

  .topbar{
    align-items:flex-start;
    flex-direction:column;
  }
}

@media(max-width:620px){
  .content{
    padding:18px;
  }

  .dashboard-row.pm-row,
  .dashboard-row.env-row,
  .summary-strip,
  .mini-grid,
  .logger-toolbar,
  .settings-grid,
  .alert-summary{
    grid-template-columns:1fr;
  }

  .iaq-gauge{
    width:190px;
    height:190px;
  }

  .iaq-number{
    font-size:52px;
  }

  .tile-value{
    font-size:38px;
  }

  .wide-value{
    font-size:42px;
  }

  .alert{
    grid-template-columns:46px 1fr;
  }

  .alert-level{
    grid-column:1/-1;
    justify-self:start;
  }
}
</style>
</head>

<body>
<div class="app">

<aside class="sidebar">
  <div class="brand">
    <div class="brand-icon">◌</div>
    <div>
      <h1>AeroSense IoT</h1>
      <p>CO2 & air quality monitor</p>
    </div>
  </div>

  <div class="nav-title">Pages</div>
  <nav class="nav">
    <button class="active" onclick="showPage('dashboard',this)">🌫 Dashboard</button>
    <button onclick="showPage('pm',this)">📊 PM Readings</button>
    <button onclick="showPage('environment',this)">🌡 Environment</button>
    <button onclick="showPage('history',this)">🕒 History</button>
    <button onclick="showPage('alerts',this)">⚠ Alerts</button>
  </nav>

  <div class="sidebar-footer">
    <div class="online"><span class="dot"></span> Device Online</div>
    <strong>AQ-MONITOR-01</strong>
    <span>ESP32 · SCD40 · APM10<br>IP: <span id="deviceIp">--</span></span>
  </div>
</aside>

<main class="content">

<section id="page-dashboard" class="page active">
  <header class="topbar">
    <div>
      <h2>Air Quality Monitoring</h2>
    </div>
    <button class="btn btn-primary" onclick="fetchReadings()">Refresh Data</button>
  </header>

  <div class="dashboard-hero">
    <div class="iaq-priority-card">
      <div class="iaq-label">Air Quality Index</div>

      <div class="iaq-gauge-wrap">
        <div class="iaq-gauge" id="iaqGauge">
          <div class="iaq-gauge-center">
            <div class="iaq-number" id="aqiValue">--</div>
            <div class="iaq-unit">AQI</div>
          </div>
        </div>
      </div>

      <div class="iaq-status-main" id="aqiLabel">Loading...</div>
      <div class="iaq-desc" id="aqiMessage">Waiting for ESP32 sensor readings.</div>
      <div class="iaq-badge" id="aqiStatus">● Connecting</div>
    </div>

    <div class="dashboard-readings-wrap">
      <div class="dashboard-row pm-row">
        <div class="reading-tile" style="--accent:#0ea5e9">
          <div class="tile-icon">CO2</div>
          <div class="tile-title">CO2</div>
          <div class="tile-value-row">
            <div class="tile-value" id="dashCo2">--</div>
            <div class="tile-unit">ppm</div>
          </div>
          <div class="tile-badge good" id="co2Badge">--</div>
        </div>

        <div class="reading-tile" style="--accent:#f97316">
          <div class="tile-icon pm-icon">
            <svg viewBox="0 0 24 24">
              <path d="M4 8c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
              <path d="M4 12c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
              <path d="M4 16c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
            </svg>
          </div>
          <div class="tile-title">PM2.5</div>
          <div class="tile-value-row">
            <div class="tile-value" id="dashPm25">--</div>
            <div class="tile-unit">µg/m³</div>
          </div>
          <div class="tile-badge moderate" id="pm25Status">--</div>
        </div>

        <div class="reading-tile" style="--accent:#7c3aed">
          <div class="tile-icon">AQI</div>
          <div class="tile-title">AQI</div>
          <div class="tile-value-row">
            <div class="tile-value" id="dashAqi">--</div>
            <div class="tile-unit"></div>
          </div>
          <div class="tile-badge good" id="aqiTileBadge">--</div>
        </div>
      </div>

      <div class="dashboard-row env-row">
        <div class="reading-tile" style="--accent:#f97316">
          <div class="tile-icon">°C</div>
          <div class="tile-title">Temp</div>
          <div class="tile-value-row">
            <div class="tile-value" id="dashTemp">--</div>
            <div class="tile-unit">°C</div>
          </div>
          <div class="tile-badge good">Live</div>
        </div>

        <div class="reading-tile" style="--accent:#16a34a">
          <div class="tile-icon">%</div>
          <div class="tile-title">Hum</div>
          <div class="tile-value-row">
            <div class="tile-value" id="dashHum">--</div>
            <div class="tile-unit">%</div>
          </div>
          <div class="tile-badge good">Live</div>
        </div>
      </div>
    </div>
  </div>

  <div class="summary-strip">
    <div class="summary-box">
      <span>Device</span>
      <strong id="deviceState">Online</strong>
    </div>
    <div class="summary-box">
      <span>SCD40</span>
      <strong>Active</strong>
    </div>
    <div class="summary-box">
      <span>APM10</span>
      <strong>Active</strong>
    </div>
    <div class="summary-box">
      <span>Last Update</span>
      <strong id="lastUpdate">--</strong>
    </div>
  </div>
</section>

<section id="page-pm" class="page">
  <header class="topbar">
    <div>
      <h2>PM Readings</h2>
      <p>Live APM10 (PWM mode) readings with trend graph.</p>
    </div>
    <button class="btn btn-primary" onclick="fetchReadings()">Refresh PM Data</button>
  </header>

  <div class="pm-reading-cards">
    <div class="wide-card" style="--accent:#f97316">
      <div class="wide-icon pm-icon">
        <svg viewBox="0 0 24 24">
          <path d="M4 8c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
          <path d="M4 12c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
          <path d="M4 16c1.5-1.4 3-1.4 4.5 0s3 1.4 4.5 0 3-1.4 4.5 0"/>
        </svg>
      </div>
      <div class="wide-main">
        <p>PM2.5</p>
        <div class="wide-reading-row">
          <div class="wide-value" id="pm25PageValue">--</div>
          <div class="wide-unit">µg/m³</div>
        </div>
      </div>
      <span class="wide-badge moderate" id="pm25PageBadge">--</span>
    </div>

    <div class="wide-card" style="--accent:#7c3aed">
      <div class="wide-icon">AQI</div>
      <div class="wide-main">
        <p>Air Quality Index</p>
        <h3 id="aqiPageValue">--</h3>
      </div>
      <span class="wide-badge good" id="aqiPageBadge">--</span>
    </div>
  </div>

  <div class="panel">
    <div class="panel-header">
      <div>
        <h3>PM2.5 Trend</h3>
        <p>Hover to see PM2.5 values.</p>
      </div>
      <div class="range-controls">
        <button class="range-btn active" onclick="setPmRange('15m',this)">15 min</button>
        <button class="range-btn" onclick="setPmRange('1h',this)">1 hour</button>
        <button class="range-btn" onclick="setPmRange('3h',this)">3 hours</button>
        <button class="range-btn" onclick="setPmRange('6h',this)">6 hours</button>
        <button class="range-btn" onclick="setPmRange('12h',this)">12 hours</button>
        <button class="range-btn" onclick="setPmRange('24h',this)">24 hours</button>
      </div>
    </div>

    <div class="chart interactive-chart" id="pmChart">
      <div class="chart-tooltip" id="pmTooltip"></div>
      <svg viewBox="0 0 900 430" preserveAspectRatio="none" id="pmSvg">
        <defs>
          <linearGradient id="pm25Fill" x1="0" y1="0" x2="0" y2="1">
            <stop offset="0%" stop-color="#f97316" stop-opacity=".30"/>
            <stop offset="100%" stop-color="#f97316" stop-opacity="0"/>
          </linearGradient>
        </defs>

        <path id="pm25Area" fill="url(#pm25Fill)"/>

        <path id="pm25Line" fill="none" stroke="#f97316" stroke-width="5" stroke-linecap="round"/>

        <line id="hoverLine" class="hover-line" y1="24" y2="406"/>
        <circle id="hoverPm25" class="hover-point" r="6" fill="#f97316"/>
      </svg>
    </div>

    <div class="legend">
      <span><i style="--c:#f97316"></i> PM2.5</span>
    </div>
  </div>
</section>

<section id="page-environment" class="page">
  <header class="topbar">
    <div>
      <h2>Environment</h2>
      <p>SCD40 temperature, humidity and CO2 readings.</p>
    </div>
    <button class="btn btn-primary" onclick="fetchReadings()">Refresh Environment</button>
  </header>

  <div class="panel">
    <div class="panel-header">
      <div>
        <h3>SCD40 Environment Data</h3>
        <p>Temperature, humidity and CO2.</p>
      </div>
    </div>

    <div class="environment-reading-cards">
      <div class="wide-card" style="--accent:#f97316">
        <div class="wide-icon">°C</div>
        <div class="wide-main">
          <p>Temperature</p>
          <h3 id="envTemp">--<span class="unit">°C</span></h3>
        </div>
        <span class="wide-badge good">Live</span>
      </div>

      <div class="wide-card" style="--accent:#16a34a">
        <div class="wide-icon">%</div>
        <div class="wide-main">
          <p>Humidity</p>
          <h3 id="envHumidity">--<span class="unit">%</span></h3>
        </div>
        <span class="wide-badge good">Live</span>
      </div>

      <div class="wide-card" style="--accent:#0ea5e9">
        <div class="wide-icon">CO2</div>
        <div class="wide-main">
          <p>CO2</p>
          <h3 id="envCo2">--<span class="unit">ppm</span></h3>
        </div>
        <span class="wide-badge good" id="envCo2Badge">--</span>
      </div>
    </div>
  </div>

  <div class="panel" style="margin-top:20px">
    <div class="comfort">
      <div class="comfort-layout">
        <div class="comfort-left">
          <div class="comfort-meter">
            <strong id="comfortScore">--</strong>
          </div>
          <h4 id="comfortLabel">Loading</h4>
          <p id="comfortText">Waiting for SCD40 readings.</p>
        </div>

        <div class="mini-grid">
          <div class="mini"><span>CO2</span><strong id="co2Mini">-- ppm</strong></div>
          <div class="mini"><span>AQI</span><strong id="aqiMini">--</strong></div>
          <div class="mini"><span>PM2.5</span><strong id="pm25Mini">-- µg/m³</strong></div>
          <div class="mini"><span>UPTIME</span><strong id="uptimeMini">--</strong></div>
        </div>
      </div>
    </div>
  </div>
</section>

<section id="page-history" class="page">
  <header class="topbar">
    <div>
      <h2>History & Data Logger</h2>
      <p>Log readings and export as Excel.</p>
    </div>
    <div>
      <button class="btn btn-primary" onclick="addLog()">Add Log</button>
      <button class="btn btn-dark" onclick="exportExcel()">Export Excel</button>
    </div>
  </header>

  <div class="panel">
    <div class="panel-header">
      <div>
        <h3>Data Logger Controls</h3>
        <p>Start automatic logging, choose interval, clear logs, or download records.</p>
      </div>
      <div id="loggerStatus" class="logger-status">
        <span class="logger-dot"></span> Logger Stopped
      </div>
    </div>

    <div class="logger-toolbar">
      <div class="logger-control">
        <span>Logging Interval</span>
        <select id="loggingInterval">
          <option value="2000">Every 2 seconds</option>
          <option value="5000" selected>Every 5 seconds</option>
          <option value="10000">Every 10 seconds</option>
          <option value="30000">Every 30 seconds</option>
          <option value="60000">Every 1 minute</option>
        </select>
      </div>

      <div class="logger-control">
        <span>Total Records</span>
        <strong id="recordCount">0</strong>
      </div>

      <div class="logger-control">
        <span>File Name</span>
        <input id="exportFileName" type="text" value="air_quality_log">
      </div>

      <div class="logger-control">
        <span>Actions</span>
        <div class="logger-actions">
          <button class="btn btn-success" onclick="startLogger()">Start</button>
          <button class="btn btn-danger" onclick="stopLogger()">Stop</button>
          <button class="btn" onclick="clearLogs()">Clear</button>
        </div>
      </div>
    </div>

    <div class="table-wrap">
      <table>
        <thead>
          <tr>
            <th>Time</th>
            <th>CO2</th>
            <th>AQI</th>
            <th>PM2.5</th>
            <th>Temp</th>
            <th>Humidity</th>
          </tr>
        </thead>
        <tbody id="logBody"></tbody>
      </table>
    </div>
  </div>
</section>

<section id="page-alerts" class="page">
  <header class="topbar">
    <div>
      <h2>Alerts & Settings</h2>
      <p>Live safety warnings with adjustable threshold settings.</p>
    </div>
    <button class="btn btn-primary" onclick="saveAlertSettings()">Save Alert Settings</button>
  </header>

  <div class="alert-summary">
    <div class="alert-metric">
      <span>Active Alerts</span>
      <strong id="activeAlertCount">0</strong>
    </div>
    <div class="alert-metric">
      <span>Highest Level</span>
      <strong id="highestAlertLevel">Normal</strong>
    </div>
    <div class="alert-metric">
      <span>Last Check</span>
      <strong id="alertLastCheck">--</strong>
    </div>
  </div>

  <div class="alert-dashboard-grid">
    <div class="panel">
      <div class="panel-header">
        <div>
          <h3>Smart Air Quality Alerts</h3>
          <p>Generated from PM2.5, AQI, CO2, temperature, humidity and device status.</p>
        </div>
      </div>

      <div class="alerts" id="alertsBox">
        <div class="alert">
          <div class="alert-icon">📡</div>
          <div>
            <strong>Waiting for data</strong>
            <span>Dashboard is connecting to ESP32.</span>
          </div>
          <div class="alert-level level-info">Info</div>
        </div>
      </div>
    </div>

    <div class="panel">
      <div class="panel-header">
        <div>
          <h3>Alert Threshold Settings</h3>
          <p>Change these values to control when alerts appear.</p>
        </div>
      </div>

      <div class="alert-settings">
        <div class="settings-grid">
          <div class="setting-card">
            <label>PM2.5 warning</label>
            <input id="setPm25Warn" type="number" value="35">
          </div>

          <div class="setting-card">
            <label>PM2.5 danger</label>
            <input id="setPm25Danger" type="number" value="55">
          </div>

          <div class="setting-card">
            <label>AQI warning</label>
            <input id="setAqiWarn" type="number" value="100">
          </div>

          <div class="setting-card">
            <label>AQI danger</label>
            <input id="setAqiDanger" type="number" value="200">
          </div>

          <div class="setting-card">
            <label>CO2 warning ppm</label>
            <input id="setCo2Warn" type="number" value="1000">
          </div>

          <div class="setting-card">
            <label>CO2 danger ppm</label>
            <input id="setCo2Danger" type="number" value="2000">
          </div>

          <div class="setting-card">
            <label>Min comfort humidity %</label>
            <input id="setHumMin" type="number" value="30">
          </div>

          <div class="setting-card">
            <label>Max comfort humidity %</label>
            <input id="setHumMax" type="number" value="70">
          </div>

          <div class="setting-card">
            <label>Min comfort temp °C</label>
            <input id="setTempMin" type="number" value="18">
          </div>

          <div class="setting-card">
            <label>Max comfort temp °C</label>
            <input id="setTempMax" type="number" value="32">
          </div>
        </div>

        <button class="btn btn-dark" onclick="resetAlertSettings()">Reset Defaults</button>
      </div>
    </div>
  </div>
</section>

</main>
</div>

<script>
let latest=null;
let loggerTimer=null;
let pmHistory=[];

const defaultAlertSettings={
  pm25Warn:35,
  pm25Danger:55,
  aqiWarn:100,
  aqiDanger:200,
  co2Warn:1000,
  co2Danger:2000,
  humMin:30,
  humMax:70,
  tempMin:18,
  tempMax:32
};

let alertSettings={...defaultAlertSettings};

function showPage(page,button){
  document.querySelectorAll(".page").forEach(s=>s.classList.remove("active"));
  document.getElementById("page-"+page).classList.add("active");

  document.querySelectorAll(".nav button").forEach(x=>x.classList.remove("active"));
  button.classList.add("active");
}

function cls(status){
  return status==="Good" ? "good" :
         status==="Unhealthy" || status==="Very Unhealthy" || status==="Hazardous" ? "danger" :
         "moderate";
}

function setHTML(id,value){
  const e=document.getElementById(id);
  if(e)e.innerHTML=value;
}

function setText(id,value){
  const e=document.getElementById(id);
  if(e)e.textContent=value;
}

function pm25Status(v){
  if(v<=12)return "Good";
  if(v<=35)return "Moderate";
  if(v<=55)return "Poor";
  return "Unhealthy";
}

function getIaqColor(iaq){
  if(iaq<=50)return "#16a34a";
  if(iaq<=100)return "#84cc16";
  if(iaq<=150)return "#eab308";
  if(iaq<=200)return "#f97316";
  if(iaq<=300)return "#ef4444";
  return "#991b1b";
}

function updateIaqGauge(iaq){
  const gauge=document.getElementById("iaqGauge");
  if(!gauge)return;

  const value=Math.max(0,Math.min(500,Number(iaq)));
  const degrees=(value/500)*360;
  const color=getIaqColor(value);

  gauge.style.background=`conic-gradient(${color} 0deg ${degrees}deg, rgba(255,255,255,.16) ${degrees}deg 360deg)`;
  gauge.style.boxShadow=`0 22px 50px rgba(0,0,0,.22), 0 0 34px ${color}55, inset 0 0 0 1px rgba(255,255,255,.12)`;
}

function updateUI(d){
  latest=d;

  const status=d.status || "Loading";
  const now=new Date().toLocaleTimeString([],{
    hour:"2-digit",
    minute:"2-digit",
    second:"2-digit"
  });

  setText("dashCo2",Number(d.co2).toFixed(0));
  setText("dashPm25",Number(d.pm25).toFixed(1));
  setText("dashAqi",Number(d.aqi).toFixed(0));
  setText("dashTemp",Number(d.temperature).toFixed(1));
  setText("dashHum",Number(d.humidity).toFixed(0));

  setText("pm25PageValue",Number(d.pm25).toFixed(1));
  setText("aqiPageValue",Number(d.aqi).toFixed(0));

  setHTML("envTemp",`${Number(d.temperature).toFixed(1)}<span class="unit">°C</span>`);
  setHTML("envHumidity",`${Number(d.humidity).toFixed(1)}<span class="unit">%</span>`);
  setHTML("envCo2",`${Number(d.co2).toFixed(0)}<span class="unit">ppm</span>`);

  setText("aqiValue",Number(d.aqi).toFixed(0));
  setText("aqiLabel",`${status} Air Quality`);
  setText("aqiStatus",`● Current status: ${status}`);

  updateIaqGauge(d.aqi);
  setText("aqiMessage","Live AQI reading derived from APM10 PM2.5.");

  const pms=pm25Status(Number(d.pm25));
  [ ["pm25Status",pms], ["pm25PageBadge",pms] ].forEach(([id,val])=>{
    const el=document.getElementById(id);
    if(el){ el.className=(id==="pm25Status"?"tile-badge ":"wide-badge ")+cls(val); el.textContent=val; }
  });

  const aqiCls=cls(status);
  [ ["aqiTileBadge",status], ["aqiPageBadge",status] ].forEach(([id,val])=>{
    const el=document.getElementById(id);
    if(el){ el.className=(id==="aqiTileBadge"?"tile-badge ":"wide-badge ")+aqiCls; el.textContent=val; }
  });

  const co2Word=Number(d.co2)>=2000?"Danger":Number(d.co2)>=1000?"High":"Good";
  [ ["co2Badge",co2Word], ["envCo2Badge",co2Word] ].forEach(([id,val])=>{
    const el=document.getElementById(id);
    if(el){ el.className=(id==="co2Badge"?"tile-badge ":"wide-badge ")+cls(val==="Good"?"Good":"Unhealthy"); el.textContent=val; }
  });

  setText("deviceIp",d.ip || "--");
  setText("lastUpdate",now);
  setText("deviceState","Online");

  setText("co2Mini",`${Number(d.co2).toFixed(0)} ppm`);
  setText("aqiMini",Number(d.aqi).toFixed(0));
  setText("pm25Mini",`${Number(d.pm25).toFixed(1)} µg/m³`);
  setText("uptimeMini",`${d.uptime}s`);

  const comfort=Math.max(
    45,
    Math.min(
      96,
      100-Math.abs(d.temperature-25)*5-Math.abs(d.humidity-50)*.6
    )
  );

  setText("comfortScore",Math.round(comfort)+"%");
  setText("comfortLabel",comfort>75 ? "Very Comfortable" : comfort>60 ? "Comfortable" : "Needs Improvement");
  setText("comfortText","Temperature and humidity are within measured range.");

  updateAlerts(d);
  pushPmHistory(d);
  renderPmChart();
}

function getAlertSettingsFromInputs(){
  alertSettings={
    pm25Warn:Number(document.getElementById("setPm25Warn").value),
    pm25Danger:Number(document.getElementById("setPm25Danger").value),
    aqiWarn:Number(document.getElementById("setAqiWarn").value),
    aqiDanger:Number(document.getElementById("setAqiDanger").value),
    co2Warn:Number(document.getElementById("setCo2Warn").value),
    co2Danger:Number(document.getElementById("setCo2Danger").value),
    humMin:Number(document.getElementById("setHumMin").value),
    humMax:Number(document.getElementById("setHumMax").value),
    tempMin:Number(document.getElementById("setTempMin").value),
    tempMax:Number(document.getElementById("setTempMax").value)
  };
}

function loadAlertSettings(){
  const saved=localStorage.getItem("aerosense_alert_settings");
  if(saved){
    try{
      alertSettings={...defaultAlertSettings,...JSON.parse(saved)};
    }catch(e){
      alertSettings={...defaultAlertSettings};
    }
  }

  document.getElementById("setPm25Warn").value=alertSettings.pm25Warn;
  document.getElementById("setPm25Danger").value=alertSettings.pm25Danger;
  document.getElementById("setAqiWarn").value=alertSettings.aqiWarn;
  document.getElementById("setAqiDanger").value=alertSettings.aqiDanger;
  document.getElementById("setCo2Warn").value=alertSettings.co2Warn;
  document.getElementById("setCo2Danger").value=alertSettings.co2Danger;
  document.getElementById("setHumMin").value=alertSettings.humMin;
  document.getElementById("setHumMax").value=alertSettings.humMax;
  document.getElementById("setTempMin").value=alertSettings.tempMin;
  document.getElementById("setTempMax").value=alertSettings.tempMax;
}

function saveAlertSettings(){
  getAlertSettingsFromInputs();
  localStorage.setItem("aerosense_alert_settings",JSON.stringify(alertSettings));
  if(latest) updateAlerts(latest);
  alert("Alert settings saved.");
}

function resetAlertSettings(){
  alertSettings={...defaultAlertSettings};
  localStorage.removeItem("aerosense_alert_settings");
  loadAlertSettings();
  if(latest) updateAlerts(latest);
}

function makeAlert(icon,title,message,level){
  const levelClass=level==="Danger" ? "level-danger" :
                   level==="Warning" ? "level-warning" :
                   level==="Good" ? "level-good" :
                   "level-info";

  return `
    <div class="alert">
      <div class="alert-icon">${icon}</div>
      <div>
        <strong>${title}</strong>
        <span>${message}</span>
      </div>
      <div class="alert-level ${levelClass}">${level}</div>
    </div>
  `;
}

function updateAlerts(d){
  getAlertSettingsFromInputs();

  let h="";
  let count=0;
  let highest="Normal";

  function add(icon,title,msg,level){
    h+=makeAlert(icon,title,msg,level);
    if(level==="Warning" || level==="Danger") count++;
    if(level==="Danger") highest="Danger";
    else if(level==="Warning" && highest!=="Danger") highest="Warning";
  }

  if(Number(d.pm25)>=alertSettings.pm25Danger){
    add("🚨","PM2.5 danger level","PM2.5 is "+d.pm25+" µg/m³. Consider filtration and ventilation.","Danger");
  }else if(Number(d.pm25)>=alertSettings.pm25Warn){
    add("⚠️","PM2.5 warning","PM2.5 is "+d.pm25+" µg/m³. Air quality is becoming unhealthy.","Warning");
  }

  if(Number(d.aqi)>=alertSettings.aqiDanger){
    add("🛑","AQI danger level","AQI is "+Number(d.aqi).toFixed(0)+". Air quality is unhealthy.","Danger");
  }else if(Number(d.aqi)>=alertSettings.aqiWarn){
    add("⚠️","AQI warning","AQI is "+Number(d.aqi).toFixed(0)+". Air quality needs attention.","Warning");
  }

  if(Number(d.co2)>=alertSettings.co2Danger){
    add("🫁","CO2 danger level","CO2 is "+Number(d.co2).toFixed(0)+" ppm. Improve ventilation immediately.","Danger");
  }else if(Number(d.co2)>=alertSettings.co2Warn){
    add("💨","CO2 warning","CO2 is "+Number(d.co2).toFixed(0)+" ppm. Ventilation may be low.","Warning");
  }

  if(Number(d.humidity)<alertSettings.humMin){
    add("💧","Low humidity","Humidity is "+Number(d.humidity).toFixed(0)+"%. Air may feel dry.","Warning");
  }else if(Number(d.humidity)>alertSettings.humMax){
    add("💦","High humidity","Humidity is "+Number(d.humidity).toFixed(0)+"%. Risk of discomfort or moisture buildup.","Warning");
  }

  if(Number(d.temperature)<alertSettings.tempMin){
    add("❄️","Low temperature","Temperature is "+Number(d.temperature).toFixed(1)+" °C. Room is below comfort limit.","Warning");
  }else if(Number(d.temperature)>alertSettings.tempMax){
    add("🔥","High temperature","Temperature is "+Number(d.temperature).toFixed(1)+" °C. Room is above comfort limit.","Warning");
  }

  if(h===""){
    h+=makeAlert("✅","All readings normal","PM2.5, AQI, CO2, temperature and humidity are within the configured limits.","Good");
  }

  h+=makeAlert("📡","Device online","ESP32 webserver is serving live readings from SCD40 and APM10.","Info");

  document.getElementById("alertsBox").innerHTML=h;
  setText("activeAlertCount",count);
  setText("highestAlertLevel",highest);
  setText("alertLastCheck",new Date().toLocaleTimeString([],{
    hour:"2-digit",
    minute:"2-digit",
    second:"2-digit"
  }));
}

async function fetchReadings(){
  try{
    const r=await fetch("/api/readings");
    const d=await r.json();
    updateUI(d);
  }catch(e){
    setText("deviceState","Offline");
  }
}

function addLog(d=latest){
  if(!d)return;

  const row=document.createElement("tr");
  const now=new Date().toLocaleTimeString([],{
    hour:"2-digit",
    minute:"2-digit",
    second:"2-digit"
  });

  row.innerHTML=`
    <td>${now}</td>
    <td>${Number(d.co2).toFixed(0)}</td>
    <td>${Number(d.aqi).toFixed(0)}</td>
    <td>${Number(d.pm25).toFixed(1)}</td>
    <td>${Number(d.temperature).toFixed(1)}°C</td>
    <td>${Number(d.humidity).toFixed(1)}%</td>
  `;

  document.getElementById("logBody").prepend(row);
  updateRecordCount();
}

function updateRecordCount(){
  setText("recordCount",document.querySelectorAll("#logBody tr").length);
}

function startLogger(){
  if(loggerTimer)return;

  const interval=Number(document.getElementById("loggingInterval").value);
  const s=document.getElementById("loggerStatus");

  s.classList.add("running");
  s.innerHTML='<span class="logger-dot"></span> Logger Running';

  loggerTimer=setInterval(()=>addLog(),interval);
}

function stopLogger(){
  if(loggerTimer){
    clearInterval(loggerTimer);
    loggerTimer=null;
  }

  const s=document.getElementById("loggerStatus");
  s.classList.remove("running");
  s.innerHTML='<span class="logger-dot"></span> Logger Stopped';
}

function clearLogs(){
  if(confirm("Clear all logged records?")){
    document.getElementById("logBody").innerHTML="";
    updateRecordCount();
  }
}

function exportExcel(){
  const table=document.querySelector("#page-history table");

  let html="<html><head><meta charset='UTF-8'></head><body><table border='1'><tr><th colspan='6'>IoT CO2 and Air Quality Monitoring Data Log</th></tr>";

  table.querySelectorAll("tr").forEach(r=>{
    html+="<tr>";
    r.querySelectorAll("th,td").forEach(c=>{
      html+=`<td>${c.innerText}</td>`;
    });
    html+="</tr>";
  });

  html+="</table></body></html>";

  const blob=new Blob([html],{
    type:"application/vnd.ms-excel"
  });

  const name=(document.getElementById("exportFileName").value || "air_quality_log").replace(/[^a-z0-9_-]/gi,"_");

  const a=document.createElement("a");
  a.href=URL.createObjectURL(blob);
  a.download=name+".xls";
  a.click();
}

function pushPmHistory(d){
  pmHistory.push({
    time:new Date(),
    label:new Date().toLocaleTimeString([],{
      hour:"2-digit",
      minute:"2-digit"
    }),
    pm25:Number(d.pm25)
  });

  if(pmHistory.length>80){
    pmHistory.shift();
  }
}

function yVal(v,max){
  return 394-(v/max)*(394-34);
}

function path(points){
  if(!points.length)return "";

  let d=`M${points[0].x},${points[0].y}`;

  for(let i=1;i<points.length;i++){
    let p=points[i-1];
    let c=points[i];
    let m=(p.x+c.x)/2;
    d+=` C${m},${p.y} ${m},${c.y} ${c.x},${c.y}`;
  }

  return d;
}

function setPmRange(k,b){
  document.querySelectorAll(".range-btn").forEach(x=>x.classList.remove("active"));
  b.classList.add("active");
  renderPmChart();
}

function renderPmChart(){
  const data=pmHistory.length<2
    ? Array.from({length:30},()=>({label:"--",pm25:0}))
    : pmHistory.slice(-30);

  const max=Math.max(1,...data.map(x=>x.pm25))*1.15;

  const pts=data.map((d,i)=>{
    let x=24+(i/(data.length-1))*852;
    return {
      ...d,
      x,
      y25:yVal(d.pm25,max)
    };
  });

  const p25=path(pts.map(p=>({x:p.x,y:p.y25})));

  const line=document.getElementById("pm25Line");
  if(line)line.setAttribute("d",p25);

  const a25=document.getElementById("pm25Area");
  if(a25)a25.setAttribute("d",`${p25} L876,394 L24,394 Z`);

  setupHover(pts);
}

function setupHover(points){
  const chart=document.getElementById("pmChart");
  if(!chart)return;

  const svg=document.getElementById("pmSvg");
  const tip=document.getElementById("pmTooltip");

  chart.onmousemove=e=>{
    const r=svg.getBoundingClientRect();
    const x=((e.clientX-r.left)/r.width)*900;

    let n=points[0];
    let m=Math.abs(points[0].x-x);

    points.forEach(p=>{
      let dd=Math.abs(p.x-x);
      if(dd<m){
        m=dd;
        n=p;
      }
    });

    const hl=document.getElementById("hoverLine");
    hl.setAttribute("x1",n.x);
    hl.setAttribute("x2",n.x);

    const hp=document.getElementById("hoverPm25");
    hp.setAttribute("cx",n.x);
    hp.setAttribute("cy",n.y25);

    tip.innerHTML=`
      <strong>${n.label}</strong>
      <div class="tooltip-row">
        <span class="tooltip-label"><span class="tooltip-dot" style="--dot:#f97316"></span>PM2.5</span>
        <b>${n.pm25}</b>
      </div>
    `;

    tip.style.left=(n.x/900*r.width)+"px";
    tip.style.top=Math.max(80,(n.y25/430*r.height))+"px";

    chart.classList.add("active-hover");
    tip.classList.add("show");
  };

  chart.onmouseleave=()=>{
    chart.classList.remove("active-hover");
    tip.classList.remove("show");
  };
}

window.addEventListener("load",()=>{
  loadAlertSettings();
});

setInterval(fetchReadings,2000);
fetchReadings();
renderPmChart();
</script>

</body>
</html>
)rawliteral";

#endif
