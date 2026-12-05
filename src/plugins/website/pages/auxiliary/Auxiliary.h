// -----------------------------------------------------------------------------------
// Telescope auxiliary feature related functions 
#pragma once

#include "../htmlHeaders.h"
#include "../htmlMessages.h"
#include "../htmlScripts.h"

const char html_auxOnSwitch[] PROGMEM = 
"<button id='sw%d_on' class='btns_right' style='line-height: 1.2rem' onpointerdown=\"s('x%dv1','1')\" type='button'>" L_ON "</button>";
const char html_auxOffSwitch[] PROGMEM = 
"<button id='sw%d_off' class='btns_left' style='line-height: 1.2rem' onpointerdown=\"s('x%dv1','0')\" type='button'>" L_OFF "</button>\n";

const char html_auxStartStop[] PROGMEM =
"<button id='sh%d_start' name='x%dv1' value='1' type='submit'>" L_START "</button>"
"<button id='sh%d_stop' name='x%dv1' value='0' type='submit' formnovalidate>" L_STOP "</button>";

const char html_auxNumber[] PROGMEM =
"<div class='aux-row aux-number-row'><label for='sh%d_%s'>%s</label>"
"<input id='sh%d_%s' name='sh%d_%s' type='number' min='%s' max='%s' step='%s' value='%s' required oninput=\"this.dataset.dirty='1'\">"
"<span>%s</span></div>";

const char html_auxAnalog[] PROGMEM ="<input style='width: 12em; background: #111' type='range' min='0' max='255' value='";
#if UNITS == METRIC
  const char html_auxHeater[] PROGMEM ="<input style='width: 12em; background: #111' type='range' min='-50' max='200' value='";
#else
  const char html_auxHeater[] PROGMEM ="<input style='width: 12em; background: #111' type='range' min='-90' max='360' value='";
#endif
const char html_auxAuxE[] PROGMEM = "</div>\n";

const char html_auxEnd[] PROGMEM = "<br />\n";
