/*
 * 文件名: func_logic.c
 * 功能: 数字时钟功能逻辑控制
 * 描述: 实现时钟显示、设置模式、闹钟管理等功能
 * 硬件: 数码管显示、LED跑马灯、蜂鸣器
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include "func_logic.h"
#include "seven_segment.h"
#include "Driver\DrvSYS.h"
#include "Driver\DrvGPIO.h"
#include "LED.h"
#include "Music.h"   // 蜂鸣器控制
#include "time.h"

/* 全局变量定义 */
Func_Type g_current_func = FUNC_REAL_TIME_CLOCK;  // 当前功能模式
unsigned char g_selected_pos = 0;                 // 设置模式下选中的位置(0-3)
unsigned char g_blink_flag = 0;                   // 闪烁标志位
Func_Type g_prev_func = FUNC_REAL_TIME_CLOCK;     // 前一个功能模式

/* 闹钟相关静态变量 */
static int alarm_triggered = 0;   // 闹钟触发标志
static int alarm_stopped   = 0;   // 闹钟停止标志

/* -------------------- 显示函数 -------------------- */

/**
 * 显示实时时间
 * 功能: 将实时时间显示到数码管
 * 参数: 无
 * 返回: 无
 */
void show_real_time(void) {
    seg_display[3] = g_real_time.hour / 10;    // 小时十位
    seg_display[2] = g_real_time.hour % 10;    // 小时个位
    seg_display[1] = g_real_time.minute / 10;  // 分钟十位
    seg_display[0] = g_real_time.minute % 10;  // 分钟个位
}

/**
 * 显示闹钟时间
 * 功能: 将闹钟时间显示到数码管
 * 参数: 无
 * 返回: 无
 */
void show_alarm_time(void) {
    seg_display[3] = g_alarm_time.hour / 10;   // 小时十位
    seg_display[2] = g_alarm_time.hour % 10;   // 小时个位
    seg_display[1] = g_alarm_time.minute / 10; // 分钟十位
    seg_display[0] = g_alarm_time.minute % 10; // 分钟个位
}

/**
 * 显示设置模式
 * 功能: 在设置模式下显示时间，并实现选中位置的闪烁效果
 * 参数: 无
 * 返回: 无
 */
void show_setting_mode(void) {
    Time_Type* target_time;
    unsigned char digits[4];
	
    /* 根据前一个功能确定要设置的时间目标 */
    if (g_prev_func == FUNC_REAL_TIME_CLOCK) {
        target_time = &g_real_time;  // 设置实时时钟
    } else {
        target_time = &g_alarm_time; // 设置闹钟时间
    }

    /* 提取时间各位数字 */
    digits[3] = target_time->hour / 10;   // 小时十位
    digits[2] = target_time->hour % 10;   // 小时个位
    digits[1] = target_time->minute / 10; // 分钟十位
    digits[0] = target_time->minute % 10; // 分钟个位

    /* 设置数码管显示 */
    seg_display[3] = digits[3];
    seg_display[2] = digits[2];
    seg_display[1] = digits[1];
    seg_display[0] = digits[0];

    /* 实现选中位置的闪烁效果 */
    if (g_blink_flag == 0) {
        switch (g_selected_pos) {
            case 0: seg_display[3] = 10; break;  // 小时十位闪烁(显示为空白)
            case 1: seg_display[2] = 10; break;  // 小时个位闪烁
            case 2: seg_display[1] = 10; break;  // 分钟十位闪烁
            case 3: seg_display[0] = 10; break;  // 分钟个位闪烁
        }
    }
}

/* -------------------- 更新函数 -------------------- */
static unsigned int blink_counter = 0;  // 闪烁计数器

/**
 * 更新数码管显示
 * 功能: 根据当前功能模式更新数码管显示内容
 * 参数: 无
 * 返回: 无
 */
void update_seven_segment(void) {
    /* 闪烁计数器递增 */
    blink_counter++;
    if (blink_counter >= 100) {
        blink_counter = 0;
        g_blink_flag ^= 1;  // 切换闪烁标志
    }

    /* 根据当前功能模式选择显示内容 */
    switch (g_current_func) {
        case FUNC_REAL_TIME_CLOCK: show_real_time(); break;  // 显示实时时钟
        case FUNC_ALARM_CLOCK:     show_alarm_time(); break; // 显示闹钟时间
        case FUNC_SETTING:         show_setting_mode(); break; // 显示设置模式
        default:
            /* 默认情况：所有数码管显示空白 */
            seg_display[3] = seg_display[2] = seg_display[1] = seg_display[0] = 10;
            break;
    }
}

/* -------------------- 按键处理 -------------------- */

/**
 * 处理功能按键
 * 功能: 根据按键类型执行相应的功能操作
 * 参数: key - 按键类型
 * 返回: 无
 */
