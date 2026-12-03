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
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "tsk_config_and_callback.h"
#include "ChassisTask.h"
#include "Uart_Task.h"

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
/* Definitions for MAVLinkTask */
osThreadId_t MAVLinkTaskHandle;
const osThreadAttr_t MAVLinkTask_attributes = {
  .name = "MAVLinkTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ChassisTask */
osThreadId_t ChassisTaskHandle;
const osThreadAttr_t ChassisTask_attributes = {
  .name = "ChassisTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};

void StartMAVLinkTask(void *argument);
void StartTaskChassis(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  // Bind motor objects before CAN interrupts can deliver their first feedback.
  Chassis_Task_Init();
  Task_Init();

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of MAVLinkTask */
  MAVLinkTaskHandle = osThreadNew(StartMAVLinkTask, NULL, &MAVLinkTask_attributes);

  /* creation of ChassisTask */
  ChassisTaskHandle = osThreadNew(StartTaskChassis, NULL, &ChassisTask_attributes);
  if (MAVLinkTaskHandle == NULL)
  {
    Error_Handler();
  }
  if (ChassisTaskHandle == NULL)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartMAVLinkTask */
/**
  * @brief  Function implementing the MAVLinkTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartMAVLinkTask */
void StartMAVLinkTask(void *argument)
{
  /* USER CODE BEGIN StartMAVLinkTask */
  UartTask();
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartMAVLinkTask */
}

/* USER CODE BEGIN Header_StartTaskChassis */
/**
* @brief Function implementing the ChassisTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTaskChassis */
void StartTaskChassis(void *argument)
{
  /* USER CODE BEGIN StartTaskChassis */
  /* Infinite loop */
  Chassis_Task(argument);
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartTaskChassis */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

