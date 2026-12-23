
/************************************************************************************************************************************************************************************
* 1号位置：(0,      0)
* 2号位置：(590,   0)
* 3号位置：(0,   590)
* 4号位置：(590,590)
*
* TIM4_CH1-3 -> 3个舵机
* TIM1_CH1   -> x轴电机
* TIM5_CH1	 -> y轴电机
* TIM3	 	 -> x轴电机定时
* TIM6		 -> y轴电机定时
* PA4		 -> x轴电机方向
* PA5		 -> y轴电机方向
*
* _________________> x
* |
* |           
* |	   1       2
* |
* |
* |	   3       4
* |
* | y
* V
* 
* 
************************************************************************************************************************************************************************************/

#include "Task_Shoot.h"

void Task_Shoot(void *pvParameters)
{	
	static portTickType currentTime;
	for(;;)
	{
		currentTime = xTaskGetTickCount();
		
//		/* 检测到投入垃圾 */
//		if(Rx_Flag == 1)
//		{
//			if(X_Position_Next != 0 && Y_Position_Next != 0)
//			{
//				Coordinate(X_Position_Next, Y_Position_Next); // 移动至目标点坐标
//				Revolve(claw_state.revolve);	// 旋转
//			}
//			
//			 /* 已移至目标点 */
//			if(X_Flag == 1 && Y_Flag == 1)
//			{
//				Stretch(claw_state.stretch);		// 伸长
//				HAL_Delay(500);
//				Open_Clip(claw_state.clip);			// 夹取
//				HAL_Delay(500);
//				Stretch(claw_state.shrink);		// 收缩
//				Revolve(875);	// 旋转复位
//				
//				X_Flag = 0;
//				Y_Flag = 0;
//			}
//			
//			/* 复位 */
//			switch (Waste_Flag) {
//				case 1:      // 1：有害垃圾
//					Coordinate(0,     0);
//					break;
//				case 2:      // 2：可回收垃圾
//					Coordinate(590,   0);
//					break;
//				case 3:      // 3：厨余垃圾
//					Coordinate(0,   590);
//					break;
//				case 4:      // 4：其他垃圾
//					Coordinate(590, 590);
//					break;
//			}
//			
//			/* 已移至目标点 */
//			if(X_Flag == 1 && Y_Flag == 1)
//			{
//				X_Flag = 0;
//				Y_Flag = 0;
//				
//				Open_Clip(claw_state.open);		// 释放
//				cnt_check = 2;
//				Rx_Flag = 0; //垃圾已回收
//			}
//		}
		

		
		
		if(Rx_Flag < 10)
			Rx_Flag ++;
		
		/* 遥控器模式 */
		if(Rx_Ct_Flag == 1) 
		{
			if(Shoot_Check_Flag == 0)
				Check();

			if(Shoot_Check_Flag == 1)
			{
				/* 左拨杆上 */
				if(Shoot_Flag == 1)
				{
					Coordinate(X_Position_Next, Y_Position_Next); // 移动至目标点坐标
					Revolve(claw_state.revolve); // 旋转
					Open_Clip(claw_state.clip);	// 抓取 
					Stretch(claw_state.stretch);		// 伸长
					
					if(X_Flag == 1)
					{
						X_Flag = 0;
						//X_Position_Next += 100;
					}

					if(Y_Flag == 1)
					{
						Y_Flag = 0;	
						//Y_Position_Next += 100;
					}					
				}
				
				/* 左拨杆中 */
				if(Shoot_Flag == 3)
				{
					Revolve(claw_state.revolve); //旋转
					Open_Clip(claw_state.open);		// 释放
					Stretch(claw_state.shrink);		// 收缩
				}
				
				/* 左拨杆下 */
				if(Shoot_Flag == 2)
				{
					__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0); // x轴电机停
					__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 0);
					
					Revolve(0); //旋转
					Open_Clip(0);		// 释放
					Stretch(0);		// 收缩					
				}
			}
		}

		/* 急停模式 */
		if(Rx_Ct_Flag == 2) 
		{
			__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0); // 电机停
			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 0);		
		}

	    vTaskDelayUntil(&currentTime, 1);
	}
}



