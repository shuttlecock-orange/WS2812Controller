#ifndef __WS2812_H__
#define __WS2812_H__

#include "main.h"
#include "tim.h"
 
#define WS_H           	57   // 1 码相对计数值
#define WS_L           	28   // 0 码相对计数值
#define LED_NUM        	144   // WS2812灯个数
#define LED_COLUMN		12		//WS2812列数
#define LED_ROW			12		//WS2812行数
#define DATA_LEN       	24   // WS2812数据长度，单个需要24个字节
#define WS2812_RST_NUM 	250   // 官方复位时间为50us（40个周期），保险起见使用50个周期
 
extern uint16_t WS2812_RGB_Buff[LED_NUM*DATA_LEN+WS2812_RST_NUM];

void WS2812_Init(void);
void WS2812_Set(uint16_t num,uint8_t R,uint8_t G,uint8_t B);

void WS2812_Matrix_Display(uint8_t row, uint8_t col, uint8_t R, uint8_t G, uint8_t B);
void WS2812_Matrix_Display_Size(uint8_t row, uint8_t col, uint8_t R, uint8_t G, uint8_t B, uint8_t size);

#endif
