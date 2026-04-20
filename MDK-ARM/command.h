#ifndef __COMMAND_H__
#define __COMMAND_H__

#include "main.h"
#include "String.h"

#define CMD_TABLE_SIZE (sizeof(cmd_table)/sizeof(cmd_table[0]))

typedef struct {
    const char* cmd_name;
    uint8_t cmd_code;
} CmdMap_t;

const CmdMap_t cmd_table[] = {
    {"MODE_LINE",   1},
    {"MODE_CIRCLE", 2},
    {"MODE_SQUARE", 3},
    {"MODE_CLEAN",  4},
};

uint8_t Cmd_StrToCode(char* rx_str);

#endif
