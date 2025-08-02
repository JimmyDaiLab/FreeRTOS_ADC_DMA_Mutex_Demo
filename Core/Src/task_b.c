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
#include "adc.h"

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
void StartTask_B(void *argument)
{
    //uint32_t notification_value;
    uint32_t adc_value;

    /* Infinite loop */
    for(;;)
    {
        /* peek xDataQueue if there's no new value , block Starttask_B forever*/
        if (xQueuePeek(xDataQueue, &adc_value, portMAX_DELAY) != pdPASS)
        {
            printf("Task B: No new value in queue\n");
        }

        /*GPIO Logic_ch2 on*/
        HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_SET);

        /* check mutex if it's available please take it, but if not, block Starttask_B forever*/
        if (xSemaphoreTake(xAdcMutex, portMAX_DELAY) != pdPASS)
        {
            printf("Task B: Mutex not available\n");
        }

        /* receive xDataQueue from Task A*/
        if (xQueueReceive(xDataQueue, &adc_value, portMAX_DELAY) != pdPASS)
        {
            printf("Task B: Failed to receive value from queue\n");
        }

        /* Read from the appropriate buffer */
        if (adc_value == 1)
        {
            adc_value = adc_buffer_1;
            printf("Task B: Buffer 1 = %lu\n", adc_value);
        }
        else if (adc_value == 2)
        {
            adc_value = adc_buffer_2;
            printf("Task B: Buffer 2 = %lu\n", adc_value);
        }
        // printf("------------------------------------\n");

        /*GPIO Logic_ch2 off*/
        HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_RESET);

        /* release mutex*/
        xSemaphoreGive(xAdcMutex);
    }
}
