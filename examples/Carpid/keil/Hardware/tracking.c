#include "tracking.h"
#include "board.h"

/*
 * 小车任务状态机
 *
 *   CAR_IDLE -> CAR_LINE_FOLLOW -> CAR_CAMERA_ALIGN -> CAR_TARGET_REACHED
 *                    |                      |(超时)
 *                    |                      +----> CAR_LINE_FOLLOW
 *                    +--(路口数跑完)--> CAR_FINISH -> CAR_IDLE
 *   CAR_TARGET_FOLLOW -> CAR_TARGET_REACHED
 *   CAR_RESET -> CAR_IDLE
 *
 * tracking() 由 TIMA0 每 20ms 调用一次，作为状态机的执行节拍。
 */

/* 用户参数，定义在 main.c */
extern uint16_t number;   /* 需要经过的路口数：跑完 4*number 个路口后结束 */
extern uint8_t N;         /* 启动使能：N 非 0 才执行循迹/对准 */
extern uint16_t cx, cy;   /* 摄像头目标中心坐标 */

/* 状态机内部数据 */
static CarState g_state = CAR_IDLE;
static volatile CarCommand g_pending_cmd = CAR_CMD_NONE;

static uint16_t g_intersections = 0;   /* 已经过的路口数 */
static uint8_t g_intersection_latched = 0;   /* 防止同一路口重复计数 */
static uint8_t g_align_x_ok = 0;   /* X 轴对准标志 */
static uint8_t g_align_y_ok = 0;   /* Y 轴对准标志 */
static uint16_t g_align_ticks = 0;   /* 对准超时计数 */
static uint16_t g_finish_ticks = 0;   /* 完成任务后的停车计时 */

static uint16_t left = 40;   /* 左轮速度：无传感器压线时保持上一次速度 */
static uint16_t right = 40;   /* 右轮速度 */

/* tracking() 每 20ms 执行一次 */
#define ALIGN_MAX_TICKS   50U  /* 对准超时 1s，超时回到循迹 */
#define FINISH_HOLD_TICKS 50U  /* 完成任务后停车保持 1s */

static void car_stop_drive(void)
{
	Motor_speed(0, 0);
	increment_PID(0, 0);
}

static void car_stop_turret(void)
{
	Motor_up(0);
	Motor_down(0);
}

static void car_stop_all(void)
{
	car_stop_drive();
	car_stop_turret();
}

void car_fsm_init(void)
{
	g_state = CAR_IDLE;
	g_pending_cmd = CAR_CMD_NONE;
	g_intersections = 0;
	g_intersection_latched = 0;
	g_align_x_ok = 0;
	g_align_y_ok = 0;
	g_align_ticks = 0;
	g_finish_ticks = 0;
	car_stop_all();
	laser__OFF;
}

void car_set_state(CarState next)
{
	if (next >= CAR_STATE_COUNT || next == g_state)
	{
		return;
	}

	/* 退出动作 */
	if (g_state == CAR_CAMERA_ALIGN || g_state == CAR_TARGET_FOLLOW)
	{
		car_stop_turret();
	}
	if (g_state == CAR_TARGET_REACHED || g_state == CAR_FINISH)
	{
		laser__OFF;
	}

	/* 进入动作 */
	g_state = next;
	switch (g_state)
	{
	case CAR_IDLE:
		car_stop_all();
		laser__OFF;
		g_intersection_latched = 0;
		g_align_x_ok = 0;
		g_align_y_ok = 0;
		g_align_ticks = 0;
		g_finish_ticks = 0;
		break;

	case CAR_LINE_FOLLOW:
		break;

	case CAR_CAMERA_ALIGN:
		car_stop_drive();	/* 瞄准前先停车 */
		g_align_x_ok = 0;
		g_align_y_ok = 0;
		g_align_ticks = 0;
		break;

	case CAR_TARGET_FOLLOW:
		car_stop_drive();
		g_align_x_ok = 0;
		g_align_y_ok = 0;
		break;

	case CAR_TARGET_REACHED:
		car_stop_all();
		laser_ON;
		break;

	case CAR_FINISH:
		car_stop_all();
		laser__OFF;
		g_finish_ticks = 0;
		break;

	default:
		break;
	}
}

void car_post_command(CarCommand cmd)
{
	g_pending_cmd = cmd;
}

CarState car_get_state(void)
{
	return g_state;
}

uint16_t car_get_intersections(void)
{
	return g_intersections;
}

const char* car_state_name(void)
{
	static const char* const names[CAR_STATE_COUNT] =
	{
		"IDLE",
		"LINE",
		"ALIGN",
		"FOLLOW",
		"HIT",
		"FINISH",
		"RESET"
	};
	return names[g_state];
}

