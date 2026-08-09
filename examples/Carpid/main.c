/*
									 _ooOoo_
									o8888888o
									88" . "88
									(| -_- |)
									O\  =  /O
							 ____/`---'\____
						 .'  \\|     |//  `.
						/  \\|||  :  |||//  \
					 /  _||||| -:- |||||-  \
					 |   | \\\  -  /// |   |
					 | \_|  ''\---/''  |   |
					 \  .-\__  `-`  ___/-. /
					__`. .'  /--.--\  `. . __
			."" '<  `.___\_<|>_/___.'  >'"".
		 | | :  `- \`.;`\ _ /`;.`/ - ` : | |
		 \  \ `-.   \_ __\ /__ _/   .-` /  /
======`-.____`-.___\_____/___.-`____.-'======
									 '=---='
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
		 佛祖保佑       永无BUG
*/

#include "board.h"

char str[30] = "";

volatile int Left_Speed, Left_CNT ,Right_Speed, Right_CNT;

volatile int Left_Speed_cnt = 0;

uint8_t Serial_RxData; //接收数据
uint8_t Serial_RxFlag; //接收标志位
uint8_t buffer[9];     //数据缓存区
uint8_t RxData_Cnt;    //数据长度

uint8_t Serial_RxData_instruct; //接收数据
uint8_t Serial_RxFlag_instruct; //接收标志位
uint16_t cnt,cnt1,cnt2;
uint16_t cx,cy,rx,ry;
float distance;

uint16_t cnt,cnt_up,cnt_down,cnt2;
uint8_t du_up,du_down,N,mode_identify;

uint16_t number=0,flag=0,flag_count=0;

int32_t X_PWM,Y_PWM;



int main(void)
{
	// 开发板初始化327,224
	board_init();
//	LED_RED_ON;
	
	OLED_Init(); // 初始化OLED
	OLED_Clear();
	
	Motor_speed(0,0);
	car_fsm_init();
	
//	laser__OFF;
	
	while (1)
	{
		sprintf(str, "Left_Speed:%d       \r\n", Left_Speed);
		OLED_ShowString(0, 0, (uint8_t *)str, 8, 1); // 8*16 “ABC”
		sprintf(str, "Right_Speed:%d      \r\n", Right_Speed);
		OLED_ShowString(0, 10, (uint8_t *)str, 8, 1); // 8*16 “ABC”
		sprintf(str, "state:%d %s     \r\n", car_get_state(), car_state_name());
		OLED_ShowString(0, 20, (uint8_t *)str, 8, 1); // 8*16 “ABC”	
		sprintf(str, "num:%d cnt:%d N:%d\r\n", number, car_get_intersections(), N);
		OLED_ShowString(0, 30, (uint8_t *)str, 8, 1); // 8*16 “ABC”	
		OLED_ShowFloat(0,40,cx,1,8,1);
		OLED_ShowFloat(0,50,cy,1,8,1);
		OLED_Refresh();

//		Motor_down(-64000);		//逆时针
//		Motor_up(-64000);			//顺时针
	}
}


