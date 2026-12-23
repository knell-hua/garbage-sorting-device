/*!
 * @file    Task_WatchDog.h
 * @author  杨文岐 
 * @date    2024.4.6
 * @brief   断控保护任务头文件
 */

#ifndef __TASK_INIT__H__
#define __TASK_INIT__H__

#include "Define.h"

/**
* @brief 喂狗回调函数
*/
void FeedDog_CallBack(WatchDogp handle);

/**
* @brief 看门狗回调函数
*/
void WatchDog_CallBack(WatchDogp handle);

#endif
