#pragma once
#include "../htmlHeaders.h"

void solarTile(String &data);
void solarTileAjax(String &data);
void handleSolarPreview();
void handleSolarAction();
extern bool solarTrackingActive;

const char html_solar_tile[] PROGMEM = R"HTML(
<div class='b1 solar-tile'>
<div>太阳系</div><hr>
<label for='solar_body'>目标天体</label>
<select id='solar_body' style='width:100%;margin:8px 0' onchange='solarPreview()'>
<option value='0'>太阳</option><option value='1' selected>月球</option>
<option value='2'>水星</option><option value='3'>金星</option><option value='4'>火星</option>
<option value='5'>木星</option><option value='6'>土星</option><option value='7'>天王星</option>
<option value='8'>海王星</option></select>
<div id='solar_follow_state' role='status'>等待状态…</div>
<p id='solar_preview' role='status'>选择天体后计算当前位置。</p>
<div class='solar-actions'>
<button type='button' onclick='solarPreview()'>计算坐标</button>
<button type='button' onclick="solarAction('target')">设为目标</button>
<button type='button' onclick="solarAction('goto')">前往并跟踪</button>
<button id='solar_follow' type='button' onclick="solarAction('follow')">开始跟踪</button>
<button id='solar_stop' type='button' onclick="solarAction('stop')">停止</button>
</div>
<p id='solar_notice' role='status'></p>
<p>使用主板时间与观测地点。先完成零位、对极轴和校准。</p>
<p>“开始跟踪”保持当前指向并设置此天体的跟踪速率。主板每30秒更新速率，关闭网页后继续运行。</p>
<p id='solar_sun_warning' hidden>太阳观测须使用可靠的前置太阳滤镜。</p>
</div>
<script>
let solarBusy=false,solarPreviewGeneration=0,solarActionGeneration=0;
const solarErrors=['','请先设置主板日期与时间','日期、地点超出计算范围或星历计算失败',
  '当前功能支持赤道仪模式','请先停止当前转向或手动移动','请检查停放、时间和电机状态','Goto指令被拒绝'];
function solarError(data){
  const motionErrors={15:'目标低于地平限位',16:'目标高于仰角限位',17:'控制器处于待机',
    18:'赤道仪已停放',19:'正在转向',20:'目标超出限位',21:'电机驱动故障',22:'赤道仪正在运动'};
  return motionErrors[data.controller_error]||solarErrors[data.error]||'控制器通信失败';
}
async function solarRequest(url,options={}){
  const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),8000);
  try{
    const response=await fetch(url,{...options,signal:controller.signal,cache:'no-store'});
    const data=await response.json();
    if(!response.ok||!data.ok)throw Error(solarError(data));
    return data;
  }finally{clearTimeout(timer);}
}
function solarAngle(value,hours){
  const sign=value<0?'-':'+',total=Math.round(Math.abs(value)*3600);
  const first=Math.floor(total/3600),minute=Math.floor(total/60)%60,second=total%60;
  return (hours?'':sign)+(hours?first%24:first).toString().padStart(2,'0')+
    (hours?'h':'°')+minute.toString().padStart(2,'0')+(hours?'m':'′')+
    second.toString().padStart(2,'0')+(hours?'s':'″');
}
async function solarPreview(){
  const generation=++solarPreviewGeneration,body=document.getElementById('solar_body').value;
  document.getElementById('solar_sun_warning').hidden=body!=='0';
  const output=document.getElementById('solar_preview');output.textContent='正在计算…';
  try{
    const data=await solarRequest('/solar.json?body='+body);
    if(generation!==solarPreviewGeneration)return;
    output.textContent='赤经 '+solarAngle(data.ra,true)+' · 赤纬 '+solarAngle(data.dec,false)+
      ' · 高度 '+data.alt.toFixed(1)+'° · RA变化 '+data.ra_rate.toFixed(4)+
      '″/秒 · DEC变化 '+data.dec_rate.toFixed(4)+'″/秒';
  }catch(error){if(generation===solarPreviewGeneration)output.textContent=error.name==='AbortError'?'计算请求超时，请重试':error.message;}
}
async function solarAction(action){
  if(solarBusy&&action!=='stop')return;
  const generation=++solarActionGeneration;
  solarBusy=true;
  const notice=document.getElementById('solar_notice');notice.textContent='正在发送…';
  try{
    await solarRequest('/solar',{method:'POST',body:new URLSearchParams({action,body:document.getElementById('solar_body').value})});
    if(generation!==solarActionGeneration)return;
    notice.textContent={target:'已设为Goto目标',goto:'已开始前往并跟踪',follow:'已开启星历跟踪',stop:'已发送停止指令'}[action];
  }catch(error){if(generation===solarActionGeneration)notice.textContent=error.name==='AbortError'?'请求超时，请查看主板状态后重试':error.message;}
  finally{if(generation===solarActionGeneration)solarBusy=false;}
}
</script>
)HTML";
