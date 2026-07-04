/*
 * 文件名: Music.h
 * 功能: 蜂鸣器控制头文件
 * 描述: 定义蜂鸣器控制函数声明
 * 硬件: GPB11引脚控制蜂鸣器
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#ifndef __MUSIC_H__
#define __MUSIC_H__

#include "NUC1xx.h"

/* 函数声明 */
void Music_Init(void);              // 初始化蜂鸣器GPIO
void Music_PlayBeep1Min(void);      // 播放闹钟蜂鸣(持续1分钟)
void Music_Stop(void);              // 停止蜂鸣器(立即停止)
void Music_Snooze(void);            // 贪睡功能(延迟3分钟后再次响铃)
void Music_UpdateByTimer0(void);    // 在Timer0中断中更新蜂鸣器状态

#endif /* __MUSIC_H__ */
