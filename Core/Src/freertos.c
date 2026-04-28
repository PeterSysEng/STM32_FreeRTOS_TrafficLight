/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "main.h"
#include "cmsis_os2.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal_gpio.h"
#include "task.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "led_effects.h"
#include <stdint.h>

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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for pedButtonSem */
osSemaphoreId_t pedButtonSemHandle;
const osSemaphoreAttr_t pedButtonSem_attributes = {
  .name = "pedButtonSem"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

void Set_Pedestrian_Green(uint8_t state);

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of pedButtonSem */
  pedButtonSemHandle = osSemaphoreNew(1, 1, &pedButtonSem_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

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
  /* Infinite loop */
  for(;;)
  {
    // The begining of the normal cycle (for the auto traffic) ---
    Set_Traffic_Light(RED);

    // Check if the button was pressed (we wait 3 sec) ---
    if(osSemaphoreAcquire(pedButtonSemHandle, 3000) == osOK){
        // If the button was pressed ---
        osDelay(3000);              // Safety waiting time
        Set_Traffic_Light(RED);     // Red light for the auto traffic
        Set_Pedestrian_Green(1);    // Starting pedestrian traffic
        Set_Pedestrian_Green(0);    // Pedestrian traffic stop
        osDelay(2000);              // Safety waiting time
    }

    Set_Traffic_Light(RED_YELLOW);  // Red-Yellow light switching
    osDelay(2000);

    Set_Traffic_Light(GREEN);       // Green light switching
    osDelay(4000);

    Set_Traffic_Light(YELLOW);      // Yellow light switching
    osDelay(3000);
    }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

// Button interrupt ---
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
   if (GPIO_Pin == My_button_Pin){
        osSemaphoreRelease(pedButtonSemHandle);
    } 
}

// Pedestrian light ---
void Set_Pedestrian_Green(uint8_t state){
    
    if (state == 1) {
      
        // Green light turn on, red light turn off ---
        HAL_GPIO_WritePin(GPIOA, LED_green_ped_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOA, LED_red_ped_Pin, GPIO_PIN_RESET);
        osDelay(5000);

        // flashing green light (4 times) ---
        for (uint8_t i = 0; i < 8; i++) {
            HAL_GPIO_TogglePin(GPIOA, LED_green_ped_Pin);
            osDelay(500);  
        }

    }else{
        
        // Red light turn on, green light turn off ---
        HAL_GPIO_WritePin(GPIOA, LED_red_ped_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOA, LED_green_ped_Pin, GPIO_PIN_RESET);
    }

}


/* USER CODE END Application */
