// DitroniX.net: exercise actual dashboard rendering with clearly synthetic snapshots.
import fs from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';
const html=fs.readFileSync(new URL('../web/dashboard.html',import.meta.url),'utf8');
const source=html.match(/<script>([\s\S]*?)<\/script>/)[1].replace(/poll\(\);\s*$/,'');
const elements=new Map(),labels=[];
const canvasContext={scale(){},clearRect(){},fillText(v){labels.push(v);},beginPath(){},moveTo(){},lineTo(){},stroke(){}};
function element(){return {textContent:'',addEventListener(){},append(){},replaceChildren(){},getBoundingClientRect(){return {width:500,height:190};},getContext(){return canvasContext;}};}
const context=vm.createContext({document:{getElementById(id){if(!elements.has(id))elements.set(id,element());return elements.get(id);},createElement:element,body:{}},
 window:{devicePixelRatio:1,addEventListener(){}},getComputedStyle(){return {getPropertyValue(){return '#123456';}};},Number,AbortController,setTimeout,clearTimeout});
vm.runInContext(source,context);
function draw(d){context.snapshot=d;vm.runInContext('draw(snapshot)',context);}
const data={phase:1,seq:1,uptime_ms:1000,valid:true,age_ms:20,version:'synthetic-test',display_voltage_cutoff_v:10,
 voltage:[1.4,1.4,1.4],display_voltage:[0,0,0],current:[.62,.008,.008],display_current:[0,0,0],mute_current_at_zero_voltage:true,current_display_muted:true,model_state:'No mains reference',model_trained:true};
draw(data);assert.equal(elements.get('voltage').textContent,'0.00');assert.equal(elements.get('current').textContent,'0.000');
assert.equal(data.voltage[0],1.4);assert.equal(data.current[0],.62);assert.equal(vm.runInContext('points[0].i',context),0);
elements.get('raw-current').checked=true;draw(data);assert.equal(elements.get('current').textContent,'0.620');
assert.equal(vm.runInContext('points[0].i',context),.62);
elements.get('raw-current').checked=false;
draw({...data,seq:2,uptime_ms:1500,voltage:[240,240,240],display_voltage:[240,240,240],current:[1.36,0,0],display_current:[1.36,0,0],current_display_muted:false});
assert.equal(elements.get('voltage').textContent,'240.00');assert.equal(elements.get('current').textContent,'1.360');
assert.equal(vm.runInContext('points.length',context),1);
draw({...data,seq:3,uptime_ms:2000,display_voltage_cutoff_v:0,display_voltage:data.voltage});
assert.equal(vm.runInContext('points.length',context),1);assert.equal(elements.get('voltage').textContent,'1.40');
draw({...data,seq:1,uptime_ms:100});assert.equal(vm.runInContext('points.length',context),1);
assert.ok(!labels.some(t=>/^\-0\.0+$/.test(t)));
console.log('PASS: voltage cutoff, current squelch/raw-view switch, raw preservation, normal readings, trend reset and axis labels. Synthetic UI checks only.');
