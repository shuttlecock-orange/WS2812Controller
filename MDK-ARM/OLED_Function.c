#include "OLED_Function.h"
#include "OLED_Front.h"

/**
 * ************************************************************************
 * @brief 字符串显示函数
 * 
 * @param[in] x  	起始点横坐标（0~127）
 * @param[in] y  	起始点纵坐标（0~63）
 * @param[in] ch  	字符串（通过双引号引入）
 * @param[in] TextSize  字符大小（1:6*8 ；2:8*16）
 * 
 * ************************************************************************
 */
void OLED_ShowStr(signed short int x, signed short int y, unsigned char ch[], unsigned char TextSize)
{ 
	if (x >= 0 && x < SCREEN_COLUMN && y >= 0 && y < SCREEN_ROW) 
	{
		int32_t c = 0;
		unsigned char j = 0;
	
		switch(TextSize)
		{
			case 1:
			{
				while(ch[j] != '\0')
				{
					c = ch[j] - 32;
					if(c < 0)	//无效字符
						break;
					
					if(x >= 125 || (127-x < 6))//一行最大显示字符数：21字节显示,多出两列，不显示 || 剩余列小于6不能显示完整字符，换行显示
					{
						x = 0;
						y += 8;//换行显示
						if(63 - y < 8)	// 不足以显示一行时不显示
							break;
					}
					for(unsigned char m = 0; m < 6; m++)
					{
						for(unsigned char n = 0; n < 8; n++)
						{
							OLED_SetPixel(x+m, y+n, (F6x8[c][m] >> n) & 0x01);
						}
					}
					x += 6;
					j++;
				}
			}break;
			case 2:
			{
				while(ch[j] != '\0')
				{
					c = ch[j] - 32;
					if(c < 0)	//无效字符
						break;
					
					if(x >= 127 || (127-x < 8))//16字节显示 || 剩余列小于8不能显示完整字符，换行显示
					{
						x = 0;
						y += 16;//换行显示
						if(63 - y < 16)	// 不足以显示一行时不显示
							break;
					}
					for(unsigned char m = 0; m < 2; m++)
					{
						for(unsigned char n = 0; n < 8; n++)
						{
							for(unsigned char i = 0; i < 8; i++)
							{
								OLED_SetPixel(x+n, y+i+m*8, (F8X16[c][n+m*8] >> i) & 0x01);
							}
						}	
					}
					x += 8;
					j++;
				}
			}break;
		}
	}
	OLED_RefreshRAM();
}


/**
 * 整数转字符串（带占位数、补前导空格，处理正负号）
 * @param num  要转换的整数
 * @param buf  存储转换后的字符串（需提前分配足够空间，建议至少16字节）
 * @param width  要求的占位数
 */
static void Int_to_String(int num, unsigned char buf[], unsigned char width)
{
    unsigned char i = 0, j = 0;
    unsigned char temp[16] = {0};  // 临时存储数字字符（反向）
    int abs_num = num;             // 存储数字的绝对值，方便处理

    // 1. 处理负数：记录负号，取绝对值
    if (num < 0)
    {
        abs_num = -num;
        buf[j++] = '-';  // 先存入负号
        width--;         // 负号占用一个占位位
    }

    // 2. 处理0的特殊情况
    if (abs_num == 0)
    {
        temp[i++] = '0';
    }

    // 3. 逐位提取数字（反向存入temp）
    while (abs_num > 0 && i < 15)  // 防止数组越界
    {
        temp[i++] = (abs_num % 10) + '0';  // 取个位，转为ASCII码
        abs_num /= 10;                     // 去掉个位
    }

    // 4. 补前导空格（满足占位数要求，不足宽度时前面补空格）
    while (j + i < width)
    {
        buf[j++] = ' ';
    }

    // 5. 反向复制到最终缓冲区（恢复数字正序）
    while (i > 0)
    {
        i--;
        buf[j++] = temp[i];
    }

    // 6. 添加字符串结束符（兼容OLED_ShowStr的结束判断）
    buf[j] = '\0';
}

/**
 * OLED显示整数变量（核心函数，满足你的需求）
 * @param x  显示起始列坐标
 * @param y  显示起始行坐标
 * @param num  要显示的整数变量
 * @param width  显示占位数（不足补空格，负数的负号占用一个位数）
 * @param TextSize  显示字号（1=6x8，2=8x16，与OLED_ShowStr兼容）
 */