/* x轴电机运动 */
void X_Move(int X_Disdance)
{
	if(X_Disdance > 0) // 正转
	{
		cnt_x = X_Disdance;   							     	// 脉冲数
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);   // 方向
	}
	else if(X_Disdance < 0)			   // 反转
	{
		cnt_x = -X_Disdance;   							     	// 脉冲数
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);    	// 方向		
	}
	else
	{
		return;
	}
		
	X_Time = cnt_x / 2000.0;    							    	// 定时时长
	x_arr  = X_Time * 8400.0 - 1;								// ARR
	__HAL_TIM_SET_AUTORELOAD(&htim3, x_arr);					// 修改定时时长
	
	if(X_Finish_Flag == 0 && X_Flag == 0)
	{
		htim3.State = HAL_TIM_STATE_READY;						
		X_Time_State = HAL_TIM_Base_Start_IT(&htim3);	   	 	// 使能并启动定时器3
		
		if(X_Time_State == HAL_OK)				 				// 定时器成功开启
			__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 900); // 启动x轴电机
	}
	
	if(X_Finish_Flag == 1)
	{
		__HAL_TIM_DISABLE(&htim3);						     	// 禁能定时器3
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1, 0);   	 	// 关闭x轴电机
		X_Finish_Flag = 0;
		X_Rec_Flag = 1;
	}
	
	if(X_Rec_Flag == 1)
	{
		X_Position_Current = X_Position_Next; 					// 记录位置
		X_Rec_Flag = 0;
	}
}

/* y轴电机运动 */
void Y_Move(int Y_Distance)
{
	if(Y_Distance > 0) // 正转
	{
		cnt_y = Y_Distance;   							     		// 脉冲数
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);    	// 方向
	}
	else if(Y_Distance < 0)	// 反转
	{
		cnt_y = -Y_Distance;   							     		// 脉冲数
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);    		// 方向		
	}
	else
	{
		return;
	}
		
	Y_Time = cnt_y / 2000.0;    							    	// 定时时长
	y_arr = Y_Time * 8400.0 - 1;									// ARR
	__HAL_TIM_SET_AUTORELOAD(&htim6, y_arr);						// 修改定时时长
	
	if(Y_Finish_Flag == 0 && Y_Flag == 0)
	{
		htim6.State = HAL_TIM_STATE_READY;						
		Y_Time_State = HAL_TIM_Base_Start_IT(&htim6);	   	 		// 使能并启动定时器6
		
		if(Y_Time_State == HAL_OK)				 					// 定时器成功开启
			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 900); 		// 启动y轴电机		
	}
	
	if(Y_Finish_Flag == 1)
	{
		__HAL_TIM_DISABLE(&htim6);						     		// 禁能定时器6
		__HAL_TIM_SET_COMPARE(&htim5,TIM_CHANNEL_1, 0);   	 		// 关闭y轴电机
		Y_Finish_Flag = 0;
		Y_Rec_Flag = 1;
	}
	
	if(Y_Rec_Flag == 1)
	{
		Y_Position_Current = Y_Position_Next; 						// 记录位置
		Y_Rec_Flag = 0;
	}
}

/* 从当前位置运动至某其他位置 */
void Coordinate(int X_Position_Next, int Y_Position_Next)
{
	X_Distance = X_Position_Next - X_Position_Current;
	Y_Distance = Y_Position_Next - Y_Position_Current;
	
	X_Move(X_Distance);
	Y_Move(Y_Distance);
}

/* 检查函数 */
void Check()
{
	Cnt ++;
	if(Cnt >10)
	{
		Cnt = 0;
		
		if(Shoot_Flag == 2)
			Shoot_Check_Flag = 1;
	}
}


/* 机械爪旋转 */
void Revolve(uint32_t r_arr)
{
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, r_arr);	
}

/* 机械爪打开和夹取 */
void Open_Clip(uint32_t o_arr)
{
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, o_arr);
}

/* 机械爪伸长和收缩 */
void Stretch(uint32_t arr)
{
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, arr);
}
