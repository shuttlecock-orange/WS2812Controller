#include "command.h"
#include <stdlib.h>
#include <string.h>

WS2812_Display_State_t display_state = {7, 1, 255, 255, 255};
uint8_t is_started = 0;

uint16_t current_led_index = 0;
static uint8_t led_order[MAX_LED_COUNT];
uint8_t is_initialized = 0;

static void Generate_Random_Order(uint8_t size)
{
    uint8_t count = size * size;
    for(uint8_t i = 0; i < count; i++)
    {
        led_order[i] = i;
    }
    
    for(uint8_t i = count - 1; i > 0; i--)
    {
        uint8_t j = rand() % (i + 1);
        uint8_t temp = led_order[i];
        led_order[i] = led_order[j];
        led_order[j] = temp;
    }
}

static void Generate_Line_Order(uint8_t size)
{
    uint8_t count = size * size;
    for(uint8_t i = 0; i < count; i++)
    {
        led_order[i] = i;
    }
}

static void Generate_Inward_Order(uint8_t size)
{
    uint8_t count = size * size;
    uint8_t index = 0;
    int8_t left = 0, right = size - 1, top = 0, bottom = size - 1;
    
    while(left <= right && top <= bottom)
    {
        for(int8_t row = bottom; row >= top; row--)
        {
            if(index < count)
            {
                led_order[index++] = (uint8_t)(row * size + left);
            }
        }
        left++;
        
        for(int8_t col = left; col <= right; col++)
        {
            if(index < count)
            {
                led_order[index++] = (uint8_t)(top * size + col);
            }
        }
        top++;
        
        for(int8_t row = top; row <= bottom; row++)
        {
            if(index < count)
            {
                led_order[index++] = (uint8_t)(row * size + right);
            }
        }
        right--;
        
        for(int8_t col = right; col >= left; col--)
        {
            if(index < count)
            {
                led_order[index++] = (uint8_t)(bottom * size + col);
            }
        }
        bottom--;
    }
}

static void Generate_Outward_Order(uint8_t size)
{
    uint8_t count = size * size;
    
    Generate_Inward_Order(size);
    
    for(uint8_t i = 0; i < count / 2; i++)
    {
        uint8_t temp = led_order[i];
        led_order[i] = led_order[count - 1 - i];
        led_order[count - 1 - i] = temp;
    }
}

void Light_Next_LED(void)
{
    uint8_t size = display_state.size;
    
    if(current_led_index >= (uint16_t)(size * size))
    {
		current_led_index = 0;
        is_started = 0;
		Mode_Init();
    }
    
    uint8_t led_num = led_order[current_led_index];
    uint8_t row = (led_num / size) + 1;
    uint8_t col = (led_num % size) + 1;
    
    WS2812_Matrix_Display_Size(row, col, display_state.color_R, display_state.color_G, display_state.color_B, size);
    
    current_led_index++;
}

void Mode_Init(void)
{
    uint8_t size = display_state.size;
    uint8_t mode = display_state.mode;
    
    for(int i = 0; i < LED_NUM; i++)
    {
        WS2812_Set(i, 0, 0, 0);
    }
    
    current_led_index = 0;
    
    switch(mode)
    {
        case 1:
            Generate_Random_Order(size);
            break;
        case 2:
            Generate_Line_Order(size);
            break;
        case 3:
            Generate_Inward_Order(size);
            break;
        case 4:
            Generate_Outward_Order(size);
            break;
        default:
            break;
    }
    
    is_initialized = 1;
}

void Mode_Random(void)
{
    display_state.mode = 1;
    Mode_Init();
    Light_Next_LED();
}

void Mode_Line(void)
{
    display_state.mode = 2;
    Mode_Init();
    Light_Next_LED();
}

void Mode_Inward(void)
{
    display_state.mode = 3;
    Mode_Init();
    Light_Next_LED();
}

void Mode_Outward(void)
{
    display_state.mode = 4;
    Mode_Init();
    Light_Next_LED();
}

void Set_Size_7(void)
{
    display_state.size = 7;
    if(is_initialized)
    {
        Mode_Init();
    }
}

void Set_Size_9(void)
{
    display_state.size = 9;
    if(is_initialized)
    {
        Mode_Init();
    }
}

void Set_Size_11(void)
{
    display_state.size = 11;
    if(is_initialized)
    {
        Mode_Init();
    }
}

void Start_Display(void)
{
	for(int i=0;i<LED_NUM;i++)
	{
		WS2812_Set(i,0,0,0);
	}
    is_started = 1;
    Mode_Init();
}

void WS2812_Display_Mode(uint8_t index)
{
	switch (index)
	{
		case 0:Mode_Random();	break;
		case 1:Mode_Line();		break;
		case 2:Mode_Inward();	break;
		case 3:Mode_Outward();	break;
		
		case 4:Set_Size_7();	break;
		case 5:Set_Size_9();	break;
		case 6:Set_Size_11();	break;
		
		case 7:Start_Display();	break;
		
		default: break;
	}
}

void WS2812_Display_Next(void)
{
    if(!is_started)
    {
        return;
    }
	for(int i=0;i<LED_NUM;i++)
	{
		WS2812_Set(i,0,0,0);
	}
    Light_Next_LED();
}

uint8_t Cmd_StrToCode(char* rx_str)
{
    for(uint16_t i = 0; i < CMD_TABLE_SIZE; i++)
    {
        if(strcmp(rx_str, cmd_table[i].cmd_name) == 0)
        {
            return cmd_table[i].cmd_code;
        }
    }
    return 0;
}

uint8_t is_preview = 0;

void WS2812_Preview_Mode(void)
{
	if (!is_initialized)
	{
		Mode_Init();
	}
}

