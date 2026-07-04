/*
 * 文件名: LED.c
 * 功能: LED跑马灯控制
 * 描述: 实现LED跑马灯、静态显示、闹钟闪烁等功能
 * 硬件: GPC12-15引脚控制4个LED
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include "LED.h"
#include "NUC1xx.h"
#include "Driver/DrvSYS.h"

/* LED控制相关静态变量 */
static LED_Mode g_led_mode = LED_MODE_RUNNING;  // 当前LED模式
static int led_index = 0;                        // 跑马灯当前位置索引(0-3)
static int static_led = 12;                      // 静态模式下的LED引脚号
static int saved_led_index = 0;                  // 保存进入设置模式前的LED位置

/**
 * LED初始化
 * 功能: 初始化GPC12-15引脚为输出模式，并关闭所有LED
 * 参数: 无
 * 返回: 无
 */
void LED_Init(void) {
    int i;
    /* 初始化GPC12-15引脚为输出模式 */
    for (i = 12; i <= 15; i++) {
        DrvGPIO_Open(E_GPC, i, E_IO_OUTPUT);
        DrvGPIO_SetBit(E_GPC, i);  /* 关闭LED(高电平关闭) */
    }
}

/**
 * 设置LED模式
 * 功能: 根据模式参数设置LED的工作模式
 * 参数: mode - LED模式, param - 模式参数
 *       LED_MODE_STATIC: param=0-3指定LED位置, param=-1保持当前位置
 *       LED_MODE_RUNNING: param=0从位置0开始, param=-1从保存位置继续
 * 返回: 无
 */
void LED_SetMode(LED_Mode mode, int param) {
    g_led_mode = mode;
    if (mode == LED_MODE_STATIC) {
        // 如果param为-1，则保持当前位置；否则使用指定位置
        if (param == -1) {
            saved_led_index = led_index;  // 保存当前跑马灯位置
            static_led = 12 + led_index;  // 保持当前跑马灯位置
        } else {
            static_led = 12 + (param % 4);  // param = 0~3 -> GPC12~15
        }
    }
    if (mode == LED_MODE_RUNNING) {
        // 如果param为-1，则从保存的位置继续；否则从0开始
        if (param == -1) {
            led_index = saved_led_index;  // 从保存的位置继续
        } else {
            led_index = 0;  // 从0开始
        }
    }
}

/**
 * LED状态更新
 * 功能: 根据当前模式更新LED显示状态
 * 参数: 无
 * 返回: 无
 */
void LED_Update(void) {
    int i;

    switch (g_led_mode) {
        case LED_MODE_OFF:
            /* 关闭模式：所有LED关闭 */
            for (i = 12; i <= 15; i++) {
                DrvGPIO_SetBit(E_GPC, i);  /* 关闭LED(高电平关闭) */
            }
            break;

        case LED_MODE_RUNNING:  /* 跑马灯模式 */
            /* 关闭所有LED */
            for (i = 12; i <= 15; i++) {
                DrvGPIO_SetBit(E_GPC, i);
            }
            /* 点亮当前LED */
            DrvGPIO_ClrBit(E_GPC, 12 + led_index);

            /* 移动到下一个位置 */
            led_index = (led_index + 1) % 4;
            break;

        case LED_MODE_ALARM:  /* 闹钟闪烁模式 */
        {
            static int alarm_toggle = 0;  /* 闪烁切换标志 */
            alarm_toggle ^= 1;            /* 切换状态 */

            /* 所有LED同时闪烁 */
            for (i = 12; i <= 15; i++) {
                if (alarm_toggle) {
                    DrvGPIO_ClrBit(E_GPC, i);  /* 点亮LED(低电平点亮) */
                } else {
                    DrvGPIO_SetBit(E_GPC, i);  /* 关闭LED(高电平关闭) */
                }
            }
        }
        break;
				
		case LED_MODE_STATIC:
            /* 静态模式：点亮指定位置的LED */
            for (i = 12; i <= 15; i++) DrvGPIO_SetBit(E_GPC, i);  // 关闭所有LED
			DrvGPIO_ClrBit(E_GPC, static_led); // 点亮指定位置的LED
            break;
    }
}

/**
 * Timer1中断服务程序
 * 功能: 每1秒执行一次，用于LED状态更新
 * 参数: 无
 * 返回: 无
 */
void TMR1_IRQHandler(void) {
    TIMER1->TISR.TIF = 1;   // 清除Timer1中断标志
    LED_Update();           // 更新LED状态
}

/**
 * LED定时器初始化
 * 功能: 配置Timer1为1秒定时器，用于LED状态更新
 * 参数: 无
 * 返回: 无
 */
void LED_Timer_Init(void) {
    /* Step 1: 使能Timer1时钟 */
    SYSCLK->APBCLK.TMR1_EN = 1;

    /* Step 2: 选择时钟源(12MHz) */
    SYSCLK->CLKSEL1.TMR1_S = 0;

    /* Step 3: 配置定时器(1秒中断) */
    TIMER1->TCSR.MODE = 1;        // 周期模式
    TIMER1->TCSR.PRESCALE = 11;   // 预分频器(12MHz / (11+1) = 1MHz)
    TIMER1->TCMPR = 1000000;      // 1秒(1MHz * 1s)

    /* Step 4: 使能中断 */
    TIMER1->TCSR.IE = 1;
    TIMER1->TISR.TIF = 1;         // 清除中断标志
    NVIC_EnableIRQ(TMR1_IRQn);    // 使能NVIC中断

    /* Step 5: 启动Timer1 */
    TIMER1->TCSR.CRST = 1;        // 复位计数器
    TIMER1->TCSR.CEN = 1;         // 启动定时器
}
