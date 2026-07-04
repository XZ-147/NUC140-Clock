/*
 * 文件名: func_logic.h
 * 功能: 功能逻辑控制头文件
 * 描述: 定义功能类型枚举、全局变量声明、函数声明
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#ifndef FUNC_LOGIC_H
#define FUNC_LOGIC_H

#include "NUC1xx.h"
#include "time.h"  

/* 功能类型枚举定义 */
typedef enum {
    FUNC_NONE,              // 无功能
    FUNC_REAL_TIME_CLOCK,   // 实时时钟模式
    FUNC_ALARM_CLOCK,       // 闹钟时钟模式
    FUNC_SELECT_LEFT,       // 左选择(设置模式下向左移动)
    FUNC_SELECT_RIGHT,      // 右选择(设置模式下向右移动)
    FUNC_ADD,               // 增加(设置模式下增加数值)
    FUNC_REDUCE,            // 减少(设置模式下减少数值)
	FUNC_ALARM_STOP,        // 停止闹钟
	FUNC_SNOOZE,            // 贪睡功能
    FUNC_SETTING            // 设置模式
} Func_Type;

/* 全局变量声明 */
extern Func_Type g_current_func;     // 当前功能模式
extern unsigned char g_selected_pos; // 设置模式下选中的位置(0-3)
extern unsigned char g_blink_flag;   // 闪烁标志位
extern Func_Type g_prev_func;        // 前一个功能模式

/* 函数声明 */
void handle_func_key(Func_Type key);  // 处理功能按键
void show_real_time(void);            // 显示实时时间
void show_alarm_time(void);           // 显示闹钟时间
void show_setting_mode(void);         // 显示设置模式
void check_alarm_trigger(void);       // 检查闹钟触发

#endif

