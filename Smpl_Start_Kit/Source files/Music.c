/*
 * 文件名: Music.c
 * 功能: 蜂鸣器控制和闹钟音乐
 * 描述: 实现闹钟蜂鸣、贪睡功能、蜂鸣器状态管理
 * 硬件: GPB11引脚控制蜂鸣器
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include "DrvGPIO.h"
#include "Music.h"
#include "time.h"   // 访问g_real_time等全局变量

#define BUZZER_PIN   E_GPB11  // 蜂鸣器控制引脚

/* 闹钟相关静态变量 */
static volatile int alarm_active = 0;      // 闹钟激活标志
static volatile int buzzer_on = 0;         // 蜂鸣器开关状态
static volatile int buzzer_tick = 0;       // 蜂鸣器计数器
static volatile int alarm_elapsed = 0;     // 闹钟已持续时间(秒)

/* 蜂鸣器控制宏定义 */
#define BUZZER_ON()   DrvGPIO_ClrBit(E_GPB, 11)   // 开启蜂鸣器(低电平有效)
#define BUZZER_OFF()  DrvGPIO_SetBit(E_GPB, 11)   // 关闭蜂鸣器(高电平无效)

/* 贪睡功能相关变量 */
static volatile int snooze_active = 0;      // 贪睡激活标志
static volatile int snooze_elapsed = 0;     // 贪睡已持续时间(秒)
#define SNOOZE_DURATION 180                 // 180秒 = 3分钟

/* ---------------- 初始化函数 ---------------- */

/**
 * 蜂鸣器初始化
 * 功能: 初始化蜂鸣器控制引脚，并关闭蜂鸣器
 * 参数: 无
 * 返回: 无
 */
void Music_Init(void)
{
    DrvGPIO_Open(E_GPB, 11, E_IO_OUTPUT);  // 配置GPB11为输出模式
    BUZZER_OFF();  // 关闭蜂鸣器
}

/* ---------------- 闹钟播放1分钟 ---------------- */

/**
 * 播放1分钟闹钟蜂鸣
 * 功能: 启动闹钟蜂鸣，持续1分钟后自动停止
 * 参数: 无
 * 返回: 无
 */
void Music_PlayBeep1Min(void)
{
    alarm_active = 1;      // 激活闹钟
    buzzer_on = 0;         // 初始状态为关闭
    buzzer_tick = 0;       // 重置计数器
    alarm_elapsed = 0;     // 重置持续时间
    BUZZER_OFF();          // 确保蜂鸣器关闭
}

/* ---------------- 停止闹钟 ---------------- */

/**
 * 停止闹钟
 * 功能: 停止闹钟蜂鸣，重置所有相关状态
 * 参数: 无
 * 返回: 无
 */
void Music_Stop(void)
{
    alarm_active = 0;      // 停用闹钟
    buzzer_on = 0;         // 关闭蜂鸣器状态
    buzzer_tick = 0;       // 重置计数器
    alarm_elapsed = 0;     // 重置持续时间
    BUZZER_OFF();          // 关闭蜂鸣器
}

/* ---------------- 贪睡功能 ---------------- */

/**
 * 贪睡功能
 * 功能: 停止当前闹钟，启动3分钟贪睡倒计时
 * 参数: 无
 * 返回: 无
 */
void Music_Snooze(void)
{
    Music_Stop();           // 停止当前闹钟
    snooze_active = 1;      // 激活贪睡功能
    snooze_elapsed = 0;     // 重置贪睡计时
}

/* ---------------- Timer0中断更新(1ms中断) ---------------- */

/**
 * 蜂鸣器状态更新
 * 功能: 在Timer0中断中调用，更新蜂鸣器和贪睡状态
 * 参数: 无
 * 返回: 无
 */
void Music_UpdateByTimer0(void)
{
    /* 闹钟蜂鸣处理 */
    if (alarm_active) {
        buzzer_tick++;

        if (buzzer_tick >= 1000) {   // 每1秒切换一次蜂鸣器状态
            buzzer_tick = 0;
            buzzer_on = !buzzer_on;  // 切换蜂鸣器状态

            if (buzzer_on) BUZZER_ON();   // 开启蜂鸣器
            else           BUZZER_OFF();  // 关闭蜂鸣器

            alarm_elapsed++;  // 闹钟持续时间递增
            if (alarm_elapsed >= 60) {
                Music_Stop();   // 1分钟后自动停止闹钟
            }
        }
    }

    /* 贪睡倒计时处理 */
    if (snooze_active) {
        buzzer_tick++;

        if (buzzer_tick >= 1000) {   // 每1秒更新一次
            buzzer_tick = 0;
            snooze_elapsed++;  // 贪睡时间递增

            if (snooze_elapsed >= SNOOZE_DURATION) {
                snooze_active = 0;   // 停用贪睡功能
                Music_PlayBeep1Min(); // 重新启动1分钟闹钟
            }
        }
    }
}
