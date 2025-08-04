/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    task_b.c
  * @brief   This file provides code for the Task B thread
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "task_b.h"
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* The TaskB_Handle is already declared in task_b.h as extern */

/* Private function prototypes -----------------------------------------------*/
/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Function implementing the Task B thread.
  * @param  argument: Not used
  * @retval None
  */
void StartTask_B(void* parm)
{
	uint32_t adc_evt_mask = 0;
	while (1) {
		/* 1. wait any data finish, not clear PRODUCED (0) | PRODUCED (1) */
		xTaskNotifyWait(0x0, 0x0, &adc_evt_mask, portMAX_DELAY);

        HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_SET);

		/* 2. get mutex and log data*/
		for (int i = 0; i < 2; i++) {
			if (adc_evt_mask & PRODUCED(i)) {
				/* 2.1 take mutex, and set consuming bit */
				xSemaphoreTake(g_xMutex, portMAX_DELAY);
				xTaskNotify(TaskA_Handle, CONSUMING(i), eSetBits);
				/* 2.2 consuming data */
				printf("buffer %d, adc code is %d\n", i, pdata[i]);

				/* 2.3 after consumed done, clear produced bit */
				ulTaskNotifyValueClear(NULL, PRODUCED(i));
				xSemaphoreGive(g_xMutex);
			}
		}
		//elog_flush();
        HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_RESET);
	}
}
