/*
 * 文件名: time.c
 * 功能: 时间管理和定时器控制
 * 描述: 实现实时时钟计数、定时器中断处理、时间更新等功能
 * 硬件: Timer0定时器(1ms精度)
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include "time.h"
#include "music.h"
#include "func_logic.h"
#include "Seven_Segment.h"
#include "Driver\DrvSYS.h"
#include "Driver\DrvGPIO.h"

/* 全局时间变量 */
Time_Type g_real_time = {6, 59, 0};  // 实时时钟: 小时=6, 分钟=59, 秒=0
Time_Type g_alarm_time = {7, 0, 0};   // 闹钟时间: 小时=7, 分钟=0, 秒=0

/* 定时器相关变量 */
volatile uint32_t tick = 0;    // 1ms计数器，用于精确计时
static unsigned char seg_pos = 0;  // 数码管扫描位置(0-3)

/*------------------------------------------------------
  初始化 Timer0 为 1ms 定时器
------------------------------------------------------*/

/**
 * 初始化1ms定时器
 * 功能: 配置Timer0为1ms中断定时器，用于精确的时间计数
 * 参数: 无
 * 返回: 无
 */
void Timer0_Init_1ms(void)
{
    /* 选择Timer0时钟源为系统时钟 */
    SYSCLK->CLKSEL1.TMR0_S = 0; 
    /* 使能Timer0时钟 */
    SYSCLK->APBCLK.TMR0_EN = 1; 

    /* 配置Timer0工作模式 */
    TIMER0->TCSR.MODE = 1;      // 设置为周期模式
    TIMER0->TCSR.PRESCALE = 11; // 预分频器: 12MHz/(11+1) = 1MHz
    TIMER0->TCMPR = 1000;       // 比较值: 1MHz/1000 = 1ms中断

    /* 使能Timer0中断 */
    TIMER0->TCSR.IE = 1;
    TIMER0->TISR.TIF = 1;       // 清除中断标志
    NVIC_EnableIRQ(TMR0_IRQn);  // 使能NVIC中断

    /* 启动Timer0 */
    TIMER0->TCSR.CRST = 1;      // 复位计数器
    TIMER0->TCSR.CEN = 1;       // 启动定时器
}

/*------------------------------------------------------
  Timer0 中断服务程序(1ms 中断)
------------------------------------------------------*/

/**
 * Timer0中断服务程序
 * 功能: 每1ms执行一次，用于时间计数和数码管扫描
 * 参数: 无
 * 返回: 无
 */
void TMR0_IRQHandler(void)
{
    /* 清除Timer0中断标志 */
    TIMER0->TISR.TIF = 1;  

    /* 实时时钟时间更新 - 在非设置模式下才更新时间 */
    if (!(g_current_func == FUNC_SETTING && g_prev_func == FUNC_REAL_TIME_CLOCK)) {
        tick++;  // 1ms计数器递增
        if (tick >= 1000) {
            tick = 0;  // 重置1ms计数器
            g_real_time.second++;  // 秒数递增
            if (g_real_time.second >= 60) {
                g_real_time.second = 0;  // 秒数归零
                g_real_time.minute++;    // 分钟递增
                if (g_real_time.minute >= 60) {
                    g_real_time.minute = 0;  // 分钟归零
                    g_real_time.hour = (g_real_time.hour + 1) % 24;  // 小时递增，24小时制
                }
            }
        }
    }

    /* 数码管动态扫描显示 */
    close_seven_segment();  // 关闭所有数码管
    show_seven_segment(seg_pos, seg_display[seg_pos]);  // 显示当前位置的数码管
    seg_pos = (seg_pos + 1) % 4;  // 切换到下一个数码管位置

    /* 更新蜂鸣器状态 */
    Music_UpdateByTimer0();
}

/*------------------------------------------------------
  辅助函数: 手动更新时间
------------------------------------------------------*/

/**
 * 手动更新实时时间
 * 功能: 手动递增实时时钟的秒数，并处理进位
 * 参数: 无
 * 返回: 无
 */
void update_real_time(void)
{
    g_real_time.second++;  // 秒数递增
    if (g_real_time.second >= 60) {
        g_real_time.second = 0;  // 秒数归零
        g_real_time.minute++;    // 分钟递增
        if (g_real_time.minute >= 60) {
            g_real_time.minute = 0;  // 分钟归零
            g_real_time.hour = (g_real_time.hour + 1) % 24;  // 小时递增，24小时制
        }
    }
}
