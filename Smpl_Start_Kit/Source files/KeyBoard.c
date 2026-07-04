/*
 * 文件名: KeyBoard.c
 * 功能: 3x3矩阵键盘扫描和按键处理
 * 描述: 实现按键扫描、防抖处理、按键映射等功能
 * 硬件: GPA0-5引脚组成3x3矩阵键盘
 * 作者: Nuvoton Technology Corp.
 * 日期: 2024
 */

#include "NUC1xx.h"
#include "Driver\DrvGPIO.h"
#include "Driver\DrvSYS.h"
#include "Seven_Segment.h"
#include "time.h"
#include "func_logic.h"

/* 键盘行列引脚定义 */
#define ROW0 E_GPA3  // 第0行引脚
#define ROW1 E_GPA4  // 第1行引脚
#define ROW2 E_GPA5  // 第2行引脚
#define COL0 E_GPA2  // 第0列引脚
#define COL1 E_GPA1  // 第1列引脚
#define COL2 E_GPA0  // 第2列引脚

#define DEBOUNCE_COUNT 5   /* 防抖计数: 5*10ms = 50ms */
#define NO_KEY '\0'        // 无按键定义

/* 延时函数(用于防抖，约10ms) */
void DrvSYS_Delay10ms(uint32_t count) {
    uint32_t i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 50000; j++) {
            __NOP(); // 空操作延时
        }
    }
}

/* 行稳定延时函数(用于GPIO状态稳定) */
static void RowSettleDelay(void) {
    volatile int k;
    for (k = 0; k < 300; k++) {
        __NOP();
    }
}

/**
 * 键盘初始化
 * 功能: 初始化键盘GPIO引脚为准双向模式
 * 参数: 无
 * 返回: 无
 */
void Key_Init(void) {
    /* 配置所有键盘引脚为准双向模式(输入输出可切换) */
    DrvGPIO_Open(E_GPA, 0, E_IO_QUASI);
    DrvGPIO_Open(E_GPA, 1, E_IO_QUASI);
    DrvGPIO_Open(E_GPA, 2, E_IO_QUASI);
    DrvGPIO_Open(E_GPA, 3, E_IO_QUASI);
    DrvGPIO_Open(E_GPA, 4, E_IO_QUASI);
    DrvGPIO_Open(E_GPA, 5, E_IO_QUASI);

    /* 设置行引脚为高电平(默认状态)，列引脚为低电平 */
    DrvGPIO_SetBit(E_GPA, 3);  // ROW0
    DrvGPIO_SetBit(E_GPA, 4);  // ROW1
    DrvGPIO_SetBit(E_GPA, 5);  // ROW2
}

/* 全局按键变量 */
char g_pressed_key = NO_KEY;  // 当前按下的按键

/* 防抖相关静态变量 */
static char last_key = NO_KEY;      // 上次扫描到的按键
static int debounce_counter = 0;    // 防抖计数器

/* 扫描单行 + 检测列 */
static char scan_row(int row_pin, char key1, char key2, char key3)
{
    int count = 0;
    char result = NO_KEY;

    /* 重置所有行引脚 */
    DrvGPIO_SetBit(E_GPA, 3);
    DrvGPIO_SetBit(E_GPA, 4);
    DrvGPIO_SetBit(E_GPA, 5);
    DrvGPIO_ClrBit(E_GPA, row_pin); // 设置当前行为低电平
    RowSettleDelay();  // 等待GPIO状态稳定

    /* 检测列引脚状态 */
    if (DrvGPIO_GetBit(E_GPA, 2) == 0) { result = key1; count++; }  // COL0
    if (DrvGPIO_GetBit(E_GPA, 1) == 0) { result = key2; count++; }  // COL1
    if (DrvGPIO_GetBit(E_GPA, 0) == 0) { result = key3; count++; }  // COL2

    /* 恢复行引脚状态 */
    DrvGPIO_SetBit(E_GPA, row_pin);

    /* 如果同时检测到多个按键，返回无按键 */
    if (count > 1) return NO_KEY;
    return result;
}

/**
 * 原始扫描函数
 * 功能: 使用准双向模式进行原始按键扫描
 * 参数: 无
 * 返回: 扫描到的按键字符，无按键返回NO_KEY
 */
static char raw_scan(void)
{
    char key;

    /* 扫描第0行: 按键1,2,3 */
    key = scan_row(3, '1', '2', '3');
    if (key != NO_KEY) return key;

    /* 扫描第1行: 按键4,5,6 */
    key = scan_row(4, '4', '5', '6');
    if (key != NO_KEY) return key;

    /* 扫描第2行: 按键7,8,9 */
    key = scan_row(5, '7', '8', '9');
    if (key != NO_KEY) return key;

    return NO_KEY;
}

/**
 * 键盘扫描函数(带防抖)
 * 功能: 扫描键盘并实现防抖处理
 * 参数: 无
 * 返回: 确认按下的按键字符，无按键返回NO_KEY
 */
char scan_keyboard(void)
{
    char key = raw_scan();  // 获取原始扫描结果

    /* 防抖处理 */
    if (key != last_key) {
        /* 按键状态改变，重置防抖计数器 */
        debounce_counter = DEBOUNCE_COUNT;
        last_key = key;
    } else {
        /* 按键状态未改变 */
        if (debounce_counter > 0) {
            debounce_counter--;
            if (debounce_counter == 0 && key != NO_KEY) {
                /* 防抖完成，确认按键按下 */
                g_pressed_key = key;
                return key;
            }
        }
    }

    return NO_KEY;
}

/**
 * 按键映射函数
 * 功能: 将按键字符映射为功能类型
 * 参数: key - 按键字符('1'-'9')
 * 返回: 对应的功能类型
 */
Func_Type map_key_to_func(char key) {
    switch (key) {
        case '1': return FUNC_REAL_TIME_CLOCK;  // 按键1: 实时时钟
        case '2': return FUNC_ADD;               // 按键2: 增加
        case '3': return FUNC_ALARM_CLOCK;      // 按键3: 闹钟时钟
        case '4': return FUNC_SELECT_LEFT;      // 按键4: 左选择
        case '5': return FUNC_SETTING;          // 按键5: 设置模式
        case '6': return FUNC_SELECT_RIGHT;     // 按键6: 右选择
		case '7': return FUNC_ALARM_STOP;       // 按键7: 停止闹钟
        case '8': return FUNC_REDUCE;           // 按键8: 减少
		case '9': return FUNC_SNOOZE;           // 按键9: 贪睡功能
        default: return FUNC_NONE;              // 其他: 无功能
    }
}
