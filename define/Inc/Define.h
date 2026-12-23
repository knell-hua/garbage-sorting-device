/*!
 * @file    Define.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   定义和函数头文件
 */

#ifndef __DEFINE_H__
#define __DEFINE_H__

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "CANDrive.h"
#include "PID.h"
#include "remote.h"
#include <motor.h>
#include "usart.h"
#include <WatchDog.h>
#include "ramp.h"
#include "semphr.h"
#include "tim.h"
#include "DMA_double_buffer.h"
#include "VCOMCOMM.h"
#include "CRC.h"
#include "math.h"

#define X_Length 1000
#define Y_Length 1000


/* 接收视觉数据结构体 */
typedef struct
{
	float coordinate_1[2];					 // 点坐标
	float coordinate_2[2];
	float coordinate_3[2];
	float coordinate_4[2];
    uint8_t litter_type;					 // 垃圾种类
} Aim_Rx_info;
extern Aim_Rx_info Aim_Rx_infopack;

/* 垃圾类型 */
typedef enum
{
	Harmful_Waste    = 1,					 // 有害垃圾
	Recyclable_Waste = 2,					 // 可回收垃圾
	Kitchen_Waste    = 3,					 // 厨余垃圾
	Other_Waste      = 4,					 // 其他垃圾
} Litter_type;
extern Litter_type litter_type;

/* 机械爪状态 */
typedef struct
{
	uint32_t stretch; // 伸长
	uint32_t shrink;  // 收缩
	uint32_t clip;	  // 夹取
	uint32_t open;	  // 放下
	uint32_t revolve; // 旋转
} Claw_State;
extern Claw_State claw_state;

/* 标志位 */
extern uint8_t WatchDog_Flag;
extern uint8_t Rx_Ct_Flag;
extern uint8_t Shoot_Flag;
extern uint8_t Shoot_Check_Flag;
extern uint8_t Shaft_Flag;
extern uint8_t Rx_Flag;
extern uint8_t X_Finish_Flag;
extern uint8_t Y_Finish_Flag;
extern uint8_t X_Flag, Y_Flag;
extern uint8_t X_Rec_Flag;
extern uint8_t Y_Rec_Flag;
extern uint8_t Waste_Flag;

/* 电机运动循环次数 */
extern int cnt_x, cnt_y;

/* 检测垃圾 */
extern uint32_t cnt_check;

/* 定时器 */
extern uint32_t cnt;
extern double X_Time, Y_Time;
extern uint32_t x, y;
extern uint32_t x_arr, y_arr;
extern HAL_StatusTypeDef X_Time_State;
extern HAL_StatusTypeDef Y_Time_State;

/* 坐标 */
extern uint32_t X_Position_Current;
extern uint32_t Y_Position_Current;	
extern uint32_t X_Position_Next;
extern uint32_t Y_Position_Next;

/* 距离 */
extern int X_Distance, Y_Distance;

/* 舵机 */
extern uint32_t push, pull;

/* 看门狗 */
extern WatchDog_TypeDef Remote_Dog;

/* 遥控器接收 */
extern uint8_t Remote_Receive_Data[18];
extern DMA_HandleTypeDef hdma_usart1_rx;

/* 遥控器开启检测 */
extern int Cnt;

/* 任务句柄 */
extern TaskHandle_t Task_Shoot_Handle;
extern TaskHandle_t Task_Protect_Handle;
extern TaskHandle_t Task_Vision_Handle;


/**
* @brief 虚拟串口PC通信接收回调函数
*/
void VCOMM_CallBack(uint8_t fun_code, uint16_t id, uint8_t *data, uint8_t len);


#endif

