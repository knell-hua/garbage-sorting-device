/*!
 * @file    Define.h
 * @author  杨文岐 
 * @date    
 * @brief   
 */

#ifndef __TASK_INIT__H__
#define __TASK_INIT__H__

#include "Define.h"


/**
* @brief x轴电机运动函数
*/
void X_Move(int X_Disdance);

/**
* @brief y轴电机运动函数
*/
void Y_Move(int Y_Disdance);

/**
* @brief 运动函数
*/
void Coordinate(int X_Position, int Y_Position);

/**
* @brief 检查函数
*/
void Check(void);

/**
* @brief 机械爪打开和夹取函数
*/
void Open_Clip(uint32_t o_arr);

/**
* @brief 机械爪旋转函数
*/
void Revolve(uint32_t r_arr);

/**
* @brief 机械爪伸长函数
*/
void Stretch(uint32_t arr);


#endif
