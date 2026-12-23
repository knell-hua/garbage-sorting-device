/*!
 * @file    Define.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   定义和函数
 */

#include "Define.h"

/* 标志位 */
uint8_t WatchDog_Flag    		= 0;		  	 // 看门狗标志位
uint8_t Rx_Ct_Flag       		= 0;		     // 遥控器S2，1 3 2 分别代表S2的上 中 下
uint8_t Shoot_Check_Flag 		= 0;	  		 // 射击检测标志位
uint8_t Shoot_Flag 		 		= 0;			 // 遥控器S1，1 3 2 分别代表S2的上 中 下 (飞镖遥控器坏了，S1为2，3，1)
uint8_t Shaft_Flag				= 0;
uint8_t Rx_Flag					= 0;
uint8_t X_Finish_Flag			= 0;			 // 电机完成运动标志位
uint8_t Y_Finish_Flag			= 0;
uint8_t X_Flag, Y_Flag			= 0;			 
uint8_t X_Rec_Flag				= 0;			 // 电机记录标志位
uint8_t Y_Rec_Flag				= 0;
uint8_t Waste_Flag				= 0;			 // 垃圾类别

/* 机械爪 */	
Claw_State claw_state = {720, 780, 1150, 725, 875};

/* 电机 */
int cnt_x, cnt_y				= 0;			 // 脉冲数

/* 垃圾 */
uint32_t cnt_check 				= 0;			 // 检测

/* 定时器 */
uint32_t cnt					= 0;			 // 进入定时中断次数
double X_Time, Y_Time			= 0;			 // 需要运动时间
uint32_t x, y					= 0;			 // 系数
uint32_t x_arr, y_arr			= 0;
HAL_StatusTypeDef X_Time_State;
HAL_StatusTypeDef Y_Time_State;

/* 坐标 */
uint32_t X_Position_Current     = 0;			 // 当前位置坐标
uint32_t Y_Position_Current     = 0;
uint32_t X_Position_Next     	= 0;			 // 下次位置坐标
uint32_t Y_Position_Next        = 0;

/* 距离 */
int X_Distance, Y_Distance		= 0;			 // 距离

/* 舵机 */
uint32_t push, pull				= 0;

/* 视觉 */
Aim_Rx_info Aim_Rx_infopack;
Litter_type litter_type;

/* 看门狗 */
WatchDog_TypeDef Remote_Dog;

/* 遥控器 */
uint8_t Remote_Receive_Data[18] = {0};			 // 遥控器接收数组

/* 遥控器开启检测 */
int Cnt = 0;


/* 虚拟串口PC通信接收回调函数 */
void VCOMM_CallBack(uint8_t fun_code, uint16_t id, uint8_t *data, uint8_t len)
{
	static double Angle, Tg;
	
	/* 转存数据 */
	memcpy(&Aim_Rx_infopack, data, sizeof(Aim_Rx_info));
	
	/* 目标点坐标 */
	X_Position_Next = (Aim_Rx_infopack.coordinate_1[0] + Aim_Rx_infopack.coordinate_3[0]) / 2;
	Y_Position_Next = (Aim_Rx_infopack.coordinate_1[1] + Aim_Rx_infopack.coordinate_3[1]) / 2;
	
	/* 垃圾类型 */
    switch (Aim_Rx_infopack.litter_type) {
        case Harmful_Waste:    // 1：有害垃圾
			Waste_Flag = 1;
            break;
        case Recyclable_Waste: // 2：可回收垃圾
			Waste_Flag = 2;
            break;
        case Kitchen_Waste:    // 3：厨余垃圾
            Waste_Flag = 3;
            break;
        case Other_Waste:      // 4：其他垃圾
			Waste_Flag = 4;
            break;
    }
	
	/* 正切值 */ 
	Tg  = (Aim_Rx_infopack.coordinate_2[1] - Aim_Rx_infopack.coordinate_3[1]) / 
		  (Aim_Rx_infopack.coordinate_2[0] - Aim_Rx_infopack.coordinate_3[0]);
	
	if(Tg >= 0) {
		Angle = atan(Tg) * 180.0 / 3.1416;
		claw_state.revolve += Angle / 180 * 500;
	}
	else {
		Angle = 180 - (atan(Tg) * 180.0 / 3.1416);
		claw_state.revolve -= Angle / 180 * 500;
	}
	
	limit(claw_state.revolve, 1125, 625); // 限位
}

/* 外部中断回调函数 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(IS_GPIO_ALL_INSTANCE(GPIOA) && GPIO_Pin == GPIO_PIN_6)
	{
		cnt_check = 1;
		Rx_Flag = 1;
	}
	
	if(IS_GPIO_ALL_INSTANCE(GPIOA) && GPIO_Pin == GPIO_PIN_7)
	{
		cnt ++;
	}	
}

/* 遥控器控制 */
void RemoteControlProcess(Remote *rc)
{
	Rx_Ct_Flag = 1;
	
    switch (RC_CtrlData.rc.s1) {
        case 1:
            Shoot_Flag = 1;
            break;
        case 3:
            Shoot_Flag = 3;
            break;
        case 2:
            Shoot_Flag = 2;
            break;
    }
}

/* 急停模式 */
void STOPControlProcess() {
	Rx_Ct_Flag = 2;
}

/* DMA回调函数 */
void HAL_UART_IdleCpltCallback(UART_HandleTypeDef *huart)
{
	/* 遥控器 */
	if(huart == (&huart1))
	{
		__HAL_DMA_DISABLE(&hdma_usart1_rx);
		HAL_UART_Receive_DMA(&huart1, (uint8_t*)Remote_Receive_Data, 18);
	}
}


