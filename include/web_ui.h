// Auto-generated from www/index.html. Do not edit.
#pragma once
#include <stddef.h>
static const char index_html[] = R"rawliteral(
<!doctype html>
<html>
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<title>Xmas Tree Controller</title>
<style>
  body { font-family: Arial, Helvetica, sans-serif; padding:16px; max-width:900px; margin:auto; }
  .row { display:flex; gap:8px; align-items:center; margin:8px 0; }
  .stripe { border:1px solid #ddd; padding:8px; border-radius:6px; margin:6px 0; }
  label { margin-right:8px; }
  .hidden { display:none; }
</style>
</head>
<body>
<h1>🎄 Xmas Tree Lights Controller</h1>

<div class="row">
  <button id="btnToggle">Toggle ALL ON/OFF</button>
  <span id="globalState">Loading...</span>
</div>

<div class="row">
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

<div id="customArea" class="hidden">
  <h3>Custom per-stripe settings</h3>
  <div id="stripes"></div>
  <button id="btnApplyCustom">Apply Custom</button>
</div>

<script>
const NUM = 6;

function makeStripeControls(i) {
  const div = document.createElement('div');
  div.className = 'stripe';
  div.id = 'stripe'+i;
  div.innerHTML = `
    <strong>Stripe ${i+1}</strong>
    <div>
      <label>Mode:</label>
      <select class="mode">
        <option value="off">Always off</option>
        <option value="on">Always on</option>
        <option value="blink">Blink</option>
        <option value="glow">Glow</option>
      </select>
    </div>
    <div class="params hidden">
      <label>Freq (Hz):</label><input type="number" class="freq" value="1" step="0.1" min="0.01">
      <label>Phase (deg):</label><input type="number" class="phase" value="0" min="0" max="360">
      <label>Duty (%):</label><input type="number" class="duty" value="50" min="0" max="100">
      <label>Max (%) <span class="maxLabel hidden">for Glow</span>:</label><input type="number" class="maxb" value="100" min="0" max="100">
    </div>
  `;
  div.querySelector('.mode').addEventListener('change', (ev)=>{
    const m = ev.target.value;
    const p = div.querySelector('.params');
    if (m === 'blink' || m === 'glow') p.classList.remove('hidden'); else p.classList.add('hidden');
    const maxLabel = div.querySelector('.maxLabel');
    if (m==='glow') maxLabel.classList.remove('hidden'); else maxLabel.classList.add('hidden');
  });
  return div;
}

window.addEventListener('load', () => {
  const stripesDiv = document.getElementById('stripes');
  for (let i=0;i<NUM;i++) stripesDiv.appendChild(makeStripeControls(i));

  const modeSelect = document.getElementById('modeSelect');
  const customArea = document.getElementById('customArea');
  modeSelect.addEventListener('change', ()=>{
    customArea.classList.toggle('hidden', modeSelect.value!=='custom');
    sendSettings();
  });

  document.getElementById('btnToggle').addEventListener('click', ()=>{
    fetch('/api/toggle').then(()=> refreshStatus());
  });

  document.getElementById('btnApplyCustom').addEventListener('click', ()=> sendSettings());

  refreshStatus();
  setInterval(refreshStatus, 2000);
});

function gatherCustom() {
  const arr = [];
  for (let i=0;i<NUM;i++){
    const div = document.getElementById('stripe'+i);
    const mode = div.querySelector('.mode').value;
    const params = {};
    if (mode==='blink' || mode==='glow') {
      params.freq = parseFloat(div.querySelector('.freq').value) || 1;
      params.phase = parseFloat(div.querySelector('.phase').value) || 0;
      params.duty = parseFloat(div.querySelector('.duty').value) || 50;
      params.maxb = parseFloat(div.querySelector('.maxb').value) || 100;
    }
    arr.push({mode, params});
  }
  return arr;
}

function sendSettings() {
  const payload = {
    mode: document.getElementById('modeSelect').value,
    custom: gatherCustom()
  };
  fetch('/api/set', {
    method:'POST',
    headers:{'Content-Type':'application/json'},
    body: JSON.stringify(payload)
  }).then(r=>r.text()).then(t=>{ console.log('set result', t); refreshStatus(); });
}

function refreshStatus() {
  fetch('/api/status').then(r=>r.json()).then(json=>{
    document.getElementById('globalState').innerText = json.global_on ? 'Global: ON' : 'Global: OFF';
    document.getElementById('modeSelect').value = json.mode;
    document.getElementById('customArea').classList.toggle('hidden', json.mode!=='custom');
    if (json.custom && Array.isArray(json.custom)) {
      for (let i=0;i<NUM;i++){
        const div = document.getElementById('stripe'+i);
        const s = json.custom[i] || {mode:'off', params:{}};
        div.querySelector('.mode').value = s.mode || 'off';
        if (s.params) {
          div.querySelector('.freq').value = s.params.freq || 1;
          div.querySelector('.phase').value = s.params.phase || 0;
          div.querySelector('.duty').value = s.params.duty || 50;
          div.querySelector('.maxb').value = s.params.maxb || 100;
        }
        const ev = new Event('change');
        div.querySelector('.mode').dispatchEvent(ev);
      }
    }
  }).catch(e=> console.log('status error', e));
}
</script>
</body>
</html>

)rawliteral";
