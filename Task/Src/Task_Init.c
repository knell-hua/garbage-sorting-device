/*!
 * @file    Task_Init.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   初始化任务
 */
 
#include "Task_Init.h"

TaskHandle_t Task_Shoot_Handle;
TaskHandle_t Task_Protect_Handle;
TaskHandle_t Task_Vision_Handle;

/* 初始化任务 */
void StartTask()
{	
	/* 看门狗初始化 */
    WatchDog_Init(&Remote_Dog,  40); 
	
	/* PWM初始化 */
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);   
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);   
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_1);
	
	/* 清除更新中断标志 */
	__HAL_TIM_CLEAR_IT(&htim3,TIM_IT_UPDATE);
	__HAL_TIM_CLEAR_IT(&htim6,TIM_IT_UPDATE);
	
	/* 串口1（遥控器）初始化 */
	__HAL_UART_ENABLE_IT(&huart1,UART_IT_IDLE);
	HAL_UART_Receive_DMA(&huart1,(uint8_t*)Remote_Receive_Data,18);
		
	/* 创建任务 */
	xTaskCreate(Task_Shoot,   "Task_Shoot",   128, NULL, osPriorityNormal, &Task_Shoot_Handle);
	xTaskCreate(Task_Protect, "Task_Protect", 128, NULL, osPriorityNormal, &Task_Protect_Handle);
	xTaskCreate(Task_Vision,  "Task_Vision",  128, NULL, osPriorityNormal, &Task_Vision_Handle);	
}
