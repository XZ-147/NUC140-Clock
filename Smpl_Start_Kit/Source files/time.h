/*
 * 文件名: time.h
 * 功能: 时间管理头文件
 * 描述: 定义时间结构体、全局变量声明、函数声明
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#ifndef TIME_H
#define TIME_H

#include "NUC1xx.h"

/* 时间结构体定义 */
typedef struct {
    unsigned char hour;   // 小时(0-23)
    unsigned char minute; // 分钟(0-59)
    unsigned char second; // 秒(0-59)
} Time_Type;

/* 全局变量声明 */
extern Time_Type g_real_time;   // 实时时钟
extern Time_Type g_alarm_time;  // 闹钟时间
extern volatile uint32_t tick;  // 1ms计数器

/* 函数声明 */
void Timer0_Init_1ms(void);    // 初始化1ms定时器
void TMR0_IRQHandler(void);    // Timer0中断服务程序
void update_real_time(void);   // 手动更新实时时间

#endif

