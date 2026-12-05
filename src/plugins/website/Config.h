#pragma once
#define DISPLAY_LANGUAGE             L_cn //   L_en, 英语。或者 L_ce, L_de, L_en, L_us, L_es (两字母国家代码)。                按需
#define DISPLAY_WEATHER               OFF //    OFF, ON 以本地默认单位显示环境状况 (需传感器)。                               可选
#define DISPLAY_INTERNAL_TEMPERATURE   ON //    OFF, ON 以本地默认单位显示 MCU 内部温度。                                     可选
#define DISPLAY_WIFI_SIGNAL_STRENGTH   ON //     ON, 通过 Web 界面报告无线信号强度。OFF 则不显示。                              可选
#define DISPLAY_RESET_CONTROLS        OFF //    OFF, ON 允许复位 (如果支持)，FWU 用于 STM32 固件上传引脚置高。                可选
#define DISPLAY_SERVO_MONITOR         OFF //    OFF, ON 显示 OnStepX 的伺服电机监视器 (任意轴)。                              可选
#define DISPLAY_SERVO_ORIGIN_CONTROLS OFF //    OFF, ON 显示用于设置伺服绝对编码器原点的控制选项。                            可选
#define ENC_AUTO_SYNC_DEFAULT          ON //     ON, 自动将编码器位置同步给 OnStep。                                          可选
#define ENC_AUTO_SYNC_MEMORY          OFF //    OFF, ON 掉电保存“自动同步”的设置。                                            可选
#define ENC_SYNC_DURING_GOTO           ON //    OFF, ON 高分辨率编码器即使在 GOTO (高速转向) 期间也能修正指向。               可选
#define AXIS1_ENCODER                 OFF //    OFF, AB, AB_ESP32, CW_CCW, PULSE_DIR, AS37_H39B_B. 赤经/方位轴 (A/MA) & (B/SLO.) 可选
#define AXIS1_ENCODER_TICKS_DEG  22.22222 // 22.222, n, (ticks/degree.) 每度编码器脉冲数 (步数)。                             按需
#define AXIS1_ENCODER_REVERSE         OFF //    OFF, ON 反转计数方向。                                                        可选
#define AXIS1_ENCODER_DIFF_LIMIT_TO   300 //    300, n, (角秒) 编码器同步 *到* OnStep 时的最小差异阈值 (小于此值不更正)。     按需
#define AXIS1_ENCODER_DIFF_LIMIT_FROM OFF //    OFF, n, (角秒) 从 OnStep 同步 *回* 编码器时的最大差异阈值。                   按需
#define AXIS2_ENCODER                 OFF //    OFF, AB, AB_ESP32, CW_CCW, PULSE_DIR, AS37_H39B_B. 赤纬/高度轴 (配置同上)。    可选
#define AXIS2_ENCODER_TICKS_DEG  22.22222 // 22.222, n, (ticks/degree.) 每度编码器脉冲数 (步数)。                             按需
#define AXIS2_ENCODER_REVERSE         OFF //    OFF, ON 反转计数方向。                                                        可选
#define AXIS2_ENCODER_DIFF_LIMIT_TO   300 //    300, n, (角秒) 最小差异阈值。                                                 按需
#define AXIS2_ENCODER_DIFF_LIMIT_FROM OFF //    OFF, n, (角秒) 最大差异阈值。                                                 按需
#define LED_STATUS OFF
#define ENCODERS OFF
#define VGPIO_PIN_0 OFF
#define VGPIO_PIN_1 OFF
#define VGPIO_PIN_2 OFF
#define VGPIO_PIN_3 OFF
#define VGPIO_PIN_4 OFF
#define VGPIO_PIN_5 OFF
#define VGPIO_PIN_6 OFF
#define VGPIO_PIN_7 OFF
#include "Extended.config.h"