void OLED_ShowInt(signed short int x, signed short int y, int num, unsigned char width, unsigned char TextSize)
{
    // 安全校验：坐标合法、占位数合理、字号合法
    if (x < 0 || x >= SCREEN_COLUMN || y < 0 || y >= SCREEN_ROW || 
        width == 0 || width > 15 || (TextSize != 1 && TextSize != 2))
    {
        return;
    }

    unsigned char str_buf[16] = {0};  // 存储转换后的数字字符串（足够容纳最大整数+符号）
    
    // 1. 整数转字符串（带占位数处理）
    Int_to_String(num, str_buf, width);
    
    // 2. 复用已有OLED_ShowStr函数完成显示
    OLED_ShowStr(x, y, str_buf, TextSize);
}

///**
// * ************************************************************************
// * @brief 中文汉字显示函数
// * 
// * @param[in] x  	起始点横坐标（0~127）
// * @param[in] y  	起始点纵坐标（0~63）
// * @param[in] ch  	汉字字模库索引
// * 
// * @example OLED_ShowCN(0,0,"字");
// * ************************************************************************
// */
//void OLED_ShowChinese(signed short int x, signed short int y, unsigned char* ch)
//{
//	if (x >= 0 && x < SCREEN_COLUMN && y >= 0 && y < SCREEN_ROW) {
//		int32_t  len = 0,offset = sizeof(F16x16_CN[0].index);
//		
//		while(ch[len] != '\0')
//		{
//			if(x >= 127 || (127-x < 16))//8个汉字显示||剩余列小于16不能显示完整字符，换行显示
//			{
//				x = 0;
//				y += 16;
//				if(63 - y < 16)	// 不足以显示一行时不显示
//					break;
//			}
//					
//			//需要处理输入数据大于显示数据的问题
//			for(unsigned char i = 0; i < sizeof(F16x16_CN)/sizeof(GB2312_CN); i++)
//			{
//				if(((F16x16_CN[i].index[0] == ch[len]) && (F16x16_CN[i].index[1] == ch[len+1]))){
//						for(unsigned char m = 0; m < 2; m++)	//页
//						{
//							for(unsigned char n = 0; n < 16; n++) // 列
//							{
//								for(unsigned char j = 0; j < 8; j++)	// 行
//								{
//									OLED_SetPixel(x+n, y+j+m*8, (F16x16_CN[i].encoder[n+m*16] >> j) & 0x01);
//								}
//							}
//						}			
//						x += 16;
//						len += offset;
//						break;
//				}
//				else if(F16x16_CN[i].index[0] == ch[len] && ch[len] == 0x20){
//					for(unsigned char m = 0; m < 2; m++)
//					{
//						for(unsigned char n = 0; n < 16; n++)
//						{
//							for(unsigned char j = 0; j < 8; j++)
//							{
//								OLED_SetPixel(x+n, y+j+m*8, (F16x16_CN[i].encoder[n+m*16] >> j) & 0x01);
//							}								
//						}	
//					}			
//					x += 16; 
//					len++;
//					break;
//				}
//			}
//		}
//	}
//	OLED_RefreshRAM();
//}


/**
 * ************************************************************************
 * @brief BMP图片显示函数
 * 
 * @param[in] x0  	起始点横坐标（0~127）
 * @param[in] y0  	起始点纵坐标（0~63）
 * @param[in] L  	BMP图片宽度
 * @param[in] H  	BMP图片高度
 * @param[in] BMP  	图片取模地址
 * 
 * @example OLED_ShowBMP(0,0,52,48,(unsigned char *)astronaut_0);
 * ************************************************************************
 */
void OLED_ShowBMP(signed short int x0,signed short int y0,signed short int L,signed short int H,const unsigned char BMP[])
{
	if (x0 >= 0 && x0 < SCREEN_COLUMN && x0+L <= SCREEN_ROW &&\
		y0 >= 0 && y0 < SCREEN_COLUMN && y0+H <= SCREEN_ROW) {
		
		unsigned char *p = (unsigned char *)BMP;
		for(signed short int y = y0; y < y0+H; y+=8)
		{
			for(signed short int x = x0; x < x0+L; x++)
			{
				for(signed short int i = 0; i < 8; i++)
				{
					OLED_SetPixel(x, y+i, ((*p) >> i) & 0x01);
				}
				p++;
			}
		}
	}

	OLED_RefreshRAM();
}


