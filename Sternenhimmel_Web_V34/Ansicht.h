#pragma once
#include <Arduino.h>
static const char SEITE[] PROGMEM = R"STERNWEB(<!doctype html>
<html lang="de">
<head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#0c1220"><title>StarLight</title>
<style>
*{box-sizing:border-box}html{color-scheme:dark;--amber:#ffd091;--pale:#e7edf9;--gray:#abbad2;--base:#10192a;--line:#2c3a50;--mint:#83dfbd}
body{margin:0;color:var(--pale);font:15px/1.45 system-ui,sans-serif;background:radial-gradient(ellipse at 86% 0,#22325777,transparent 58%),#0a111f;min-height:100vh}
main{width:min(1024px,94%);margin:auto;padding:28px 0 42px}header,.row,.end,.toggle,.inputs,.btns,.status{display:flex;align-items:center;gap:12px}
header,.end{justify-content:space-between}header{margin-bottom:26px;flex-wrap:wrap}
.logo{width:42px;height:42px;fill:var(--amber);filter:drop-shadow(0 0 12px #ffbd6150)}
h1,h2,h3,p{margin:0}h1{font-size:clamp(23px,3vw,30px);letter-spacing:-.9px;font-weight:650}h2{font-size:24px;letter-spacing:-.6px}
h3{font-size:16px;font-weight:620}.sub,small{font-size:13px;color:var(--gray)}.status{font-size:13px;gap:8px;color:var(--gray)}
#lamp{height:9px;width:9px;border-radius:50%;background:#dfad75}#lamp.on{background:var(--mint);box-shadow:0 0 10px #66dfbc44}
.layout{display:grid;grid-template-columns:310px minmax(0,1fr);gap:20px;align-items:start}
.panel{padding:24px;border:1px solid var(--line);border-radius:20px;background:#111b2c;box-shadow:0 16px 45px #05091233}
aside.panel{padding:21px;background:linear-gradient(165deg,#17263e,#101929)}
#channels{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin:18px 0}
button,input,select{font:inherit;color:inherit;accent-color:var(--amber);min-width:0}button{background:#1b293e;border:1px solid #33425a;border-radius:11px;padding:11px 15px;cursor:pointer;font-size:14px;font-weight:550;min-height:44px}
button:focus-visible,input:focus-visible{outline:2px solid #9dc6ff;outline-offset:3px}button:hover:enabled{border-color:#94a7c8}button:disabled,fieldset:disabled{opacity:.55;cursor:default}
button[aria-pressed=true]{background:#352e2a;border-color:var(--amber);color:var(--amber)}
.channel{position:relative;padding:8px 0;display:grid;justify-items:center;gap:3px;color:#a6b6ce;background:#101b2c;font-variant-numeric:tabular-nums}
.channel:before{content:"";display:block;width:16px;height:16px;clip-path:polygon(50% 0,61% 36%,98% 38%,68% 60%,79% 100%,50% 76%,19% 99%,29% 60%,1% 38%,38% 36%);background:#485975}
.channel.an:before{background:var(--amber)}.channel.tmp:after{content:"";width:6px;height:6px;position:absolute;right:5px;top:5px;background:#98bdff;border-radius:50%}
.legend{display:flex;flex-wrap:wrap;gap:6px 15px;font-size:12px;color:var(--gray)}
.legend span:before{content:"";display:inline-block;width:7px;height:7px;border-radius:50%;background:var(--amber);margin-right:6px}.legend span+span:before{background:#98bdff}
hr{border:none;border-top:1px solid var(--line);margin:19px 0}
.device{font-size:13px;color:var(--gray);display:grid;gap:8px}#sync{font-size:12px;padding:3px 6px;border:0;color:#a9caff;background:transparent;min-height:36px}
.toggle{font-size:14px;cursor:pointer}.toggle input{appearance:none;position:relative;width:48px;height:28px;background:#374760;border-radius:30px;margin:0}
.toggle input:before{content:"";position:absolute;background:#fff;width:20px;height:20px;border-radius:50%;top:4px;left:4px;transition:transform .18s}
.toggle input:checked{background:var(--amber)}.toggle input:checked:before{transform:translateX(20px);background:#302418}
fieldset{border:0;padding:0;min-width:0;margin:0}#modes{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px;margin:12px 0}
.mode{display:flex;flex-direction:column;align-items:start;gap:8px;background:#101a2b;color:#c5d2e7;padding:12px;font-size:13px;text-align:left}
.mode svg{height:25px;width:100%;max-width:118px;color:#92b4ef}.mode[aria-pressed=true] svg{color:inherit}.mode span{display:flex;gap:6px}.mode i{font-style:normal;opacity:.72}
#desc{min-height:20px}#reset{font-size:13px;background:transparent;border:0;color:var(--amber);min-height:30px;padding:5px}
.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px 18px;margin-top:12px}
.grid label{display:flex;flex-direction:column;gap:6px;font-size:13px;color:#bdcce1}.grid output{font-size:14px;color:var(--amber);font-variant-numeric:tabular-nums}
.inputs{border:1px solid #34455f;background:#0d1626;border-radius:10px;padding:0 12px 0 0;gap:4px}.inputs input{width:100%;border:0;background:transparent;padding:10px 0 10px 12px;color:var(--pale);font-size:16px;font-variant-numeric:tabular-nums}
input[type=range]{width:100%;margin:2px 0;height:25px}.inputs span{color:var(--gray);font-size:13px}
#note{margin-top:9px}.actions{display:flex;gap:8px;align-items:center;flex-wrap:wrap;border-top:1px solid var(--line);margin-top:21px;padding-top:16px}
#restore{margin-right:auto;background:transparent;color:var(--gray)}
#save{background:var(--amber);color:#271e14;border-color:var(--amber);font-weight:680}
#msg{min-height:22px;margin-top:11px;font-size:14px;color:var(--mint)}#msg.err,#fault{color:#ffb1a4}#fault{margin-bottom:12px}
#shoot{margin-top:14px}#preview{font-size:13px;color:var(--amber);margin-bottom:12px}
[hidden]{display:none!important}.state{display:inline-flex;font-size:13px;color:var(--gray)}
@media(max-width:860px){.layout{grid-template-columns:245px minmax(0,1fr);gap:14px}.panel,aside.panel{padding:17px}.mode{padding:9px}.mode span{gap:4px}#modes{grid-template-columns:repeat(2,1fr)}}
@media(max-width:720px){main{width:94%;padding:16px 0 26px}header{margin-bottom:14px;gap:7px}.layout{grid-template-columns:minmax(0,1fr);gap:12px}#channels{grid-template-columns:repeat(8,1fr);gap:4px;margin:10px 0}.channel{padding:5px 0;font-size:12px}.channel:before{width:12px;height:12px}.channel.tmp:after{width:4px;height:4px;right:3px;top:3px}.panel,aside.panel{padding:14px;border-radius:15px}.device,aside hr{display:none}.grid{gap:12px}.mode{font-size:13px;padding:10px}.actions button{flex:1;padding:10px 8px}#restore{margin-right:0}#modes{gap:7px}.grid label{font-size:12px}.status{margin-left:3px}.logo{height:32px;width:32px}hr{margin:14px 0}.end{gap:6px;flex-wrap:wrap}.actions{background:#111b2cf7;position:sticky;bottom:0;padding:10px 0;z-index:3}.actions button{font-size:13px}}
main{max-width:980px;padding-top:22px}
header{margin-bottom:19px}.brand{gap:9px}.brand .logo{width:37px}.brand h1{font-size:26px}
nav,.lang{display:flex;gap:4px}nav{border-bottom:1px solid var(--line);margin:0 0 22px;gap:20px}
nav button,.lang button,.link{background:none;border:0;color:var(--gray);padding:7px;min-height:36px;border-radius:0}
nav button,nav button[aria-pressed=true]{padding:4px 1px 14px;border-bottom:2px solid transparent;letter-spacing:.1px}
nav button[aria-pressed=true],.lang button[aria-pressed=true]{background:none;border-color:var(--amber);color:var(--amber)}
.lang{gap:0;align-items:center;border:1px solid var(--line);border-radius:11px;padding:3px}
.lang button{min-height:30px;font-size:12px;padding:3px 9px;border-radius:7px}
.lang button[aria-pressed=true]{background:#3a332d}
.link{color:#abd2ff;min-height:32px;padding:3px 0}
#home,#setup{max-width:840px;margin:auto}.summary{position:relative;overflow:hidden;padding:24px 26px;background:linear-gradient(112deg,#17263e,#172a4b)}
#stars{position:absolute;inset:0 0 0 auto;height:100%;width:58%;opacity:.94;mask-image:linear-gradient(90deg,transparent 0%,black 60%);pointer-events:none}
.summary h2{margin:4px 0;font-size:clamp(24px,4vw,36px);line-height:1.18}
.summary>div{position:relative}.over{text-transform:uppercase;letter-spacing:1.8px;font-size:11px;font-weight:650;color:#a8c9fa}
#liveInfo{color:#c6d6ef;font-size:13px;margin-top:8px}.pair{display:flex;align-items:center;gap:8px;flex-wrap:wrap}
#shortcuts{margin-top:19px}.heading{margin:0 0 12px}.heading h3{font-size:18px}
#presets{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px}
.preset{display:flex;gap:10px;justify-content:flex-start;align-items:center;padding:15px 13px;background:#142137;color:#dae6fa;font-size:15px;border-radius:15px}
.preset svg{width:29px;height:29px;flex:none;color:#9ebbf2}
.preset[aria-pressed=true] svg{color:inherit}.preset[aria-pressed=true]{background:linear-gradient(105deg,#41362d,#292627)}
#adjust{margin:14px 0;padding:20px 23px}#hint{margin-top:5px;color:#b1c2dd;line-height:1.55;font-size:14px;max-width:640px}
#settings{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px 24px}
#settings:not(:empty){margin-top:17px}
.rangeLine{display:grid;gap:5px;font-size:14px}.rangeLine output{font-size:15px;color:var(--amber);font-weight:600;white-space:nowrap;font-variant-numeric:tabular-nums}
input[type=range]{cursor:pointer}.primary{background:var(--amber);border-color:var(--amber);color:#281c17;font-weight:650}
#homeButtons{display:flex;gap:8px;margin-top:16px;justify-content:flex-end;align-items:center;flex-wrap:wrap}
#revert{margin-right:auto}.info{color:var(--mint);font-size:14px;line-height:1.5;margin:10px 0 0}
.noteBox{margin:0 0 16px;border:1px solid #365681;background:#152947;border-radius:14px;padding:11px 16px;display:flex;justify-content:space-between;align-items:center;gap:12px;color:#c8dcfb;font-size:14px}
.noteBox button{padding:0;white-space:nowrap}
#setup{display:grid;gap:14px}#setup h2{font-size:22px;margin-bottom:8px}#setup p{max-width:680px;color:#c6d4e9;font-size:14px;margin:6px 0 13px}
#setup .fields{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin:14px 0}
#setup .field{display:grid;gap:6px;font-size:14px;min-width:0}
select,input[type=password],input[type=text]{min-width:0;width:100%;color:#e7edf9;background:#0b1525;border:1px solid #3d506d;border-radius:10px;padding:11px 12px;font-size:16px}
#choices{display:flex;flex-wrap:wrap;gap:6px;margin-top:10px}#choices button{min-height:35px;font-size:13px;overflow-wrap:anywhere;max-width:100%}
#setup .netmsg{color:var(--mint);margin:12px 0 0}#setup .err,.err,#fault{color:#ffc1ab}
#sceneChannels,#outputList{overflow-wrap:anywhere;color:var(--amber);font-size:14px;line-height:1.55;margin:6px 0 12px}
#sceneChannels.empty{color:#ffb6a1}#pwmValue{margin:12px 0 0;color:#b9daef;font-variant-numeric:tabular-nums;font-size:13px}
#playProfiles{margin-bottom:10px}#joinPanel{margin-top:18px}#pwLabel input{margin:0 6px 0 0}
details summary{cursor:pointer;font-weight:600;padding:5px 0}details p:first-of-type{padding-top:10px}
a{color:var(--amber);text-underline-offset:3px}#fault{overflow-wrap:anywhere}#notice{min-height:20px}
#foot{margin-top:18px;padding:4px;color:#93a6c4;font-size:12px;gap:10px;flex-wrap:wrap}
#foot button{font-size:12px}
@media(max-width:720px){.status{font-size:12px}.brand h1{font-size:22px}.brand .logo{width:28px}.brand{gap:5px}.tools{gap:7px}
nav{justify-content:space-between;gap:7px;margin-bottom:14px}nav button{font-size:13px}
#presets{grid-template-columns:repeat(2,minmax(0,1fr));gap:8px}.preset{font-size:14px;gap:8px;padding:13px 10px}.preset svg{width:25px;height:25px}
.summary{padding:18px}.summary #stars{width:53%}#settings,#setup .fields{grid-template-columns:minmax(0,1fr);gap:10px}#adjust{padding:16px}
#homeButtons>button:not(.link){flex:1;padding:10px 11px}#homeButtons{gap:7px}#shortcuts{margin-top:14px}.noteBox{font-size:13px;padding:8px 11px}.rangeLine{gap:2px}
#setup h2{font-size:20px}.panel{padding:16px}.heading h3{font-size:16px}}
@media(max-width:410px){.status #status{max-width:80px;text-overflow:ellipsis;white-space:nowrap;overflow:hidden}.preset{gap:6px;padding:12px 8px;font-size:13px}#revert{font-size:12px}.summary{padding:15px}.lang button{padding:3px 7px}.brand h1{font-size:20px}}
@media(max-width:345px){.status #status{display:none}nav button{font-size:12px}.preset svg{width:20px}#homeButtons>#revert{width:100%;text-align:left}}


#auRoot{max-width:900px;margin:auto;display:grid;gap:14px}
#auRoot h2{font-size:21px}
#auRoot .auBody{display:grid;gap:16px;margin-top:16px}
#auRoot .auGroup{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:15px 23px}
#auRoot label:not(.toggle){display:grid;gap:6px;min-width:0;font-size:14px;color:#c7d7f0}
#auRoot .toggle{flex:none}
#auRoot .auTitle{display:flex;align-items:center;gap:10px}
#auRoot .auTitle svg{width:26px;height:26px;color:var(--amber);flex:none}
#auRoot .auTitle+label{margin-left:auto}
#auRoot output{color:var(--amber);font-size:14px;font-weight:600;white-space:nowrap;font-variant-numeric:tabular-nums}
#auRoot p{font-size:14px;line-height:1.55;color:#b8cbe6}
#auRoot .auBox{padding:14px 16px;border:1px solid #334964;border-radius:13px;background:#13243c}
#auRoot .auBox p{margin-top:5px}
#auRoot .auBox strong{font-weight:600;color:#e3efff}
#auRoot .auActions{position:sticky;bottom:0;background:#111b2cf7;z-index:3;display:flex;align-items:center;gap:12px;padding:12px 16px;flex-wrap:wrap}
#auRoot #auMsg{flex:1;min-width:130px;font-size:13px;color:var(--mint)}
#auRoot #auMsg.err{color:#ffc1ab}
@media(max-width:640px){
 #auRoot .auGroup{grid-template-columns:minmax(0,1fr);gap:12px}
 #auRoot .auBody{gap:12px}
 #auRoot .auActions{gap:8px;padding:10px 12px}
 #auRoot #auMsg{flex-basis:100%}
 #auRoot .auActions button{flex:1;padding:9px 5px}
 #auRoot h2{font-size:18px}
 #auRoot .auTitle svg{width:22px;height:22px}
 #auRoot .auBox{padding:12px}
}
#auRoot .auSummary{background:linear-gradient(116deg,#17263e,#1b3050)}
#auRoot .auToday,#auRoot .auTriple,#auRoot .auPair{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}
#auRoot .auPair{grid-template-columns:repeat(2,minmax(0,1fr));gap:15px 23px}
#auRoot .auToday strong{display:block;font-weight:600;letter-spacing:-.4px;font-size:clamp(23px,4vw,32px);font-variant-numeric:tabular-nums}
#auRoot #auStart{color:var(--amber)}
#auRoot .auIntro,#auRoot #auClockInfo{margin-top:7px}
#auRoot input[type=time]{width:100%;min-width:0;background:#0b1525;border:1px solid #3d506d;border-radius:10px;padding:9px 10px;font-size:16px;min-height:44px}
#auRoot input[type=time]::-webkit-date-and-time-value{text-align:left}
#auRoot #auTrigger,#auRoot #auPlace .auPair,#auRoot #auPlace .pair{margin-top:12px}
#auRoot .auMeter{height:6px;position:relative;background:#354763;border-radius:8px;margin:12px 0}
#auRoot .auMeter i{display:block;height:100%;width:0;background:var(--mint);border-radius:8px;transition:width .35s}
#auRoot .auMeter b{position:absolute;height:12px;width:2px;top:-3px;background:var(--amber)}
#auRoot #auAccumBar{background:var(--amber)}
#auRoot #auAccumValue{font-variant-numeric:tabular-nums;color:var(--amber)}
#auRoot .auCurve svg{width:100%;height:28px;color:var(--amber);margin:0 0 6px}
#auRoot #auStop{border-color:var(--amber);color:var(--amber)}
@media(max-width:640px){
 #auRoot .auPair,#auRoot .auTriple,#auRoot .auToday{gap:9px}
 #auRoot .auToday{grid-template-columns:1fr 1.5fr 1fr}
 #auRoot .auToday .over{font-size:10px;letter-spacing:.2px;overflow-wrap:anywhere}
 #auRoot .auTriple .inputs{padding-right:7px}
 #auRoot .auTriple input{padding-left:7px}
 #auRoot .auTriple label{font-size:13px}
 #auRoot #auMsg{font-size:12px}
}

#apply,#testPreset{display:none!important}
#homeButtons{position:sticky;bottom:0;background:#111b2cf7;padding:10px 0;z-index:2}
#revert,#restore{color:#c6ddff;min-height:44px}
#presets{grid-template-columns:repeat(3,minmax(0,1fr))}
nav{flex-wrap:wrap}
@media(max-width:720px){nav{display:grid;grid-template-columns:1fr 1fr;gap:4px 8px}nav button,nav button[aria-pressed=true]{padding:6px 1px;border-radius:8px}nav button[aria-pressed=true]{background:#352e2a}#presets{grid-template-columns:repeat(2,minmax(0,1fr))}}
#smartState{margin-top:5px;font-size:13px;color:var(--mint)}
#auRoot #auGeo{margin:16px 0 0;min-width:0}
#auGeo .auGroup{margin:8px 0 10px}
#auGeo .link{color:#bfd8ff;font-size:13px;font-weight:500;min-height:36px;padding:2px 0 2px 8px}
#auGeo .end{gap:12px;flex-wrap:wrap}
#auGeo select{max-width:100%;text-overflow:ellipsis}
#auGeo #auActive{font-size:13px}
#auExact{display:flex;justify-content:space-between;align-items:center;margin-top:8px;gap:6px;flex-wrap:wrap}
#auGeo #auTown{color:var(--mint);overflow-wrap:anywhere}
#auGeo details{margin-top:11px;border-top:1px solid #354763;padding-top:6px}
#auGeo summary{font-size:14px;color:#d1e4ff;padding:8px 0;font-weight:550}
#auGeo #auPlace summary{color:#aabed9;font-size:13px;font-weight:400;padding:4px 0}
#auGeo #auPlace{border:0;margin:0;padding:0}
#auGeo #auPlace:not([open]) summary{margin-top:6px}
#auGeo #auPrompt{margin-top:6px}
#auGeo #auResult{font-size:13px;min-height:20px}
#auHits{display:grid;gap:5px;margin:6px 0;max-height:300px;overflow:auto;overscroll-behavior:contain}
#auHits button{display:grid;text-align:left;gap:4px;width:100%;border-radius:8px;min-height:44px;background:#1a304c;padding:9px 12px;white-space:normal;overflow-wrap:anywhere}
#auHits button:hover,#auHits button:focus-visible{border-color:var(--amber);background:#243d5c}
#auHits button span,#auGeo .attribution,#auGeo .attribution a{font-size:12px;color:#adc6e7;line-height:1.55}
#auGeo .attribution{margin-top:8px}
#setup #openLocation{min-height:42px}
#auGeo [hidden]{display:none!important}
#auGeo #auUse,#auGeo #auMore{min-height:40px}
@media(max-width:640px){#auGeo .end{gap:0 6px}#auGeo #auGeoTitle{font-size:15px}#auGeo #auClear{min-height:30px}}

</style></head>
<body><main>
<header><div class="row brand"><svg class="logo" viewBox="0 0 44 44" aria-hidden="true"><path d="M17 3Q19 20 34 22Q20 24 17 42Q15 25 0 22Q15 19 17 3M35 0Q36 8 43 9Q36 10 35 18Q34 10 27 9Q34 8 35 0M36 29L38 34L43 36L38 38L36 43L34 38L29 36L34 34Z"/></svg><h1>StarLight</h1></div><div class="row tools"><div class="status"><span id="lamp"></span><span id="status">…</span></div><div class="lang"><button id="de" lang="de">DE</button><button id="en" lang="en">EN</button></div></div></header>
<nav><button id="tab0"></button><button id="tab1"></button><button id="tab3"></button><button id="tab2"></button></nav>
<p id="preview" hidden></p>
<div id="fault" role="alert" hidden></div>
<div id="home">
<div class="noteBox" id="invite" hidden><span id="setupHint"></span><button class="link" id="goSetup"></button></div>
<section class="panel summary"><svg id="stars" viewBox="0 0 390 120" preserveAspectRatio="xMaxYMid slice" aria-hidden="true"><defs><radialGradient id="warm"><stop stop-color="#fff3c9" stop-opacity=".85"/><stop offset="1" stop-color="#ffbf67" stop-opacity="0"/></radialGradient></defs><circle cx="210" cy="68" r="0.5" fill="#ffdfaf" opacity="0.85"/><circle cx="116" cy="39" r="0.5" fill="#ffdfaf" opacity="0.55"/><circle cx="292" cy="3" r="0.5" fill="#ffdfaf" opacity="0.95"/><circle cx="353" cy="40" r="1.3" fill="#88afdd" opacity="0.85"/><circle cx="354" cy="87" r="1" fill="#e0eaff" opacity="0.55"/><circle cx="174" cy="109" r="1" fill="#88afdd" opacity="0.55"/><circle cx="58" cy="67" r="0.5" fill="#88afdd" opacity="0.55"/><circle cx="139" cy="42" r="0.5" fill="#88afdd" opacity="0.85"/><circle cx="18" cy="46" r="1.3" fill="#ffdfaf" opacity="0.85"/><circle cx="244" cy="26" r="0.7" fill="#ffdfaf" opacity="0.85"/><circle cx="383" cy="33" r="0.5" fill="#ffdfaf" opacity="0.95"/><circle cx="349" cy="57" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="356" cy="96" r="1" fill="#e0eaff" opacity="0.85"/><circle cx="323" cy="60" r="0.7" fill="#ffdfaf" opacity="0.85"/><circle cx="234" cy="103" r="1" fill="#88afdd" opacity="0.95"/><circle cx="23" cy="37" r="0.7" fill="#ffdfaf" opacity="0.55"/><circle cx="8" cy="76" r="1" fill="#e0eaff" opacity="0.95"/><circle cx="102" cy="53" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="58" cy="109" r="0.7" fill="#88afdd" opacity="0.95"/><circle cx="31" cy="57" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="243" cy="17" r="0.7" fill="#ffdfaf" opacity="0.95"/><circle cx="377" cy="108" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="151" cy="84" r="0.5" fill="#e0eaff" opacity="0.55"/><circle cx="4" cy="57" r="1" fill="#ffdfaf" opacity="0.95"/><circle cx="269" cy="82" r="0.7" fill="#ffdfaf" opacity="0.85"/><circle cx="248" cy="35" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="169" cy="71" r="1.3" fill="#ffdfaf" opacity="0.85"/><circle cx="252" cy="40" r="1.3" fill="#e0eaff" opacity="0.85"/><circle cx="281" cy="114" r="1.3" fill="#ffdfaf" opacity="0.85"/><circle cx="130" cy="18" r="0.7" fill="#88afdd" opacity="0.55"/><circle cx="39" cy="58" r="1.3" fill="#88afdd" opacity="0.85"/><circle cx="228" cy="12" r="1" fill="#88afdd" opacity="0.55"/><circle cx="143" cy="97" r="1" fill="#ffdfaf" opacity="0.55"/><circle cx="360" cy="31" r="1.3" fill="#ffdfaf" opacity="0.95"/><circle cx="140" cy="112" r="1.3" fill="#88afdd" opacity="0.55"/><circle cx="232" cy="34" r="0.7" fill="#ffdfaf" opacity="0.95"/><circle cx="188" cy="69" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="255" cy="20" r="0.5" fill="#ffdfaf" opacity="0.85"/><circle cx="326" cy="89" r="1.3" fill="#e0eaff" opacity="0.95"/><circle cx="324" cy="97" r="1.3" fill="#ffdfaf" opacity="0.55"/><circle cx="81" cy="90" r="0.7" fill="#88afdd" opacity="0.55"/><circle cx="171" cy="41" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="109" cy="79" r="0.7" fill="#ffdfaf" opacity="0.55"/><circle cx="279" cy="4" r="0.5" fill="#ffdfaf" opacity="0.55"/><circle cx="201" cy="70" r="0.5" fill="#88afdd" opacity="0.85"/><circle cx="207" cy="18" r="1" fill="#88afdd" opacity="0.55"/><circle cx="348" cy="81" r="0.5" fill="#e0eaff" opacity="0.95"/><circle cx="304" cy="42" r="1" fill="#ffdfaf" opacity="0.55"/><circle cx="106" cy="16" r="0.7" fill="#ffdfaf" opacity="0.55"/><circle cx="39" cy="24" r="0.5" fill="#ffdfaf" opacity="0.85"/><circle cx="358" cy="36" r="1.3" fill="#e0eaff" opacity="0.55"/><circle cx="300" cy="37" r="0.7" fill="#e0eaff" opacity="0.85"/><circle cx="208" cy="100" r="0.7" fill="#88afdd" opacity="0.55"/><circle cx="246" cy="24" r="1" fill="#e0eaff" opacity="0.85"/><circle cx="242" cy="38" r="1" fill="#88afdd" opacity="0.95"/><circle cx="228" cy="65" r="1.3" fill="#e0eaff" opacity="0.85"/><circle cx="58" cy="104" r="1" fill="#88afdd" opacity="0.55"/><circle cx="129" cy="109" r="0.7" fill="#e0eaff" opacity="0.95"/><circle cx="90" cy="46" r="0.5" fill="#e0eaff" opacity="0.55"/><circle cx="218" cy="56" r="1" fill="#ffdfaf" opacity="0.85"/><circle cx="276" cy="91" r="1.3" fill="#ffdfaf" opacity="0.55"/><circle cx="118" cy="104" r="1" fill="#ffdfaf" opacity="0.55"/><circle cx="327" cy="28" r="1" fill="#88afdd" opacity="0.95"/><circle cx="326" cy="114" r="1" fill="#e0eaff" opacity="0.85"/><circle cx="3" cy="75" r="0.5" fill="#e0eaff" opacity="0.55"/><circle cx="335" cy="30" r="1" fill="#88afdd" opacity="0.55"/><circle cx="179" cy="23" r="0.5" fill="#88afdd" opacity="0.85"/><circle cx="25" cy="90" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="62" cy="22" r="1.3" fill="#e0eaff" opacity="0.55"/><circle cx="119" cy="69" r="0.5" fill="#e0eaff" opacity="0.55"/><circle cx="27" cy="8" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="286" cy="45" r="1.3" fill="#ffdfaf" opacity="0.95"/><circle cx="170" cy="59" r="0.7" fill="#88afdd" opacity="0.95"/><circle cx="250" cy="5" r="0.5" fill="#ffdfaf" opacity="0.85"/><circle cx="9" cy="108" r="0.5" fill="#ffdfaf" opacity="0.95"/><circle cx="113" cy="82" r="1.3" fill="#88afdd" opacity="0.95"/><circle cx="28" cy="51" r="1.3" fill="#88afdd" opacity="0.95"/><circle cx="345" cy="29" r="0.5" fill="#88afdd" opacity="0.85"/><circle cx="58" cy="84" r="0.7" fill="#ffdfaf" opacity="0.55"/><circle cx="131" cy="115" r="1" fill="#e0eaff" opacity="0.55"/><circle cx="275" cy="45" r="0.5" fill="#88afdd" opacity="0.95"/><circle cx="196" cy="91" r="0.5" fill="#e0eaff" opacity="0.55"/><circle cx="216" cy="3" r="1.3" fill="#e0eaff" opacity="0.55"/><circle cx="8" cy="52" r="0.7" fill="#ffdfaf" opacity="0.55"/><circle cx="292" cy="42" r="1.3" fill="#e0eaff" opacity="0.85"/><circle cx="169" cy="114" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="240" cy="83" r="1" fill="#88afdd" opacity="0.85"/><circle cx="82" cy="109" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="366" cy="78" r="0.5" fill="#e0eaff" opacity="0.85"/><circle cx="124" cy="95" r="1" fill="#88afdd" opacity="0.95"/><g transform="translate(92 22) scale(0.55)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(184 94) scale(0.6)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(130 70) scale(0.7)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(215 41) scale(1.35)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(267 64) scale(0.6)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(283 18) scale(0.5)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(307 95) scale(0.65)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><g transform="translate(349 48) scale(0.85)"><circle r="24" fill="url(#warm)"/><path d="M0 -13Q1 -1 10 0Q1 1 0 13Q-1 1 -10 0Q-1 -1 0 -13Z" fill="#ffe5ab"/></g><path d="M320 7L258 35 261 32Z" fill="#ffddaa" opacity=".8"/><circle cx="259" cy="34" r="2" fill="#ffedc5"/></svg>
<div><div class="over" id="nowLabel"></div><h2 id="nowMode">…</h2><p id="liveInfo"></p><p id="smartState"></p></div></section>
<fieldset id="shortcuts" disabled><div class="end heading"><h3 id="choose"></h3><button class="link" id="goCustom"></button></div>
<p id="sceneChannels" aria-live="polite"></p><div id="presets"></div>
<div class="panel" id="adjust"><h3 id="selection"></h3><p id="hint"></p><div id="settings"></div>
<div id="homeButtons"><button id="revert" class="link"></button><button id="savePreset" class="primary"></button></div><p id="notice" role="status" class="info"></p></div></fieldset></div>
<div id="advanced" hidden><div class="layout">
<aside class="panel"><div class="end"><h3 id="cuTitle">Kanäle</h3><span class="sub" id="count"></span></div>
<div id="channels" role="group" aria-label="Kanal wählen"></div>
<div class="legend"><span id="cuEnabled">Aktiviert</span><span id="cuTemporary">Live geändert</span></div>
<hr><div class="device"><div class="end"><span>Controller</span><span>XIAO ESP32-C3</span></div><div class="end"><span id="cuModule">PWM-Modul</span><span>PCA9685</span></div></div>
</aside>
<section class="panel">
<button type="button" class="link" id="playProfiles" hidden></button><p class="sub" id="cuPreset" style="margin-bottom:14px;color:var(--amber)" hidden></p>
<div class="end"><div><h2 id="led">LED 00</h2><div class="state" id="saved"></div></div><label class="toggle"><span id="onlabel">Aus</span><input id="on" type="checkbox" role="switch" aria-label="LED aktivieren" disabled></label></div>
<hr>
<p id="pwmValue"></p><fieldset id="editor" disabled>
<div class="end"><h3 id="cuMode">Leuchtmodus</h3><button type="button" id="reset">Standardwerte</button></div>
<div id="modes" role="group" aria-label="Leuchtmodus wählen"></div>
<p class="sub" id="desc"></p>
<hr>
<h3><span id="cuLight">Helligkeit</span> <small>· PWM</small></h3>
<div id="light" class="grid"></div>
<hr>
<h3 id="cuTimes">Zeiten</h3>
<div class="grid" id="times"></div>
<p class="sub" id="note"></p>
<button type="button" id="shoot" hidden>Sternschnuppe vormerken</button>
</fieldset>
<div class="actions">
<button type="button" id="restore" disabled>Zurücksetzen</button><button type="button" id="apply" disabled>Testen</button><button type="button" id="save" disabled>Speichern</button>
</div>
<p id="msg" role="status" aria-live="polite"></p>
<div class="end"><small id="cuHelp"></small><button type="button" id="sync">Neu laden</button></div>
</section>
</div>
</div>
<div id="schedule" hidden>
<div id="auRoot">
<section class="panel auSummary">
<div class="auToday">
<div><span class="over" id="auLocal"></span><strong id="auClock">--:--</strong></div>
<div><span class="over" id="auSetLabel"></span><strong id="auSunset">--:--</strong></div>
<div><span class="over" id="auStartLabel"></span><strong id="auStart">--:--</strong></div>
</div>
<p id="auClockInfo"></p>
</section>
<section class="panel">
<div class="end"><div class="auTitle"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" aria-hidden="true"><path d="M2 17h20M6 21h12M7 17a5 5 0 0 1 10 0M2 12h1m18 0h1M5 6l1.5 1.5M19 6l-1.5 1.5M12 2v3"/></svg><h2 id="auEvening"></h2></div>
<label class="toggle"><span id="auEveningOn"></span><input id="au0" type="checkbox" role="switch" aria-labelledby="auEvening" disabled></label></div>
<p class="auIntro" id="auPlan"></p>
<fieldset id="auGeo" class="auBox" disabled>
<div class="end"><strong id="auGeoTitle"></strong><button type="button" class="link" id="auClear"></button></div>
<div class="auGroup">
<label><span id="auCountryLabel"></span><select id="auCountry"></select></label>
<label><span id="auStateLabel"></span><select id="auState"></select></label>
</div>
<p id="auActive" role="status"></p>
<div id="auExact" hidden><strong id="auTown"></strong><button id="auRemoveTown" type="button" class="link"></button></div>
<details id="auFinder" hidden>
<summary id="auFindLabel"></summary>
<label><span id="auPrompt"></span>
<input id="auQuery" type="text" maxlength="64" autocomplete="off" spellcheck="false" aria-controls="auHits"></label>
<p id="auResult" role="status"></p><div id="auHits"></div>
<button type="button" id="auMore" hidden></button>
<button type="button" id="auRetry" hidden></button>
<div class="attribution"><span id="auCredit"></span> <a href="https://download.geonames.org/export/zip/" target="_blank" rel="noopener noreferrer">GeoNames</a> · <a href="https://creativecommons.org/licenses/by/4.0/" target="_blank" rel="noopener noreferrer">CC BY 4.0</a></div>
</details>
<details id="auPlace">
<summary id="auLocation"></summary>
<p id="auLocHint"></p>
<div class="auPair">
<label><span id="auLat"></span><span class="inputs"><input id="au1" type="number" inputmode="decimal" min="-89.9" max="89.9" step="any"><span>°</span></span></label>
<label><span id="auLon"></span><span class="inputs"><input id="au2" type="number" inputmode="decimal" min="-180" max="180" step="any"><span>°</span></span></label>
</div>
<div class="pair"><button type="button" id="auUse"></button></div>
</details>
</fieldset>

<fieldset id="auDay" class="auBody" hidden>
<div class="auGroup">
<label><span id="auSeasons"></span><select id="au18"></select></label>
<label><span id="auScene"></span><select id="au5"></select></label>
</div>
<div class="auPair">
<label><span id="auLimit"></span><input type="time" required step="60" id="au3"></label>
<label><span id="auEnd"></span><input type="time" required step="60" id="au4"></label>
</div>
<p id="auProfiles"></p>
</fieldset>
</section>
<section class="panel">
<div class="end"><div class="auTitle"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round" aria-hidden="true"><path d="M20 15.5A9 9 0 1 1 8.5 4 9 9 0 0 0 20 15.5ZM17 2l1.3 3.7L22 7l-3.7 1.3L17 12l-1.3-3.7L12 7l3.7-1.3Z"/></svg><h2 id="auChild"></h2></div>
<label class="toggle"><span id="auNightOn"></span><input id="au6" type="checkbox" role="switch" aria-labelledby="auChild" disabled></label></div>
<p id="auNightHint" class="auIntro"></p>
<fieldset id="auNightSettings" class="auBody" disabled>
<div class="auPair" id="auSleep">
<label><span id="auBed"></span><input id="au7" required type="time" step="60"></label>
<label><span id="auWake"></span><input id="au8" required type="time" step="60"></label>
</div>
<div id="auSound" class="auBox">
<div class="end"><strong id="auMicrophone"></strong><label class="toggle"><span id="auMicOn"></span><input type="checkbox" id="au9" role="switch" aria-labelledby="auMicrophone"></label></div>
<p id="auMicStatus"></p>
<div id="auTrigger" hidden>
<div class="auGroup">
<label><span class="end"><span id="auThreshold"></span><output id="auLevelLimit" for="au10"></output></span><input type="range" min="1" max="90" id="au10"></label>
<label><span id="auDuration"></span><select id="au11"></select></label>
</div>
<div class="auMeter" aria-hidden="true"><i id="auBar"></i><b id="auMark"></b></div>
<label><span class="end"><span id="auWindow"></span><output id="auWindowValue" for="au20"></output></span><input type="range" min="15" max="60" step="1" id="au20"></label>
<div class="end"><strong id="auAccum"></strong><span id="auAccumValue"></span></div>
<div class="auMeter" aria-hidden="true"><i id="auAccumBar"></i></div>
<p id="auNoiseHint"></p>
</div>
</div>
<div class="auGroup">
<label><span id="auProfile"></span><select id="au16"></select></label>
<label><span class="end"><span id="auDim"></span><output id="auCeil" for="au15"></output></span><input type="range" id="au15" min="1" max="100"></label>
</div>
<div class="auCurve">
<svg viewBox="0 0 300 25" preserveAspectRatio="none" aria-hidden="true"><path d="M0 22C50 22 50 3 100 3H200C250 3 250 22 300 22V25H0Z" fill="#ffd09114"/><path d="M0 22C50 22 50 3 100 3H200C250 3 250 22 300 22" stroke="currentColor" stroke-width="2" fill="none" vector-effect="non-scaling-stroke"/></svg>
<div class="auTriple">
<label><span id="auUp"></span><span class="inputs"><input type="number" inputmode="numeric" id="au12" required min="10" max="600" step="1"><span>s</span></span></label>
<label><span id="auQuiet"></span><span class="inputs"><input type="number" inputmode="numeric" id="au13" required min="5" max="3600" step="1"><span>s</span></span></label>
<label><span id="auDown"></span><span class="inputs"><input type="number" inputmode="numeric" id="au14" required min="10" max="1200" step="1"><span>s</span></span></label>
</div>
</div>
<p id="auCycle"></p>
<div class="pair"><button id="auTest" type="button"></button><button id="auStop" type="button" hidden></button><span class="sub" id="auPhase"></span></div>
</fieldset>
</section>
<div class="panel auActions">
<p id="auMsg" role="status" aria-live="polite"></p>
<button type="button" id="auReset" disabled></button><button type="button" id="auSave" class="primary" disabled></button>
</div>
</div>
</div>
<div id="setup" hidden>
<section class="panel"><div class="end"><h2 id="netTitle"></h2><span class="over">2.4 GHz</span></div><p id="netInfo"></p>
<div id="joinPanel" hidden><fieldset id="netfields"><button id="searchWifi"></button><div id="choices"></div>
<div class="fields"><label class="field"><span id="ssidLabel"></span><input id="ssid" type="text" autocomplete="off" autocapitalize="off" autocorrect="off" spellcheck="false" maxlength="32"></label>
<label class="field"><span id="pwCaption"></span><input type="password" id="key" autocomplete="new-password" maxlength="63" spellcheck="false" autocapitalize="off" autocorrect="off"></label></div>
<div class="end pair"><label id="pwLabel" class="sub"><input type="checkbox" id="showKey"><span id="pwShow"></span></label><button class="primary" id="joinWifi"></button></div></fieldset>
<p class="netmsg" role="status" id="netMsg"></p></div>
<hr><h3 id="whereLabel"></h3><p id="where"></p><a id="localLink" href="http://starlight.local/">http://starlight.local/</a></section>
<section class="panel"><div class="end"><h3 id="whereSun"></h3><button id="openLocation" type="button"></button></div><p id="sunHelp"></p></section>
<section class="panel"><h3 id="outputTitle"></h3><p id="outputList"></p><p id="outputInfo"></p><button class="link" id="editOutputs"></button></section>
<details class="panel"><summary id="factoryLabel"></summary><p id="setupAgain"></p><p id="erase"></p><p id="warning"></p></details>
</div>
<footer class="end" id="foot"><span>StarLight &nbsp;·&nbsp; V3.4</span><button class="link" id="refresh"></button></footer></main>

<script>
'use strict';
const offline=false;
const el=id=>document.getElementById(id);
let lang='de';try{lang=localStorage.getItem('starlight.lang')||(/^de/i.test(navigator.language)?'de':'en')}catch{}
const tr=(a,b)=>lang==='en'?b:a;
let state=null,online=false,busy=false,page=location.hash==='#auto'?3:location.hash==='#setup'?2:location.hash==='#custom'?1:0;
let working=[1,34,100,1,30],homeDirty=false,feedback=null,netError='',netResult='',netBusy=false;
const names=()=>tr(['Benutzerdefiniert','Natürlich','Daueran','Funkeln','Lichtwelle','Einschlafen','Aus'],['Custom','Natural','Always on','Twinkle','Wave','Nightfall','Off']);
function txt(id,a,b){el(id).textContent=tr(a,b)}
const icons=[
'M13 2l2.2 7.7L23 12l-7.8 2.4L13 22l-2.5-7.6L3 12l7.5-2.3ZM4 1v5M1.5 3.5h5',
'M12 2v2m0 16v2M2 12h2m16 0h2M4.6 4.6 6 6m12 12 1.4 1.4M4.6 19.4 6 18M18 6l1.4-1.4M12 6.5a5.5 5.5 0 1 1 0 11 5.5 5.5 0 1 1 0-11Z',
'M8 2l1.9 6.1L16 10l-6.1 1.9L8 18l-1.9-6.1L0 10l6.1-1.9ZM18 12l1.3 3.7L23 17l-3.7 1.3L18 22l-1.3-3.7L13 17l3.7-1.3ZM19 2v6m-3-3h6',
'M1 8Q6 2 12 8T23 8M1 13q5-6 11 0t11 0M1 18q5-6 11 0t11 0',
'M20.8 15.4A9.5 9.5 0 0 1 8.6 3.2a9.5 9.5 0 1 0 12.2 12.2ZM17 2v8m-4-4h8',
'M12 2v10M6.5 5.5a9 9 0 1 0 11 0'
];
function enabledLEDs(){
 return state?state.rows.flatMap((r,i)=>r[3]?[String(i).padStart(2,'0')]:[]):[];
}
function channelLabels(){
 const ids=enabledLEDs();
 const text=!state?'…':!ids.length?tr('Keine LED aktiv. Unter „Benutzerdefiniert“ einschalten.','No LEDs enabled. Turn them on in Custom.'):
  ids.length===16?tr('Alle 16 LEDs aktiviert','All 16 LEDs enabled'):tr('Aktive LEDs · ','Enabled LEDs · ')+ids.join(', ');
 el('sceneChannels').textContent=el('outputList').textContent=text;
 el('sceneChannels').classList.toggle('empty',!!state&&!ids.length);
}
function homeLabels(){
 channelLabels();
 const m=working[0];
 const all=names();
 txt('nowLabel','Aktiv','Now playing');txt('choose','Lichtprogramm','Light scene');
 txt('goCustom','LEDs auswählen ›','Choose LEDs ›');txt('savePreset','Speichern','Save');txt('revert','Zurücksetzen','Restore');
 txt('goSetup','Einrichten ›','Set up ›');txt('setupHint','Mit dem Heim-WLAN verbinden','Connect to home Wi-Fi');
 el('invite').hidden=!state?.ap;
 const current=state?.scene;
 if(current){
   el('nowMode').textContent=all[current[0]];
   let n=enabledLEDs().length;
   const words=current[0]===6?[tr('Alle Ausgänge aus','All outputs off')]:[n+(n===1?' LED':' LEDs')];
   if(current[0]!==0&&current[0]!==6)words.push(current[1]+' %');
   if(state.temp||(!current[0]&&state.rows.some(r=>r[2])))words.push(tr('Test','Test'));
   el('liveInfo').textContent=words.join('  ·  ');
 }
 el('shortcuts').disabled=busy||!state||!online;
 el('savePreset').disabled=!state?.nvs;
 el('presets').replaceChildren();
 for(let i=1;i<=6;i++){
   const b=document.createElement('button');b.className='preset';b.setAttribute('aria-pressed',String(m===i));
   b.innerHTML='<svg viewBox="-1 -1 26 26" fill="none" stroke="currentColor" stroke-width="1.55" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+icons[i-1]+'"/></svg>'+all[i];
   b.onclick=()=>{if(working[0]!==i){working[2]=i===5?30:working[0]===5?100:working[2];working[0]=i;editHome();homeLabels()}else editHome()};el('presets').append(b)
 }
 el('selection').textContent=all[m];
 el('hint').textContent=tr([
   'Öffne „Benutzerdefiniert“, um die LEDs einzeln einzustellen.',
   'Jeder Stern pulsiert für sich. Alle 120–500 s leuchtet ein zufälliger Stern vom Tiefpunkt aus hell auf. Das Tempo verändert diesen Abstand nicht.',
   'Alle ausgewählten Ausgänge leuchten gleichmäßig.',
   'Kurze, weiche Lichtblitze wandern zufällig über den Himmel.',
   'Die Lichtwelle läuft in Kanalreihenfolge über die aktivierten LEDs.',
   'Das Licht wird bis zum Ende der eingestellten Zeit immer dunkler und geht dann aus.',
   'Schaltet alle Ausgänge aus. Die Einzelprofile bleiben erhalten.'],[
   'Open Custom to adjust individual LEDs.',
   'Each star pulses independently. Every 120–500 s a random star flares from its lowest level. Speed does not change this interval.',
   'All selected outputs stay at a constant brightness.',
   'Short, soft flashes appear at random across the sky.',
   'A smooth wave travels through enabled LEDs in channel order.',
   'The lights fade to black over the selected time, then stay off.',
   'Turns all outputs off and keeps your individual profiles.'])[m];
 el('settings').replaceChildren();
 if(m&&m!==6){
   rangeControl(1,m===2?tr('Helligkeit','Brightness'):tr('Maximale Helligkeit','Maximum brightness'),0,100,' %');
   if(m===1)rangeControl(4,tr('Pulsanteil am Maximum','Pulse ceiling relative to peak'),1,100,' %');
   if([1,3,4].includes(m))rangeControl(2,tr('Tempo','Speed'),25,200,' %');
   if(m===5)rangeControl(2,tr('Dauer','Duration'),5,120,' min');
 }
 el('notice').textContent=feedback?tr(...feedback):tr('Speichern merkt sich das Startprogramm und die eingeschalteten LEDs.','Save keeps the startup scene and enabled LEDs.');
}
function editHome(){
 homeDirty=true;feedback=['Übernehme …','Applying …'];queueLive('tryPreset',{p:working.join(',')});
 el('notice').textContent=tr(...feedback)
}
function rangeControl(k,title,min,max,unit){
 const label=document.createElement('label');
 label.className='rangeLine';label.innerHTML='<span class="end"><span>'+title+'</span><output id="val'+k+'"></output></span><input id="ctl'+k+'" type="range" min="'+min+'" max="'+max+'">';
 el('settings').append(label);let r=el('ctl'+k);r.value=working[k];
 const show=()=>{el('val'+k).textContent=working[k]+unit};show();r.oninput=()=>{working[k]=Number(r.value);show();editHome()}
}
function netLabels(){
 txt('netTitle','Heim-WLAN','Home Wi-Fi');
 txt('searchWifi','Netze suchen','Find networks');txt('ssidLabel','WLAN-Name','Network name');txt('pwCaption','WLAN-Passwort','Wi-Fi password');
 txt('pwShow','Passwort anzeigen','Show password');txt('joinWifi','Verbinden','Connect');
 txt('whereLabel','Im Browser öffnen','Open in a browser');
 txt('where','Im selben WLAN erreichst du StarLight unter dieser Adresse. Im Einrichtungs-WLAN funktioniert zusätzlich http://starlight.test/.','Use this address on the same Wi-Fi network. During setup you can also use http://starlight.test/.');
 txt('outputTitle','LED-Auswahl','LED selection');
 txt('outputInfo','Die Schalter unter „Benutzerdefiniert“ gelten für alle Lichtprogramme. Auf „Start“ bestimmst du Effekt, Helligkeit und Tempo.','The switches in Custom apply to every scene. Home controls the effect, brightness and speed.');
 txt('editOutputs','Zur Kanalauswahl ›','Choose LEDs ›');
 txt('factoryLabel','WLAN wechseln oder Werkseinstellungen','Change Wi-Fi or factory reset');
 txt('setupAgain','WLAN wechseln — BOOT im Betrieb 3 Sekunden drücken und loslassen. StarLight-Setup öffnet sich für 10 Minuten. Die Profile bleiben erhalten.','Change Wi-Fi — Hold BOOT for 3 seconds while running, then release. StarLight-Setup opens for 10 minutes. Your profiles are kept.');
 txt('erase','Werkseinstellungen — BOOT im Betrieb 10 Sekunden halten und loslassen. Das Gerät löscht WLAN und Lichtprofile und startet wieder mit StarLight-Setup.','Factory reset — Hold BOOT for 10 seconds while running, then release. This erases Wi-Fi and light profiles and restarts StarLight-Setup.');
 txt('warning','Erst nach dem Start drücken. Währenddessen weder RESET drücken noch die Stromversorgung trennen.','Press only after startup. Do not press RESET or disconnect power while holding BOOT.');
 const ap=!!state?.ap;
 el('joinPanel').hidden=!ap;
 if(ap)txt('netInfo','Netz auswählen oder Namen eingeben. Nur in vertrauter Umgebung einrichten. Das Einrichtungs-WLAN hat ein Standardpasswort und die Seite verwendet lokales HTTP. Nach erfolgreicher Verbindung schließt sich das Einrichtungs-WLAN.','Pick a network or enter its name. Set up in a trusted place only. Setup Wi-Fi has a default password and the page uses local HTTP. Setup Wi-Fi closes once connected.');
 else txt('netInfo','Zum Wechseln des Netzwerks BOOT im Betrieb 3 Sekunden halten und loslassen. Danach mit StarLight-Setup verbinden.','To change networks, hold BOOT for 3 seconds while running and release. Then join StarLight-Setup.');
 el('netfields').disabled=busy||netBusy||!online||offline||!state?.nvs;
 el('editOutputs').disabled=busy||!online;
 const msgs={
  preview:['Vorschau. Bitte keine WLAN-Daten eingeben.','Preview. Do not enter Wi-Fi details.'],
  scan:['Suche läuft …','Scanning …'],found:['Netz wählen oder Namen eingeben.','Pick a network or enter its name.'],
  join:['Verbindung wird geprüft. Das Handy kann kurz die Verbindung verlieren. Danach im Heim-WLAN starlight.local öffnen.','Connecting. Your phone may briefly disconnect. Then open starlight.local on your home Wi-Fi.'],
  ok:['Verbunden. Wechsle ins Heim-WLAN und öffne http://starlight.local/.','Connected. Join your home Wi-Fi and open http://starlight.local/.'],
  lost:['Verbindung unterbrochen. Versuche starlight.local im Heim-WLAN. Ist StarLight-Setup noch verfügbar, erneut verbinden und WLAN-Daten prüfen.','Connection lost. Try starlight.local on home Wi-Fi. If StarLight-Setup is still available, reconnect and check your Wi-Fi details.'],
  bad:['Verbindung fehlgeschlagen. Prüfe WLAN-Name, Passwort und Empfang.','Connection failed. Check the Wi-Fi name, password and signal.'],
  wifi:['Gib einen WLAN-Namen und ein Passwort mit 8–63 Bytes ein.','Enter a Wi-Fi name and an 8–63 byte password.'],
  store:['Speichern fehlgeschlagen.','Could not save your settings.'],noscan:['Kein Netz gefunden. Den Namen kannst du auch eingeben.','No networks found. You can enter the name manually.']
 };
 const code=offline?'preview':netError||netResult;
 el('netMsg').textContent=msgs[code]?tr(...msgs[code]):'';
 el('netMsg').classList.toggle('err',!!netError);
}


const custom=(()=>{
'use strict';
const defaults=[[1,1,16,410,0,0,1232,1568,2600,100,100,5,19,4095,100,160,950,1450],[1,2,16,246,6000,6000,1232,1568,2600,100,100,5,19,4095,100,160,950,1450],[1,3,16,327,4000,4000,1232,1568,2600,100,100,5,19,4095,100,160,950,1450],[1,4,16,350,1118,1482,1232,1568,2600,100,100,5,19,4095,100,160,950,1450],[1,5,16,369,1500,6500,1232,1568,2600,100,100,5,19,4095,100,160,950,1450],[1,6,16,410,3150,3150,1232,1568,2600,100,100,5,19,4095,100,160,950,1450]];
const paths=['M1 22C13 22 13 3 26 3S37 22 52 22S69 10 82 10S98 22 117 22','M1 22C26 22 30 3 59 3S91 22 117 22','M1 22Q14 22 17 12T26 19Q35 18 39 7T50 15Q62 14 67 6T77 15Q81 18 85 11T96 19Q103 22 117 22','M1 22C9 22 11 2 21 2S31 22 41 22S52 12 61 12S73 22 83 22H117','M1 22Q11 3 24 3C57 3 55 22 117 22','M1 22Q9 22 19 18T37 22H46Q50 2 54 2C60 2 59 22 100 22H117'];
const pad=i=>String(i).padStart(2,'0');
let idx=0,draft=[],version=0,dirty=false,waiting=false,model=null,names=[],hints=[],notice=null;
function message(de='',en='',bad=false){
 notice=[de,en,bad];el('msg').textContent=tr(de,en);el('msg').classList.toggle('err',bad)
}
function labels(){
 names=tr(['Natürlich','Langsames Atmen','Funkeln','Doppelpuls','Nachglühen','Sternschnuppe'],['Natural','Slow breathing','Twinkle','Double pulse','Afterglow','Shooting star']);
 hints=tr(['Pulsdauer und Spitzenhelligkeit variieren zufällig.','Zwei gleichmäßige, weiche Übergänge.','Vier versetzte Lichtakzente auf einem ruhigen Grundpuls.','Ein heller Puls, ein schwächerer Puls und eine Ruhephase.','Schnelles Aufhellen und langes, sanftes Ausklingen.','Nach dem ersten Puls startet die Sternschnuppe am Tiefpunkt. Danach gilt der eingestellte Abstand.'],
 ['Pulse duration and peak brightness vary randomly.','Two smooth, even transitions.','Four staggered flashes over a gentle pulse.','A bright pulse, a softer pulse and a pause.','A quick rise followed by a long, gentle fade.','The first shooting star starts at minimum brightness after one pulse. Later ones follow the selected interval.']);
 const text={
  cuTitle:tr('Kanäle','Channels'),cuEnabled:tr('Aktiviert','Enabled'),cuTemporary:tr('Live geändert','Temporary'),cuModule:tr('PWM-Modul','PWM module'),
  cuMode:tr('Leuchtmodus','Light mode'),reset:tr('Standardwerte','Defaults'),cuLight:tr('Helligkeit','Brightness'),cuTimes:tr('Zeiten','Timing'),
  shoot:tr('Sternschnuppe vormerken','Queue shooting star'),restore:tr('Zurücksetzen','Restore'),apply:tr('Testen','Test'),save:tr('Speichern','Save'),sync:tr('Neu laden','Reload'),
  cuHelp:tr('Änderungen wirken direkt. Speichern sichert alle hier geänderten LEDs. Zurücksetzen lädt die gespeicherten Werte dieser LED.','Edits apply immediately. Save keeps all LEDs changed here. Restore loads this LED’s saved values.'),
  playProfiles:tr('Einzelprofile starten','Play custom profiles'),
  cuPreset:tr('An/Aus wählt die LEDs für das Hauptprogramm. Änderst du einen Effekt oder Regler, starten die Einzelprofile.','On/off selects LEDs for the main scene. Editing an effect or slider starts the individual profiles.')
 };
 for(const [id,t] of Object.entries(text))el(id).textContent=t;
 el('channels').setAttribute('aria-label',tr('Kanal wählen','Select channel'));
 el('on').setAttribute('aria-label',tr('LED aktivieren','Enable LED'));
 el('modes').setAttribute('aria-label',tr('Leuchtmodus wählen','Select light mode'));
 if(notice)message(...notice);
}
function makeButtons(){
 if(!el('channels').children.length)for(let i=0;i<16;i++){
   let b=document.createElement('button');b.type='button';b.className='channel';b.textContent=pad(i);b.onclick=()=>select(i);el('channels').append(b)
 }
 el('modes').replaceChildren();
 names.forEach((name,i)=>{
   let b=document.createElement('button');b.type='button';b.className='mode';b.style.overflowWrap='anywhere';
   b.innerHTML='<svg viewBox="0 0 118 26" aria-hidden="true"><path d="'+paths[i]+'" fill="none" stroke="currentColor" stroke-width="2.1" stroke-linecap="round"/></svg><span><i>'+(i+1)+'</i>'+name+'</span>';
   b.onclick=()=>{if(draft[1]!==i+1)preset(i+1);else changed()};el('modes').append(b);
 })
}
function preset(m){
 let on=draft[0];draft=defaults[m-1].slice();draft[0]=on;dirty=true;draw();
 changed()
}
function pwmReadout(x){
 if(!state)return;
 const v=x?.pwm?.[idx];
 const caption='SIG'+idx+' · S'+pad(idx+1)+' · ';
 el('pwmValue').textContent=caption+(offline?tr('Vorschau ohne Gerät','Preview only'):
   Number.isInteger(v)?tr('PWM-Sollwert ','PWM command ')+v+' / 4095  ('+Math.round(v*100/4095)+' %)':
   tr('PWM nicht verfügbar','PWM unavailable'));
}
function buttons(){
 pwmReadout(state?.live);
 const lock=busy||waiting||!state||!online;
 el('editor').disabled=busy||waiting||!state;el('on').disabled=busy||waiting||!state;
 el('save').disabled=lock||!state?.nvs;el('apply').disabled=lock;el('restore').disabled=lock;
 el('shoot').disabled=lock||dirty||!draft[0]||!state?.ok||state?.scene[0]!==0;
 el('cuPreset').hidden=!state||state.scene[0]===0;
 el('playProfiles').hidden=el('cuPreset').hidden;
 el('playProfiles').disabled=lock;
 el('sync').disabled=busy||waiting;
 Array.from(el('channels').children).forEach((b,i)=>{
   b.disabled=!state||busy||waiting;b.setAttribute('aria-pressed',String(i===idx));
   if(!state)return;const r=state.rows[i];b.classList.toggle('an',!!r[3]);b.classList.toggle('tmp',!!r[2]);
   b.setAttribute('aria-label','LED '+i+', '+(r[3]?names[r[4]-1]:tr('aus','off'))+(r[2]?tr(', nur getestet',', temporary'):''));
 });
 el('count').textContent=state?state.rows.filter(r=>r[3]).length+tr(' von 16 aktiviert',' of 16 enabled'):'';
 el('saved').textContent=dirty?tr('Entwurf · noch nicht angewendet','Draft · not applied'):state?(state.rows[idx][2]?tr('Live · nicht gespeichert','Live · unsaved'):offline?tr('Vorschau','Preview'):tr('Startwerte','Startup values')):tr('Noch keine Verbindung','Waiting for device');
 el('onlabel').textContent=draft[0]?tr('An','On'):tr('Aus','Off');
}
function changed(keep=false){
 dirty=true;message();buttons();
 if(!draft.every(Number.isFinite)||!valid())return;
 const toggleOnly=keep && draft.slice(1).join()===state.rows[idx].slice(4).join();
 queueLive('apply',{id:idx,rev:version,p:draft.join(','),keep:toggleOnly?1:0})
}
function ack(which,values){
 if(which!==idx)return;
 version=state.rows[idx][0];model=state;
 if(draft.join(',')===values){dirty=false;message('Live übernommen.','Applied live.')}
 buttons()
}
function discard(){return !dirty||confirm(tr('Ungesendete Änderungen verwerfen?','Discard unsent changes?'))}
function load(){
 const r=state.rows[idx];version=r[0];draft=r.slice(3);dirty=false;model=state;message()
}
async function select(i){
 if(dirty&&!(await flushLive()))return;
 if(!state||busy||waiting||i===idx||!discard())return;
 idx=i;load();draw()
}
function slider(k,label,min,max){
 const box=document.createElement('label');
 box.innerHTML='<span class="end"><span>'+label+'</span><output id="out'+k+'"></output></span><input id="p'+k+'" type="range" min="'+min+'" max="'+max+'" step="1">';
 el('light').append(box);const e=el('p'+k);e.value=draft[k];e.oninput=()=>{
 draft[k]=Number(e.value);
 if(k===2)draft[2]=Math.min(draft[2],draft[3]-1);
 if(k===3){draft[3]=Math.max(draft[3],draft[2]+1);draft[13]=Math.max(draft[13],draft[3])}
 if(k===13)draft[13]=Math.max(draft[13],draft[3]);
 lights();changed()
 }
}
function lights(){for(const k of [2,3,13])if(el('p'+k)){
 el('p'+k).value=draft[k];el('out'+k).textContent=(draft[k]*100/4095).toFixed(2).replace('.',tr(',','.'))+' %'
}}
function num(k,label,min=100,max=60000,unit='s'){
 let scale=unit==='s'?1000:1,box=document.createElement('label');
 box.innerHTML='<span>'+label+'</span><span class="inputs"><input id="p'+k+'" inputmode="'+(scale===1?'numeric':'decimal')+'" type="number" required min="'+min/scale+'" max="'+max/scale+'" step="'+1/scale+'"><span>'+unit+'</span></span>';
 el('times').append(box);let e=el('p'+k);e.value=Number.isFinite(draft[k])?draft[k]/scale:'';
 e.oninput=()=>{draft[k]=Math.round(e.valueAsNumber*scale);if(k===4||k===5)syncAuto();changed()};
}
function syncAuto(){if(draft[1]===1){el('p9').disabled=draft[4]!==0;el('p10').disabled=draft[5]!==0}}
function draw(){
 if(!state||!draft.length){buttons();return}
 el('led').textContent='LED '+pad(idx);el('on').checked=!!draft[0];
 let m=draft[1];Array.from(el('modes').children).forEach((b,i)=>b.setAttribute('aria-pressed',String(m===i+1)));
 el('desc').textContent=hints[m-1];el('light').replaceChildren();el('times').replaceChildren();
 slider(2,'Minimum',0,4094);slider(3,m===6?tr('Pulsmaximum','Pulse peak'):'Maximum',1,4095);
 if(m===6)slider(13,names[5],1,4095);lights();
 const lo=m===1?0:m===3?1000:100;
 num(4,m===4?tr('1. Anstieg','First rise'):tr('Anstieg','Rise'),lo);num(5,m===4?tr('1. Abstieg','First fall'):tr('Abstieg','Fall'),lo);
 if(m===1){num(9,tr('Anstieg bei Zufall','Random rise scale'),10,1000,'%');num(10,tr('Abstieg bei Zufall','Random fall scale'),10,1000,'%');syncAuto()}
 if(m===4){num(6,tr('2. Anstieg','Second rise'));num(7,tr('2. Abstieg','Second fall'));num(8,tr('Ruhephase','Pause'),0)}
 if(m===6){
   num(11,tr('Abstand ab','Min. interval'),1,100,tr('Pulse','pulses'));num(12,tr('Abstand bis','Max. interval'),1,100,tr('Pulse','pulses'));
   num(14,tr('Aufleuchten ab','Min. flash rise'),100,160,'ms');num(15,tr('Aufleuchten bis','Max. flash rise'),100,160,'ms');
   num(16,tr('Schweif ab','Min. trail'),950,1450,'ms');num(17,tr('Schweif bis','Max. trail'),950,1450,'ms')
 }
 el('note').textContent=m===1?tr('0 s lässt die Zeit zufällig variieren. 150 % verlängert die jeweilige Phase um die Hälfte. Feste Zeiten ab 0,1 s.','Set 0 s for random timing. At 150%, that phase lasts 50% longer. Fixed times start at 0.1 s.'):m===3?tr('Mindestens 1 s pro Phase. Die vier Akzente passen sich der Gesamtdauer an.','Allow at least 1 s per phase. The four flashes scale with the total duration.'):m===6?tr('Aufleuchten 100–160 ms, Schweif 950–1450 ms. Für eine Sternschnuppe nach jedem Puls beide Abstände auf 1 setzen.','Flash rise 100–160 ms, trail 950–1450 ms. Set both intervals to 1 for a shooting star after every pulse.'):tr('Je Phase sind 0,1 bis 60 Sekunden möglich.','Each rise or fall can last 0.1 to 60 seconds.');
 el('shoot').hidden=m!==6;buttons();
}
function valid(){
 for(const e of el('times').querySelectorAll('input'))if(!e.disabled&&!e.checkValidity())return false;
 if(draft[1]===1){
  for(const k of [4,5])if(draft[k]!==0){
   if(draft[k]<100){message('Bitte 0 für Zufall oder mindestens 0,1 s wählen.','Choose 0 for random timing or at least 0.1 s.',true);return false}
   if(!Number.isInteger(draft[k+5])||draft[k+5]<10||draft[k+5]>1000)draft[k+5]=100
  }
 }
 if(draft[1]===6&&(draft[11]>draft[12]||draft[14]>draft[15]||draft[16]>draft[17])){message('Der Wert „ab“ darf nicht größer als „bis“ sein.','Each minimum must be less than or equal to its maximum.',true);return false}
 return true;
}
async function send(op){
 if(busy||waiting||((op==='save'||op==='apply')&&(!draft.every(Number.isFinite)||!valid()))||(!op&&!discard()))return;
 if(op==='shoot'&&el('shoot').disabled)return;
 waiting=true;message();buttons();
 try{
  const ok=op?await run(op,{id:idx,rev:version,p:draft.join(',')}):await run('');
  if(!ok||!state)return;
  load();draw();
  if(!op)return;
  const texts={save:['Auf dem ESP32 gespeichert.','Saved on the ESP32.'],apply:['Zum Testen übernommen.','Test settings applied.'],restore:['Letzten Speicherstand geladen.','Saved settings restored.'],shoot:['Für den nächsten Tiefpunkt vorgemerkt.','Queued for the next minimum.']};
  const [de,en]=texts[op];
  if(offline)message('Vorschau aktualisiert.','Preview updated.');
  else message(de+(draft[0]?'':' LED ist ausgeschaltet.'),en+(draft[0]?'':' LED is off.'))
 }finally{waiting=false;buttons()}
}
function render(){
 labels();makeButtons();
 if(state&&model!==state)load();
 draw()
}
el('on').onchange=()=>{draft[0]=Number(el('on').checked);changed(true)};
el('playProfiles').onclick=async()=>{
 if(!state||busy||waiting||!(await flushLive()))return;
 const p=state.scene.slice();if(p[0]===5)p[2]=100;p[0]=0;
 await run('tryPreset',{p:p.join(',')})
};
el('reset').onclick=()=>preset(draft[1]);
el('sync').onclick=()=>send('');
for(const op of ['apply','save','restore','shoot'])el(op).onclick=()=>send(op);
return {render,dirty:()=>dirty,ack,pwmReadout};
})();


const automation=(()=>{
'use strict';
const a=k=>el('au'+k), put=(k,s)=>a(k).textContent=s;
const time=n=>Number.isInteger(n)&&n>=0&&n<1440?String(Math.floor(n/60)).padStart(2,'0')+':'+String(n%60).padStart(2,'0'):'–:–';
const flags=[0,6,9],times=[3,4,7,8],nums=[12,13,14],all=[0,3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,20];
const goalTicks=[1,30,100];
const secondsLabel=ticks=>(ticks/10).toFixed(1).replace('.',tr(',','.'))+' s';
const seasons=()=>tr(['Ganzjährig','Frühling','Sommer','Herbst','Winter'],['All year','Spring','Summer','Autumn','Winter']);
let draft=null,live={},error='',placeDirty=false,pending=false,action='',feedback='';
function options(i,words){
 const e=a(i),v=e.value;e.replaceChildren();
 words.forEach((s,j)=>{const o=document.createElement('option');o.value=j;o.textContent=s;e.append(o)});
 if(v!=='')e.value=v
}
function labels(){
 const copy={
  Local:['Ortszeit','Local time'],SetLabel:['Sonnenuntergang','Sunset'],StartLabel:['Start heute','Starts today'],
  Evening:['Abendlicht','Evening light'],Seasons:['Jahreszeit','Season'],Scene:['Beim nächsten Einschalten','At next automatic start'],
  End:['Ausschalten','Switch off'],Lat:['Breitengrad','Latitude'],Lon:['Längengrad','Longitude'],
  Use:['Ort übernehmen','Use location'],Clear:['Ort entfernen','Clear location'],
  LocHint:['Nur für manuelle Eingabe in Dezimalgrad. Die Uhrzeit bleibt MEZ/MESZ.','For manual entry in decimal degrees only. Time remains CET/CEST.'],
  Child:['Kindermodus','Kids mode'],Bed:['Schlafenszeit ab','Bedtime'],Wake:['Bis','Wake time'],
  Microphone:['I²S-Mikrofon','I²S microphone'],Threshold:['Schwelle','Threshold'],Duration:['Benötigte Geräuschzeit','Required loud time'],
  Window:['Zeitfenster','Time window'],Accum:['Gesammelte Zeit','Accumulated time'],
  Profile:['Nachtlicht','Night light'],Dim:['Höchstens','Limit'],Up:['Anstieg','Fade in'],Quiet:['Stille','Quiet'],Down:['Abstieg','Fade out'],
  Test:['Ohne Mikrofon testen','Test without mic'],Stop:['Test stoppen','Stop test'],
  Reset:['Zurücksetzen','Restore'],Save:['Speichern','Save'],
  NightHint:['Das Nachtlicht reagiert auf Geräusche. Es erkennt weder Weinen noch Schlaf zuverlässig. Während der Schlafenszeit hat es Vorrang vor dem Abendlicht.','The night light responds to sound. It cannot reliably identify crying or sleep. It takes priority over evening light during bedtime.']
 };
 for(const [k,v] of Object.entries(copy))put(k,tr(...v));
 options(18,seasons());options(5,[...names().slice(0,6),tr('Zuletzt manuell gewählt','Last manual selection')]);
 const picker=a(5), before=picker.value;
 picker.prepend(picker.lastElementChild);
 picker.value=before||String(draft?.[5]??6);
 options(11,tr(['Sofort · 0,1 s','Mittel · 3 s','Lang · 10 s'],['Immediate · 0.1 s','Medium · 3 s','Long · 10 s']));
 options(16,tr(['Sanft gedimmt','Benutzerdefiniert'],['Soft and dim','Custom']))
}
// IDs encode the country and a reference point, or an entry in the local postal directory.
// The actual solar coordinates are always stored alongside the ID, even across updates.
const regions=[null,[["DE",515544,104592,31],["Baden-Württemberg",484153,89753,10],["Bayern",488636,109817,15],["Berlin",524692,133914,2],["Brandenburg",526633,134400,12],["Bremen",532861,87250,3],["Hamburg",537169,94506,6],["Hessen",505948,90226,8],["Mecklenburg-Vorpommern",536523,126511,10],["Niedersachsen",528689,90395,14],["Nordrhein-Westfalen",515719,74963,11],["Rheinland-Pfalz",498653,75555,8],["Saarland",494176,69220,3],["Sachsen",510384,133109,9],["Sachsen-Anhalt",520466,117054,9],["Schleswig-Holstein",542733,95956,10],["Thüringen",509727,110434,7]],[["AT",476639,135133,18],["Burgenland",475103,165012,5],["Kärnten",468092,138662,6],["Niederösterreich",483084,157375,7],["Oberösterreich",481752,139698,6],["Salzburg",472742,130840,5],["Steiermark",472530,149811,7],["Tirol",470799,115761,7],["Vorarlberg",472649,98768,3],["Wien",482027,163916,2]],[["CH",465341,82105,11],["Aargau",474100,81336,3],["Appenzell Ausserrhoden",474037,94147,2],["Appenzell Innerrhoden",473767,94654,1],["Basel-Landschaft",474389,76439,2],["Basel-Stadt",475627,76138,1],["Bern",468403,75277,4],["Freiburg",467301,70527,2],["Genf",462078,61272,1],["Glarus",470215,90784,1],["Graubünden",466685,96721,5],["Jura",473238,71497,2],["Luzern",470621,80985,2],["Neuenburg",469793,67718,2],["Nidwalden",469622,83999,1],["Obwalden",468361,82620,1],["Schaffhausen",476743,86367,2],["Schwyz",470908,87226,2],["Solothurn",473273,76276,2],["St. Gallen",472622,93094,3],["Tessin",462714,88741,3],["Thurgau",475718,90732,3],["Uri",468218,86246,2],["Waadt",464993,67276,4],["Wallis",463825,75717,4],["Zug",471491,85333,1],["Zürich",473908,86577,2]]];
const builtIn=null;/*LOCAL_LIST*/;
const books={},loads={};
const countries=()=>tr(['Kein Standort','Deutschland','Österreich','Schweiz'],['No location','Germany','Austria','Switzerland']);
const areaWords=c=>c===3?tr('Kanton','Canton'):tr('Bundesland','State');
let country=0,area=0,exact=null,nextLimit=8,requestNo=0,attempt=0,waitQuery,restoring=false;
function normal(s){
 return s.toLowerCase().replace(/ß/g,'ss').normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/[^a-z0-9]+/g,' ').trim()
}
const alt=s=>s.toLowerCase().replace(/ä/g,'ae').replace(/ö/g,'oe').replace(/ü/g,'ue');
function decode(text,c){
 const dir=regions[c];
 return text.split('\n').map((line,i)=>{
  const [zip,name,y,x,r]=line.split('\t');
  if(!name||!dir[+r]||!Number.isFinite(+y)||!Number.isFinite(+x))throw Error('place');
  return {zip,name,y:+y,x:+x,r:+r,id:c*100000+i+1000,keys:[normal(name),normal(alt(name))]}
 })
}
async function directory(c){
 if(books[c])return books[c];
 if(!loads[c])loads[c]=(async()=>{
  let t;
  if(offline)t=builtIn[c];
  else{
   const ctrl=new AbortController(),timer=setTimeout(()=>ctrl.abort(),16000);
   try{
    const reply=await fetch('/places/'+regions[c][0][0]+'.tsv',{signal:ctrl.signal,cache:'no-store'});
    if(!reply.ok)throw Error('location');
    t=await reply.text()
   }finally{clearTimeout(timer)}
  }
  books[c]=decode(t,c);return books[c]
 })();
 try{return await loads[c]}finally{delete loads[c]}
}
function clearSearch(){
 clearTimeout(waitQuery);requestNo++;nextLimit=8;a('Query').value='';a('Hits').replaceChildren();
 a('Retry').hidden=true;a('More').hidden=true;put('Result','')
}
function identify(){
 attempt++;clearSearch();exact=null;restoring=false;a('Finder').open=false;
 const id=draft[19]||0,c=Math.floor(id/100000),part=id%100000;
 country=0;area=0;
 if(!draft[17]||!regions[c])return;
 if(part<1000){
  const row=regions[c][part];if(!row||row[1]!==draft[1]||row[2]!==draft[2])return;
  country=c;area=part;return
 }
 country=c;restoring=true;
 const no=attempt;
 directory(c).then(book=>{
  if(no!==attempt)return;
  const row=book[part-1000];
  restoring=false;
  if(row&&row.y===draft[1]&&row.x===draft[2]){exact=row;area=row.r}
  else country=0;
  locationLabels()
 }).catch(()=>{if(no===attempt){country=0;restoring=false;locationLabels()}})
}
function locationLabels(){
 put('GeoTitle',tr('Standort für den Sonnenuntergang','Sunset location'));
 put('Clear',tr('Entfernen','Clear'));put('CountryLabel',tr('Land','Country'));
 put('StateLabel',areaWords(country));
 options('Country',countries());a('Country').value=String(country);
 options('State',[country?tr('Gesamtes Land','Entire country'):tr('Zuerst Land wählen','Choose a country first'),...(regions[country]||[]).slice(1).map(z=>z[0])]);
 a('State').value=String(area);a('State').disabled=!country;
 a('Finder').hidden=!country;a('Exact').hidden=!exact;
 put('FindLabel',exact?tr('Ort ändern','Change town'):tr('Genauer einstellen · Ort oder PLZ','Refine location · town or postcode'));
 put('Prompt',tr('Ortsname oder Postleitzahl','Town or postcode'));
 a('Query').placeholder=country===3?'Zürich · 8001':country===2?'Wien · 1010':'Zwickau · 08056';
 put('More',tr('Weitere Treffer','More matches'));put('Retry',tr('Erneut versuchen','Retry'));
 put('Credit',tr('Ortsdaten, gefiltert und aufbereitet nach','Location data adapted from'));
 put('Town',exact?exact.zip+' '+exact.name:'');put('RemoveTown',tr('Nur '+areaWords(country),'Use '+areaWords(country).toLowerCase()+' only'));
 put('Location',tr('Eigene Koordinaten · optional','Manual coordinates · optional'));
 let value=tr('Ohne Standort gilt die feste Startzeit.','The fixed start time applies without a location.');
 if(restoring)value=tr('Gespeicherter Ort wird geladen …','Loading saved town …');
 else if(exact)value=tr('Der Sonnenuntergang wird für diesen Ort berechnet.','Sunset is calculated for this town.');
 else if(country){
  const zone=regions[country][area],d=zone[3];
  value=tr('Näherung für '+(area?zone[0]:countries()[country])+' · je nach Ort etwa ±'+d+' Min.',
           'Estimate for '+(area?zone[0]:countries()[country])+' · approx. ±'+d+' min depending on town.');
  if(!area)value+=' '+tr('Mit '+(country===3?'Kanton':'Bundesland')+' wird es genauer.','Select a '+areaWords(country).toLowerCase()+' for a closer estimate.')
 }else if(draft?.[17])value=tr('Bisheriger Standort aktiv. Du kannst direkt ein neues Land wählen.','Previous location active. You can select a new country.');
 put('Active',value);
 el('openLocation').textContent=tr('Standort auswählen','Select location');
 el('whereSun').textContent=tr('Sonnenuntergang','Sunset');
 el('sunHelp').textContent=tr('Für das Abendlicht reichen Land und Bundesland oder Kanton.','Choose a country and state or canton for evening light.');
 if(a('Finder').open&&a('Query').value)showResults()
}
function choose(c,r=0,town=null){
 ++attempt;restoring=false;country=c;area=r;exact=town;clearSearch();
 const point=c&&regions[c][r];
 draft[1]=town?town.y:point?point[1]:0;draft[2]=town?town.x:point?point[2]:0;
 draft[17]=c?1:0;draft[19]=town?town.id:c*100000+r;
 position();a('Place').open=false;a('Finder').open=false;
 locationLabels();changed()
}
function matches(book,term){
 const words=normal(term).split(' ').filter(Boolean);
 if(!words.length)return [];
 const scored=[];
 for(const t of book){
  if(area&&t.r!==area)continue;
  if(!words.every(w=>/^\d+$/.test(w)?t.zip.startsWith(w):t.keys.some(k=>k.includes(w))))continue;
  let m=words.join(' '),rank=t.zip===m||t.keys.includes(m)?0:t.keys.some(k=>k.startsWith(m))?1:2;
  scored.push({t,rank})
 }
 scored.sort((p,q)=>p.rank-q.rank||p.t.name.length-q.t.name.length||p.t.zip.localeCompare(q.t.zip));
 return scored.map(s=>s.t)
}
async function showResults(){
 clearTimeout(waitQuery);
 const seq=++requestNo,c=country,q=a('Query').value.trim(),target=a('Hits');
 target.replaceChildren();a('Retry').hidden=true;a('More').hidden=true;
 if(!c||!q){put('Result','');return}
 if(normal(q).length<2){put('Result',tr('Mindestens zwei Zeichen eingeben.','Enter at least two characters.'));return}
 if(!books[c])put('Result',tr('Lade Ortsliste vom Gerät …','Loading towns from the device …'));
 let rows;
 try{rows=await directory(c)}catch{
  if(seq!==requestNo)return;
  put('Result',tr('Ortsliste nicht verfügbar. Die regionale Einstellung bleibt aktiv.','Town list unavailable. The region remains active.'));
  a('Retry').hidden=false;return
 }
 if(seq!==requestNo)return;
 const list=matches(rows,q),batch=list.slice(0,nextLimit);
 if(!list.length){
  put('Result',area?tr('Kein Treffer. Wähle „Gesamtes Land“ oder versuche eine andere PLZ.','No matches. Choose “Entire country” or try another postcode.'):tr('Kein Treffer. Versuche eine andere PLZ oder einen Nachbarort.','No matches. Try a different postcode or a nearby town.'));
  return
 }
 put('Result',tr(list.length+' Treffer · zum Übernehmen antippen',list.length+' matches · tap to select'));
 for(const t of batch){
  const btn=document.createElement('button'),sub=document.createElement('span');
  btn.type='button';btn.textContent=t.zip+' '+t.name;sub.textContent=regions[c][t.r][0];btn.append(sub);
  btn.onclick=()=>{if(seq===requestNo){choose(c,t.r,t);a('FindLabel').focus()}};
  target.append(btn)
 }
 a('More').hidden=batch.length===list.length
}
a('Country').onchange=()=>choose(+a('Country').value);
a('State').onchange=()=>choose(country,+a('State').value);
a('RemoveTown').onclick=()=>choose(country,area);
a('Query').oninput=()=>{
 ++requestNo;clearTimeout(waitQuery);nextLimit=8;a('Hits').replaceChildren();put('Result','');a('More').hidden=true;a('Retry').hidden=true;waitQuery=setTimeout(showResults,120)
};
a('Query').onkeydown=async ev=>{
 if(ev.key==='Enter'){ev.preventDefault();await showResults();a('Hits').children[0]?.focus()}
};
a('More').onclick=()=>{nextLimit+=16;return showResults()};
a('Retry').onclick=showResults;
el('openLocation').onclick=async()=>{await changePage(3);if(page===3){a('Country').focus();a('Geo').scrollIntoView?.({block:'center'})}};

function position(){
 for(const i of [1,2])a(i).value=draft[17]?draft[i]/10000:'';
 placeDirty=false
}
function load(){
 draft=state.auto.slice();pending=false;feedback='';error='';position();identify();
 for(const k of all){
  if(flags.includes(k))a(k).checked=!!draft[k];
  else a(k).value=times.includes(k)?time(draft[k]):draft[k]
 }
}
function status(x){
 if(x)live=x;
 if(!draft)return;
 const t=live,valid=t.clock>=0,season=seasons()[t.season]||'';
 put('Clock',time(t.clock));put('Sunset',draft[17]?time(t.sunset):'–:–');
 put('Start',draft[0]?time(t.start):tr('Aus','Off'));
 let msg=tr('MEZ/MESZ','CET/CEST');
 if(draft[17]&&country)msg=(exact?exact.name:area?regions[country][area][0]:countries()[country])+' · '+msg;
 if(!valid)msg=tr('Uhrzeit fehlt. Öffne die Seite mit korrekt eingestellter Gerätezeit oder verbinde StarLight mit dem Internet.','Clock unavailable. Check your device clock and reopen this page or connect StarLight to the internet.');
 else{
  if(t.season)msg+=' · '+season;
  if(t.manual)msg+=tr(' · Manuell gesteuert',' · Manual override');
  else if(t.night)msg+=tr(' · Nachtlicht',' · Night light');
  else if(t.evening)msg+=tr(' · Abendlicht aktiv',' · Evening light active');
  else if(draft[0]&&draft[18]&&draft[18]!==t.season)msg+=tr(' · Heute pausiert',' · Paused today')
 }
 put('ClockInfo',msg);
 const level=Math.min(90,Math.max(0,Number(t.level)||0));
 const mic=tr(['Mikrofon aus. Die Automatik braucht ein Mikrofon.','Pegel','Mikrofonfehler. Anschluss prüfen.','Kein Signal. Mikrofon und Anschluss prüfen.'],['Microphone off. Automatic lighting requires a microphone.','Level','Microphone error. Check wiring.','No signal. Check the microphone and wiring.']);
 put('MicStatus',t.mic===1?mic[1]+' '+level+' / 90':!t.mic&&draft[9]?tr('Das Mikrofon misst nur während der Schlafenszeit. Beim Test bleibt es aus.','The microphone measures sound only during bedtime. It stays off during the test.'):mic[t.mic]||mic[0]);
 a('Bar').style.width=(t.mic===1?100*level/90:0)+'%';
 const ticks=t.mic===1?Math.max(0,Number(t.loudTicks)||0):0;
 const goal=goalTicks[draft[11]];
 put('AccumValue',secondsLabel(ticks)+' / '+secondsLabel(goal));
 a('AccumBar').style.width=Math.min(100,ticks*100/goal)+'%';
 const stages=tr(['Inaktiv','Wartet auf Geräusch','Wird heller','Leuchtet','Dimmt ab','Test läuft'],['Idle','Listening','Fading in','On','Fading out','Test running']);
 put('Phase',stages[t.night]||stages[0]);
 a('Stop').hidden=t.night!==5;a('Test').hidden=t.night===5
}
function details(){
 if(!draft)return;
 const on=tr('An','On'),off=tr('Aus','Off');
 put('EveningOn',draft[0]?on:off);put('NightOn',draft[6]?on:off);put('MicOn',draft[9]?on:off);
 a('Day').hidden=!draft[0];a('Sleep').hidden=a('Sound').hidden=!draft[6];a('Trigger').hidden=!draft[9];
 put('LevelLimit',draft[10]+' / 90');put('Ceil',draft[15]+' %');a('Mark').style.left=(draft[10]*100/90)+'%';
 put('Plan',draft[17]?tr('Das Licht startet bei Sonnenuntergang, spätestens zur gewählten Uhrzeit. Ohne Sonnenuntergang gilt die feste Zeit.','The light starts at sunset or at your chosen time, whichever comes first. If there is no sunset, the fixed time applies.'):tr('Wähle für den Sonnenuntergang dein Land und deine Region.','For sunset timing, choose your country and region.'));
 put('Limit',draft[17]?tr('Spätester Start','Latest start'):tr('Startzeit','Start time'));
 a('Clear').hidden=!draft[17]&&!placeDirty;
 const nextMode=draft[5]===6?(state?.lastManual??1):draft[5];
 const nextLabel=tr('Nächster Start mit ','Next start with ')+names()[nextMode]+'. ';
 put('Profiles',nextLabel+(nextMode===5?tr('Einschlafdauer auf der Startseite, sonst 30 Minuten.','Uses the Home sleep timer or 30 minutes.'):nextMode===0?tr('Die Einzelprofile bestimmen, welche LEDs wie leuchten.','Individual profiles determine which LEDs light up and how.'):tr('Die Schalter unter „Benutzerdefiniert“ wählen die LEDs. Helligkeit und Tempo kommen von der Startseite.','The switches in Custom select the LEDs. Brightness and speed come from Home.')));
 const seconds=goalTicks[draft[11]]/10,win=draft[20];
 put('WindowValue',win+' s');
 put('NoiseHint',draft[11]?tr('In den letzten '+win+' s müssen insgesamt '+seconds+' s die Schwelle erreichen. Pausen zählen nicht mit. Ältere Geräusche fallen aus dem Fenster.','Sound must reach the threshold for a total of '+seconds+' s in the last '+win+' s. Pauses do not count. Older sounds expire.'):tr('Ein einzelner Messabschnitt von 0,1 s an oder über der Schwelle genügt.','One 0.1 s measurement at or above the threshold is enough.'));
 put('Cycle',tr('Nach der eingestellten Stille dimmt das Licht langsam ab. Der Test simuliert ein Geräusch und läuft auch außerhalb der Schlafenszeit.','After the quiet period, the light slowly fades out. The test simulates a sound, even outside bedtime hours.'));
 status()
}

function controls(){
 const ready=!!draft&&!!state&&online;
 const lock=!ready||!!action;
 for(const k of [0,6,'Day','Geo','NightSettings'])a(k).disabled=lock;
 a('Save').disabled=lock||!!error||placeDirty||!state?.nvs;
 a('Reset').disabled=lock;
 a('Test').disabled=lock||!!error||placeDirty;
 const why={
  place:['Koordinaten prüfen und den Ort übernehmen oder entfernen.','Check the coordinates, then use or clear the location.'],
  time:['Bitte vollständige Uhrzeiten eingeben.','Please enter valid times.'],
  same:['Start und Ende müssen sich unterscheiden.','Start and end times must be different.'],
  number:['Anstieg 10–600 s, Stille 5–3600 s, Abstieg 10–1200 s. Bitte ganze Sekunden eingeben.','Use whole seconds. Fade in 10–600 s, quiet 5–3600 s, fade out 10–1200 s.'],
  saveAuto:['Automatik gespeichert.','Automation saved.'],restoreAuto:['Gespeicherte Automatik geladen.','Saved automation restored.'],
  wait:['Änderungen werden übernommen …','Applying changes …'],
  live:['Live aktiv. Speichern behält die Werte nach dem Neustart.','Live changes. Save to keep them after restart.'],
  ready:['Änderungen wirken sofort. Zurücksetzen lädt die gespeicherten Werte.','Changes apply immediately. Restore loads your saved settings.'],
  offline:['Vorschau · Änderungen bleiben in diesem Tab.','Preview · Changes stay in this tab.'],
  missing:['Keine Verbindung. Bitte neu laden.','No connection. Please reload.']
 };
 const reason=error||(placeDirty?'place':!ready?'missing':pending?'wait':offline?'offline':feedback||(state.atmp?'live':'ready'));
 put('Msg',tr(...why[reason]));a('Msg').classList.toggle('err',!!error||placeDirty||!ready)
}
function check(){
 for(const i of times)if(!a(i).value||!a(i).checkValidity())return 'time';
 if(draft[3]===draft[4]||draft[7]===draft[8])return 'same';
 for(const i of nums)if(!a(i).checkValidity())return 'number';
 return ''
}
function changed(){
 error=check();feedback='';details();
 if(!error){pending=true;queueAuto(draft.slice())}
 controls()
}
function edit(k){
 const e=a(k);
 if(flags.includes(k))draft[k]=Number(e.checked);
 else if(times.includes(k)){
  if(e.value){const [h,m]=e.value.split(':').map(Number);draft[k]=60*h+m}
 }else if(e.value!==''&&e.checkValidity())draft[k]=Number(e.value);
 changed()
}
function render(op=''){
 if(op==='auto'){
  if(state?.auto?.join()===draft?.join())pending=false;
  status(state?.live);controls();return
 }
 const reload=state?.auto?.length===21&&(!draft||['saveAuto','restoreAuto','load'].includes(op));
 if(reload){load();if(op==='saveAuto'||op==='restoreAuto')feedback=op}
 labels();locationLabels();details();status(state?.live);controls()
}
async function send(op){
 if(action||!draft)return;
 action=op;controls();
 try{
  const ok=op==='saveAuto'?await run(op,{p:draft.join(',')}):await run(op);
  if(ok&&(op==='saveAuto'||op==='restoreAuto'))render(op)
 }finally{action='';controls()}
}
for(const k of all){
 const input=flags.includes(k)||times.includes(k)||[5,11,16,18].includes(k)?'onchange':'oninput';
 a(k)[input]=()=>edit(k)
}
for(const k of [1,2])a(k).oninput=()=>{placeDirty=true;a('Clear').hidden=false;controls()};
a('Use').onclick=()=>{
 for(const i of [1,2]){
  const e=a(i);e.required=true;const ok=e.reportValidity();e.required=false;
  if(!ok){placeDirty=true;controls();return}
 }
 for(const i of [1,2])draft[i]=Math.round(a(i).valueAsNumber*10000);
 draft[17]=1;draft[19]=0;position();identify();locationLabels();a('Place').open=false;changed()
};
a('Clear').onclick=()=>choose(0);
a('Save').onclick=()=>send('saveAuto');a('Reset').onclick=()=>send('restoreAuto');
a('Test').onclick=()=>send('nightTest');a('Stop').onclick=()=>send('nightStop');
return {render,dirty:()=>!!error||placeDirty||pending,status};
})();

function render(op='lang'){
 document.documentElement.lang=lang;
 const tabs=tr(['Start','Benutzerdefiniert','Einrichtung','Automatik'],['Home','Custom','Setup','Automation']);
 ['de','en'].forEach(l=>el(l).setAttribute('aria-pressed',String(l===lang)));
 ['home','advanced','setup','schedule'].forEach((id,i)=>{el(id).hidden=i!==page;el('tab'+i).textContent=tabs[i];el('tab'+i).setAttribute('aria-pressed',String(i===page))});
 txt('refresh','Neu laden','Reload');
 el('preview').hidden=!offline;
 txt('preview','Offline-Vorschau · Keine Verbindung zur Hardware. Änderungen gelten nur in diesem Tab.','Offline preview · No hardware connection. Changes apply only in this tab.');
 el('lamp').classList.toggle('on',online&&!!state?.ok);
 el('status').textContent=offline?tr('Vorschau','Preview'):!online?tr('Offline','Offline'):state?.ap?tr('Einrichtung','Setup'):tr('Heim-WLAN','Home Wi-Fi');
 el('refresh').disabled=busy;
 homeLabels();netLabels();custom.render();automation.render(op);liveStatus(state?.live);
}
function problem(msg=''){
 el('fault').textContent=msg;el('fault').hidden=!msg
}
async function changePage(i){
 if(busy||netBusy)return;
 if(i!==page&&!(await flushLive()))return;
 if(i!==page&&(custom.dirty()||homeDirty||automation.dirty())){
    if(!confirm(tr('Ungesendete Änderungen verwerfen?','Discard unsent changes?')))return;
    if(state){state={...state};working=state.scene.slice()}homeDirty=false;feedback=null;automation.render('load')
 }
 if(page===2&&i!==2){clearKey();el('ssid').value='';el('choices').replaceChildren()}
 page=i;try{history.replaceState(null,'',['#home','#custom','#setup','#auto'][i])}catch{}
 render();
}
function clearKey(){
 el('key').value='';el('key').type='password';el('showKey').checked=false;
}
const demoCfg=[1,1,16,410,0,0,1232,1568,2600,100,100,5,19,4095,100,160,950,1450];
let fake={lastManual:1,auto:[0,0,0,1200,1380,6,0,1200,420,0,50,1,90,120,180,4,0,0,0,0,15],ar:1,live:{night:0,mic:0,level:0,loudTicks:0},ok:true,ap:true,nvs:true,scene:[1,34,100,1,30],sr:1,rows:Array.from({length:16},(_,i)=>[1,0,0,i===0?1:0,...demoCfg.slice(1)])};
let savedAuto=fake.auto.slice();let localSaved=fake.rows.map(r=>r.slice(3)),localScene=fake.scene.slice();
function simulate(op,args){
 const p=args.p?.split(',').map(Number);
 if(['auto','saveAuto','restoreAuto'].includes(op)){
   fake.auto=op==='restoreAuto'?savedAuto.slice():p;fake.ar++;
   if(op==='saveAuto')savedAuto=p.slice();
   fake.atmp=fake.auto.join()!==savedAuto.join();if(op==='restoreAuto')fake.live.night=0;
 }else if(op==='nightTest')fake.live.night=5;
 else if(op==='nightStop')fake.live.night=0;
 else if(['preset','tryPreset','restorePreset'].includes(op)){
   fake.scene=op==='restorePreset'?localScene.slice():p;
   if(fake.scene[0]!==6)fake.lastManual=fake.scene[0];
   if(op==='preset'){
     localScene=p.slice();
     fake.rows.forEach((v,j)=>{localSaved[j][0]=v[3];v[2]=Number(v.slice(3).join()!==localSaved[j].join())})
   }
   fake.sr++;
 }else if(['apply','save','restore'].includes(op)){
   const i=args.id, row=fake.rows[i], a=op==='restore'?localSaved[i].slice():p;
   if(op==='apply'&&Number(args.keep)!==1){
     if(fake.scene[0]===5)fake.scene[2]=100;
     if(fake.scene[0]!==0)fake.sr++;fake.scene[0]=0;fake.lastManual=0;
   }
   if(a[0]!==row[3])fake.sr++;
   if(op==='save'){localSaved[i]=a.slice();if(!fake.scene[0])localScene=fake.scene.slice();fake.rows.forEach((v,j)=>{if(args.mask&(1<<j)){localSaved[j]=v.slice(3);v[2]=0}})}
   fake.rows[i]=[row[0]+1,0,Number(a.join()!=localSaved[i].join()),...a]
 }
 fake.scene[3]=fake.rows.filter(v=>v[3]).length;
 localScene[3]=localSaved.filter(v=>v[0]).length;
 Object.assign(fake.live,previewClock(fake.auto));
 fake.temp=fake.scene.join()!==localScene.join()||fake.rows.some((v,i)=>v[3]!==localSaved[i][0]);
 return JSON.parse(JSON.stringify(fake))
}
async function request(path,data=null){
 if(offline)throw Error('preview');
 const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),8000);
 try{
   const opts=data?{method:'POST',headers:{'X-StarLight':'31'},body:new URLSearchParams(data)}:{};
   const r=await fetch(path,{...opts,cache:'no-store',signal:controller.signal});
   if(!r.ok){const err=Error(await r.text());err.api=true;throw err}
   return await r.json()
 }finally{clearTimeout(timer)}
}
let pending=null,dispatch=null,flight=null,dirtyMask=0,liveSeq=0;
function queueAuto(data){queueLive('auto',{p:data.join(',')})}
function queueLive(op,args){
 if(!state||busy)return;
 pending={op,args};
 clearTimeout(dispatch);
 dispatch=setTimeout(flushLive,op==='tryPreset'?105:215)
}
async function flushLive(cancel=false){
 clearTimeout(dispatch);
 if(cancel)pending=null;
 if(flight&&!(await flight))return false;
 if(!pending)return true;
 const {op,args}=pending;pending=null;
 if(op==='apply')args.rev=state.rows[args.id][0];
 flight=execute(op,args,true);
 try{return await flight}finally{flight=null}
}
async function run(op,args={}){
 if(busy||netBusy)return false;
 const cancel=['restorePreset','restore','restoreAuto'].includes(op);
 if(!(await flushLive(cancel))&&!cancel)return false;
 if(op==='save'||op==='restore')args.rev=state.rows[args.id][0];
 return execute(op,args)
}
function liveStatus(x){
 if(!state||!x)return;
 custom.pwmReadout(x);
 const m=x.actual??state.scene[0];
 el('nowMode').textContent=names()[m];
 let n=enabledLEDs().length;
 el('liveInfo').textContent=m===6?tr('Alle Ausgänge aus','All outputs off'):
   n+(n===1?' LED':' LEDs')+(m&&!x.night?' · '+state.scene[1]+' %':'');
 el('smartState').textContent=x.night?tr('Nachtlicht','Night light')+(x.night===5?' · Test':''):
  x.manual?tr('Manuell bis zur nächsten Schaltzeit','Manual until next transition'):
  state.auto[0]?(x.clock<0?tr('Warte auf Uhrzeit','Waiting for time'):tr('Abendautomatik','Evening schedule')):'';
 if(x.compare){
   el('nowMode').textContent=tr('Kanaltest','Output test');
   el('liveInfo').textContent='SIG0 + SIG1 · 100 % · 5 s'
 }
 automation.status(x)
}
async function poll(){
 if(offline||!state||busy||netBusy||flight||pending||document.hidden||page===2)return;
 const rev=state;
 try{
  const x=await request('/live');
  if(rev===state&&!busy){state.live=x;liveStatus(x)}
 }catch{}
}
function previewClock(v){
 const d=new Date(),format=new Intl.DateTimeFormat('sv-SE',{timeZone:'Europe/Berlin',hour:'2-digit',minute:'2-digit',month:'2-digit',day:'2-digit',year:'numeric',hourCycle:'h23'});
 const p=Object.fromEntries(format.formatToParts(d).map(t=>[t.type,Number(t.value)]));
 const m=p.month,clock=p.hour*60+p.minute,day=(Date.UTC(p.year,m-1,p.day)-Date.UTC(p.year,0,1))/86400000;
 let season=m<3||m===12?4:m<6?1:m<9?2:3,sunset=-1;
 if(v[17]){
   if(v[1]<0)season=(season+1)%4+1;
   const {PI,cos,sin,acos}=Math,rad=PI/180,lat=v[1]/10000*rad,lon=v[2]/10000;
   const g=2*PI/(new Date(Date.UTC(p.year,1,29)).getUTCDate()===29?366:365)*(day+.25);
   const eq=229.18*(.000075+.001868*cos(g)-.032077*sin(g)-.014615*cos(2*g)-.040849*sin(2*g));
   const dec=.006918-.399912*cos(g)+.070257*sin(g)-.006758*cos(2*g)+.000907*sin(2*g)-.002697*cos(3*g)+.00148*sin(3*g);
   const angle=acos((cos(90.833*rad)-sin(lat)*sin(dec))/(cos(lat)*cos(dec)))/rad;
   if(Number.isFinite(angle)){
    const parts=Object.fromEntries(format.formatToParts(new Date(Date.UTC(p.year,m-1,p.day,0,Math.round(720-4*(lon-angle)-eq)))).map(t=>[t.type,Number(t.value)]));
    sunset=60*parts.hour+parts.minute
   }
 }
 const start=v[18]&&v[18]!==season?-1:sunset<0?v[3]:Math.min(v[3],sunset);
 return {clock,sunset,start,season,evening:!!v[0]&&start>=0&&(start<v[4]?clock>=start&&clock<v[4]:clock>=start||clock<v[4])}
}

async function execute(op,args={},live=false){
 if(busy||netBusy)return false;
 if(!live){busy=true;el('shortcuts').disabled=true}problem();
 let ok=false;
 try{
  if(!offline&&!op)await request('/clock',{stamp:Math.floor(Date.now()/1000)});
  if(op==='save')args.mask=dirtyMask;
  const fresh=offline?simulate(op,args):await request(op?'/set':'/api',op?{op,sr:state.sr,ar:state.ar,...args}:null);
  if(!Array.isArray(fresh.rows)||fresh.rows.length!==16||fresh.scene?.length!==5)throw Error('response');
  state=fresh;online=true;ok=true;
  if(op==='save')dirtyMask=0;
  if(op==='restore')dirtyMask&=~(1<<args.id);
  if(live){
   if(op==='apply'&&!homeDirty){working=state.scene.slice();channelLabels()}
   if(op==='apply'){dirtyMask|=1<<args.id;custom.ack(args.id,args.p)}
   if(op==='auto')automation.render('auto');
   if(op==='tryPreset'&&working.join(',')===args.p){homeDirty=false;feedback=['Live übernommen. Speichern behält Programm und LED-Auswahl.','Applied live. Save to keep the scene and enabled LEDs.'];el('notice').textContent=tr(...feedback)}
   
   liveStatus(state.live);return true
  }
  working=state.scene.slice();homeDirty=false;

  const msg={preset:['Als Startprogramm gespeichert.','Startup scene saved.'],tryPreset:['Test läuft bis zum Neustart.','Test running until restart.'],restorePreset:['Startprogramm geladen.','Startup scene loaded.']};
  feedback=msg[op]||null;

  if(!state.ok)problem(state.unsicher?tr('PWM-Fehler. Ausgangszustand unbekannt.','PWM error. Output state unknown.'):tr('PWM-Modul prüfen.','Check PWM board.'));
  else if(!state.nvs)problem(tr('Speicher nicht verfügbar.','Storage unavailable.'));
  else if(state.demo)problem(tr('USB-Vorführung läuft.','USB demo running.'));
  else if(!offline&&!state.mdns)problem(tr('Namensdienst noch nicht bereit. Bitte neu laden.','Name service not ready yet. Reload to check.'));
  if(!op&&state.ap&&!offline){
    if(state.link===4)netError='bad';
    if(state.link===5)netError='store';
    if(state.link===1||state.link===2||state.link===3)setTimeout(()=>watchWifi('join',false),0)
  }
 }catch(e){
   if(!e.api)online=false;
   const why={conflict:['Neue Werte am Gerät. Bitte neu laden.','Settings changed on device. Reload first.'],store:['Speichern fehlgeschlagen.','Could not save.'],invalid:['Bitte Werte prüfen.','Check your settings.'],shoot:['Zuerst die Sternschnuppe aktivieren.','Activate Shooting star first.'],host:['Bitte starlight.local direkt öffnen.','Open starlight.local directly.']};
   problem(tr(...(why[e.message]||['Keine Antwort. WLAN prüfen und neu laden.','No response. Check Wi-Fi and reload.'])))
 }finally{if(!live){busy=false;render(op||'load')}}
 return ok
}
function showNames(names){
 el('choices').replaceChildren();
 for(const ssid of names){
   let b=document.createElement('button');b.textContent=ssid;
   b.onclick=()=>{el('ssid').value=ssid;el('key').focus()};
   el('choices').append(b)
 }
}
async function watchWifi(op,start=true){
 if(offline||netBusy||busy)return;
 let post={op};
 netError='';netResult=op;
 if(op==='join'&&start){
   post.ssid=el('ssid').value;post.key=el('key').value;
   const n=x=>new TextEncoder().encode(x).length;
   if(!post.ssid||n(post.ssid)>32||n(post.key)<8||n(post.key)>63){netError='wifi';netLabels();return}
   clearKey()
 }
 netBusy=true;netLabels();
 try{
   let s=await request('/wifi',start?post:null);post=null;
   const end=Date.now()+(op==='join'?36000:14000);
   while(Date.now()<end){
    if(op==='scan'&&!s.scan){
      showNames(s.names);netResult=s.names.length?'found':'noscan';return
    }
    if(op==='join'){
     if(s.link===3||s.link===7){netResult='ok';return}
     if(s.link===4||s.link===5){netError=s.link===5?'store':'bad';return}
    }
    await new Promise(resolve=>setTimeout(resolve,950));
    s=await request('/wifi')
   }
   netError=op==='scan'?'noscan':'lost'
 }catch(e){netError=['store','wifi','noscan'].includes(e.message)?e.message:op==='scan'?'noscan':'lost'}
 finally{netBusy=false;netLabels()}
}

for(const l of ['de','en'])el(l).onclick=()=>{if(busy)return;lang=l;try{localStorage.setItem('starlight.lang',l)}catch{}render()};
for(let i=0;i<4;i++)el('tab'+i).onclick=()=>changePage(i);
el('goSetup').onclick=()=>changePage(2);el('goCustom').onclick=()=>changePage(1);
el('editOutputs').onclick=()=>changePage(1);
el('savePreset').onclick=()=>run('preset',{p:working.join(',')});
el('revert').onclick=()=>run('restorePreset');

el('refresh').onclick=async()=>{if(!(await flushLive()))return;if(!(homeDirty||custom.dirty()||automation.dirty())||confirm(tr('Ungesendete Änderungen verwerfen?','Discard unsent changes?')))run('')};
el('showKey').onchange=()=>{el('key').type=el('showKey').checked?'text':'password'};
el('searchWifi').onclick=()=>watchWifi('scan');el('joinWifi').onclick=()=>watchWifi('join');
window.addEventListener('pagehide',clearKey);
render();run('');setInterval(poll,1200);

</script></body></html>)STERNWEB";
