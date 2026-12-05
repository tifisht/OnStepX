#pragma once

#include "Pages.common.h"

#ifndef COLOR_BODY_BACKGROUND
#define COLOR_BODY_BACKGROUND "#0b1418"
#endif

#ifndef COLOR_FOREGROUND
#define COLOR_FOREGROUND "#c4d5d7"
#endif
#ifndef COLOR_LIGHT_FOREGROUND
#define COLOR_LIGHT_FOREGROUND "#e5eeee"
#endif
#ifndef COLOR_ALERT
#define COLOR_ALERT "#ffc191"
#endif
#ifndef COLOR_BACKGROUND
#define COLOR_BACKGROUND "#101d22"
#endif
#ifndef COLOR_LIGHT_BACKGROUND
#define COLOR_LIGHT_BACKGROUND "#172a30"
#endif
#ifndef COLOR_BORDER
#define COLOR_BORDER "#2d474b"
#endif

#ifndef COLOR_LINK
#define COLOR_LINK "#b3d9d5"
#endif
#ifndef COLOR_LINK_BACKGROUND
#define COLOR_LINK_BACKGROUND "#172d32"
#endif
#ifndef COLOR_LINK_SELECTED_BACKGROUND
#define COLOR_LINK_SELECTED_BACKGROUND "#e9b85f"
#endif
#ifndef COLOR_LINK_BORDER
#define COLOR_LINK_BORDER "#4f9289"
#endif

#ifndef COLOR_CONTROL
#define COLOR_CONTROL "#28786f"
#endif
#ifndef COLOR_CONTROL_BACKGROUND
#define COLOR_CONTROL_BACKGROUND "#142329"
#endif
#ifndef COLOR_CONTROL_DISABLED
#define COLOR_CONTROL_DISABLED "#8ca3a7"
#endif
#ifndef COLOR_CONTROL_DISABLED_BACKGROUND
#define COLOR_CONTROL_DISABLED_BACKGROUND "#27383e"
#endif

#ifndef COLOR_COLLAPSIBLE
#define COLOR_COLLAPSIBLE "#c4d5d7"
#endif
#ifndef COLOR_COLLAPSIBLE_BACKGROUND
#define COLOR_COLLAPSIBLE_BACKGROUND "#1e393e"
#endif
#ifndef COLOR_COLLAPSIBLE_ACTIVE_BACKGROUND
#define COLOR_COLLAPSIBLE_ACTIVE_BACKGROUND "#2b514f"
#endif
#ifndef COLOR_COLLAPSIBLE_CONTENT_BACKGROUND
#define COLOR_COLLAPSIBLE_CONTENT_BACKGROUND "#14292f"
#endif

#ifndef COLOR_SERVO_BACKGROUND_1
#define COLOR_SERVO_BACKGROUND_1 "#222222"
#endif
#ifndef COLOR_SERVO_BACKGROUND_2
#define COLOR_SERVO_BACKGROUND_2 "#552222"
#endif
#ifndef COLOR_SERVO_BACKGROUND_3
#define COLOR_SERVO_BACKGROUND_3 "#AA2222"
#endif
#ifndef COLOR_SERVO_PEN_1
#define COLOR_SERVO_PEN_1 "#303030"
#endif
#ifndef COLOR_SERVO_PEN_2
#define COLOR_SERVO_PEN_2 "#444444"
#endif
#ifndef COLOR_SERVO_PEN_3
#define COLOR_SERVO_PEN_3 "#666666"
#endif
#ifndef COLOR_SERVO_PEN_4
#define COLOR_SERVO_PEN_4 "#CCCCCC"
#endif

const char html_head_begin[] PROGMEM = "<!DOCTYPE HTML>\n"
                                  "<html>\n"
                                  "<head>\n"
                                  "<meta charset='utf-8'/>\n"
                                  "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">\n";
const char html_headerPec[] PROGMEM = "<meta http-equiv=\"refresh\" content=\"5; URL=/pec.htm\">\n";
const char html_headerIdx[] PROGMEM = "<meta http-equiv=\"refresh\" content=\"5; URL=/index.htm\">\n";
const char html_head_end[] PROGMEM = "</head>\n";
const char html_body_begin[] PROGMEM = "<body bgcolor='" COLOR_BODY_BACKGROUND "'>\n";
const char html_page_and_body_end[] PROGMEM = "</div></body></html>\n";

const char html_main_css_begin[] PROGMEM = 
"<STYLE>";

