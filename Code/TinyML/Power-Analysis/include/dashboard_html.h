/* Generated from web/dashboard.html by scripts/embed_dashboard.py. DitroniX.net */
#pragma once
#include <pgmspace.h>
const char DASHBOARD_HTML[] PROGMEM=R"IPEM_DASH(<!doctype html>
<html lang="en-GB"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>TinyML Power Analysis | DitroniX</title>
<style>
:root{color-scheme:light dark;--bg:#f0f4f8;--panel:white;--ink:#14253d;--muted:#53657b;--line:#cbd6e2;--accent:#1b6597;--tag:#e2f0fa}
@media(prefers-color-scheme:dark){:root{--bg:#101725;--panel:#1a2639;--ink:#eff5ff;--muted:#afc0d5;--line:#3e526e;--accent:#9ddaff;--tag:#263e56}}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.5 system-ui,sans-serif}main{max-width:1120px;margin:auto;padding:28px 22px}
header{border-bottom:1px solid var(--line);padding-bottom:20px;margin-bottom:22px}.brand{letter-spacing:.08em;font-size:.8rem;color:var(--muted);font-weight:700}h1{font-size:clamp(1.7rem,4vw,2.6rem);margin:8px 0}h2{font-size:1.15rem;margin:0 0 14px}p{margin:8px 0}a{color:var(--accent)}.subtle{color:var(--muted)}.badge{display:inline-block;border:1px solid var(--line);border-radius:999px;padding:4px 12px;background:var(--tag);font-size:.9rem}
.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:16px}.card{background:var(--panel);border:1px solid var(--line);border-radius:14px;padding:20px;min-width:0}.value{font-size:2.1rem;font-weight:700;line-height:1.25}.unit{font-size:1rem;color:var(--muted);margin-left:5px}.label{color:var(--muted);font-size:.9rem}.wide{grid-column:1/-1}.split{display:grid;grid-template-columns:1fr 1fr;gap:20px}.state{font-size:1.7rem;font-weight:700}.notice{border-left:4px solid #e3b515;padding:10px 16px;margin:20px 0;background:var(--panel)}canvas{display:block;width:100%;height:190px}table{width:100%;border-collapse:collapse}th,td{text-align:left;border-bottom:1px solid var(--line);padding:9px 10px;white-space:nowrap}th{color:var(--muted);font-size:.9rem}.table-wrap{overflow:auto}button{background:var(--tag);border:1px solid var(--line);border-radius:6px;color:var(--ink);padding:9px 14px;cursor:pointer}footer{border-top:1px solid var(--line);margin-top:24px;padding-top:16px;display:flex;justify-content:space-between;gap:12px;font-size:.9rem}details{margin-top:12px}summary{cursor:pointer}pre{white-space:pre-wrap;overflow-wrap:anywhere;font:13px/1.5 monospace}li{margin:6px 0}.online{color:var(--accent)}
@media(max-width:700px){.grid{grid-template-columns:1fr 1fr}.split{grid-template-columns:1fr}.model{grid-column:1/-1}.value{font-size:1.8rem}main{padding:20px 14px}}
@media(max-width:420px){.grid{grid-template-columns:1fr}.model{grid-column:auto}}
@page{size:A4;margin:15mm;@bottom-left{content:"DitroniX.net"}@bottom-right{content:"Page " counter(page)}}
@media print{body{background:#fff;color:#14253d;font-size:10pt;--panel:white;--ink:#14253d;--muted:#53657b;--line:#cbd6e2;--accent:#1b6597;--tag:#e2f0fa}main{padding:0}.card{break-inside:avoid;padding:12px}.grid{gap:10px}.value{font-size:21pt}canvas{height:150px}button,.no-print{display:none}header{padding-bottom:8px;margin-bottom:12px}h1{font-size:23pt}.notice{margin:10px 0}.wide{break-inside:avoid}footer{font-size:8pt}}
</style></head><body><main>
<header><div class="brand">DITRONIX · IPEM S3-AI</div><h1>TinyML Power Analysis</h1>
<p class="subtle">Real ATM90E36A measurements. A small model running on the IPEM S3-AI. One view alongside the optional OLED.</p>
<p><span id="connection" class="badge" role="status">Connecting to board…</span> <span id="version" class="subtle"></span></p></header>
<div class="notice"><strong>Development measurement example.</strong> Calibration has not been independently verified. Readings use the E36's existing register gains and the displayed software multipliers. Model outputs describe only the trained task.</div>
<section class="grid" aria-label="Live measurements and model">
<div class="card"><div id="voltage-label" class="label">Selected voltage</div><div><span id="voltage" class="value">—</span><span class="unit">V RMS</span></div><p class="label">Measured by the ATM90E36A</p><p id="voltage-cutoff" class="label">Voltage cutoff: loading</p></div>
<div class="card"><div id="current-label" class="label">Selected current</div><div><span id="current" class="value">—</span><span class="unit">A RMS</span></div><p id="current-note" class="label">RMS current</p><label class="label no-print"><input id="raw-current" type="checkbox"> Show raw current (this browser)</label></div>
<div class="card model"><div class="label">TinyML result</div><div id="model-state" class="state" role="status">Waiting for data</div><p id="model-detail" class="label">A model needs labelled recordings before recognising a load.</p></div>
<div class="card wide"><div class="split"><div><h2>Voltage trend</h2><canvas id="v-trend" aria-label="Recent selected-channel RMS voltage trend"></canvas></div><div><h2>Current trend</h2><canvas id="i-trend" aria-label="Recent selected-channel RMS current trend"></canvas></div></div><p class="label">Up to 120 browser observations; these are RMS trends, not sampled sine waves. Values and units are shown above and in the table below. Reopening the page starts a new trend.</p></div>
<div class="card wide"><h2>Across the three channels</h2><div class="table-wrap"><table><thead><tr><th>Channel</th><th>Voltage RMS (V)</th><th>Current RMS (A)</th></tr></thead><tbody id="channels"><tr><td colspan="3">Waiting for measurements</td></tr></tbody></table></div><p><span id="frequency">Frequency: —</span> · <span id="apparent">Selected apparent power: —</span></p><p class="label">Apparent power is derived as V RMS × A RMS. It is VA, not an active-power measurement in watts. Shared single-phase voltage inputs do not create a three-phase supply.</p></div>
<div class="card wide"><h2>What is the model doing?</h2><div class="split"><div><p>Every eight valid half-second register polls form a non-overlapping window. The model receives:</p><ul><li>Mean selected-channel voltage.</li><li>Mean selected-channel current.</li><li>Current variation within that window.</li></ul><p>It compares this pattern with recorded <strong>idle</strong> and <strong>running</strong> examples. A pattern outside the example's distance limits is labelled <strong>Unknown</strong>.</p></div><div><p id="scores">Class scores: not available</p><p id="window">Feature window: waiting</p><p id="timing">Inference time: not available</p><p class="label">Class scores are relative model outputs, not calibrated confidence percentages. No voltage, no valid data, changed settings and an untrained model are reported separately.</p></div></div></div>
<div class="card wide"><h2>Reproduce this result</h2><p><a href="https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics">TinyML Basics</a> · <a href="https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current">Power Analysis</a> · <a href="https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-E36-Integration">E36 Integration</a> · <a href="https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Test-Summary">Test Summary</a> · <a href="https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Power-Analysis/">Firmware, recording and model instructions</a></p><p class="no-print"><button id="download" type="button">Download this snapshot and settings</button> <button type="button" onclick="window.print()">Print this view</button></p><details><summary>Register settings and software multipliers</summary><p class="label">The settings identifier binds a model to its measurement configuration. It is a change-detection identifier, not a security check.</p><pre id="settings">Loading…</pre></details></div>
</section><footer><a href="https://ditronix.net/">DitroniX.net</a><span>Local board dashboard · read-only</span></footer>
</main><script>
'use strict';
let latest=null,settings=null,lastSeq=-1,lastSuccess=0,lastUptime=0,lastCutoff=null,lastPhase=null,lastMute=null,lastRaw=null,lastSettingsId=null;const points=[];
const el=id=>document.getElementById(id);
const fmt=(x,n=2)=>typeof x==='number'&&Number.isFinite(x)?x.toFixed(n):'—';
function plot(id,key,unit){const canvas=el(id),rect=canvas.getBoundingClientRect(),dpr=window.devicePixelRatio||1;
 canvas.width=rect.width*dpr;canvas.height=rect.height*dpr;const c=canvas.getContext('2d');c.scale(dpr,dpr);
 const w=rect.width,h=rect.height,pad=45,values=points.filter(p=>typeof p[key]==='number');
 c.clearRect(0,0,w,h);const style=getComputedStyle(document.body);c.font='11px system-ui';c.fillStyle=style.getPropertyValue('--muted');
 if(!values.length){c.fillText('Waiting for valid measurements',pad,h/2);return;}
 let min=Math.min(...values.map(p=>p[key])),max=Math.max(...values.map(p=>p[key]));const margin=Math.max((max-min)*.15,key==='v'?.5:.01);min=Math.max(0,min-margin);max+=margin;
 const digits=key==='v'?1:(max-min<.1?3:2);c.strokeStyle=style.getPropertyValue('--line');c.lineWidth=1;for(let n=0;n<=3;n++){const y=12+n*(h-40)/3;c.beginPath();c.moveTo(pad,y);c.lineTo(w-8,y);c.stroke();c.fillText(fmt(n===3?min:Math.max(min,max-(max-min)*n/3),digits),2,y+4);}
 c.fillText(unit,2,h-5);c.fillText('Recent →',w-75,h-5);c.strokeStyle=style.getPropertyValue('--accent');c.lineWidth=2;c.beginPath();let open=false;
 points.forEach((p,n)=>{if(typeof p[key]!=='number'){open=false;return;}const x=pad+n*(w-pad-8)/Math.max(1,points.length-1),y=12+(max-p[key])/(max-min)*(h-40);if(open)c.lineTo(x,y);else c.moveTo(x,y);open=true;});c.stroke();}
async function get(path){const controller=new AbortController(),timeout=setTimeout(()=>controller.abort(),1800);try{const r=await fetch(path,{cache:'no-store',signal:controller.signal});if(!r.ok)throw Error(r.status);return await r.json();}finally{clearTimeout(timeout);}}
function draw(d){const p=d.phase-1,volts=d.display_voltage||d.voltage,rawCurrent=el('raw-current').checked;
 const amps=rawCurrent?d.current:(d.display_current||d.current);el('version').textContent='Firmware '+d.version;
 el('connection').textContent=d.valid?'Board online · data age '+d.age_ms+' ms':'Board online · meter data unavailable';
 el('voltage-label').textContent='Voltage V'+d.phase;el('current-label').textContent='Current I'+d.phase;
 el('voltage').textContent=fmt(volts[p]);el('current').textContent=fmt(amps[p],3);
 el('current-note').textContent=rawCurrent?'Raw current view; no display squelch.':d.current_display_muted?'Current display squelched. Raw values are included in the snapshot.':'RMS magnitude; raw values are included in the snapshot.';
 el('voltage-cutoff').textContent='Voltage cutoff: '+fmt(d.display_voltage_cutoff_v)+' V after gain/scaling. Raw values are included in the snapshot.';
 el('model-state').textContent=d.model_state;el('model-detail').textContent=d.model_trained?'Model checks the recorded task once per valid window.':'No trained bench model installed. Record labelled examples first.';
 el('channels').replaceChildren(...volts.map((v,n)=>{const tr=document.createElement('tr');['V'+(n+1)+' / I'+(n+1),fmt(v),fmt(amps[n],3)].forEach(text=>{const td=document.createElement('td');td.textContent=text;tr.append(td);});return tr;}));
 el('frequency').textContent='Frequency: '+fmt(d.frequency)+' Hz';el('apparent').textContent='Selected apparent power: '+fmt(!rawCurrent&&d.current_display_muted?null:d.apparent_va)+' VA';
 el('scores').textContent='Class scores — idle: '+fmt(d.score_idle,4)+', running: '+fmt(d.score_running,4);
 el('window').textContent=d.feature_ready?'Window '+d.feature_id+': '+fmt(d.mean_voltage)+' V, '+fmt(d.mean_current,4)+' A, current CV '+fmt(d.current_cv,4):'Feature window: collecting or unavailable';
 el('timing').textContent='Inference time: '+fmt(d.inference_us,0)+' microseconds (model call only)';
 if(d.uptime_ms<lastUptime||d.display_voltage_cutoff_v!==lastCutoff||d.phase!==lastPhase||d.mute_current_at_zero_voltage!==lastMute||rawCurrent!==lastRaw||d.settings_id!==lastSettingsId){points.length=0;lastSeq=-1;}
 lastUptime=d.uptime_ms;lastCutoff=d.display_voltage_cutoff_v;lastPhase=d.phase;lastMute=d.mute_current_at_zero_voltage;lastRaw=rawCurrent;lastSettingsId=d.settings_id;
 if(d.seq!==lastSeq){points.push({v:volts[p],i:amps[p]});if(points.length>120)points.shift();lastSeq=d.seq;}
 plot('v-trend','v','V');plot('i-trend','i','A');}
async function poll(){try{const d=await get('/api/data');latest=d;lastSuccess=Date.now();draw(d);
 if(!settings||settings.settings_id!==d.settings_id||settings.display_voltage_cutoff_v!==d.display_voltage_cutoff_v||settings.mute_current_at_zero_voltage!==d.mute_current_at_zero_voltage){settings=await get('/api/settings');el('settings').textContent=JSON.stringify(settings,null,2);}}
 catch(e){el('connection').textContent='Connection unavailable · last update '+(lastSuccess?Math.round((Date.now()-lastSuccess)/1000)+' seconds ago':'not received');el('model-state').textContent='No live connection';el('voltage').textContent=el('current').textContent='—';}
 finally{setTimeout(poll,1000);}}
el('raw-current').addEventListener('change',()=>{if(latest)draw(latest);});
el('download').addEventListener('click',()=>{if(!latest)return;const blob=new Blob([JSON.stringify({source:'IPEM S3-AI local dashboard',snapshot:latest,settings,browser_view:{show_raw_current:el('raw-current').checked}},null,2)],{type:'application/json'});const a=document.createElement('a');a.href=URL.createObjectURL(blob);a.download='IPEM-TinyML-Power-Snapshot.json';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000);});
window.addEventListener('resize',()=>{plot('v-trend','v','V');plot('i-trend','i','A');});window.addEventListener('beforeprint',()=>{plot('v-trend','v','V');plot('i-trend','i','A');});poll();
</script></body></html>
)IPEM_DASH";
