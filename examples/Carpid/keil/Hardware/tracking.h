#ifndef _TRACKING_H
#define _TRACKING_H

#include <stdio.h>
#include <stdlib.h>
#include "ti_msp_dl_config.h"

#define Left1 DL_GPIO_readPins(tracking_PORT, tracking_Left4_PIN)
#define Left2 DL_GPIO_readPins(tracking_PORT, tracking_Left3_PIN)
#define Left3 DL_GPIO_readPins(tracking_PORT, tracking_Left2_PIN)
#define Left4 DL_GPIO_readPins(tracking_PORT, tracking_Left1_PIN)
#define Right1 DL_GPIO_readPins(tracking_PORT, tracking_Right4_PIN)
#define Right2 DL_GPIO_readPins(tracking_PORT, tracking_Right3_PIN)
#define Right3 DL_GPIO_readPins(tracking_PORT, tracking_Right2_PIN)
#define Right4 DL_GPIO_readPins(tracking_PORT, tracking_Right1_PIN)

/* 小车任务状态机 */
typedef enum
{
	CAR_IDLE = 0,			/* 待机：电机全部停止 */
	CAR_LINE_FOLLOW,		/* 循迹行驶 */
	CAR_CAMERA_ALIGN,		/* 路口停车，摄像头对准目标 */
	CAR_TARGET_FOLLOW,		/* 摄像头跟踪目标 */
	CAR_TARGET_REACHED,		/* 目标已对准：停车并打开激光 */
	CAR_FINISH,				/* 任务完成：停车保持一段时间 */
	CAR_RESET,				/* 复位：清空计数并回到待机 */
	CAR_STATE_COUNT
} CarState;

/* 外部事件：按键只投递事件，状态机在任务定时器中处理 */
typedef enum
{
	CAR_CMD_NONE = 0,
	CAR_CMD_NEXT_STATE		/* 板载按键：切换下一个状态 */
} CarCommand;

void tracking(void);
void car_fsm_init(void);
void car_set_state(CarState next);
CarState car_get_state(void);
const char* car_state_name(void);
void car_post_command(CarCommand cmd);
uint16_t car_get_intersections(void);

#endif
