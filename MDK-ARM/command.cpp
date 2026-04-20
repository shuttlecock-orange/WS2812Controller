#include "command.h"

uint8_t Cmd_StrToCode(char* rx_str)
{
    for(uint16_t i = 0; i < CMD_TABLE_SIZE; i++)
    {
        if(strcmp(rx_str, cmd_table[i].cmd_name) == 0)
        {
            return cmd_table[i].cmd_code;
        }
    }
    return 0; // 匹配失败返回0
}

