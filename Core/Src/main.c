/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  * 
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

#define DEBOUNCE_TIME     50    // ms
#define DOUBLE_PRESS      400   // max delay between 2 clicks
#define LONG_PRESS        800   // ms to detect long press

<<<<<<< HEAD
=======

>>>>>>> 6c3aa347a8d13b52d8f0e683eb0d6f9aed2cf5e3
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//============================= DEBOUNCE ===========================//
uint8_t Debounce() {
<<<<<<< HEAD
  static uint8_t stable_state = 0;
  static uint8_t pre_state = 0;
  static uint32_t last_time = 0;
  uint8_t now_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);

  if (now_state != pre_state) {
    last_time = HAL_GetTick();
    pre_state = now_state;
  }

  if ((HAL_GetTick() - last_time) > DEBOUNCE_TIME) {
    if (now_state != stable_state) {
      stable_state = now_state;
    }
  }

  return stable_state;
}

void LED1_Execute() {
  HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
}

void LED2_Execute() {
  HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
}

void LED3_Execute() {
  HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
}

//----------------- State Machine for Button ---------------------//
typedef enum {
  BTN_IDLE = 0,
  BTN_PRESSED,
  BTN_WAIT_SECOND,
  BTN_LONG_PRESS
} ButtonState;

void CheckButton() {
  static ButtonState state = BTN_IDLE;
  static uint32_t first_tick = 0;
  static uint32_t second_tick = 0;
  static uint8_t last_state = 0;
  uint8_t cur_state = Debounce();

  switch (state) {
    case BTN_IDLE:
      if (cur_state == GPIO_PIN_SET && last_state == GPIO_PIN_RESET) {
          first_tick = HAL_GetTick();
          state = BTN_PRESSED;
      }
      break;

    case BTN_PRESSED:
      // Long press detection
      if (cur_state == GPIO_PIN_SET && (HAL_GetTick() - first_tick) > LONG_PRESS) {
          LED3_Execute();
          state = BTN_IDLE;
      }
      // Button released before long press
      else if (cur_state == GPIO_PIN_RESET && last_state == GPIO_PIN_SET) {
          state = BTN_WAIT_SECOND;
          second_tick = HAL_GetTick();
      }
      break;

    case BTN_WAIT_SECOND:
      // Second press for double click
      if (cur_state == GPIO_PIN_SET && last_state == GPIO_PIN_RESET) {
          if ((HAL_GetTick() - first_tick) < DOUBLE_PRESS) {
              LED2_Execute();
              state = BTN_IDLE;
          }
      }
      // Timeout, treat as single click
      else if ((HAL_GetTick() - first_tick) > DOUBLE_PRESS) {
        LED1_Execute();
        state = BTN_IDLE;
      }
      break;

    default:
      state = BTN_IDLE;
      break;
  }

  last_state = cur_state;
}

=======
    static uint8_t stable_state = 0;  // stable state
    static uint8_t pre_state = 0;     // previous state
    static uint32_t last_time = 0;    // last time
    uint8_t now_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);  // current state

    // Check if the state has changed
    if (now_state != pre_state) {
        last_time = HAL_GetTick();
        pre_state = now_state;
    }

    // Debounce logic: update stable state after 50ms
    if ((HAL_GetTick() - last_time) > DEBOUNCE_TIME) {
        if (now_state != stable_state) {
            stable_state = now_state;
        }
    }

    return stable_state;
}

void LED1_Execute() {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
}

void LED2_Execute() {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
}

void LED3_Execute() {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
}

void CheckButton() {
    static uint32_t first_tick = 0;
    static uint32_t second_tick = 0;
    static uint8_t prs_cnt = 0;
    static uint8_t is_holding = 0;
    static uint8_t last_state = 0;
    static uint8_t cur_state = 0;
    static uint8_t released_after_single = 0;

    cur_state = Debounce();  // Get debounced button state

    // Check for button press (transition from RESET to SET)
    if (cur_state == GPIO_PIN_SET && last_state == GPIO_PIN_RESET) {
        prs_cnt++;

        if (prs_cnt == 1) {
            first_tick = HAL_GetTick();  // Record time of first press
            is_holding = 1;
        } else if (prs_cnt == 2) {
            second_tick = HAL_GetTick();  // Record time of second press
        }
    }

    
    // Check for button press (transition from RESET to SET)
    if (cur_state == GPIO_PIN_RESET && last_state == GPIO_PIN_SET)
    {
      is_holding = 0;
      if (prs_cnt == 1) {
      released_after_single = 1;
      }
    }
    // If the button was pressed twice within 500ms
    if (prs_cnt == 2 && ((second_tick - first_tick) < DOUBLE_PRESS)) 
    {
      LED2_Execute();  // Double press, toggle LED2
      prs_cnt = 0;
      released_after_single = 0;
    }

    //Reset prs_cnt if 2 times press and time out
    if (prs_cnt == 2 && (HAL_GetTick() - first_tick) > DOUBLE_PRESS )
    {
      prs_cnt = 0;
      released_after_single = 0;
    }

    // If the button was pressed for longer than 800ms
    if (prs_cnt == 1) 
    {
      if (cur_state == GPIO_PIN_SET && (HAL_GetTick() - first_tick) > LONG_PRESS && is_holding == 1)
      {
        LED3_Execute();
        is_holding = 0;
        prs_cnt = 0;
      }
    }

    // If release the button and wait past DOUBLE_PRESS without pressing it a second time
    if (released_after_single && (HAL_GetTick() - first_tick) > DOUBLE_PRESS) {
        LED1_Execute();
        prs_cnt = 0;
        released_after_single = 0;
    }

    last_state = cur_state;
}

>>>>>>> 6c3aa347a8d13b52d8f0e683eb0d6f9aed2cf5e3
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  CheckButton();
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV8;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PD12 PD13 PD14 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

