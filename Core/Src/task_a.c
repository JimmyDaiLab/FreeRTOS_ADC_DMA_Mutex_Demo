/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    task_a.c
  * @brief   This file provides code for the Task A thread
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "task_a.h"
#include "task_b.h"

/* Private includes ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* The TaskA_Handle is already declared in task_a.h as extern */

/* Private function prototypes -----------------------------------------------*/
/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Function implementing the Task A thread.
  * @param  argument: Not used
  * @retval None
  */
void StartTask_A(void *argument)
{
    uint32_t current_buffer = 2;  // Start with buffer 1



    /* Infinite loop */
    for(;;)
    {
        /* Start first ADC conversion with buffer 1 */
        /* Switch buffers and start next conversion */
        if (current_buffer == 1)
        {
            current_buffer = 2;
            HAL_ADC_Start_DMA(&hadc1, &adc_buffer_2, ADC_BUFFER_SIZE);
        }
        else
        {
            current_buffer = 1;
            HAL_ADC_Start_DMA(&hadc1, &adc_buffer_1, ADC_BUFFER_SIZE);
        }

        /* Wait for notification from ADC completion callback */
        if (ulTaskNotifyTake(pdTRUE, portMAX_DELAY) == pdTRUE)
        {
            /*GPIO Logic_ch1 on*/
            HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_SET);

            /* peek xDataQueue if there's no new value , block Starttask_A forever*/
            while (uxQueueMessagesWaiting(xDataQueue) > 0)
            {
                vTaskDelay(pdMS_TO_TICKS(50));
            }

            /* check mutex if it's available please take it, but if not, block Starttask_A forever*/
            if (xSemaphoreTake(xAdcMutex, portMAX_DELAY) != pdPASS)
            {
                printf("Task A: Mutex not available\n");
            }

            /* send xDataQueue to Task B */
            xQueueSend(xDataQueue, &current_buffer, portMAX_DELAY);

            /* release mutex*/
            xSemaphoreGive(xAdcMutex);

            /*GPIO Logic_ch1 off*/
            HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_RESET);
        }
    }
}
