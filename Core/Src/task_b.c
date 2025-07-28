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
    uint32_t notification_value;
    uint32_t adc_value;

    /* Infinite loop */
    for(;;)
    {
        /* Wait for notification from Task A */
        if (xTaskNotifyWait(0, 0xFFFFFFFF, &notification_value, portMAX_DELAY) == pdTRUE)
        {
            /*GPIO Logic_ch2 on*/
            HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_SET);

            /* Read from the appropriate buffer */
            if (notification_value == 1)
            {
                adc_value = adc_buffer_1;
                printf("Task B: Buffer 1 = %lu\n", adc_value);
            }
            else if (notification_value == 2)
            {
                adc_value = adc_buffer_2;
                printf("Task B: Buffer 2 = %lu\n", adc_value);
            }
            // printf("------------------------------------\n");

            /*GPIO Logic_ch2 off*/
            HAL_GPIO_WritePin(Logic_ch2_GPIO_Port, Logic_ch2_Pin, GPIO_PIN_RESET);
        }
    }
}
