#include "Task_Vision.h"

void Task_Vision(void *pvParameters)
{	
	static portTickType currentTime;
	for(;;)
	{
		currentTime = xTaskGetTickCount();

		if(cnt_check == 1) // 检测到投放垃圾
		{
			VCOMM_Transmit(0, 1, (uint8_t *)"Start", sizeof("Start")); // 发送信号
			cnt_check = 0;
		}
		
		if(cnt_check == 2) // 分类完成
		{
			VCOMM_Transmit(0, 1, (uint8_t *)"Finish", sizeof("Finish")); // 发送信号
			cnt_check = 0;			
		}
		
		if(cnt > 500) // 满载检测
		{
			VCOMM_Transmit(0, 1, (uint8_t *)"Full", sizeof("Full")); // 发送信号
			cnt = 0;
		}
		
	    vTaskDelayUntil(&currentTime, 1);
	}
}
