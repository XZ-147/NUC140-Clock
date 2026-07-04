/*---------------------------------------------------------------------------------------------------------*/
/*                                                                                                         */
/* Copyright (c) Nuvoton Technology Corp. All rights reserved.                                             */
/*                                                                                                         */
/*---------------------------------------------------------------------------------------------------------*/

/*
 * 文件名: Smpl_Start_Kit.c
 * 功能: 数字时钟主程序
 * 描述: 实现实时时钟显示、闹钟设置、时间调整等功能
 * 硬件: NUC140开发板 + 数码管显示 + LED跑马灯 + 蜂鸣器 + 按键
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include <stdio.h>
#include "NUC1xx.h"
#include "Driver\DrvSYS.h"
#include "Driver\DrvGPIO.h"
#include "LCD_Driver.h"
#include "Seven_Segment.h"
#include "KeyBoard.h"
#include "func_logic.h"
#include "time.h"
#include "LED.h"
#include "Music.h"

/*----------------------------------------------------------------------------
  中断服务程序
  ----------------------------------------------------------------------------*/

/**
 * 主函数
 * 功能: 系统初始化和主循环
 * 参数: 无
 * 返回: 无
 */
int main(void)
{
	 int i=0;
	 //char key;
	 
	/* 解锁受保护的寄存器 */	
	UNLOCKREG();
   	/* 启用12MHz晶振振荡器 */
	DrvSYS_SetOscCtrl(E_SYS_XTL12M, 1);
 
     /* 等待12M晶振稳定 */
    SysTimerDelay(5000);
 
	/* HCLK时钟源选择: 0=外部12MHz; 4=内部22MHz RC振荡器 */
	DrvSYS_SelectHCLKSource(0);		
    /* 锁定受保护的寄存器 */
	LOCKREG();				

	/* HCLK时钟分频器设置: HCLK时钟频率 = HCLK时钟源 / (HCLK_N + 1) */
	DrvSYS_SetClockDivider(E_SYS_HCLK_DIV, 0);

	/* GPIO初始化 - 数码管控制引脚 */
    for(i=0; i<8; i++) {
        DrvGPIO_Open(E_GPE, i, E_IO_OUTPUT);  // GPE0-7用于数码管段选
    }
    for(i=4; i<8; i++) {
        DrvGPIO_Open(E_GPC, i, E_IO_OUTPUT);  // GPC4-7用于数码管位选
    }

    /* LCD显示屏初始化 */
    Initial_pannel();  
    clr_all_pannal();
    print_lcd(0, "1.Real Time ");	  // 显示功能说明
    print_lcd(1, "3.Alarm Time  ");
    print_lcd(2, "2&8.Add & Reduce ");	  
    print_lcd(3, "4&6.Select ");	  

    /* 按键初始化 */
    Key_Init();
		
	/* 蜂鸣器初始化 */
	Music_Init();

	/* LED跑马灯初始化 */
	LED_Init();
    LED_SetMode(LED_MODE_RUNNING,0);  // 设置为跑马灯模式
	LED_Timer_Init();  // 启动LED定时器
		
    /* 设置初始功能为实时时钟 */
    g_current_func = FUNC_REAL_TIME_CLOCK;
	/* 启动1ms定时器用于时间计数 */
	Timer0_Init_1ms();
    
    /* 主循环 */
    while(1)
    {
        /* 扫描按键 */
        char key = scan_keyboard(); 
        if (key != '\0') {
            /* 将按键映射为功能 */
            Func_Type func = map_key_to_func(key); 
            /* 处理功能按键 */
            handle_func_key(func);
        }

        /* 更新数码管显示 */
        update_seven_segment();
        /* 检查闹钟触发 */
        check_alarm_trigger();    
			           
    }	  		

}
