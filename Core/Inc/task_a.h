/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    task_a.h
  * @brief   This file contains the task_a thread definitions
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TASK_A_H__
#define __TASK_A_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "adc.h"
#include "queue.h"
#include "semphr.h"

extern QueueHandle_t xDataQueue; // USER CODE: Extern for global queue
extern SemaphoreHandle_t xAdcMutex; // USER CODE: Extern for global mutex

/* Exported types ------------------------------------------------------------*/
extern TaskHandle_t TaskA_Handle;  // Using FreeRTOS native task handle type

/* Exported functions prototypes ---------------------------------------------*/
void StartTask_A(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* __TASK_A_H__ */
