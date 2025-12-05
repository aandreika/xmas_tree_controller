// Auto-generated. Do not edit.
#pragma once

static const char INDEX_HTML[] = R"HTML(
<!doctype html>
<html>
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<title>🎄 Xmas Tree Lights Controller</title>

<style>
  :root{
    --bg-top: #021428;
    --bg-bottom: #052a1f;
    --panel: rgba(255,255,255,0.05);
    --accent: #ffd47a;
    --text: #eef8ff;
    --muted: #9fc2e6;
  }
  html,body { height:100%; margin:0; font-family: system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial; color:var(--text); }
  body {
    background: linear-gradient(180deg, var(--bg-top) 0%, #06314a 45%, var(--bg-bottom) 100%);
    overflow:hidden;
  }

  /* tree silhouette */
  .tree {
    position: absolute;
    left: 50%;
    top: 6%;
    transform: translateX(-50%);
    width: 56vmin;
    max-width: 840px;
    opacity: 0.22;
    pointer-events:none;
    z-index:0;
  }

  /* logo top-right - external file */
  img.logo {
    position: absolute;
    right: 18px;
    top: 12px;
    width: 220px;
    height: auto;
    z-index:40;
    pointer-events:none;
    opacity: 0.98;
  }

  /* UI panel */
  .ui {
    position: absolute;
    left: 20px;
    top: 20px;
    width: min(560px, 94vw);
    background: linear-gradient(180deg, rgba(255,255,255,0.03), rgba(255,255,255,0.02));
    border-radius: 12px;
    padding: 16px;
    box-shadow: 0 8px 30px rgba(0,0,0,0.6);
    z-index: 30;
    box-sizing: border-box;
  }
  h1 { margin:0 0 6px 0; font-size:20px; display:flex; align-items:center; gap:10px; }
  .row { display:flex; gap:8px; align-items:center; margin:8px 0; flex-wrap:wrap; }
  .controls { display:flex; gap:8px; align-items:center; flex-wrap:wrap; }

  button { background:var(--accent); border:none; padding:8px 12px; border-radius:8px; cursor:pointer; color:#2b2b2b; font-weight:600; }
  label { min-width:70px; display:inline-block; }

  /* make selects readable when dropdown opens: white background and dark option text */
  select, input[type="number"], input[type="range"] {
    padding:6px 8px; border-radius:6px; border:none;
    background: #ffffff;
    color: #14211e;
    font-weight:600;
  }
  select option { color:#14211e; background:#ffffff; }

  .small { font-size:13px; color: var(--muted); }
  /* panel taller: 20% taller than before (was ~46vh) */
  .stripes { margin-top:8px; display:block; max-height: 60vh; overflow:auto; padding-right:6px; }
  .stripe { background: rgba(255,255,255,0.02); padding:10px; border-radius:8px; margin-bottom:8px; display:block; }
  .params { display:flex; gap:8px; flex-wrap:wrap; margin-top:8px; }

  /* Snowflakes: fixed fall + sway (two animations combined correctly) */
  .snowflake {
    position: fixed;
    top: -10px;
    color: #ffffff;
    opacity: 0.85;
    user-select: none;
    pointer-events: none;
    z-index: 20;
    animation-name: fall, sway;
    animation-iteration-count: infinite, infinite;
    animation-timing-function: linear, ease-in-out;
  }
  @keyframes fall {
    from { transform: translateY(-10vh); }
    to   { transform: translateY(110vh); }
  }
  @keyframes sway {
    0% { transform: translateX(0); }
    50% { transform: translateX(18px); }
    100% { transform: translateX(0); }
  }

  .hint { margin-top:8px; font-size:12px; color:var(--muted); }

  @media (max-width:560px) {
    img.logo{ width:160px; height:auto; right:8px; top:8px; }
    .ui { left:8px; top:8px; width:calc(100% - 16px); padding:10px; }
    .stripes { max-height: 48vh; }
  }

  /* hide .hidden via class */
  .hidden { display:none !important; }
</style>
</head>
<body>
  <!-- background tree silhouette -->
  <svg class="tree" viewBox="0 0 600 800" preserveAspectRatio="xMidYMin meet" aria-hidden="true">
    <g transform="translate(0,20)">
      <polygon fill="#063b2b" points="300,15 80,300 520,300"/>
      <polygon fill="#084d37" points="300,130 110,400 490,400"/>
      <polygon fill="#0a5f45" points="300,260 150,550 450,550"/>
      <rect x="270" y="550" width="60" height="120" fill="#3b2b1a"/>
      <circle cx="300" cy="200" r="6" fill="#ffd47a" opacity="0.9"/>
      <circle cx="230" cy="310" r="5" fill="#ff7aa3" opacity="0.9"/>
      <circle cx="360" cy="350" r="5" fill="#8ef0ff" opacity="0.9"/>
    </g>
  </svg>

  <!-- logo as separate file served by /logo.svg -->
  <img class="logo" src="logo.svg" alt="logo">

  <div class="ui" role="main" aria-label="Xmas Tree Lights Controller">
    <h1>🎄 Xmas Tree Lights Controller</h1>

    <div class="row controls">
      <button id="btnToggle">Toggle ALL ON/OFF</button>
      <div id="globalState" class="small">Loading...</div>
    </div>

    <div class="row controls">
      <label for="modeSelect">Mode:</label>
      <select id="modeSelect">
        <option value="steady">Steady</option>
        <option value="blink_all">Blink (all)</option>
        <option value="chase">Chase</option>
        <option value="fade">Fade</option>
        <option value="twinkle">Twinkle</option>
        <option value="custom">Custom (per-stripe)</option>
      </select>
    </div>

    <div class="row controls">
      <label for="speed">Speed</label>
      <input id="speed" type="range" min="1" max="100" value="50">
      <div id="speedVal" class="small">50%</div>
    </div>

    <div id="customArea" class="hidden">
      <h3 class="small">Custom per-stripe settings</h3>
      <div id="stripes" class="stripes"></div>
      <div class="row controls">
        <button id="btnApplyCustom">Apply Custom</button>
      </div>
    </div>

    <div class="hint">
      Tip: choose a standard mode and adjust Speed. Use Custom to configure each stripe (blink/glow/on/off). When editing, the UI will not auto-refresh for 1.5s to avoid interfering with changes.
    </div>
  </div>

<script>
const NUM = 6;
let isSending = false;
let lastSentAt = 0;
let uiLockUntil = 0; // timestamp (ms) until which auto-refresh is suppressed

function nowMs() { return Date.now(); }

/* Build stripe controls */
function makeStripeControls(i) {
  const div = document.createElement('div');
  div.className = 'stripe';
  div.id = 'stripe'+i;
  div.innerHTML = `
    <strong>Stripe ${i+1}</strong>
    <div style="display:flex; gap:8px; align-items:center; margin-top:6px;">
      <label>Mode:</label>
      <select class="mode">
        <option value="off">Always off</option>
        <option value="on">Always on</option>
        <option value="blink">Blink</option>
        <option value="glow">Glow</option>
      </select>
      <div style="flex:1"></div>
    </div>
    <div class="params hidden">
      <label>Freq(Hz)</label><input type="number" class="freq" value="1" step="0.1" min="0.01" style="width:100px">
      <label>Phase(deg)</label><input type="number" class="phase" value="0" min="0" max="360" style="width:100px">
      <label>Duty(%)</label><input type="number" class="duty" value="50" min="0" max="100" style="width:100px">
      <label>Max(%)</label><input type="number" class="maxb" value="100" min="0" max="100" style="width:100px">
    </div>
  `;

  const sel = div.querySelector('.mode');
  const params = div.querySelector('.params');

  // When user interacts, lock auto-refresh briefly to avoid flicker
  function lockUI() {
    uiLockUntil = nowMs() + 1500; // suppress refresh for 1.5s
  }

  sel.addEventListener('change', (e)=>{
    const v = e.target.value;
    if (v === 'blink' || v === 'glow') params.classList.remove('hidden'); else params.classList.add('hidden');
    lockUI();
    // do not auto-send on every mode change to avoid race; user can 'Apply Custom' explicitly
  });

  div.querySelectorAll('.params input').forEach(inp=>{
    inp.addEventListener('input', ()=> {
      lockUI();
    });
  });

  return div;
}

/* Send settings (called when user presses Apply or changes top-level mode/speed) */
function sendSettings() {
  const mode = document.getElementById('modeSelect').value;
  const speedVal = parseInt(document.getElementById('speed').value || "50");
  const payload = {
    mode: mode,
    speed: speedVal,
    custom: gatherCustom()
  };
  isSending = true;
  fetch('/api/set', {
    method: 'POST',
    headers: {'Content-Type':'application/json'},
    body: JSON.stringify(payload)
  }).then(r=>r.text())
    .then(t=>{
      lastSentAt = nowMs();
      isSending = false;
      // small delay then sync
      setTimeout(refreshStatus, 300);
    }).catch(e=> { console.warn('set error', e); isSending = false; });
}

/* Debounced apply for 'Apply Custom' button */
function sendSettingsDebounced() {
  // We rely on explicit Apply button now; this function kept for compatibility
  sendSettings();
}

/* Gather custom array from UI */
function gatherCustom() {
  const arr = [];
  for (let i=0;i<NUM;i++){
    const div = document.getElementById('stripe'+i);
    const mode = div.querySelector('.mode').value;
    const params = {};
    if (mode === 'blink' || mode === 'glow') {
      params.freq = parseFloat(div.querySelector('.freq').value) || 1;
      params.phase = parseFloat(div.querySelector('.phase').value) || 0;
      params.duty = parseFloat(div.querySelector('.duty').value) || 50;
      params.maxb = parseFloat(div.querySelector('.maxb').value) || 100;
    }
    arr.push({mode, params});
  }
  return arr;
}

/* Refresh UI from server, but skip while user is interacting */
function refreshStatus(){
  // Respect UI lock
  if (nowMs() < uiLockUntil) return;

  fetch('/api/status').then(r=>{
    if(!r.ok) throw new Error("status failed");
    return r.json();
  }).then(json=>{
    document.getElementById('globalState').innerText = json.global_on ? "Global: ON" : "Global: OFF";

    // Update top-level mode & speed only when not editing custom
    const modeSelect = document.getElementById('modeSelect');
    if (modeSelect !== document.activeElement) {
      modeSelect.value = json.mode || 'steady';
    }
    // Speed should be shown always, but disable when custom mode active
    document.getElementById('speed').value = json.speed || 50;
    document.getElementById('speedVal').innerText = (json.speed||50) + '%';
    document.getElementById('customArea').classList.toggle('hidden', json.mode !== 'custom');

    if (json.custom && Array.isArray(json.custom)) {
      for (let i=0;i<NUM;i++){
        const div = document.getElementById('stripe'+i);
        const s = json.custom[i] || {mode:'off', params:{}};
        // Only update field if user not focused inside it
        const sel = div.querySelector('.mode');
        if (document.activeElement !== sel) sel.value = s.mode || 'off';

        if (s.params) {
          const f = div.querySelector('.freq'); if (f && document.activeElement !== f) f.value = s.params.freq || 1;
          const p = div.querySelector('.phase'); if (p && document.activeElement !== p) p.value = s.params.phase || 0;
          const d = div.querySelector('.duty'); if (d && document.activeElement !== d) d.value = s.params.duty || 50;
          const m = div.querySelector('.maxb'); if (m && document.activeElement !== m) m.value = s.params.maxb || 100;
        }
        // update params visibility without triggering lock
        const params = div.querySelector('.params');
        if (s.mode === 'blink' || s.mode === 'glow') params.classList.remove('hidden'); else params.classList.add('hidden');
      }
    }
  }).catch(e=>{
    // ignore transient errors
    // console.log('refresh error', e);
  });
}

/* Build UI on load */
window.addEventListener('load', ()=>{
  const stripesDiv = document.getElementById('stripes');
  for (let i=0;i<NUM;i++) stripesDiv.appendChild(makeStripeControls(i));

  const modeSelect = document.getElementById('modeSelect');
  const customArea = document.getElementById('customArea');

  modeSelect.addEventListener('change', ()=>{
    customArea.classList.toggle('hidden', modeSelect.value !== 'custom');
    // if switching to custom, we avoid using speed - server will ignore speed for custom handling
    sendSettings(); // explicit commit
  });

  document.getElementById('btnToggle').addEventListener('click', ()=>{
    fetch('/api/toggle').then(()=> {
      // after toggle, refresh UI shortly
      setTimeout(refreshStatus, 200);
    });
  });

  document.getElementById('btnApplyCustom').addEventListener('click', ()=> {
    // user explicitly applies custom params
    sendSettings();
  });

  const speedSlider = document.getElementById('speed');
  const speedVal = document.getElementById('speedVal');
  speedSlider.addEventListener('input', ()=> {
    speedVal.innerText = speedSlider.value + '%';
  });
  // Only send speed change when not in custom mode
  speedSlider.addEventListener('change', ()=> {
    if (document.getElementById('modeSelect').value !== 'custom') sendSettings();
  });

  // Start periodic refresh but honor uiLockUntil
  refreshStatus();
  setInterval(()=> {
    if (nowMs() - lastSentAt < 400) return; // don't refresh immediately after sending
    refreshStatus();
  }, 1200);
});

/* Snow creation - give each snowflake its own durations */
(function createSnow(){
  const n = 40;
  for (let i=0;i<n;i++) {
    const el = document.createElement('div');
    el.className = 'snowflake';
    el.style.left = (Math.random()*100) + 'vw';
    const size = 8 + Math.random()*18;
    el.style.fontSize = size + 'px';
    el.style.opacity = 0.4 + Math.random()*0.8;
    const delay = Math.random()*10;
    const fallDuration = 8 + Math.random()*12;    // seconds
    const swayDuration = 2 + Math.random()*4;
    el.style.animationDelay = delay + 's, ' + delay + 's';
    el.style.animationDuration = fallDuration + 's, ' + swayDuration + 's';
    el.innerText = '❆';
    document.body.appendChild(el);
  }
})();
</script>
</body>
</html>

)HTML";

static const char LOGO_SVG[] = R"SVG(
<?xml version="1.0" encoding="UTF-8" standalone="no"?>
<svg
   viewBox="0 0 800 640"
   width="800"
   height="640"
   version="1.1"
   id="svg83"
   sodipodi:docname="logo.svg"
   inkscape:version="1.4.2 (f4327f4, 2025-05-13)"
   xmlns:inkscape="http://www.inkscape.org/namespaces/inkscape"
   xmlns:sodipodi="http://sodipodi.sourceforge.net/DTD/sodipodi-0.dtd"
   xmlns="http://www.w3.org/2000/svg"
   xmlns:svg="http://www.w3.org/2000/svg">
  <sodipodi:namedview
     id="namedview83"
     pagecolor="#ffffff"
     bordercolor="#000000"
     borderopacity="0.25"
     inkscape:showpageshadow="2"
     inkscape:pageopacity="0.0"
     inkscape:pagecheckerboard="0"
     inkscape:deskcolor="#d1d1d1"
     inkscape:zoom="0.7581159"
     inkscape:cx="-34.955077"
     inkscape:cy="369.9962"
     inkscape:window-width="1920"
     inkscape:window-height="1111"
     inkscape:window-x="-9"
     inkscape:window-y="-9"
     inkscape:window-maximized="1"
     inkscape:current-layer="g83" />
  <desc
     id="desc1">Logo_INFN_GE_10x8.dxf - scale = 0.529796, origin = (0.000000, 0.000000), method = auto</desc>
  <defs
     id="defs4">
    <marker
       id="DistanceX"
       orient="auto"
       refX="0"
       refY="0"
       style="overflow:visible">
      <path
         d="M 3,-3 -3,3 M 0,-5 V 5"
         style="stroke:#000000;stroke-width:0.5"
         id="path1" />
    </marker>
    <pattern
       id="Hatch"
       patternUnits="userSpaceOnUse"
       width="8"
       height="8"
       x="0"
       y="0">
      <path
         d="M8 4 l-4,4"
         stroke="#000000"
         stroke-width="0.25"
         linecap="square"
         id="path2" />
      <path
         d="M6 2 l-4,4"
         stroke="#000000"
         stroke-width="0.25"
         linecap="square"
         id="path3" />
      <path
         d="M4 0 l-4,4"
         stroke="#000000"
         stroke-width="0.25"
         linecap="square"
         id="path4" />
    </pattern>
    <symbol
       id="*MODEL_SPACE" />
    <symbol
       id="*PAPER_SPACE" />
  </defs>
  <g
     inkscape:groupmode="layer"
     inkscape:label="0"
     id="g4" />
  <g
     inkscape:groupmode="layer"
     inkscape:label="SILKSCREEN_TOP"
     id="g83">
    <path
       d="M 680.33329,47.093768 124.95806,131.91205"
       style="fill:none;stroke:#000000"
       id="path5" />
    <path
       d="M 680.33329,56.681918 130.12088,168.05198"
       style="fill:none;stroke:#000000"
       id="path6" />
    <path
       d="M 678.85815,66.270078 137.49641,203.45442"
       style="fill:none;stroke:#000000"
       id="path7" />
    <path
       d="M 682.54592,74.383178 152.2474,241.06949"
       style="fill:none;stroke:#000000"
       id="path8" />
    <path
       d="m 695.68609,57.903058 -11.73433,5.47603 37.28917,20.60029 36.7676,-20.0788 -8.60518,-7.56213"
       style="fill:none;stroke:#000000"
       id="path9" />
    <path
       d="m 695.94687,62.075258 0.27915,-1.48113 0.27931,-1.48121 0.27947,-1.48121 0.27986,-1.48128 0.28025,-1.48137 0.28089,-1.48152 0.28159,-1.4816 0.28238,-1.48176 0.28325,-1.482 0.28428,-1.48215 0.1337,-0.69382 0.13544,-0.69342 0.13866,-0.69279 0.1434,-0.69161 0.14955,-0.69011 0.15727,-0.6883 0.16642,-0.68593 0.17706,-0.68333 0.1892,-0.68026 0.20284,-0.67687 0.0912,-0.28814 0.0943,-0.28719 0.0974,-0.28616 0.10083,-0.28499 0.10437,-0.28356 0.10832,-0.28191 0.11226,-0.28018 0.1166,-0.27812 0.12108,-0.27608 0.12574,-0.27379 0.24557,-0.50075 0.26055,-0.49318 0.27355,-0.48657 0.28459,-0.48081 0.29381,-0.47615 0.30107,-0.47229 0.30635,-0.46954 0.30981,-0.46772 0.31124,-0.46677 0.31084,-0.46686 0.4384,-0.66535 0.43445,-0.6671 0.43098,-0.66851 0.42847,-0.66969 0.42649,-0.6704 0.42538,-0.6708 0.42484,-0.67095 0.42515,-0.67072 0.4261,-0.67017 0.42783,-0.66922 0.21844,-0.33993 0.21893,-0.33961 0.21947,-0.3393 0.21995,-0.33915 0.22026,-0.33898 0.22065,-0.33875 0.22082,-0.33867 0.22105,-0.33859 0.2212,-0.33844 0.22121,-0.33851"
       style="fill:none;stroke:#000000"
       id="path10" />
    <path
       d="m 710.81035,22.699988 7.56213,-5.73681"
       style="fill:none;stroke:#000000"
       id="path11" />
    <path
       d="m 749.40335,56.338448 0.52149,8.08369 -18.7749,7.82291 -18.51427,1.56454 -16.6888,-11.73433"
       style="fill:none;stroke:#000000"
       id="path12" />
    <path
       d="m 683.95176,63.379088 16.16731,27.64094 21.38256,11.734332 24.51179,-10.952072 11.99511,-27.90171"
       style="fill:none;stroke:#000000"
       id="path13" />
    <path
       d="m 721.50163,102.75436 -0.2607,-18.774982"
       style="fill:none;stroke:#000000"
       id="path14" />
    <path
       d="m 700.11907,91.020028 -1.04305,197.919302 23.72944,11.73441 23.99023,-13.82051 -0.78227,-195.050942"
       style="fill:none;stroke:#000000"
       id="path15" />
    <path
       d="m 721.50163,102.75436 1.30383,197.91938"
       style="fill:none;stroke:#000000"
       id="path16" />
    <path
       d="m 702.72674,107.96961 -0.26079,15.90652 12.2559,7.56221 1.04305,-18.25349 z"
       style="fill:none;stroke:#000000"
       id="path17" />
    <path
       d="m 718.37248,16.963178 0.28309,0.0325 0.28302,0.0326 0.28285,0.033 0.28262,0.0333 0.28246,0.0339 0.28215,0.0345 0.28167,0.0354 0.28128,0.0363 0.28081,0.0375 0.28017,0.0387 0.54364,0.0789 0.54222,0.0821 0.54167,0.0833 0.54214,0.0827 0.54355,0.0799 0.54593,0.0751 0.54923,0.0684 0.55357,0.0597 0.55878,0.0489 0.565,0.0362 0.38432,0.017 0.38573,0.0143 0.38534,0.0154 0.38313,0.0206 0.37911,0.0298 0.37328,0.0429 0.36563,0.0599 0.35617,0.081 0.34482,0.10588 0.33173,0.13472 0.311,0.16264 0.29784,0.1907 0.28616,0.21545 0.27561,0.23666 0.26638,0.25463 0.25841,0.26906 0.2518,0.28018 0.24635,0.28774 0.24226,0.29208 0.23942,0.29295 0.36657,0.44848 0.36343,0.44312 0.36098,0.43856 0.35917,0.43477 0.35798,0.43169 0.35735,0.42949 0.35751,0.42791 0.35822,0.4272 0.35964,0.4272 0.36162,0.42799 0.1888,0.22309 0.18889,0.22389 0.18825,0.22499 0.18676,0.22649 0.18479,0.22831 0.18202,0.23051 0.17856,0.23303 0.17438,0.23595 0.16957,0.23918 0.16398,0.24281 0.11462,0.17761 0.11171,0.17951 0.10911,0.18108 0.10682,0.18257 0.10477,0.18384 0.10319,0.18479 0.10185,0.18573 0.10083,0.18621 0.10004,0.18676 0.0997,0.18683 0.25676,0.48207 0.25597,0.48231 0.25503,0.48254 0.25376,0.48301 0.25219,0.48373 0.25038,0.48459 0.24817,0.48554 0.24588,0.48679 0.24312,0.48806 0.24013,0.48964 0.32448,0.67482 0.31825,0.67781 0.31211,0.68089 0.30587,0.6838 0.29973,0.68664 0.29342,0.68941 0.28719,0.692 0.28096,0.6946 0.27466,0.69705 0.26835,0.69941 0.26851,0.71928 0.26212,0.72149 0.25589,0.72377 0.24999,0.72575 0.24422,0.72779 0.23871,0.72961 0.23351,0.73126 0.22846,0.73292 0.22365,0.73441 0.21908,0.73576 0.16255,0.55672 0.16004,0.55752 0.15727,0.55814 0.15451,0.55901 0.15168,0.55972 0.1486,0.56051 0.14553,0.56129 0.14229,0.56209 0.13891,0.56287 0.13559,0.56374 0.0527,0.22373 0.0523,0.22381 0.0519,0.22389 0.0514,0.22397 0.0511,0.22412 0.0508,0.22413 0.0506,0.2242 0.0504,0.22428 0.0503,0.2242 0.0503,0.22429"
       style="fill:none;stroke:#000000"
       id="path18" />
    <path
       d="m 728.54228,114.2279 0.26078,16.94966 11.73433,-6.25838 v -17.99263 z"
       style="fill:none;stroke:#000000"
       id="path19" />
    <path
       d="m 728.28149,190.63155 12.51668,-6.77978 -0.52156,-17.21044 -11.73433,6.51908"
       style="fill:none;stroke:#000000"
       id="path20" />
    <path
       d="m 714.72185,172.37814 v 17.21036 l -12.51668,-6.25829 0.52157,-16.94958 z"
       style="fill:none;stroke:#000000"
       id="path21" />
    <path
       d="m 703.24822,224.0093 -0.78227,16.68888 11.99512,7.04056 0.52148,-17.99262 z"
       style="fill:none;stroke:#000000"
       id="path22" />
    <path
       d="m 728.28149,230.52838 v 17.47115 l 12.2559,-6.77987 -0.26078,-17.47114 z"
       style="fill:none;stroke:#000000"
       id="path23" />
    <path
       d="m 699.07602,271.20748 -25.81554,15.64575 50.06655,28.4232 47.45888,-27.38015 -23.99022,-15.90653"
       style="fill:none;stroke:#000000"
       id="path24" />
    <path
       d="m 673.26048,286.85323 18.25341,24.51179 30.77009,16.16731 38.8537,-22.6864 9.64823,-16.94965"
       style="fill:none;stroke:#000000"
       id="path25" />
    <path
       d="m 722.28398,327.53233 1.04305,-12.2559"
       style="fill:none;stroke:#000000"
       id="path26" />
    <path
       d="m 691.51389,311.36502 -1.96123,258.65181 31.7146,21.389 30.9771,-19.9139 0.36879,-261.46157"
       style="fill:none;stroke:#000000"
       id="path27" />
    <path
       d="m 722.28398,327.53233 -1.01672,263.8735"
       style="fill:none;stroke:#000000"
       id="path28" />
    <path
       d="m 689.16701,550.74573 -33.89924,22.4256 67.01621,52.935 67.2769,-51.8919 -37.02838,-25.8156"
       style="fill:none;stroke:#000000"
       id="path29" />
    <path
       d="m 700.11907,344.2212 0.26078,16.94958 12.77738,7.30143 -0.26078,-17.99271 z"
       style="fill:none;stroke:#000000"
       id="path30" />
    <path
       d="m 734.53987,351.26177 v 17.21044 l 12.5166,-6.51908 -0.78227,-17.99271 z"
       style="fill:none;stroke:#000000"
       id="path31" />
    <path
       d="m 698.55446,417.4957 -1.04305,17.47114 13.82051,7.30135 v -17.21036 z"
       style="fill:none;stroke:#000000"
       id="path32" />
    <path
       d="m 732.45369,424.79705 v 16.68887 l 13.03816,-6.51908 0.26079,-17.47114 z"
       style="fill:none;stroke:#000000"
       id="path33" />
    <path
       d="m 698.55446,504.06915 0.26078,17.47114 11.73433,6.77978 0.52156,-18.25341 z"
       style="fill:none;stroke:#000000"
       id="path34" />
    <path
       d="m 732.71447,510.84893 0.78227,17.99271 11.99511,-7.82292 0.26079,-16.94957 z"
       style="fill:none;stroke:#000000"
       id="path35" />
    <path
       d="M 238.23329,538.30213 V 423.58254 h 15.859 v 114.71959 z"
       style="fill:none;stroke:#000000"
       id="path36" />
    <path
       d="M 281.80464,538.30213 V 423.58254 h 16.26775 l 62.94546,90.06972 v -90.06972 h 15.20499 v 114.71959 h -16.26775 l -62.94546,-90.14805 v 90.14805 z"
       style="fill:none;stroke:#000000"
       id="path37" />
    <path
       d="M 403.7717,538.30213 V 423.58254 h 80.84822 v 13.53781 h -64.98923 v 35.52707 h 56.24222 v 13.53789 h -56.24222 v 52.11682 z"
       style="fill:none;stroke:#000000"
       id="path38" />
    <path
       d="m 728.54228,173.16041 -0.007,0.51092 -0.007,0.51092 -0.007,0.51093 -0.007,0.51092 -0.007,0.51084 -0.007,0.51092 -0.007,0.51092 -0.007,0.51093 -0.007,0.51084 -0.007,0.51092 -0.0116,0.81223 -0.012,0.81222 -0.0122,0.8123 -0.0124,0.81223 -0.0126,0.81222 -0.0128,0.81223 -0.0128,0.81222 -0.013,0.81223 -0.013,0.81222 -0.013,0.81222 -0.007,0.42397 -0.007,0.42397 -0.007,0.42397 -0.007,0.42397 -0.007,0.42396 -0.007,0.42405 -0.007,0.42397 -0.007,0.42397 -0.007,0.42397 -0.007,0.42396"
       style="fill:none;stroke:#000000"
       id="path39" />
    <path
       d="m 412.47305,599.49083 -0.17012,0.075 -0.1702,0.074 -0.17028,0.074 -0.17044,0.074 -0.1706,0.074 -0.17075,0.073 -0.17115,0.072 -0.17138,0.072 -0.1717,0.071 -0.17218,0.07 -0.17934,0.072 -0.1799,0.07 -0.18029,0.069 -0.18077,0.068 -0.18116,0.067 -0.18148,0.066 -0.18194,0.065 -0.18235,0.064 -0.18265,0.063 -0.18298,0.062 -0.1907,0.063 -0.19101,0.062 -0.19133,0.062 -0.19149,0.061 -0.1918,0.06 -0.19188,0.06 -0.19204,0.059 -0.1922,0.059 -0.1922,0.059 -0.19227,0.058"
       style="fill:none;stroke:#000000"
       id="path40" />
    <path
       d="m 407.03447,601.48693 -0.19275,0.05 -0.19275,0.05 -0.1929,0.049 -0.19299,0.049 -0.19322,0.048 -0.19346,0.047 -0.19369,0.045 -0.19409,0.044 -0.19441,0.042 -0.19487,0.04 -0.18786,0.037 -0.18834,0.035 -0.18873,0.033 -0.18912,0.031 -0.18936,0.029 -0.18967,0.027 -0.18999,0.025 -0.19023,0.023 -0.19038,0.021 -0.19062,0.019 -0.18494,0.017 -0.18503,0.015 -0.18518,0.013 -0.18526,0.012 -0.18541,0.01 -0.18542,0.01 -0.18558,0.01 -0.18557,0.01 h -0.18558 -0.18565 -0.23004 -0.23003 l -0.23004,-0.01 -0.22996,-0.01 -0.2298,-0.01 -0.2298,-0.012 -0.22964,-0.014 -0.22949,-0.017 -0.22925,-0.019 -0.22917,-0.022 -0.21797,-0.023 -0.21774,-0.025 -0.2175,-0.027 -0.21719,-0.029 -0.21687,-0.031 -0.21656,-0.034 -0.21616,-0.036 -0.21569,-0.038 -0.21537,-0.041 -0.21482,-0.043 -0.20616,-0.044 -0.20559,-0.046 -0.20513,-0.048 -0.20449,-0.051 -0.20395,-0.053 -0.20331,-0.055 -0.2026,-0.058 -0.2019,-0.06 -0.20118,-0.063 -0.20039,-0.065 -0.19141,-0.065 -0.1907,-0.067 -0.18975,-0.07 -0.18889,-0.072 -0.18786,-0.075 -0.18692,-0.077 -0.18581,-0.08 -0.18463,-0.082 -0.18352,-0.085 -0.18219,-0.088 -0.1739,-0.087 -0.17265,-0.089 -0.17131,-0.092 -0.17004,-0.094 -0.16862,-0.096 -0.16721,-0.099 -0.16563,-0.1015 -0.16421,-0.1039 -0.16256,-0.1064 -0.16098,-0.1089 -0.15617,-0.1092 -0.15459,-0.1115 -0.15286,-0.1138 -0.15112,-0.1161 -0.14931,-0.1185 -0.1475,-0.1207 -0.14569,-0.123 -0.14371,-0.1252 -0.14174,-0.1274 -0.1397,-0.1296 -0.13914,-0.1332 -0.13701,-0.1354 -0.13489,-0.1375 -0.13267,-0.1397 -0.13047,-0.1418 -0.12827,-0.1437 -0.12597,-0.1457 -0.12361,-0.1478 -0.12133,-0.1496 -0.11896,-0.1514 -0.11904,-0.1567 -0.11659,-0.1585 -0.11408,-0.1604 -0.11162,-0.162 -0.10919,-0.1637 -0.10666,-0.1654 -0.1043,-0.1669 -0.10177,-0.1684 -0.0993,-0.1699 -0.097,-0.1713 -0.0986,-0.1802 -0.096,-0.1816 -0.0933,-0.183 -0.0907,-0.1843 -0.0881,-0.1856 -0.0854,-0.1868 -0.0827,-0.188 -0.0801,-0.1892 -0.0773,-0.1903 -0.0746,-0.1914 -0.0766,-0.205 -0.0736,-0.2062 -0.0706,-0.2071 -0.0676,-0.2082 -0.0646,-0.2092 -0.0618,-0.21 -0.059,-0.2108 -0.056,-0.2116 -0.0533,-0.2124 -0.0504,-0.213 -0.0512,-0.2291 -0.048,-0.2298 -0.045,-0.2305 -0.0421,-0.231 -0.0391,-0.2315 -0.0363,-0.2319 -0.0336,-0.2323 -0.0309,-0.2328 -0.0283,-0.2331 -0.0258,-0.2332 -0.025,-0.2529 -0.0222,-0.2531 -0.0193,-0.2533 -0.0166,-0.2535 -0.0138,-0.2537 -0.0112,-0.2538 -0.009,-0.2541 -0.006,-0.2541 -0.003,-0.2543 -7.9e-4,-0.2543 0.005,-0.4539 0.0131,-0.4538 0.0217,-0.4535 0.0309,-0.453 0.0404,-0.4522 0.0504,-0.4512 0.0608,-0.4498 0.0716,-0.4482 0.0827,-0.4464 0.0944,-0.4442 0.0951,-0.3975 0.10493,-0.3952 0.11501,-0.3925 0.12519,-0.3893 0.13544,-0.3858 0.14592,-0.3819 0.15641,-0.3776 0.1672,-0.3728 0.17801,-0.3678 0.18904,-0.3622 0.19244,-0.3432 0.20252,-0.3374 0.21246,-0.3314 0.22215,-0.3251 0.23161,-0.3184 0.24084,-0.3116 0.2499,-0.3045 0.25874,-0.2969 0.26732,-0.2893 0.27576,-0.2813 0.28641,-0.2754 0.29436,-0.2667 0.30209,-0.2579 0.30958,-0.249 0.31668,-0.2396 0.32345,-0.2304 0.33008,-0.2207 0.33623,-0.211 0.34221,-0.201 0.34782,-0.1908 0.36934,-0.1885 0.37477,-0.1773 0.37982,-0.1663 0.38447,-0.1556 0.38873,-0.1449 0.39252,-0.1347 0.39606,-0.1244 0.39905,-0.1144 0.40174,-0.1045 0.40403,-0.095 0.45313,-0.095 0.45519,-0.083 0.45692,-0.072 0.4585,-0.061 0.45983,-0.051 0.46079,-0.041 0.46149,-0.031 0.46197,-0.021 0.4622,-0.012 h 0.46212 0.17391 0.17375 0.17375 l 0.17375,0.01 0.17359,0.01 0.17359,0.01 0.17351,0.01 0.17344,0.01 0.17335,0.012 0.17328,0.013 0.17659,0.014 0.17643,0.016 0.17635,0.017 0.17619,0.019 0.17604,0.02 0.17588,0.022 0.17556,0.023 0.17548,0.025 0.17509,0.026 0.17494,0.028 0.17895,0.03 0.17871,0.032 0.17848,0.033 0.17825,0.034 0.17808,0.035 0.17793,0.036 0.17777,0.037 0.17777,0.037 0.17761,0.038 0.17762,0.038"
       style="fill:none;stroke:#000000"
       id="path41" />
    <path
       d="M 505.13846,538.30213 V 423.58254 h 16.26774 l 62.94547,90.06972 v -90.06972 h 15.20506 v 114.71959 h -16.26774 l -62.94547,-90.14805 v 90.14805 z"
       style="fill:none;stroke:#000000"
       id="path42" />
    <path
       d="m 406.62706,571.48303 0.18605,0.048 0.18588,0.048 0.1859,0.048 0.18565,0.049 0.18549,0.049 0.18519,0.05 0.18494,0.051 0.18447,0.053 0.18415,0.054 0.18361,0.055 0.19693,0.062 0.19637,0.064 0.19567,0.066 0.19511,0.068 0.19448,0.069 0.19393,0.071 0.19323,0.073 0.19267,0.074 0.19203,0.076 0.19149,0.077 0.20521,0.085 0.20465,0.086 0.20402,0.088 0.20363,0.089 0.20307,0.09 0.20284,0.09 0.20245,0.091 0.20229,0.092 0.20213,0.092 0.20213,0.092"
       style="fill:none;stroke:#000000"
       id="path43" />
    <path
       d="m 412.08606,578.36793 -0.0482,-0.036 -0.0482,-0.036 -0.0482,-0.036 -0.0483,-0.036 -0.0483,-0.036 -0.0484,-0.036 -0.0486,-0.036 -0.0486,-0.036 -0.0486,-0.036 -0.0488,-0.036 -0.0605,-0.044 -0.0606,-0.043 -0.0609,-0.043 -0.0609,-0.043 -0.0612,-0.043 -0.0612,-0.043 -0.0613,-0.043 -0.0614,-0.042 -0.0615,-0.042 -0.0616,-0.042 -0.0734,-0.05 -0.0734,-0.05 -0.0736,-0.05 -0.0736,-0.05 -0.0737,-0.05 -0.0738,-0.05 -0.0739,-0.049 -0.074,-0.049 -0.0742,-0.049 -0.0743,-0.049 -0.0788,-0.051 -0.0789,-0.051 -0.0791,-0.051 -0.0793,-0.051 -0.0795,-0.05 -0.0797,-0.05 -0.0799,-0.05 -0.0802,-0.049 -0.0805,-0.049 -0.0806,-0.048 -0.0777,-0.046 -0.078,-0.046 -0.0782,-0.045 -0.0784,-0.045 -0.0787,-0.044 -0.0789,-0.044 -0.0791,-0.044 -0.0794,-0.043 -0.0795,-0.043 -0.0798,-0.042 -0.0769,-0.04 -0.0771,-0.04 -0.0772,-0.039 -0.0775,-0.039 -0.0777,-0.039 -0.0779,-0.038 -0.0782,-0.038 -0.0784,-0.037 -0.0787,-0.037 -0.0789,-0.036 -0.0966,-0.043 -0.0969,-0.042 -0.0972,-0.041 -0.0976,-0.041 -0.0979,-0.04 -0.0982,-0.039 -0.0985,-0.038 -0.0988,-0.038 -0.099,-0.037 -0.0992,-0.036 -0.10556,-0.038 -0.10571,-0.037 -0.10604,-0.036 -0.10626,-0.036 -0.10651,-0.035 -0.10666,-0.034 -0.10698,-0.034 -0.10721,-0.033 -0.10745,-0.032 -0.10761,-0.031 -0.11447,-0.032 -0.11478,-0.031 -0.11486,-0.031 -0.1151,-0.03 -0.11525,-0.029 -0.11534,-0.029 -0.11549,-0.029 -0.11549,-0.028 -0.11565,-0.028 -0.11557,-0.028"
       style="fill:none;stroke:#000000"
       id="path44" />
    <path
       d="m 404.692,574.72183 -0.12321,-0.026 -0.12322,-0.026 -0.1233,-0.026 -0.12337,-0.025 -0.12338,-0.025 -0.12353,-0.024 -0.12369,-0.023 -0.12385,-0.022 -0.124,-0.021 -0.12417,-0.02 -0.1337,-0.02 -0.13394,-0.018 -0.13409,-0.017 -0.13426,-0.016 -0.13449,-0.014 -0.13457,-0.013 -0.13472,-0.012 -0.13481,-0.011 -0.13488,-0.01 -0.13497,-0.01 -0.14505,-0.01 -0.14521,-0.01 -0.14514,-0.01 -0.14529,-0.01 -0.14521,-0.01 h -0.14529 -0.14537 -0.14545 l -0.14545,-10e-4 -0.14552,10e-5 h -0.31849 l -0.31865,0.011 -0.31833,0.017 -0.31801,0.024 -0.31739,0.031 -0.31644,0.039 -0.31533,0.047 -0.31392,0.055 -0.31242,0.064 -0.31052,0.072 -0.2816,0.074 -0.27954,0.082 -0.27718,0.09 -0.27466,0.097 -0.27166,0.1053 -0.26843,0.1132 -0.26496,0.121 -0.2611,0.1289 -0.257,0.1368 -0.25258,0.1448 -0.24517,0.1509 -0.24037,0.1585 -0.23547,0.1658 -0.23036,0.1729 -0.22514,0.1798 -0.21971,0.1863 -0.2142,0.193 -0.20843,0.1989 -0.2026,0.2051 -0.19654,0.2107 -0.19448,0.221 -0.18794,0.2265 -0.18132,0.2318 -0.17461,0.2369 -0.16784,0.2417 -0.16098,0.2463 -0.15404,0.2506 -0.14703,0.2549 -0.13993,0.2586 -0.13267,0.2624 -0.13276,0.2817 -0.12463,0.2853 -0.11692,0.2886 -0.1091,0.2917 -0.10154,0.2945 -0.0941,0.297 -0.0869,0.2993 -0.0798,0.3012 -0.0728,0.303 -0.066,0.3045 -0.066,0.3422 -0.0579,0.3436 -0.0501,0.3448 -0.0425,0.3457 -0.0352,0.3467 -0.0282,0.3472 -0.0215,0.3478 -0.015,0.3481 -0.009,0.3483 -0.003,0.3484 0.003,0.3654 0.01,0.3652 0.0162,0.3649 0.0229,0.3645 0.03,0.3641 0.0372,0.3635 0.0446,0.3629 0.0523,0.3621 0.0601,0.3615 0.068,0.3606 0.067,0.3177 0.0739,0.3164 0.0812,0.3146 0.0889,0.3123 0.0971,0.3094 0.10572,0.3061 0.11486,0.302 0.12432,0.2975 0.13433,0.2925 0.14482,0.2869 0.1449,0.2628 0.15348,0.2581 0.16106,0.2537 0.16776,0.25 0.17343,0.2468 0.17817,0.2441 0.18203,0.242 0.18478,0.2404 0.18676,0.2393 0.1877,0.2387"
       style="fill:none;stroke:#000000"
       id="path45" />
    <path
       d="m 412.45272,573.58113 v 4.7868 h -0.36666"
       style="fill:none;stroke:#000000"
       id="path46" />
    <path
       d="m 408.48068,597.45393 v -7.4348 h -8.12737 v -3.5442 h 12.11974 v 13.0159"
       style="fill:none;stroke:#000000"
       id="path47" />
    <path
       d="m 439.50303,601.73143 h -19.98224 v -30.3298 h 19.98224 v 3.585 h -15.9491 v 8.3106 h 15.9491 v 3.585 h -15.9491 v 11.2642 h 15.9491 z"
       style="fill:none;stroke:#000000"
       id="path48" />
    <path
       d="m 392.73528,595.57983 0.22129,0.1967 0.22192,0.1956 0.22317,0.1939 0.22492,0.1909 0.22735,0.1872 0.23044,0.1825 0.23405,0.1768 0.23824,0.1702 0.24312,0.1627 0.24849,0.1542 0.26109,0.1486 0.26693,0.139 0.27222,0.1296 0.2771,0.1205 0.28128,0.1118 0.28506,0.1033 0.2883,0.095 0.29097,0.087 0.29318,0.079 0.29484,0.072 0.32708,0.071 0.32827,0.063 0.32936,0.055 0.33032,0.047 0.33118,0.039 0.33173,0.032 0.33236,0.024 0.33268,0.017 0.33292,0.01 h 0.33299 l 0.13024,-2e-4 h 0.13023 0.13023 0.13016 0.13023 0.13008 l 0.13015,-0.01 0.13,-0.01 0.13007,-0.01 0.12992,-0.01 0.13008,-0.01 0.12999,-0.01 0.12984,-0.011 0.12984,-0.012 0.12976,-0.012 0.12968,-0.013 0.12961,-0.014 0.12944,-0.015 0.12937,-0.016 0.12929,-0.017 0.12984,-0.018 0.12968,-0.019 0.12952,-0.02 0.12945,-0.02 0.12936,-0.021 0.12913,-0.022 0.12905,-0.023 0.1289,-0.024 0.12873,-0.024 0.12866,-0.025 0.12558,-0.025 0.12543,-0.026 0.12534,-0.027 0.12519,-0.027 0.12503,-0.028 0.12487,-0.029 0.12464,-0.029 0.12456,-0.03 0.1244,-0.031 0.12424,-0.031 0.11509,-0.03 0.11494,-0.03 0.11471,-0.031 0.11454,-0.032 0.11431,-0.033 0.114,-0.034 0.11375,-0.034 0.11344,-0.035 0.11313,-0.036 0.11281,-0.037 0.10406,-0.036 0.10383,-0.036 0.10358,-0.037 0.10336,-0.038 0.10319,-0.038 0.10296,-0.039 0.10287,-0.039 0.1028,-0.04 0.10272,-0.04 0.10265,-0.04"
       style="fill:none;stroke:#000000"
       id="path49" />
    <path
       d="m 499.73488,574.88473 0.11825,0.1428 0.11801,0.1429 0.11746,0.1434 0.11668,0.144 0.11557,0.1446 0.11423,0.1457 0.11265,0.1469 0.11076,0.1482 0.10856,0.1498 0.10626,0.1516 0.10698,0.1585 0.10406,0.1605 0.1013,0.1625 0.0985,0.1642 0.0956,0.1659 0.0929,0.1676 0.0902,0.169 0.0874,0.1705 0.0847,0.1717 0.082,0.173 0.0834,0.1832 0.0807,0.1843 0.0784,0.1852 0.0762,0.1862 0.0745,0.187 0.0729,0.1875 0.0718,0.188 0.0709,0.1884 0.0703,0.1886 0.07,0.1888"
       style="fill:none;stroke:#000000"
       id="path50" />
    <path
       d="m 502.56619,579.87523 0.0605,0.2046 0.0602,0.2046 0.0595,0.2048 0.0587,0.205 0.0575,0.2053 0.0559,0.2056 0.0541,0.2061 0.052,0.2064 0.0495,0.2071 0.0467,0.2078 0.0463,0.2209 0.043,0.2216 0.0399,0.2223 0.037,0.223 0.034,0.2234 0.0314,0.2238 0.0288,0.2243 0.0263,0.2246 0.0241,0.2249 0.0219,0.225 0.0212,0.2406 0.019,0.2407 0.0166,0.2409 0.0144,0.241 0.0122,0.2411 0.01,0.2411 0.008,0.2412 0.005,0.2412 0.003,0.2413 0.001,0.2413 -0.001,0.2415 -0.003,0.2415 -0.006,0.2415 -0.008,0.2414 -0.0102,0.2414 -0.0124,0.2413 -0.0147,0.2411 -0.017,0.2411 -0.0193,0.241 -0.0216,0.2408 -0.0224,0.2258 -0.0246,0.2256 -0.0269,0.2253 -0.0294,0.225 -0.032,0.2246 -0.0348,0.224 -0.0377,0.2236 -0.0407,0.2229 -0.0438,0.2223 -0.0472,0.2216 -0.0478,0.2089 -0.0505,0.2082 -0.0531,0.2077 -0.0552,0.2072 -0.057,0.2067 -0.0586,0.2064 -0.0598,0.2061 -0.0608,0.2059 -0.0614,0.2058 -0.0616,0.2057"
       style="fill:none;stroke:#000000"
       id="path51" />
    <path
       d="m 502.54585,593.29863 -0.0705,0.1882 -0.0709,0.1882 -0.0714,0.1878 -0.0725,0.1875 -0.0735,0.1869 -0.0751,0.1862 -0.077,0.1854 -0.0791,0.1845 -0.0816,0.1835 -0.0843,0.1821 -0.0822,0.1704 -0.0848,0.1691 -0.0875,0.1678 -0.09,0.1665 -0.0926,0.1652 -0.0951,0.1638 -0.0976,0.1623 -0.10004,0.1609 -0.1024,0.1594 -0.10477,0.1577 -0.10249,0.1497 -0.10461,0.1482 -0.10674,0.1466 -0.10879,0.1452 -0.11084,0.1435 -0.11289,0.1419 -0.11486,0.1402 -0.11699,0.1386 -0.11888,0.1368 -0.12093,0.1352 -0.12401,0.1345 -0.12598,0.1327 -0.12794,0.1308 -0.12992,0.129 -0.13173,0.1269 -0.13371,0.125 -0.13551,0.1229 -0.13733,0.121 -0.13922,0.1188 -0.14095,0.1167 -0.1408,0.1131 -0.14253,0.111 -0.14411,0.1088 -0.14584,0.1067 -0.14734,0.1044 -0.14892,0.1022 -0.15042,0.1 -0.15191,0.098 -0.15341,0.095 -0.15483,0.093 -0.15774,0.091 -0.15917,0.089 -0.16043,0.087 -0.16176,0.084 -0.16303,0.082 -0.16413,0.079 -0.1654,0.077 -0.16642,0.075 -0.16752,0.072 -0.16847,0.07 -0.17398,0.069 -0.17501,0.067 -0.17588,0.064 -0.17682,0.061 -0.17762,0.059 -0.17848,0.056 -0.17926,0.054 -0.1799,0.051 -0.18069,0.049 -0.18132,0.046 -0.19188,0.046 -0.19243,0.044 -0.19315,0.041 -0.19361,0.038 -0.19417,0.036 -0.19456,0.033 -0.19504,0.031 -0.19534,0.028 -0.19567,0.026 -0.19598,0.024 -0.2097,0.023 -0.20993,0.02 -0.21017,0.018 -0.21041,0.015 -0.21049,0.013 -0.21064,0.01 -0.2108,0.01 -0.21088,0.01 h -0.21088 l -0.21096,10e-4 h -0.20734 -0.20725 l -0.20725,-0.01 -0.20718,-0.01 -0.2071,-0.01 -0.20686,-0.013 -0.2067,-0.015 -0.20654,-0.018 -0.20631,-0.02 -0.20607,-0.023 -0.19598,-0.024 -0.19567,-0.027 -0.19535,-0.029 -0.19503,-0.032 -0.19457,-0.034 -0.19408,-0.036 -0.19362,-0.039 -0.19306,-0.041 -0.19259,-0.044 -0.19189,-0.047 -0.18494,-0.048 -0.18431,-0.05 -0.18361,-0.053 -0.18289,-0.055 -0.18211,-0.058 -0.18132,-0.06 -0.18037,-0.063 -0.1795,-0.065 -0.17856,-0.068 -0.17753,-0.07 -0.17028,-0.07 -0.16934,-0.073 -0.16823,-0.075 -0.16713,-0.078 -0.16602,-0.08 -0.16476,-0.082 -0.16359,-0.085 -0.16224,-0.087 -0.16097,-0.09 -0.15964,-0.092 -0.15467,-0.092 -0.15334,-0.095 -0.15191,-0.097 -0.15049,-0.099 -0.14892,-0.1014 -0.14742,-0.1038 -0.14584,-0.1059 -0.14419,-0.108 -0.14253,-0.1103 -0.1408,-0.1125 -0.13914,-0.1146 -0.13741,-0.1168 -0.13559,-0.1189 -0.1337,-0.1209 -0.13189,-0.1229 -0.13,-0.125 -0.12802,-0.1269 -0.12614,-0.1287 -0.12416,-0.1307 -0.12211,-0.1326 -0.12235,-0.137 -0.12022,-0.1387 -0.11818,-0.1406 -0.11604,-0.1423 -0.11392,-0.1439 -0.11186,-0.1457 -0.10982,-0.1472 -0.10768,-0.1488 -0.10572,-0.1503 -0.10359,-0.1517 -0.10516,-0.1587 -0.10288,-0.1601 -0.10067,-0.1616 -0.0982,-0.1631 -0.0958,-0.1643 -0.0934,-0.1658 -0.0908,-0.1672 -0.0882,-0.1684 -0.0857,-0.1698 -0.0829,-0.1709 -0.0844,-0.1815 -0.0818,-0.1827 -0.0794,-0.1838 -0.0772,-0.1847 -0.0754,-0.1856 -0.0738,-0.1862 -0.0727,-0.1868 -0.0717,-0.1873 -0.0711,-0.1874 -0.0708,-0.1877"
       style="fill:none;stroke:#000000"
       id="path52" />
    <path
       d="m 476.37138,593.27813 -0.0593,-0.2037 -0.059,-0.2038 -0.0584,-0.2038 -0.0575,-0.2041 -0.0562,-0.2044 -0.0548,-0.2048 -0.053,-0.2051 -0.0508,-0.2056 -0.0485,-0.2061 -0.0458,-0.2067 -0.0455,-0.2211 -0.0423,-0.2217 -0.0392,-0.2223 -0.0362,-0.2229 -0.0334,-0.2234 -0.0307,-0.2239 -0.0282,-0.2242 -0.0257,-0.2246 -0.0235,-0.2248 -0.0214,-0.225 -0.0207,-0.2415 -0.0185,-0.2417 -0.0163,-0.2417 -0.0141,-0.2419 -0.0118,-0.2419 -0.01,-0.2421 -0.008,-0.2421 -0.005,-0.2421 -0.003,-0.2422 -0.001,-0.2422 0.001,-0.2389 0.003,-0.2388 0.005,-0.2388 0.007,-0.2388 0.01,-0.2387 0.0118,-0.2386 0.0141,-0.2384 0.0165,-0.2383 0.0188,-0.2382 0.0212,-0.238 0.0222,-0.2227 0.0244,-0.2226 0.0266,-0.2223 0.0289,-0.222 0.0312,-0.2216 0.0336,-0.2213 0.036,-0.2209 0.0385,-0.2205 0.041,-0.22 0.0437,-0.2195 0.0435,-0.2069 0.046,-0.2063 0.0483,-0.2057 0.0507,-0.2052 0.053,-0.2046 0.0555,-0.204 0.0579,-0.2033 0.0603,-0.2026 0.0628,-0.2018 0.0652,-0.2011 0.0646,-0.1914 0.0668,-0.1907 0.0692,-0.1898 0.0715,-0.189 0.0739,-0.1881 0.0762,-0.1871 0.0787,-0.1861 0.081,-0.185 0.0835,-0.1839 0.086,-0.1829 0.0847,-0.1739 0.087,-0.1728 0.0893,-0.1717 0.0916,-0.1705 0.0939,-0.1692 0.0963,-0.1679 0.0985,-0.1666 0.10083,-0.1651 0.10311,-0.1638 0.1054,-0.1623 0.10493,-0.1568 0.10721,-0.1553 0.10935,-0.1538 0.11163,-0.1521 0.11383,-0.1505 0.11605,-0.1488 0.11825,-0.1469 0.12053,-0.1452 0.12283,-0.1431 0.12511,-0.1413 0.12022,-0.1315 0.12227,-0.1297 0.12424,-0.1277 0.12621,-0.1258 0.12811,-0.1238 0.13007,-0.1218 0.13197,-0.1199 0.13378,-0.1176 0.13568,-0.1155 0.13748,-0.1133 0.14064,-0.1122 0.14238,-0.1098 0.1441,-0.1076 0.14577,-0.1054 0.14742,-0.103 0.14899,-0.1008 0.15057,-0.098 0.152,-0.096 0.15348,-0.094 0.15483,-0.091 0.16146,-0.092 0.16271,-0.09 0.16413,-0.087 0.16539,-0.085 0.16666,-0.082 0.16784,-0.08 0.16894,-0.077 0.17004,-0.075 0.17107,-0.073 0.1721,-0.07 0.17918,-0.07 0.18022,-0.068 0.18116,-0.065 0.18202,-0.062 0.1829,-0.06 0.1836,-0.057 0.18447,-0.055 0.18511,-0.053 0.18581,-0.05 0.18644,-0.048 0.19133,-0.046 0.19188,-0.044 0.19243,-0.041 0.19291,-0.039 0.19346,-0.036 0.19385,-0.034 0.19425,-0.032 0.19464,-0.029 0.19503,-0.027 0.19527,-0.024 0.20316,-0.023 0.20339,-0.02 0.20355,-0.018 0.20386,-0.015 0.20394,-0.013 0.20411,-0.01 0.20425,-0.01 0.20426,-0.01 h 0.20434 0.20434 0.21025 0.21017 l 0.21009,0.01 0.21001,0.01 0.20994,0.011 0.20985,0.013 0.2097,0.016 0.20954,0.018 0.2093,0.021 0.20923,0.023 0.197,0.024 0.19677,0.026 0.19646,0.029 0.19606,0.031 0.19543,0.034 0.19495,0.037 0.19417,0.04 0.19346,0.043 0.19267,0.046 0.19164,0.05 0.18258,0.051 0.18171,0.054 0.18101,0.056 0.18037,0.059 0.17974,0.06 0.17934,0.062 0.17896,0.063 0.17871,0.064 0.17848,0.065 0.1784,0.065"
       style="fill:none;stroke:#000000"
       id="path53" />
    <path
       d="m 469.05876,601.73143 h -4.99042 l -14.3807,-27.1318 v 27.1318 h -3.76833 v -30.3298 h 6.25341 l 13.11778,24.769 v -24.769 h 3.76826 z"
       style="fill:none;stroke:#000000"
       id="path54" />
    <path
       d="m 495.31474,571.84973 0.16745,0.076 0.16728,0.076 0.16705,0.077 0.1665,0.078 0.16602,0.079 0.16516,0.08 0.16437,0.082 0.16326,0.084 0.16208,0.086 0.16075,0.089 0.15498,0.089 0.15349,0.092 0.15192,0.095 0.15025,0.097 0.14853,0.1 0.14678,0.1025 0.1449,0.1052 0.14285,0.1077 0.14087,0.1102 0.13883,0.1127 0.13583,0.1146 0.13394,0.1167 0.13212,0.1188 0.13071,0.1204 0.12937,0.1219 0.12826,0.1231 0.12739,0.1241 0.12677,0.1249 0.12629,0.1253 0.12614,0.1256"
       style="fill:none;stroke:#000000"
       id="path55" />
    <path
       d="m 499.36822,586.57673 -0.0154,-0.3647 -0.0163,-0.3645 -0.0179,-0.3645 -0.0205,-0.3643 -0.024,-0.3641 -0.0281,-0.3638 -0.0332,-0.3634 -0.0393,-0.363 -0.046,-0.3627 -0.0536,-0.3621 -0.0533,-0.3131 -0.06,-0.3123 -0.0672,-0.3108 -0.0747,-0.3091 -0.0826,-0.3067 -0.0908,-0.304 -0.0996,-0.3008 -0.10864,-0.297 -0.11801,-0.2929 -0.12795,-0.2883 -0.12353,-0.255 -0.13102,-0.2514 -0.13757,-0.248 -0.1434,-0.2452 -0.14836,-0.2427 -0.15247,-0.2406 -0.15577,-0.239 -0.1583,-0.2377 -0.15988,-0.2369 -0.16082,-0.2365"
       style="fill:none;stroke:#000000"
       id="path56" />
    <path
       d="m 496.72019,577.47163 -0.18723,-0.1933 -0.18786,-0.1923 -0.1892,-0.1906 -0.19125,-0.188 -0.19377,-0.1845 -0.19701,-0.1802 -0.20103,-0.1748 -0.20551,-0.1687 -0.21081,-0.1617 -0.21663,-0.1539 -0.2205,-0.1436 -0.22633,-0.1352 -0.23177,-0.1269 -0.23666,-0.1188 -0.24108,-0.1106 -0.24501,-0.1028 -0.24841,-0.095 -0.25124,-0.088 -0.25376,-0.08 -0.25558,-0.073 -0.27908,-0.07 -0.28057,-0.062 -0.28198,-0.054 -0.2831,-0.046 -0.28419,-0.039 -0.28514,-0.031 -0.28586,-0.024 -0.28648,-0.017 -0.28687,-0.01 h -0.28712 -0.28955 l -0.2894,0.01 -0.28916,0.016 -0.28853,0.024 -0.28767,0.031 -0.28672,0.039 -0.28546,0.046 -0.28395,0.055 -0.28231,0.063 -0.28025,0.072 -0.25558,0.074 -0.25345,0.081 -0.25101,0.089 -0.24825,0.096 -0.24525,0.1035 -0.24194,0.1111 -0.23831,0.1185 -0.23438,0.1259 -0.23011,0.1334 -0.2257,0.1407 -0.22255,0.1494 -0.21758,0.1566 -0.21246,0.1635 -0.20717,0.1703 -0.20174,0.1768 -0.19622,0.1829 -0.19062,0.1889 -0.18478,0.1945 -0.17888,0.2 -0.17288,0.2051 -0.17682,0.2232 -0.16989,0.2284 -0.16303,0.2334 -0.15617,0.238 -0.14931,0.2424 -0.14245,0.2465 -0.13568,0.2502 -0.12881,0.2538 -0.12219,0.2571 -0.11542,0.26 -0.12069,0.2926 -0.11257,0.2957 -0.10485,0.2986 -0.0974,0.3011 -0.0901,0.3035 -0.083,0.3055 -0.0763,0.3074 -0.0698,0.309 -0.0636,0.3102 -0.0575,0.3114 -0.0594,0.3608 -0.052,0.3617 -0.0449,0.3627 -0.038,0.3633 -0.0314,0.364 -0.025,0.3644 -0.0188,0.3649 -0.013,0.365 -0.007,0.3652 -0.002,0.3651 0.003,0.3682 0.009,0.368 0.0142,0.3677 0.02,0.3675 0.026,0.3672 0.0322,0.3669 0.0386,0.3664 0.0452,0.3661 0.0519,0.3655 0.0589,0.3652 0.0567,0.3147 0.0625,0.3138 0.069,0.3125 0.0759,0.3106 0.0835,0.3083 0.0915,0.3054 0.10012,0.3021 0.10918,0.2982 0.1188,0.2939 0.12913,0.2891 0.12472,0.255 0.13244,0.2512 0.13946,0.2477 0.14544,0.2448 0.15073,0.2422 0.15499,0.2401 0.15846,0.2383 0.16105,0.2372 0.1628,0.2362 0.16358,0.2358"
       style="fill:none;stroke:#000000"
       id="path57" />
    <path
       d="m 533.87376,571.40163 -11.04019,30.3298 h -5.37741 l -11.0402,-30.3298 h 4.31828 l 9.51248,26.6837 9.5124,-26.6837 z"
       style="fill:none;stroke:#000000"
       id="path58" />
    <path
       d="m 561.16854,601.73143 h -4.29794 l -2.97392,-8.4533 h -13.11779 l -2.97392,8.4533 h -4.09423 l 11.04019,-30.3298 h 5.37742 z"
       style="fill:none;stroke:#000000"
       id="path59" />
    <path
       d="m 482.2784,595.72253 0.18936,0.1895 0.18991,0.1888 0.19117,0.187 0.19306,0.1844 0.19551,0.181 0.19866,0.1766 0.20245,0.1716 0.20685,0.1655 0.21183,0.1586 0.21742,0.151 0.22066,0.1407 0.22633,0.1326 0.23146,0.1244 0.23611,0.1165 0.24044,0.1085 0.24407,0.1009 0.24738,0.093 0.25022,0.086 0.2525,0.079 0.2544,0.071 0.27623,0.069 0.27773,0.061 0.27907,0.053 0.28026,0.045 0.28128,0.038 0.28207,0.031 0.28285,0.024 0.28349,0.017 0.2838,0.01 h 0.28419 0.28404 l 0.28388,-0.01 0.28365,-0.016 0.28301,-0.023 0.2823,-0.03 0.28128,-0.038 0.28002,-0.046 0.2786,-0.053 0.27686,-0.062 0.27505,-0.07 0.25243,-0.072 0.2503,-0.08 0.24793,-0.087 0.24525,-0.094 0.24242,-0.1017 0.2391,-0.109 0.23571,-0.1162 0.23201,-0.1234 0.22791,-0.1306 0.22373,-0.1377 0.22168,-0.1466 0.21695,-0.1537 0.21198,-0.1604 0.20686,-0.167 0.20174,-0.1733 0.19629,-0.1795 0.19094,-0.1852 0.18526,-0.1909 0.1795,-0.1961 0.17367,-0.2013 0.18022,-0.2221 0.17328,-0.2275 0.16633,-0.2325 0.15956,-0.2373 0.15263,-0.2419 0.14584,-0.2461 0.13906,-0.25 0.13229,-0.2537 0.12558,-0.2571 0.11896,-0.2603 0.12463,-0.2934 0.1166,-0.2967 0.10847,-0.2996 0.10067,-0.3024 0.0929,-0.3049 0.0852,-0.3071 0.0778,-0.3089 0.0705,-0.3106 0.0632,-0.312 0.0562,-0.313 0.0564,-0.3637 0.0481,-0.3647 0.0406,-0.3656 0.0341,-0.3664 0.0285,-0.367 0.0238,-0.3676 0.0201,-0.368 0.0173,-0.3684 0.0155,-0.3686 0.0144,-0.3687"
       style="fill:none;stroke:#000000"
       id="path60" />
    <path
       d="m 542.87879,354.99838 2.21499,2.12712 2.19828,1.96399 2.16454,1.98756 2.11425,2.02287 2.04692,2.06994 1.9628,2.12875 1.86205,2.19938 1.74436,2.28177 1.60978,2.37589 1.45858,2.48176 0.80182,1.5561 0.73844,1.59481 0.67308,1.6291 0.60584,1.65906 0.53654,1.6846 0.46536,1.7058 0.39228,1.72268 0.31722,1.73521 0.24029,1.74325 0.16129,1.74712 0.0735,1.44439 0.0237,1.444 -0.0204,1.44376 -0.0591,1.44337 -0.0923,1.44321 -0.11991,1.44297 -0.14206,1.44281 -0.15853,1.44266 -0.16973,1.44258 -0.17517,1.44258"
       style="fill:none;stroke:#000000"
       id="path68"
       sodipodi:nodetypes="ccccccccccccccccccccccccccccccc" />
    <path
       d="m 566.34745,407.84747 1.47348,-4.12048 1.42177,-4.11008 1.31842,-4.08942 1.16327,-4.05845 0.95656,-4.01705 0.69816,-3.96534 0.38802,-3.90337 0.0261,-3.83093 -0.38731,-3.74831 -0.85251,-3.65521 -0.88767,-2.48287 -1.11258,-2.43391 -1.31242,-2.38606 -1.48712,-2.3394 -1.63683,-2.29359 -1.7613,-2.24912 -1.86072,-2.20554 -1.93497,-2.16312 -1.98417,-2.12189 -2.00821,-2.08153 -1.44313,-1.46741 -1.4477,-1.44163 -1.45748,-1.41026 -1.4723,-1.37344 -1.49225,-1.33087 -1.51739,-1.28271 -1.54759,-1.22909 -1.5829,-1.16966 -1.62343,-1.10486 -1.66906,-1.03429 -1.49154,-0.83951 -1.52575,-0.78794 -1.55586,-0.7423 -1.58188,-0.70256 -1.60372,-0.66891 -1.62145,-0.64116 -1.63501,-0.61939 -1.64447,-0.60347 -1.64976,-0.5937 -1.65101,-0.58984 -2.91906,-1.04667 -2.91299,-1.04431 -2.90991,-1.03288 -2.90999,-1.0127 -2.91315,-0.98353 -2.91945,-0.94538 -2.92883,-0.89831 -2.94137,-0.84234 -2.9569,-0.77738 -2.97566,-0.70359 -2.01822,-0.42933 -2.02705,-0.39543 -2.0351,-0.36531 -2.04195,-0.33899 -2.04794,-0.31644 -2.05291,-0.2976 -2.05693,-0.28254 -2.05985,-0.27126 -2.06182,-0.2637 -2.06284,-0.26"
       style="fill:none;stroke:#000000"
       id="path69" />
    <path
       d="m 475.60181,313.45111 -3.84906,-0.37682 -3.8493,-0.37131 -3.84969,-0.36011 -3.85024,-0.34332 -3.85111,-0.32109 -3.85213,-0.29318 -3.8534,-0.25976 -3.85481,-0.22074 -3.85639,-0.17603 -3.85829,-0.1259 -4.0135,-0.0733 -4.01509,-0.0162 -4.01618,0.0377 -4.01659,0.0885 -4.01642,0.13583 -4.01571,0.18021 -4.01438,0.22121 -4.01248,0.25913 -4.00996,0.29389 -4.00688,0.32535 -4.14012,0.36626 -4.13664,0.39346 -4.13349,0.41774 -4.13073,0.43886 -4.12837,0.45708 -4.1264,0.47222 -4.12482,0.48427 -4.12364,0.49335 -4.12284,0.49949 -4.12246,0.5024"
       style="fill:none;stroke:#000000"
       id="path70" />
    <path
       d="m 355.65069,316.58026 -3.6217,0.87017 -3.62139,0.87135 -3.62083,0.87372 -3.61997,0.87718 -3.61871,0.88199 -3.61721,0.88775 -3.61547,0.89492 -3.61327,0.90304 -3.61098,0.9125 -3.60823,0.92315 -3.97062,1.02988 -3.96715,1.0436 -3.96368,1.05653 -3.96053,1.06891 -3.9573,1.08065 -3.95438,1.09169 -3.95155,1.10218 -3.94878,1.11195 -3.94618,1.12117 -3.94366,1.12969 -4.27334,1.23375 -4.2709,1.24218 -4.2687,1.2496 -4.26672,1.25606 -4.26514,1.26165 -4.26365,1.26631 -4.26262,1.27001 -4.26175,1.27285 -4.2612,1.27466 -4.26089,1.27561"
       style="fill:none;stroke:#000000"
       id="path71" />
    <path
       d="m 237.26419,348.91496 -3.94792,1.5844 -3.94665,1.58732 -3.94429,1.59308 -3.94059,1.60174 -3.93578,1.61318 -3.92978,1.62744 -3.92245,1.64479 -3.91402,1.66481 -3.90425,1.68775 -3.89344,1.71361 -4.1569,1.86679 -4.14225,1.90005 -4.1271,1.93363 -4.11118,1.96754 -4.09463,2.00167 -4.07736,2.03627 -4.05939,2.07112 -4.04086,2.10628 -4.02163,2.14176 -4.00168,2.17763 -4.36747,2.43005 -4.34524,2.46923 -4.32529,2.50408 -4.30795,2.5345 -4.29313,2.5606 -4.28068,2.58236 -4.27082,2.59978 -4.26333,2.61279 -4.25836,2.62154 -4.25592,2.62587"
       style="fill:none;stroke:#000000"
       id="path72" />
    <path
       d="m 114.18385,410.97662 -2.67302,1.73734 -2.67073,1.74073 -2.66608,1.74743 -2.65891,1.75744 -2.6496,1.77092 -2.637859,1.78756 -2.623744,1.80773 -2.607269,1.83108 -2.588507,1.85795 -2.56738,1.88807 -2.731118,2.06411 -2.70321,2.10234 -2.674278,2.14002 -2.644479,2.17747 -2.613813,2.21436 -2.582279,2.25086 -2.5498,2.28697 -2.516453,2.3226 -2.48224,2.35792 -2.447,2.39268 -2.667893,2.68823 -2.628082,2.72623 -2.592764,2.75997 -2.561861,2.78954 -2.535373,2.81476 -2.513221,2.83581 -2.495563,2.85267 -2.482318,2.86537 -2.473567,2.87381 -2.469074,2.87799"
       style="fill:none;stroke:#000000"
       id="path73" />
    <path
       d="m 36.476365,479.29658 -1.084832,1.71857 -1.085147,1.71905 -1.085856,1.71992 -1.086803,1.72118 -1.0883,1.72299 -1.089877,1.72512 -1.092006,1.7278 -1.094291,1.73087 -1.097051,1.73435 -1.100126,1.73828 -1.124406,1.77857 -1.117942,1.78566 -1.101544,1.79521 -1.075214,1.80726 -1.038872,1.82177 -0.992675,1.83888 -0.936466,1.85835 -0.870246,1.88042 -0.794093,1.90486 -0.708085,1.93198 -0.728739,2.36186 -0.603709,2.40033 -0.492475,2.43447 -0.395194,2.46442 -0.311787,2.48996 -0.242257,2.51141 -0.186678,2.52844 -0.145054,2.54127 -0.117147,2.5498 -0.103351,2.5541"
       style="fill:none;stroke:#000000"
       id="path74" />
    <path
       d="m 12.486142,539.79373 0.362399,1.5651 0.365552,1.5645 0.372095,1.5633 0.381871,1.5616 0.394879,1.5592 0.411197,1.5563 0.430669,1.5528 0.453451,1.5486 0.479546,1.544 0.508715,1.5386 0.567524,1.6043 0.605601,1.5935 0.645964,1.5779 0.68885,1.5582 0.7341,1.5337 0.781637,1.5048 0.831617,1.4715 0.883964,1.4337 0.938673,1.3913 0.99575,1.3446 1.318731,1.602 1.401428,1.5308 1.474981,1.4673 1.539308,1.412 1.594492,1.3643 1.640452,1.3247 1.677189,1.293 1.70478,1.2692 1.723149,1.2535 1.732372,1.2454"
       style="fill:none;stroke:#000000"
       id="path75" />
    <path
       d="m 40.127078,584.12343 1.376281,0.756 1.377068,0.7545 1.378566,0.7513 1.380853,0.7467 1.383848,0.7403 1.387711,0.7325 1.392126,0.7231 1.397486,0.7121 1.403557,0.6995 1.410257,0.6854 1.699735,0.8013 1.70959,0.7806 1.718497,0.7618 1.72646,0.7446 1.733476,0.7296 1.739546,0.7161 1.744592,0.7045 1.74877,0.695 1.751923,0.6869 1.754051,0.681 1.933084,0.7446 1.934502,0.7401 1.935605,0.7361 1.93671,0.7324 1.937577,0.7294 1.938365,0.7268 1.938916,0.7248 5.731686,1.63005 10.513594,1.79394 14.2236,1.29879"
       style="fill:none;stroke:#000000"
       id="path76"
       sodipodi:nodetypes="ccccccccccccccccccccccccccccccc" />
    <path
       d="m 552.65418,589.81543 -5.31639,-14.8899 -5.33673,14.8899 z"
       style="fill:none;stroke:#000000"
       id="path80" />
    <path
       d="m 543.08066,355.22947 -1.06166,-1.04375 -0.86314,-0.62614 -0.98462,-0.73344 -1.0015,-0.53717 -1.01081,-0.5177 -1.01908,-0.50036 -1.02618,-0.4853 -1.03241,-0.47229 -1.03745,-0.46165 -1.04147,-0.45314 -1.04455,-0.44675 -1.04644,-0.44257 -1.04731,-0.44068 -1.72157,-0.72386 -1.72181,-0.7229 -1.7226,-0.72015 -1.72409,-0.71581 -1.72614,-0.7099 -1.72883,-0.70217 -1.73206,-0.69295 -1.73607,-0.68207 -1.74057,-0.66946 -1.74578,-0.65526 -1.53726,-0.5624 -1.54175,-0.55034 -1.54617,-0.53812 -1.55066,-0.52606 -1.55507,-0.51407 -1.55957,-0.5021 -1.56398,-0.4901 -1.5684,-0.47829 -1.57281,-0.46646 -1.57731,-0.45463 -1.24826,-0.35018 -1.25117,-0.34049 -1.25424,-0.32834 -1.2574,-0.31368 -1.26079,-0.29681 -1.26418,-0.27733 -1.26788,-0.25551 -1.27159,-0.23129 -1.27545,-0.20458 -1.27955,-0.17548 -0.78093,-0.0918 -0.78235,-0.0813 -0.78353,-0.0717 -0.78463,-0.0631 -0.78542,-0.0557 -0.78621,-0.0494 -0.78668,-0.044 -0.78716,-0.0397 -0.78731,-0.0364 -0.78739,-0.0344 -1.27474,-0.0529 -1.27451,-0.0501 -1.27427,-0.0472 -1.27403,-0.0444 -1.27396,-0.0416 -1.27387,-0.0388 -1.2738,-0.036 -1.27371,-0.0334 -1.27388,-0.0306 -1.27387,-0.0279 -1.48649,-0.0292 -1.48665,-0.0258 -1.48681,-0.0224 -1.48688,-0.0192 -1.48712,-0.0161 -1.48728,-0.0131 -1.48736,-0.0103 -1.48759,-0.008 -1.48759,-0.005 -1.48783,-0.003 -4.3223,0.006 -4.32277,0.0252 -4.32293,0.0448 -4.32246,0.0642 -4.32159,0.0837 -4.32032,0.1032 -4.31844,0.12258 -4.31631,0.14214 -4.31355,0.16161 -4.31031,0.181 -3.3435,0.15428 -3.34192,0.16815 -3.34113,0.18431 -3.34082,0.20261 -3.34137,0.22302 -3.34247,0.2458 -3.34421,0.27072 -3.34673,0.29775 c -6.27262,0.41742 -11.62382,1.39641 -18.57698,2.845 -8.2852,1.88706 -4.21765,0.4845 -12.63446,2.77944 l -9.57796,2.43178 -3.36206,0.87804 -3.47723,1.00329 -2.54247,0.54742 -2.53987,0.5598 -2.53663,0.57415 -2.53285,0.59015 -2.52844,0.60828 -2.52339,0.62807 -2.74641,0.70935 -2.73995,0.73418 -2.73356,0.7579 -2.72725,0.78038 -2.72127,0.80189 -2.71527,0.82232 -2.70944,0.84155 -2.70384,0.85976 -2.69824,0.87687 -2.69289,0.89295 -2.9777,1.00671 -2.97164,1.02397 -2.96589,1.04005 -2.96044,1.05504 -2.95556,1.06898 -2.95083,1.08168 -2.94649,1.09335 -2.94255,1.10391 -2.939,1.11337 -2.93577,1.1218 -0.94088,0.36122 -0.94057,0.36192 -0.94041,0.36232 -0.94032,0.36264 -0.94026,0.36279 -0.94025,0.36271 -0.94033,0.36264 -0.9404,0.36232 -0.94057,0.36185 -0.94088,0.36121 -1.0097,0.38676 -1.0101,0.38574 -1.01049,0.38478 -1.01089,0.38353 -1.01144,0.38234 -1.01183,0.38101 -1.01246,0.37958 -1.01293,0.37809 -1.01357,0.37643 -1.0142,0.37478 -0.86402,0.31778 -0.86441,0.31683 -0.86457,0.31628 -0.86465,0.31604 -0.86457,0.31613 -0.86441,0.31675 -0.86418,0.31754 -0.86362,0.31881 -0.86315,0.32038 -0.86236,0.32235 -2.61839,0.99472 -2.61042,1.01617 -2.60223,1.03753 -2.59363,1.05906 -2.58496,1.08041 -2.57589,1.10178 -2.56651,1.12315 -2.55698,1.14451 -2.54712,1.16595 -2.53702,1.18724 -2.87933,1.37904 -2.8664,1.40536 -2.85402,1.43037 -2.84219,1.45401 -2.83092,1.47624 -2.82028,1.49705 -2.81011,1.51668 -2.80049,1.53474 -2.7915,1.55153 -2.78299,1.56698 -2.94255,1.67758 -2.93262,1.69477 -2.92158,1.71329 -2.90952,1.73316 -2.89643,1.75445 -2.88232,1.77707 -2.86703,1.80104 -2.85079,1.82642 -2.83344,1.85314 -2.81507,1.88113 -2.44764,1.67026 -2.43218,1.69295 -2.41617,1.7159 -2.39978,1.73907 -2.38275,1.76249 -2.36525,1.78606 -2.3472,1.80978 -2.32859,1.83383 -2.30952,1.85804 -2.2898,1.88247 -2.22595,1.86994 -2.20553,1.89406 -2.18433,1.91858 -2.16202,1.94348 -2.13884,1.9688 -2.11471,1.99457 -2.08957,2.02075 -2.06355,2.04731 -2.0366,2.07428 -2.00868,2.10171 -1.74538,1.87419 -1.722439,1.89556 -1.69895,1.91684 -1.674741,1.93789 -1.65007,1.95886 -1.624843,1.97952 -1.599064,2.00001 -1.572656,2.02051 -1.545693,2.04062 -1.518181,2.06071 -1.367293,1.90707 -1.342619,1.92425 -1.316681,1.94199 -1.2898,1.96021 -1.261813,1.9788 -1.232567,1.99805 -1.202372,2.01767 -1.170918,2.03785 -1.138518,2.05851 -1.104855,2.07963 -0.810885,1.58488 -0.787313,1.59741 -0.759957,1.61033 -0.728661,1.62351 -0.693737,1.6369 -0.654872,1.6507 -0.612302,1.66458 -0.565869,1.67892 -0.515652,1.69335 -0.461651,1.70817 -0.373199,1.57817 -0.327475,1.58937 -0.284433,1.59914 -0.244227,1.60743 -0.206702,1.61435 -0.171936,1.6198 -0.140088,1.62374 -0.11084,1.62626 -0.08435,1.62745 -0.06078,1.62705 -0.01995,0.72078 -0.01498,0.72046 -0.0091,0.72022 -0.0025,0.71993 0.0049,0.7196 0.01324,0.7195 0.02239,0.7192 0.0324,0.7191 0.0432,0.7189 0.05487,0.7189 0.04304,0.4741 0.04919,0.4738 0.05597,0.473 0.0633,0.4719 0.07142,0.4706 0.0801,0.4689 0.08948,0.4668 0.09957,0.4643 0.110209,0.4616 0.121483,0.4585 0.139615,0.4756 0.151834,0.472 0.163343,0.4685 0.173986,0.465 0.183841,0.4617 0.192827,0.4586 0.201105,0.4554 0.208437,0.4525 0.214979,0.4496 0.220735,0.4468 0.6827,1.3072 0.724167,1.2839 0.763742,1.2605 0.801424,1.2369 0.837294,1.2133 0.871271,1.1896 0.903277,1.1657 0.93355,1.1418 0.961851,1.1179 0.98826,1.0937 1.223264,1.2858 1.257005,1.2515 1.288617,1.2185 1.318258,1.1864 1.346008,1.1553 1.371629,1.1253 1.395358,1.0963 1.416958,1.0682 1.436667,1.0412 1.454404,1.0152 1.687359,1.1336 1.706909,1.1021 1.725277,1.0721 1.74262,1.0434 1.75878,1.0163 1.773839,0.9904 1.78779,0.9659 1.80065,0.9429 1.81239,0.9212 1.82303,0.901 1.83643,0.8834 1.84621,0.8628 1.85622,0.8404 1.86631,0.8165 1.87671,0.7908 1.88736,0.7634 1.89809,0.7344 1.90911,0.7036 1.92032,0.671 1.93174,0.637 1.81207,0.5621 1.82153,0.5315 1.83045,0.5014 1.83872,0.4721 1.84652,0.4432 1.85362,0.4149 1.86016,0.3872 1.86607,0.3601 1.87144,0.3336 1.87616,0.3076 2.32797,0.346 2.33316,0.3097 2.33742,0.2763 2.3405,0.2454 2.34246,0.2173 2.34342,0.1918 2.34325,0.169 2.342,0.1489 2.3397,0.1315 2.33624,0.1166 4.37197,0.1853 4.3625,0.1428 4.35935,0.1003 4.36266,0.058 4.3722,0.015 4.38821,-0.027 4.41051,-0.069 4.43913,-0.1115 4.47413,-0.1535 4.5156,-0.1959 4.88549,-0.2559 4.91426,-0.3002 4.91702,-0.3404 4.89377,-0.377 4.84441,-0.4091 4.76913,-0.4374 4.66775,-0.4617 4.54035,-0.482 4.38694,-0.4982 4.2076,-0.5105 3.71756,-0.4812 3.62509,-0.5025 3.61501,-0.5379 3.68745,-0.5876 3.8422,-0.6516 4.07941,-0.7297 4.399,-0.8221 4.80106,-0.9287 5.28557,-1.0495 5.85246,-1.1846 1.39875,-0.2852 1.39669,-0.283 1.35949,-0.2708 1.28712,-0.2488 1.17983,-0.217 1.03745,-0.1752 0.85984,-0.1237 0.64731,-0.062 0.39968,0.01 0.11699,0.09 -0.15333,0.1539 -0.37643,0.217 -0.57044,0.2708 -0.7356,0.3158 -0.87174,0.3516 -0.97888,0.3781 -1.05709,0.3958 -1.10635,0.4043 -1.12653,0.4036 -1.11779,0.3939 -2.52764,0.8683 -2.34003,0.7728 -2.17873,0.6888 -2.04408,0.6161 -1.9356,0.5549 -1.8537,0.505 -1.7982,0.4665 -1.76911,0.4395 -1.76643,0.4237 -1.79008,0.4195 -2.79142,0.6439 -2.89194,0.6564 -2.97865,0.6649 -3.05135,0.6697 -3.11015,0.6708 -3.15492,0.6679 -3.18583,0.6613 -3.20278,0.6508 -3.20578,0.6365 -3.1949,0.6185 -3.80633,0.7147 -3.77543,0.6856 -3.74933,0.6589 -3.72837,0.6347 -3.7122,0.6128 -3.70093,0.5936 -3.69462,0.5765 -3.69329,0.5621 -3.69675,0.5501 -3.70527,0.5404 -3.19923,0.4586 -3.20822,0.4502 -3.21618,0.4385 -3.2232,0.4239 -3.22919,0.406 -3.23431,0.3851 -3.23849,0.3609 -3.24157,0.3337 -3.24377,0.3034 -3.24496,0.2698 -2.32173,0.1712 -2.32189,0.154 -2.32205,0.1384 -2.32221,0.1246 -2.32244,0.1122 -2.32276,0.1014 -2.32292,0.092 -2.32331,0.085 -2.32355,0.079 -2.32386,0.074 -2.65252,0.081 -2.65291,0.076 -2.65331,0.07 -2.65347,0.062 -2.6537,0.053 -2.65386,0.043 -2.65394,0.031 -2.65394,0.018 h -2.65386 l -2.6537,-0.012 -1.93387,-0.019 -1.9338,-0.027 -1.93371,-0.034 -1.93356,-0.04 -1.93363,-0.046 -1.93348,-0.05 -1.93347,-0.054 -1.9334,-0.057 -1.93348,-0.059 -1.9334,-0.06"
       style="fill:none;stroke:#000000"
       id="path83"
       sodipodi:nodetypes="ccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc" />
  </g>
</svg>

)SVG";
