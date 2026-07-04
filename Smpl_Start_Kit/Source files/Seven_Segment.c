/*
 * 文件名: Seven_Segment.c
 * 功能: 4位数码管显示控制
 * 描述: 实现数码管数字显示、动态扫描、小数点控制等功能
 * 硬件: GPE0-7控制段选, GPC4-7控制位选
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include <stdio.h>
#include "NUC1xx.h"
#include "Driver\DrvGPIO.h"
#include "Driver\DrvSYS.h"
#include "Seven_Segment.h"

/* 数码管段码定义(共阴极) */
#define SEG_N0   0x82  // 数字0的段码
#define SEG_N1   0xEE  // 数字1的段码
#define SEG_N2   0x07  // 数字2的段码
#define SEG_N3   0x46  // 数字3的段码
#define SEG_N4   0x6A  // 数字4的段码
#define SEG_N5   0x52  // 数字5的段码
#define SEG_N6   0x12  // 数字6的段码
#define SEG_N7   0xE6  // 数字7的段码
#define SEG_N8   0x02  // 数字8的段码
#define SEG_N9   0x42  // 数字9的段码
#define SEG_DP   0xFD  // 小数点的段码(关闭小数点)
#define SEG_OFF  0xFF  // 关闭所有段

/* 数码管段码查找表 */
unsigned char SEG_BUF[11] = {
    SEG_N0, SEG_N1, SEG_N2, SEG_N3, SEG_N4,  // 数字0-4
    SEG_N5, SEG_N6, SEG_N7, SEG_N8, SEG_N9,  // 数字5-9
    SEG_OFF   // 空白显示
};

/* 数码管显示缓冲区 */
unsigned char seg_display[4] = {0, 0, 0, 0};  // 4位数码管的显示内容

/**
 * 显示单个数码管
 * 功能: 在指定位置显示指定数字
 * 参数: no - 数码管位置(0-3), number - 要显示的数字(0-9)或空白(10)
 * 返回: 无
 */
void show_seven_segment(unsigned char no, unsigned char number)
{		
    unsigned char temp, i;
    temp = SEG_BUF[number];  // 获取对应数字的段码

    /* 第2位(分钟十位)显示小数点 */
    if (no == 2) {
         temp = SEG_BUF[number] & SEG_DP;  // 与小数点段码相与，关闭小数点
    }
		
    /* 设置段选信号(GPE0-7) */
    for(i = 0; i < 8; i++) {
        if((temp & 0x01) == 0x01)		   
            DrvGPIO_SetBit(E_GPE, i);   // 高电平关闭段
        else
            DrvGPIO_ClrBit(E_GPE, i);    // 低电平点亮段
        temp >>= 1;  // 移位处理下一位
    }

    /* 关闭所有位选信号 */
    DrvGPIO_ClrBit(E_GPC, 4);  // 位选0
    DrvGPIO_ClrBit(E_GPC, 5);  // 位选1
    DrvGPIO_ClrBit(E_GPC, 6);  // 位选2
    DrvGPIO_ClrBit(E_GPC, 7);  // 位选3

    /* 开启指定位置的位选信号 */
    DrvGPIO_SetBit(E_GPC, 4 + no);
}

/**
 * 关闭所有数码管
 * 功能: 关闭所有数码管的位选信号
 * 参数: 无
 * 返回: 无
 */
void close_seven_segment(void)
{
    DrvGPIO_ClrBit(E_GPC, 4);  // 关闭位选0
    DrvGPIO_ClrBit(E_GPC, 5);  // 关闭位选1
    DrvGPIO_ClrBit(E_GPC, 6);  // 关闭位选2
    DrvGPIO_ClrBit(E_GPC, 7);  // 关闭位选3
}

/**
 * 数码管扫描显示
 * 功能: 动态扫描显示4位数码管
 * 参数: 无
 * 返回: 无
 * 注意: 此函数在定时器中断中调用，实现动态扫描效果
 */
void scan_seven_segment(void)
{
    static unsigned char pos = 0;  // 当前扫描位置

    /* 显示当前位置的数码管 */
    show_seven_segment(pos, seg_display[pos]);

    /* 移动到下一个位置 */
    pos = (pos + 1) % 4;
}
