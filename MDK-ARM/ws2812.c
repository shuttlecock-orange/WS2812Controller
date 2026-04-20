#include "ws2812.h"
 
//显存数组，长度为 灯的数量*24+复位周期
uint16_t WS2812_RGB_Buff[LED_NUM*DATA_LEN+WS2812_RST_NUM] = {0}; 
 
/**
 * 函数：WS2812单灯设置函数
 * 参数：num:灯的位置，R、G、B分别为三个颜色通道的亮度，最大值为255
 * 作用：单独设置每一个WS2812的颜色
***/
void WS2812_Set(uint16_t num,uint8_t R,uint8_t G,uint8_t B)
{
  uint32_t indexx=(num*(3*8));
  for (uint8_t i = 0;i < 8;i++)
  {
	//填充数组
		WS2812_RGB_Buff[indexx + i			] = (G & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 8	] = (R & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 16	] = (B & (0x80 >> i)) ? WS_H : WS_L;
  }
}
 
//WS2812初始化函数
void WS2812_Init()
{
//	for(int i=0;i<LED_NUM;i++)
//	{
//		HAL_Delay(10);
//		WS2812_Set(i,255,255,255);
//	}
	HAL_Delay(1000);
	//设置关闭所有灯
  for(int i=0;i<LED_NUM;i++)
  {
		WS2812_Set(i,0,0,0);
  }
  //作用：调用DMA将显存中的内容实时搬运至定时器的比较寄存器
  HAL_TIM_PWM_Start_DMA(&htim2,TIM_CHANNEL_1,(uint32_t *)WS2812_RGB_Buff,sizeof(WS2812_RGB_Buff)/sizeof(uint16_t)); 
}

/**
 * 函数：WS2812行列设置
 * 参数：row:行
				 col:列
				 R:
				 G:
				 B:
 * 作用：
***/
void WS2812_Matrix_Display(uint8_t row, uint8_t col, uint8_t R, uint8_t G, uint8_t B)
{
  uint32_t indexx=(((row-1)*12+(col-1))*(3*8));
  for (uint8_t i = 0;i < 8;i++)
  {
	//填充数组
		WS2812_RGB_Buff[indexx + i		] = (G & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 8	] = (R & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 16	] = (B & (0x80 >> i)) ? WS_H : WS_L;
  }
}

/**
 * 函数：WS2812可变尺寸行列设置
 * 参数：row:行（相对于指定尺寸屏幕，1-based）
				 col:列（相对于指定尺寸屏幕，1-based）
				 R:红色通道
				 G:绿色通道
				 B:蓝色通道
				 size:屏幕尺寸（7、9或11）
 * 作用：支持7x7、9x9、11x11三种尺寸的屏幕显示，自动居中
***/
void WS2812_Matrix_Display_Size(uint8_t row, uint8_t col, uint8_t R, uint8_t G, uint8_t B, uint8_t size)
{
  uint8_t offset = (12 - size) / 2;
  uint8_t physical_row = row + offset;
  uint8_t physical_col = col + offset;
  
  uint32_t indexx = (((physical_row - 1) * 12 + (physical_col - 1)) * (3 * 8));
  
  for (uint8_t i = 0; i < 8; i++)
  {
		WS2812_RGB_Buff[indexx + i		] = (G & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 8	] = (R & (0x80 >> i)) ? WS_H : WS_L;
		WS2812_RGB_Buff[indexx + i + 16	] = (B & (0x80 >> i)) ? WS_H : WS_L;
  }
}

