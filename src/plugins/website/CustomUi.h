#pragma once

const char html_motion_status[] PROGMEM = R"HTML(
<section class="motion-status" aria-label="运动状态" aria-live="polite">
<span id="motion_connection">正在读取状态</span>
<span>RA <strong id="motion_ra">—</strong></span>
<span>DEC <strong id="motion_dec">—</strong></span>
<span>调焦 <strong id="motion_focus">—</strong></span>
<span id="motion_error" role="status"></span>
</section>
<script>
(() => {
  const phaseNames = ['停止', '正在加速', '正在运动', '正在减速', '正在导星'];
  const errors = {
    1:'指令未完成', 2:'不支持此指令', 4:'参数超出范围', 5:'参数格式错误',
    9:'当前已停车，请先取消停车', 15:'目标低于地平限位', 16:'目标超过高度限位',
    17:'当前待机，请先开启跟踪', 18:'当前已停车，请先取消停车',
    19:'已有运动正在执行', 20:'运动方向受到限位限制', 21:'驱动器报告故障',
    22:'已有运动正在执行', 23:'运动指令被拒绝'
  };
  const put = (id, text) => { document.getElementById(id).textContent = text; };
  async function refreshMotion() {
    const abort = new AbortController();
    const timeout = setTimeout(() => abort.abort(), 4000);
    try {
      const response = await fetch('/motion.json', {cache:'no-store', signal:abort.signal});
      if (!response.ok) throw new Error('status');
      const state = await response.json();
      put('motion_connection', state.updating ? '正在升级' : state.parked ? '已停车' : state.enabled ? '电机控制已启用' : '待机');
      put('motion_ra', state.ra === 0 && state.tracking ? '正在跟踪' : phaseNames[state.ra] || '未知');
      put('motion_dec', phaseNames[state.dec] || '未知');
      put('motion_focus', phaseNames[state.focus] || '未知');
      const failed = state.error !== 0 && state.error !== 25;
      put('motion_error', failed ? '最近运动指令 · ' + (errors[state.error] || '错误代码 ' + state.error) : '');
    } catch (error) {
      put('motion_connection', '状态连接中断');
      ['motion_ra','motion_dec','motion_focus'].forEach(id => put(id, '—'));
    } finally {
      clearTimeout(timeout);
      setTimeout(refreshMotion, document.hidden ? 3000 : 800);
    }
  }
  refreshMotion();
})();
</script>
)HTML";