void tracking(void)
{
	/* 1. 先处理外部事件 */
	if (g_pending_cmd == CAR_CMD_NEXT_STATE)
	{
		g_pending_cmd = CAR_CMD_NONE;
		car_set_state((CarState)((g_state + 1) % CAR_STATE_COUNT));
		return;
	}

	/* 2. 执行当前状态并处理状态转移 */
	switch (g_state)
	{
	case CAR_IDLE:
		break;

	case CAR_LINE_FOLLOW:
		if (N == 0)
		{
			car_stop_drive();	/* 等待启动使能 */
			break;
		}
		if (g_intersections >= 4 * (int)number)
		{
			car_set_state(CAR_FINISH);
			break;
		}
		if (Left1 != 0 && Left2 != 0 && Left3 != 0)
		{
			if (g_intersection_latched == 0)
			{
				g_intersection_latched = 1;
				g_intersections++;
				car_set_state(CAR_CAMERA_ALIGN);
				break;
			}
		}
		else
		{
			g_intersection_latched = 0;
		}

		/* 循迹调速表：越靠近内侧转向越急 */
		if (Left1 != 0)
		{
			left = 38;
			right = 45;
		}
		else if (Right1 != 0)
		{
			left = 44;
			right = 38;
		}
		else if (Left2 != 0)
		{
			left = 40;
			right = 43;
		}
		else if (Right2 != 0)
		{
			left = 43;
			right = 40;
		}
		else if (Left3 != 0)
		{
			left = 40;
			right = 42;
		}
		else if (Right3 != 0)
		{
			left = 42;
			right = 40;
		}
		else if (Right4 != 0 && Left4 != 0)
		{
			left = 40;
			right = 40;
		}
		else if (Right4 != 0)
		{
			left = 40;
			right = 40;
		}
		else if (Left4 != 0)
		{
			left = 40;
			right = 40;
		}
		increment_PID(left, right);
		break;

	case CAR_CAMERA_ALIGN:
		if (N == 0)
		{
			car_stop_drive();
			car_stop_turret();
			break;
		}
		g_align_ticks++;
		if (g_align_ticks > ALIGN_MAX_TICKS)
		{
			car_set_state(CAR_LINE_FOLLOW);
			break;
		}
		if (cx > 123)
		{
			Motor_down(64000);
		}
		else if (cx < 117)
		{
			Motor_down(-64000);
		}
		else
		{
			g_align_x_ok = 1;
			Motor_down(0);
		}
		if (cy > 123)
		{
			Motor_up(-64000);
		}
		else if (cy < 117)
		{
			Motor_up(64000);
		}
		else
		{
			g_align_y_ok = 1;
			Motor_up(0);
		}
		if (g_align_x_ok == 1 && g_align_y_ok == 1)
		{
			car_set_state(CAR_TARGET_REACHED);
		}
		break;

	case CAR_TARGET_FOLLOW:
		if (cx == 0 && number == 0)
		{
			Motor_down(12000);
			break;
		}
		else if (cx == 0 && number == 1)
		{
			Motor_down(-12000);
			break;
		}
		else
		{
			if (cx - 125 > 20)
			{
				Motor_down(80000);
			}
			else if (cx - 125 > 10)
			{
				Motor_down(160000);
			}
			else if (cx - 125 > 5)
			{
				Motor_up(185000);
			}
			else if (125 - cx > 20)
			{
				Motor_down(-80000);
			}
			else if (125 - cx > 10)
			{
				Motor_down(-160000);
			}
			else if (125 - cx > 5)
			{
				Motor_up(-185000);
			}
			else
			{
				g_align_x_ok = 1;
				Motor_down(0);
			}

			if (cy > 123)
			{
				Motor_up(-64000);
			}
			else if (cy - 120 > 20)
			{
				Motor_up(-128000);
			}
			else if (cy - 120 > 5)
			{
				Motor_down(-140000);
			}
			else if (cy < 117)
			{
				Motor_up(64000);
			}
			else if (120 - cy > 20)
			{
				Motor_up(128000);
			}
			else if (120 - cy > 5)
			{
				Motor_down(140000);
			}
			else
			{
				g_align_y_ok = 1;
				Motor_up(0);
			}

			if (g_align_x_ok == 1 && g_align_y_ok == 1)
			{
				N = 1;
				car_set_state(CAR_TARGET_REACHED);
			}
		}
		break;

	case CAR_TARGET_REACHED:
		car_stop_all();
		laser_ON;
		break;

	case CAR_FINISH:
		g_finish_ticks++;
		if (g_finish_ticks >= FINISH_HOLD_TICKS)
		{
			car_set_state(CAR_IDLE);
		}
		break;

	case CAR_RESET:
		g_intersections = 0;
		g_intersection_latched = 0;
		car_set_state(CAR_IDLE);
		break;

	default:
		break;
	}
}
