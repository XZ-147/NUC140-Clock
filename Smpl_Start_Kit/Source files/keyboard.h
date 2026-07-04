#ifndef KEYBOARD_H
#define KEYBOARD_H
#include "NUC1xx.h"
#include "func_logic.h" 

#define ROW0 E_GPA3  
#define ROW1 E_GPA4  
#define ROW2 E_GPA5  
#define COL0 E_GPA2  
#define COL1 E_GPA1  
#define COL2 E_GPA0  


extern void DrvSYS_Delay10ms(uint32_t count);

extern void Key_Init(void);

extern char scan_keyboard(void);

Func_Type map_key_to_func(char key);

#endif  // KEYBOARD_H