const char html_main_css_core[] PROGMEM =
".clear { clear: both; } .a { background-color: " COLOR_BACKGROUND "; } "
".t { padding: 10px 10px 20px 10px; border: 5px solid " COLOR_BORDER "; margin: 25px 25px 0px 25px;"
"color: " COLOR_FOREGROUND "; background-color: " COLOR_BACKGROUND "; min-width: 30em; } "
"input { text-align:center; padding: 2px; margin: 3px; font-weight: bold; width:5em; background-color: " COLOR_CONTROL "}"
".b { padding: 10px; border-left: 5px solid " COLOR_BORDER "; border-right: 5px solid " COLOR_BORDER "; border-bottom: 5px solid " COLOR_BORDER "; margin: 0px 25px 25px 25px; color: " COLOR_FOREGROUND ";"
"background-color: " COLOR_BACKGROUND "; min-width: 30em; } select { width:4em; font-weight: bold; background-color: " COLOR_CONTROL "; padding: 2px 2px; }"
".c { color: " COLOR_CONTROL "; font-weight: bold; }"
"h1 { text-align: right; } a:hover, a:active { background-color: " COLOR_LINK_BORDER "; } .y { color: " COLOR_ALERT "; font-weight: bold; }"
"a:link, a:visited { background-color: " COLOR_LINK_BACKGROUND "; color: " COLOR_LINK "; border:1px solid " COLOR_LINK_BORDER "; padding: 5px 10px; margin: none; text-align: center; text-decoration: none; display: inline-block; }"
"button:disabled { background-color: " COLOR_CONTROL_DISABLED_BACKGROUND "; color: " COLOR_CONTROL_DISABLED "; } button { background-color: " COLOR_CONTROL "; font-weight: bold; border-radius: 5px; margin: 2px; padding: 4px 8px; }";

const char html_main_css_no_select[] PROGMEM =
"body { -webkit-user-select: none; -moz-user-select: none; -ms-user-select: none; user-select: none; }";

const char html_main_css_buttons[] PROGMEM = 
".btns_left { margin-left: -1px; border-top-left-radius: 0px; border-bottom-left-radius: 0px; }"
".btns_mid { margin-left: -1px; margin-right: -1px; border-top-left-radius: 0px; border-bottom-left-radius: 0px; border-top-right-radius: 0px; border-bottom-right-radius: 0px; }"
".btns_right { margin-right: -1px; border-top-right-radius: 0px; border-bottom-right-radius: 0px; }";

const char html_main_css_control[] PROGMEM = 
".b1 { float: left; border: 2px solid " COLOR_BORDER "; background-color: " COLOR_CONTROL_BACKGROUND "; text-align: center; margin: 5px; padding: 15px; padding-top: 3px; }"
".gb {  font-weight: bold; font-size: 150%; font-family: 'Times New Roman', Times, serif; width: 60px; height: 50px; padding: 0px; }"
".bb {  font-weight: bold; font-size: 105%; } .bbh {  font-weight: bold; font-size: 100%; height: 2.1em; }";

const char html_main_css_collapse[] PROGMEM =
".collapsible { background-color: " COLOR_COLLAPSIBLE_BACKGROUND "; color: " COLOR_COLLAPSIBLE "; cursor: pointer; padding: 7px; width: 80%; border: none; text-align: left; outline: none; font-size: 14px; }"
".active, .collapsible:hover { background-color: " COLOR_COLLAPSIBLE_ACTIVE_BACKGROUND "; } .content { padding: 2px 18px; display: none; overflow: hidden; background-color: " COLOR_COLLAPSIBLE_CONTENT_BACKGROUND "; }";

