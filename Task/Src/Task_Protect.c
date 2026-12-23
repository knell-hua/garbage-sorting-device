/*!
 * @file    Task_WatchDog.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   断控保护任务
 */

#include "Task_Protect.h"

void Task_Protect(void *pvParameters)
{
	static portTickType currentTime;
	for(;;)
	{       
		currentTime = xTaskGetTickCount();
		
		/* 看门狗轮询 */
		WatchDog_Polling();
		
		/* 断控保护 */
		if(WatchDog_Flag==1 )		
		{
			/* 将任务挂起 */ 
			osThreadSuspend(Task_Shoot_Handle);
			
			Shoot_Check_Flag = 0;
		}
		else
		{
			/* 恢复任务 */
			osThreadResume(Task_Shoot_Handle);

			if(Shaft_Flag == 1)
			{
				Shaft_Flag += 1;
			}
		}
		
	    vTaskDelayUntil(&currentTime, 1);
	}
}

/* 喂狗回调函数 */
void FeedDog_CallBack(WatchDogp handle)
{
	WatchDog_Flag = 0;	
}

/* 看门狗回调函数 */
void WatchDog_CallBack(WatchDogp handle)
{
	if(IS_Dog(handle,Remote_Dog))
	{
		WatchDog_Flag=1;
		Rx_Flag = 0;
	
		if(Rx_Flag < 10)
			Shaft_Flag = 1;
	}
}