void handle_func_key(Func_Type key) {
    switch (key) {
        case FUNC_REAL_TIME_CLOCK:
            /* 切换到实时时钟模式 */
            g_current_func = g_prev_func = FUNC_REAL_TIME_CLOCK; 
            break;

        case FUNC_ALARM_CLOCK:
            /* 切换到闹钟模式 */
            g_current_func = g_prev_func = FUNC_ALARM_CLOCK;  
            break;

		case FUNC_SETTING:
			if (g_current_func == FUNC_SETTING) {
				/* 退出设置模式 */
				g_current_func = g_prev_func;

				if (g_prev_func == FUNC_REAL_TIME_CLOCK) {
					LED_SetMode(LED_MODE_RUNNING, -1);  // -1表示从保存的位置继续
					/* 退出设置模式后重新累计60秒才进位 */
					tick = 0;   // 重置tick，重新开始累计
				}
			} else if (g_current_func == FUNC_REAL_TIME_CLOCK || 
						g_current_func == FUNC_ALARM_CLOCK) {
				/* 进入设置模式 */
				g_prev_func = g_current_func;
				g_current_func = FUNC_SETTING;
				g_selected_pos = 0;  // 默认选中第一个位置

				if (g_prev_func == FUNC_REAL_TIME_CLOCK) {
					LED_SetMode(LED_MODE_STATIC, -1);  // -1表示保持当前位置
					/* 进入设置模式时停止时间累计 */
					tick = 0;   // 重置tick
				}
			}
			break;

        case FUNC_SELECT_LEFT:
            /* 左选择：在设置模式下向左移动选中位置 */
            if (g_current_func == FUNC_SETTING)
                g_selected_pos = (g_selected_pos - 1 + 4) % 4;
            break;

        case FUNC_SELECT_RIGHT:
            /* 右选择：在设置模式下向右移动选中位置 */
            if (g_current_func == FUNC_SETTING)
                g_selected_pos = (g_selected_pos + 1) % 4;
            break;

        case FUNC_ADD:
            /* 增加：在设置模式下增加选中位置的时间值 */
            if (g_current_func == FUNC_SETTING) {
                Time_Type* target = (g_prev_func == FUNC_REAL_TIME_CLOCK) ? &g_real_time : &g_alarm_time;
                switch (g_selected_pos) {
                    case 0: {
                        /* 小时十位增加 */
                        int new_tens = (target->hour / 10 + 1) % 3;
                        int ones = target->hour % 10;
                        int new_hour = new_tens * 10 + ones;
                        if (new_tens == 2 && ones > 3) new_hour = 20;  // 限制最大23小时
                        target->hour = new_hour;
                    } break;
                    case 1: target->hour = (target->hour + 1) % 24; break;  // 小时个位增加
                    case 2: target->minute = (target->minute + 10) % 60; break;  // 分钟十位增加
                    case 3: target->minute = (target->minute + 1) % 60; break;   // 分钟个位增加
                }
            }
            break;

        case FUNC_REDUCE:
            /* 减少：在设置模式下减少选中位置的时间值 */
            if (g_current_func == FUNC_SETTING) {
                Time_Type* target = (g_prev_func == FUNC_REAL_TIME_CLOCK) ? &g_real_time : &g_alarm_time;
                switch (g_selected_pos) {
                    case 0: {
                        /* 小时十位减少 */
                        int ones = target->hour % 10;
                        int new_tens = (target->hour / 10 + 2) % 3;
                        if (new_tens == 2 && ones > 3) ones = 3;  // 限制最大23小时
                        target->hour = new_tens * 10 + ones;
                    } break;
                    case 1: {
                        /* 小时个位减少 */
                        int hour = target->hour;
                        if (hour == 0) hour = 9;
                        else hour = (hour - 1 + 24) % 24;
                        target->hour = hour;
                    } break;
                    case 2: target->minute = (target->minute - 10 + 60) % 60; break;  // 分钟十位减少
                    case 3: target->minute = (target->minute - 1 + 60) % 60; break;   // 分钟个位减少
                }
            }
            break;

        case FUNC_ALARM_STOP:   // 按键7
            /* 停止闹钟 */
            Music_Stop();       // 停止蜂鸣器
            alarm_stopped = 1;  // 设置闹钟停止标志
            break;

		case FUNC_SNOOZE:   // 按键9
			/* 贪睡功能：延迟3分钟后再次响铃 */
			Music_Snooze(); // 启动贪睡功能
			break;

        default: break;
    }

    /* 在设置模式下进行数据范围检查 */
    if (g_current_func == FUNC_SETTING) {
        if (g_real_time.hour   >= 24) g_real_time.hour   %= 24;
        if (g_alarm_time.hour  >= 24) g_alarm_time.hour  %= 24;
        if (g_real_time.minute >= 60) g_real_time.minute %= 60;
        if (g_alarm_time.minute>= 60) g_alarm_time.minute%= 60;
        if (g_real_time.second >= 60) g_real_time.second %= 60;
        if (g_alarm_time.second>= 60) g_alarm_time.second%= 60;
    }
}

/* -------------------- 闹钟检查 -------------------- */

/**
 * 检查闹钟触发
 * 功能: 比较当前时间与闹钟时间，如果匹配则触发闹钟
 * 参数: 无
 * 返回: 无
 */
void check_alarm_trigger(void)
{
    /* 检查当前时间是否与闹钟时间匹配 */
    if (g_real_time.hour   == g_alarm_time.hour &&
        g_real_time.minute == g_alarm_time.minute &&
        g_real_time.second == g_alarm_time.second)
    {
        /* 如果闹钟未触发且未被停止，则触发闹钟 */
        if (!alarm_triggered && !alarm_stopped) {
			Music_PlayBeep1Min();  // 播放1分钟蜂鸣
            alarm_triggered = 1;  // 设置闹钟触发标志
        }
    }
    else {
        /* 时间不匹配时重置闹钟状态 */
        alarm_triggered = 0;     // 清除闹钟触发标志
        alarm_stopped   = 0;     // 清除闹钟停止标志
    }
}
