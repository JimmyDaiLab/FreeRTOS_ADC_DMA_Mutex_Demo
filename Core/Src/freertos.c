/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc.h"
#include "task_a.h"
#include "task_b.h"
#include "semphr.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* Task Handles */
TaskHandle_t TaskA_Handle = NULL;  /* Single definition of TaskA_Handle */
TaskHandle_t TaskB_Handle = NULL;  /* Single definition of TaskB_Handle */

/* Queue Handles */
QueueHandle_t xDataQueue = NULL; // USER CODE: Global queue handle

/* Mutex Handles */
SemaphoreHandle_t xAdcMutex = NULL; // USER CODE: Global mutex handle


/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  BaseType_t xReturned;

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  xAdcMutex = xSemaphoreCreateMutex(); // USER CODE: Create mutex
  if (xAdcMutex == NULL) {
      Error_Handler();
  }
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  xDataQueue = xQueueCreate(10, sizeof(uint32_t)); // USER CODE: Create queue for uint32_t, length 10
  if (xDataQueue == NULL) {
      Error_Handler();
  }
  /* USER CODE END RTOS_QUEUES */

  /* Create Task A */
  xReturned = xTaskCreate(
                  StartTask_A,                    /* Task function */
                  "Task_A",                       /* Task name */
                  128 * 4,                        /* Stack size (in words) */
                  NULL,                           /* Task parameters */
                  tskIDLE_PRIORITY + 2,           /* Task priority */
                  &TaskA_Handle);                 /* Task handle */

  if (xReturned != pdPASS) {
      /* Task creation failed */
      Error_Handler();
  }

  /* Create Task B */
  xReturned = xTaskCreate(
                  StartTask_B,                    /* Task function */
                  "Task_B",                       /* Task name */
                  128 * 4,                        /* Stack size (in words) */
                  NULL,                           /* Task parameters */
                  tskIDLE_PRIORITY + 1,           /* Task priority */
                  &TaskB_Handle);                 /* Task handle */

  if (xReturned != pdPASS) {
      /* Task creation failed */
      Error_Handler();
  }

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */

  /* USER CODE END StartDefaultTask */
}
