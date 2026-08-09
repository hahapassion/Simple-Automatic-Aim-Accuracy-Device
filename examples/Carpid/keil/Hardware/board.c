/*
 * 立创开发板软硬件资料与相关扩展板软硬件资料官网全部开源
 * 开发板官网：www.lckfb.com
 * 技术支持常驻论坛，任何技术问题欢迎随时交流学习
 * 立创论坛：https://oshwhub.com/forum
 * 关注bilibili账号：【立创开发板】，掌握我们的最新动态！
 * 不靠卖板赚钱，以培养中国工程师为己任
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-23     LCKFB     first version
 */
#include "board.h"
#include "stdio.h"

volatile unsigned int delay_times = 0;


void board_init(void)
{
	
	// SYSCFG初始化
	SYSCFG_DL_init();
	
	//开启测速引脚的GPIOA端口中断
	NVIC_EnableIRQ(GPIOA_INT_IRQn);
	//开启测速引脚的GPIOB端口中断
	NVIC_EnableIRQ(GPIOB_INT_IRQn);
	
    //清除定时器中断标志
    NVIC_ClearPendingIRQ(TIMER_Motor_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(TIMER_Motor_INST_INT_IRQN);
	
	//清除定时器中断标志
    NVIC_ClearPendingIRQ(TIMER_tack_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(TIMER_tack_INST_INT_IRQN);
	
	//清除串口中断标志
    NVIC_ClearPendingIRQ(UART_3_INST_INT_IRQN);
    //使能串口中断
    NVIC_EnableIRQ(UART_3_INST_INT_IRQN);
	
}

//搭配滴答定时器实现的精确us延时
void delay_us(unsigned long __us) 
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 38;

    // 计算需要的时钟数 = 延迟微秒数 * 每微秒的时钟数
    ticks = __us * (32000000 / 1000000);

    // 获取当前的SysTick值
    told = SysTick->VAL;

    while (1)
    {
        // 重复刷新获取当前的SysTick值
        tnow = SysTick->VAL;

        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += SysTick->LOAD - tnow + told;

            told = tnow;

            // 如果达到了需要的时钟数，就退出循环
            if (tcnt >= ticks)
                break;
        }
    }
}
//搭配滴答定时器实现的精确ms延时
void delay_ms(unsigned long ms) 
{
	delay_us( ms * 1000 );
}


// 串口发送单个字符
void uart_send_char(UART_Regs *uart, char ch)
{
    // 当串口忙的时候等待，不忙的时候再发送传进来的字符
    while (DL_UART_isBusy(uart) == true)
        ;
    // 发送单个字符
    DL_UART_Main_transmitData(uart, ch);
}
// 串口发送字符串
void uart_send_string(UART_Regs *uart, char *str)
{
    // 当前字符串地址不在结尾 并且 字符串首地址不为空
    while (*str != 0 && str != 0)
    {
        // 发送字符串首地址中的字符，并且在发送完成之后首地址自增
        uart_send_char(uart, *str++);
    }
}

//陀螺仪Z轴校准为0
void setJy92_Yaw_Zero(void)
{
    uart_send_char(UART_3_INST,0xff);
    uart_send_char(UART_3_INST,0xaa);
    uart_send_char(UART_3_INST,0x52);
}