const char html_main_css_end[] PROGMEM = 
"body { margin:0; background:#0b1418; font-family:Inter,'Microsoft YaHei',sans-serif; line-height:1.5; }"
".c { color:#82d8cb; } .gb { font-family:inherit; }"
".t,.b { border-width:1px; min-width:0; margin-left:20px; margin-right:20px; }"
".t { border-radius:12px 12px 0 0; padding:18px; } .b { padding:12px; border-radius:0 0 12px 12px; }"
".b1 { border-width:1px; border-radius:10px; box-sizing:border-box; }"
".tile-grid { display:grid; grid-template-columns:repeat(auto-fit,minmax(min(100%,320px),1fr)); gap:14px; align-items:stretch; }"
".tile-grid-controller { grid-template-columns:repeat(2,minmax(0,1fr)); }"
".tile-grid-auxiliary { grid-template-columns:repeat(auto-fit,minmax(min(100%,420px),1fr)); }"
".tile-grid>.b1 { float:none; width:auto!important; min-width:0; min-height:0!important; margin:0; padding:14px; }"
".tile-grid>.b1>div:first-child { overflow-wrap:anywhere; } .tile-grid .collapsible { width:100%; }"
".solar-tile { text-align:left; } .solar-tile p { overflow-wrap:anywhere; } .solar-tile select { box-sizing:border-box; min-height:40px; } .solar-actions { display:flex; flex-wrap:wrap; gap:6px; }"
"#solar_notice,#solar_sun_warning { color:#ffc191; }"
".aux-actions { display:flex; flex-wrap:wrap; align-items:center; gap:8px; padding:6px 0 14px; clear:both; }"
".aux-count-status { margin-left:auto; white-space:nowrap; }"
".aux-row { display:grid; grid-template-columns:4em minmax(0,1fr) minmax(6em,max-content); align-items:center; gap:12px; padding:10px 0; }"
".aux-row label { text-align:left; } .aux-row output { text-align:right; font-variant-numeric:tabular-nums; white-space:nowrap; }"
".aux-row input[type=range] { box-sizing:border-box; width:100%!important; min-width:0; margin:0; padding:0; accent-color:#82d8cb; }"
".aux-row.aux-number-row { grid-template-columns:4em minmax(0,1fr) 1.5em; }"
".aux-number-row input { box-sizing:border-box; width:100%; min-width:0; min-height:40px; margin:0; padding:6px 8px; text-align:left; }"
"button,input,select { color:#e6f0ef; border:1px solid #3a6665; font:inherit; }"
"button { cursor:pointer; min-height:34px; touch-action:manipulation; } button:hover { filter:brightness(1.15); }"
"button:disabled { cursor:default; opacity:.65; } input { background:#172a2d; }"
"a:link,a:visited { border-radius:6px; margin:4px 4px 0 0; } hr { border:0; border-top:1px solid #2d474b; }"
"a[aria-current=page],button[aria-pressed=true]:not(:disabled),.collapsible.active { background-color:" COLOR_LINK_SELECTED_BACKGROUND "; color:#241b0d; border-color:" COLOR_LINK_SELECTED_BACKGROUND "; font-weight:700; }"
"a[aria-current=page]:hover,button[aria-pressed=true]:not(:disabled):hover,.collapsible.active:hover { background-color:" COLOR_LINK_SELECTED_BACKGROUND "; color:#241b0d; filter:none; }"
".motion-status { display:flex; flex-wrap:wrap; gap:8px 24px; margin:0 20px; padding:12px 18px; background:#112125; border:1px solid #2d474b; border-top:0; color:#abc4c6; }"
".motion-status strong { color:#82d8cb; font-weight:500; } #motion_error { color:#ffc191; flex-basis:100%; } #motion_error:empty { display:none; }"
"#motion_connection { color:#d8e6e7; } .collapsible { border-radius:6px; }"
"@media(max-width:720px) { .t,.b { margin-left:10px; margin-right:10px; } .t { margin-top:10px; padding:12px; }"
".tile-grid-controller { grid-template-columns:minmax(0,1fr); }"
".motion-status { margin:0 10px; padding:10px 12px; gap:8px 14px; font-size:14px; }"
".t table,.t tbody,.t tr,.t td { display:block; width:100%; text-align:left; } .t td { padding:0; }"
".b1 { width:100%!important; margin:6px 0; padding:12px; min-height:0!important; } .b { overflow:auto; } }"
"@media(max-width:460px) { .aux-row { grid-template-columns:1fr auto; gap:6px 12px; }"
".aux-row input[type=range] { grid-column:1/-1; grid-row:2; height:26px; } .aux-row output { grid-column:2; grid-row:1; }"
".aux-count-status { width:100%; margin-left:0; } }"
"</STYLE>";

// tile: begin takes title and width
const char html_tile_beg[] PROGMEM = "<div class='b1' style='width: %s; min-height: %s;'><div style='float: left;'>%s:</div>\n";
// tile: begin for text takes title and width
const char html_tile_text_beg[] PROGMEM = "<div class='b1' style='text-align: left; width: %s; min-height: %s;'><div style='float: left;'>%s:</div>\n";
// tile: adds status to first line
const char html_tile_status[] PROGMEM = "<div style='float: right; text-align: right;' id='%s' class='c'>%s</div><br />\n";
// tile: end
const char html_tile_end[] PROGMEM = "</div>\n";

// collapsable: begin takes title
const char html_collapsable_beg[] PROGMEM = 
"<div style='text-align: left;'> <button type='button' class='collapsible' style='vertical-align: bottom'>%s</button>"
"<div class='content' style='text-align: left;'><br />\n";
// collapsable: end
const char html_collapsable_end[] PROGMEM = "<br /></div></div>\n";

// form: begin takes webpage for get
const char html_form_begin[] PROGMEM = "<form method='get' action='/%s'>\n";
// form: end
const char html_form_end[] PROGMEM = "</form>\n";

// input: medium width numeric takes name (for get,) value, min, max, unit
const char html_ninput_wide[] PROGMEM =
"<input style='width: 4em;' type='number' name='%s' value='%s' min='%s' max='%s'>&nbsp;%s";
// input: narrow width numeric takes name (for get,) value, min, max, unit
const char html_ninput[] PROGMEM =
"<input style='width: 3.5em;' type='number' name='%s' value='%s' min='%s' max='%s'>&nbsp;%s";
