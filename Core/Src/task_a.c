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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
extern DMA_HandleTypeDef hdma_adc1;

uint32_t* pdata;
uint8_t w_ch = 0, r_ch = 0;
/* The TaskA_Handle is already declared in task_a.h as extern */

/* Private function prototypes -----------------------------------------------*/
/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Function implementing the Task A thread.
  * @param  argument: Not used
  * @retval None
  */
void StartTask_A(void* parm)
{
	uint32_t adc_evt_mask = 0, dma_evt_mask = 0;
	pdata = malloc(8);
	if (!pdata) {
		printf("malloc err\n");
		return;
	}
	memset(pdata, 0, 8);

	/* 0. start first dma transfer */
	HAL_StatusTypeDef status = HAL_ADC_Start_DMA (&hadc1, &pdata[w_ch], 1);
	if (status == HAL_OK) {
		printf("HAL_ADC_Start_DMA ng\n");
	}

	while (1) {
		/* 1. wait until dma transfer finished */
		do {
			xTaskNotifyWait(0x0, BIT_DMA, &dma_evt_mask, portMAX_DELAY);
		} while (0 == (dma_evt_mask & BIT_DMA));

    	HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_SET);

		/* 2. notify adc thread dataimmy Dad done */
		xTaskNotifyAndQuery(TaskB_Handle, PRODUCED(w_ch), eSetBits, &adc_evt_mask);

		//printf("adc_evt_mask 0x%x\n", adc_evt_mask);
		/* 3. let dma start next transfer */
		w_ch = !w_ch; /* change next write ch */
		if (adc_evt_mask & PRODUCED (w_ch)) {
			/* 3.1 buffer is full, wait adc app consuming data */
			while (0 == (dma_evt_mask & CONSUMING (w_ch))) {
				xTaskNotifyWait(0x0, CONSUMING(w_ch), &dma_evt_mask, portMAX_DELAY);
			}

			/* 3.2 wait adc app consumed data finish, take mutex */
			xSemaphoreTake(g_xMutex, portMAX_DELAY);
			xSemaphoreGive(g_xMutex); /* give mutex */
		}
		else {
			/* buffer may already consumed, clear consuming bit */
			ulTaskNotifyValueClear (NULL, CONSUMING (w_ch));
		}

		/* 3.3 start next transfer */
		status = HAL_ADC_Start_DMA(&hadc1, &pdata[w_ch], 1);
		if (status != HAL_OK) {
			printf("HAL_ADC_Start_DMA ng\n");
		}

    	HAL_GPIO_WritePin(Logic_ch1_GPIO_Port, Logic_ch1_Pin, GPIO_PIN_RESET);
		//elog_flush();
	}
}
