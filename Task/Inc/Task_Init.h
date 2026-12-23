/*!
 * @file    Task_Init.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   初始化任务头文件
 */

#ifndef __TASK_INIT__H__
#define __TASK_INIT__H__

#include "Define.h"


/**
* @brief 射击任务
*/
void Task_Shoot(void *pvParameters);

/**
* @brief 断控保护任务
*/
void Task_Protect(void *pvParameters);

/**
* @brief 视觉通信任务
*/
void Task_Vision(void *pvParameters);

/**
* @brief 初始化任务
*/
void StartTask(void);

#endif
