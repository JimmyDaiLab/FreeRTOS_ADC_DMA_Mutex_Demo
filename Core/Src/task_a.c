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
    uint32_t current_buffer = 1;  // Start with buffer 1

    /* Start first ADC conversion with buffer 1 */
    HAL_ADC_Start_DMA(&hadc1, &adc_buffer_1, ADC_BUFFER_SIZE);

    /* Infinite loop */
    for(;;)
    {
        /* Wait for notification from ADC completion callback */
        if (ulTaskNotifyTake(pdTRUE, portMAX_DELAY) == pdTRUE)
        {
            /*GPIO Logic_ch1 on*/
            HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_SET);

            // if(current_buffer == 1){printf("Task A: buffer_1 = %d\n", adc_buffer_1);}
            // else{printf("Task A: buffer_2 = %d\n", adc_buffer_2);}

            /* Send current buffer number to Task B */
            xTaskNotify(TaskB_Handle, current_buffer, eSetValueWithOverwrite);

            /* add a 100ms delay*/
            //vTaskDelay(pdMS_TO_TICKS(100));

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

            /*GPIO Logic_ch1 off*/
            HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_RESET);
        }
    }
}