uint8_t x, y, z, sum;
void GROUP1_IRQHandler(void)
{
	switch (DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1))
	{
	case DL_INTERRUPT_GROUP1_IIDX_GPIOB:
/*********************************************单片机上的按键中断*********************************************************************/
		//如果按键按下变为低电平
		if( DL_GPIO_readPins(key2_PORT, key2__3_PIN) == 0 )
		{
			delay_ms(10);
			while(DL_GPIO_readPins(key2_PORT, key2__3_PIN) == 0);
			delay_ms(10);
//			mode=5;
			N++;
		}
		
/*********************************************右电机测速***********************************************************************/		
		if (DL_GPIO_getEnabledInterruptStatus(Encoder_Right_PORT, Encoder_Right_E2A_PIN))
		{
			x = 1; // A中断，则x=1;B中断，则x=0;

			// 中断发生时，A相高电平，y=1；反之y=0;
			if (DL_GPIO_readPins(Encoder_Right_PORT, Encoder_Right_E2A_PIN))
				y = 1;
			else
				y = 0;
			// 中断发生时，B相高电平，z=1；反之z=0;
			if (DL_GPIO_readPins(Encoder_Right_PORT, Encoder_Right_E2B_PIN))
				z = 1;
			else
				z = 0;

			sum = x + y + z; // 求和判断转动方向，偶数正转，奇数反转
			if (sum == 0 || sum == 2)
				Right_CNT--;
			else
				Right_CNT++;
		}
		else if (DL_GPIO_getEnabledInterruptStatus(Encoder_Right_PORT, Encoder_Right_E2B_PIN))
		{
			x = 0; // A中断，则x=1;B中断，则x=0;
			// 中断发生时，A相高电平，y=1；反之y=0;
			if (DL_GPIO_readPins(Encoder_Right_PORT, Encoder_Right_E2A_PIN))
				y = 1;
			else
				y = 0;
			// 中断发生时，B相高电平，z=1；反之z=0;
			if (DL_GPIO_readPins(Encoder_Right_PORT, Encoder_Right_E2B_PIN))
				z = 1;
			else
				z = 0;

			sum = x + y + z; // 求和判断转动方向，偶数正转，奇数反转
			if (sum == 0 || sum == 2)
				Right_CNT--;
			else
				Right_CNT++;
		}
		break;
	case DL_INTERRUPT_GROUP1_IIDX_GPIOA:
/*********************************************板子按键中断*********************************************************************/
		//如果按键按下变为低电平
		if( DL_GPIO_readPins(key_PORT, key__1_PIN) == 0 )
		{
			delay_ms(10);
			while(DL_GPIO_readPins(key_PORT, key__1_PIN) == 0);
			delay_ms(10);
//			mode=5;
			car_post_command(CAR_CMD_NEXT_STATE);
			
		}
			//如果按键按下变为低电平
		if( DL_GPIO_readPins(key_PORT, key__2_PIN) == 0 )
		{
			delay_ms(10);
			while(DL_GPIO_readPins(key_PORT, key__2_PIN) == 0);
			delay_ms(10);
			number++;
			if(number>8)
			{ 
				number=0;
			}
		}

/*********************************************左电机测速***********************************************************************/			
		if (DL_GPIO_getEnabledInterruptStatus(GPIOA, Encoder_Left_E1A_PIN))
		{
			x = 1; // A中断，则x=1;B中断，则x=0;

			// 中断发生时，A相高电平，y=1；反之y=0;
			if (DL_GPIO_readPins(Encoder_Left_PORT, Encoder_Left_E1A_PIN))
				y = 1;
			else
				y = 0;
			// 中断发生时，B相高电平，z=1；反之z=0;
			if (DL_GPIO_readPins(Encoder_Left_PORT, Encoder_Left_E1B_PIN))
				z = 1;
			else
				z = 0;

			sum = x + y + z; // 求和判断转动方向，偶数正转，奇数反转
			if (sum == 0 || sum == 2)
				Left_CNT--;
			else
				Left_CNT++;
		}
		else if (DL_GPIO_getEnabledInterruptStatus(GPIOA, Encoder_Left_E1B_PIN))
		{
			x = 0; // A中断，则x=1;B中断，则x=0;
			// 中断发生时，A相高电平，y=1；反之y=0;
			if (DL_GPIO_readPins(Encoder_Left_PORT, Encoder_Left_E1A_PIN))
				y = 1;
			else
				y = 0;
			// 中断发生时，B相高电平，z=1；反之z=0;
			if (DL_GPIO_readPins(Encoder_Left_PORT, Encoder_Left_E1B_PIN))
				z = 1;
			else
				z = 0;

			sum = x + y + z; // 求和判断转动方向，偶数正转，奇数反转
			if (sum == 0 || sum == 2)
				Left_CNT--;
			else
				Left_CNT++;
		}

		

		break;
	default:
		break;
	}

	DL_GPIO_clearInterruptStatus(GPIOA, Encoder_Left_E1A_PIN | Encoder_Left_E1B_PIN | key__1_PIN | key__2_PIN);
	DL_GPIO_clearInterruptStatus(GPIOB, Encoder_Right_E2A_PIN | Encoder_Right_E2B_PIN |key2__3_PIN);
}

/*********************************************定时器每20ms测一次速***********************************************************************/	
// 定时器的中断服务函数 已配置为20毫秒的周期
void TIMG0_IRQHandler(void)
{
	// 如果产生了定时器中断
	if (DL_TimerG_getPendingInterrupt(TIMER_Motor_INST) == DL_TIMER_IIDX_ZERO)
	{
		Right_Speed = Right_CNT;
		Left_Speed = Left_CNT;
		Left_Speed_cnt+=abs(Left_Speed);
		distance=Count_Distance(Left_Speed_cnt);
		Left_CNT = 0;
		Right_CNT = 0;
		
		
	}
}

/*********************************************任务定时器***********************************************************************/	
void TIMA0_IRQHandler(void)			//20ms
{
	// 如果产生了定时器中断
	if (DL_TimerG_getPendingInterrupt(TIMER_tack_INST) == DL_TIMER_IIDX_ZERO)
	{
		tracking();
//		Motor_s(0,8000);
//		increment_PID(50,-50);
	}
}

/*********************************************串口3中断***********************************************************************/	
void UART3_IRQHandler(void)
{
	
	  //如果产生了串口中断
    if( DL_UART_getPendingInterrupt(UART_3_INST)==DL_UART_IIDX_RX)
    {
        Serial_RxData = DL_UART_Main_receiveData(UART_3_INST);
        
        if (Serial_RxFlag == 0 && Serial_RxData == 0x28) // 接收到 '('
        {
            Serial_RxFlag = 1;           // 开始接收数据
            RxData_Cnt = 0;              // 重置计数
        }
        else if(Serial_RxFlag == 1)  // 正在接收数据
        {
            if(Serial_RxData == 0x2C)  // 接收到 ','
            {
                buffer[RxData_Cnt] = '\0';  // 字符串结束符
                cx = atoi((char*)buffer);   // 转换为整数
                RxData_Cnt = 0;             // 重置计数，准备接收cy
                Serial_RxFlag = 2;          // 状态切换到接收cy
            }
            else if(Serial_RxData >= '0' && Serial_RxData <= '9') // 数字字符
            {
                buffer[RxData_Cnt++] = Serial_RxData;
            }
        }
        else if(Serial_RxFlag == 2)  // 接收cy数据
        {
            if(Serial_RxData == 0x29)  // 接收到 ')'
            {
                buffer[RxData_Cnt] = '\0';  // 字符串结束符
                cy = atoi((char*)buffer);   // 转换为整数
                Serial_RxFlag = 0;          // 重置状态
                RxData_Cnt = 0;             // 重置计数
            }
            else if(Serial_RxData >= '0' && Serial_RxData <= '9') // 数字字符
            {
                buffer[RxData_Cnt++] = Serial_RxData;
            }
        }
        
        NVIC_ClearPendingIRQ(UART_3_INST_INT_IRQN);//清除串口中断标志
    }
	
	

}