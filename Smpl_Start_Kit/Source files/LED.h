/*
 * 文件名: LED.h
 * 功能: LED跑马灯控制头文件
 * 描述: 定义LED模式枚举、函数声明
 * 硬件: GPC12-15引脚控制4个LED
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#ifndef LED_H
#define LED_H

#include "NUC1xx.h"
#include "Driver/DrvGPIO.h"

/* LED模式枚举定义 */
typedef enum {
    LED_MODE_OFF,       // 关闭模式
    LED_MODE_RUNNING,   // 跑马灯模式(循环点亮)
    LED_MODE_ALARM,     // 闹钟闪烁模式
	LED_MODE_STATIC     // 静态模式(固定位置点亮)
} LED_Mode;

/* 函数声明 */
void LED_Init(void);                    // 初始化LED(GPC12~15)
void LED_SetMode(LED_Mode mode,int param); // 设置LED工作模式
void LED_Update(void);                  // 更新LED状态(在定时器中断中调用)
void TMR1_IRQHandler(void);             // Timer1中断服务程序
void LED_Timer_Init(void);              // 初始化LED定时器

#endif
