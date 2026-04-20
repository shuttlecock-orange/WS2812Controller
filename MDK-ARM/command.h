#ifndef __COMMAND_H__
#define __COMMAND_H__

#include "main.h"
#include "String.h"
#include "ws2812.h"

#define CMD_TABLE_SIZE (sizeof(cmd_table)/sizeof(cmd_table[0]))

#define MAX_LED_COUNT (11*11)

typedef struct {
    const char* cmd_name;
    uint8_t cmd_code;
} CmdMap_t;

static CmdMap_t cmd_table[] = {
    {"MODE_RANDOM"	,   1},
    {"MODE_LINE"	, 	2},
    {"MODE_INWARD"	, 	3},
    {"MODE_OUTWARD"	,  	4},
	
	{"SET_SIZE_7"	,	5},
	{"SET_SIZE_9"	,	6},
	{"SET_SIZE_11"	,	7},
	
	{"START"		,	8},
};

typedef struct {
    uint8_t size;
    uint8_t mode;
    uint8_t color_R;
    uint8_t color_G;
    uint8_t color_B;
} WS2812_Display_State_t;

extern WS2812_Display_State_t display_state;
extern uint8_t is_started;
extern uint8_t is_initialized;
extern uint16_t current_led_index;

void Mode_Init(void);
void Mode_Random(void);
void Mode_Line(void);
void Mode_Inward(void);
void Mode_Outward(void);

void Set_Size_7(void);
void Set_Size_9(void);
void Set_Size_11(void);

void Start_Display(void);

uint8_t Cmd_StrToCode(char* rx_str);
void WS2812_Display_Mode(uint8_t index);
void Light_Next_LED(void);
void WS2812_Display_Next(void);

void WS2812_Preview_Mode(void);


#endif
