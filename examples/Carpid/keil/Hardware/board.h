#ifndef	__BOARD_H__
#define __BOARD_H__

#include "ti_msp_dl_config.h"
#include "ADC.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "oled.h"
#include "Motor.h"
#include "increpid.h"
#include "pluse.h"
#include "tracking.h"
#include "step_motor.h"

//#define LED_RED_OFF DL_GPIO_setPins(LED_PORT,LED_RED_PIN)    //板子上的红色LED打开
//#define LED_RED_ON DL_GPIO_clearPins(LED_PORT,LED_RED_PIN);//板子上的红色LED关闭

//#define LED_blue_ON DL_GPIO_setPins(LED_PORT,LED_blue_PIN)  //单片机上的蓝色LED打开
//#define LED_blue_OFF DL_GPIO_clearPins(LED_PORT,LED_blue_PIN) //单片机上的蓝色LED关闭

//#define LED_red_ON DL_GPIO_setPins(LED_PORT,LED_red_PIN)    //单片机上的红色LED打开
//#define LED_red_OFF DL_GPIO_clearPins(LED_PORT,LED_red_PIN)   //单片机上的红色LED关闭

//#define LED_green_ON DL_GPIO_setPins(LED_PORT,LED_green_PIN)  //单片机上的绿色LED打开
//#define LED_green_OFF DL_GPIO_clearPins(LED_PORT,LED_green_PIN) //单片机上的绿色LED关闭

#define laser_ON 	 DL_GPIO_clearPins(laser_PORT,laser_PIN_0_PIN)  //单片机上的绿色LED打开
#define laser__OFF DL_GPIO_setPins(laser_PORT,laser_PIN_0_PIN) //单片机上的绿色LED关闭

void board_init(void);

void delay_us(unsigned long __us);
void delay_ms(unsigned long ms);

void uart_send_char(UART_Regs *uart,char ch);
void uart_send_string(UART_Regs *uart,char* str);
//设置偏航角为0
void setJy92_Yaw_Zero(void);

#endif
