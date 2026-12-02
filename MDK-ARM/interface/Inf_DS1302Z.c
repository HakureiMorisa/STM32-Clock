#include "Inf_DS1302Z.h"

void Inf_Delay_us(uint32_t us)
{
    uint32_t count = us * 8;
    while(count--)
    {
        __NOP();
    }
}


/**
 * @brief 读取一个寄存器的值
 */
uint8_t Inf_DS1302Z_Read_Btye(uint8_t reg_addr)
{
    // 确认是一个读指令 => 最低位为1
    reg_addr |= 0x01;

    uint8_t data = 0;
    // 1.初始化引脚
    DS_RST_L;
    DS_CLK_L;

    // 2.拉高DS_RST引脚 => 准备发送指令
    DS_RST_H;
    Inf_Delay_us(5);

    // 3. 循环8次 低位优先 发送指令
    for(uint8_t i = 0; i < 8; i++)
    {
        if(reg_addr & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }
        DS_CLK_H;
        Inf_Delay_us(1);

        // 4. 重置时钟引脚 => 准备发送第二次数据
        DS_CLK_L;
    }

    // 5. 循环8次 低位优先 读取数据
    // 读取前要释放IO引脚
    DS_IO_H;
    for(uint8_t i = 0; i < 8; i++)
    {
        // 特殊点 => 发送完读指令之后 直接可以读取第一位数据
        
        data |= (DS_IO_READ << i);
        if(i < 7)
        {
            DS_CLK_H;
            DS_CLK_L;
        }
    }
    // 6.读取结束 释放RST引脚
    DS_RST_L;
    return data;
}

/**
 * @brief 读取一个寄存器的值
 */
void Inf_DS1032Z_Write_Byte(uint8_t reg_addr,uint8_t data)
{
    // 初始地址确认 => 确认是一个写指令 => 最低位为0
    reg_addr &= 0xFE;

    // 1.初始化
    DS_RST_L;
    DS_CLK_L;

    // 2.拉高RST引脚 准备发送数据
    DS_RST_H;
    Inf_Delay_us(5);

    // 3.循环8次 低位优先 发送地址
    for(int i = 0; i < 8; i++)
    {
        // 3.1.判断数据位
        if(reg_addr & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }

        // 3.2.拉高CLK 输出数据
        DS_CLK_H;
        Inf_Delay_us(1);
        DS_CLK_L;
    }

    // 4.准备写数据
    for (uint8_t i = 0; i < 8; i++)
    {
        if(data & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }
        DS_CLK_H;
        Inf_Delay_us(1);
        DS_CLK_L;
    }
    DS_RST_L;
}
