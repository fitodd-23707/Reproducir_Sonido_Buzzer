/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define TIM_FREQ 84000000
#define ARR 100

#define NOTA_B0 31
#define NOTA_C1 33
#define NOTA_CS1 35
#define NOTA_D1 37
#define NOTA_DS1 39
#define NOTA_E1 41
#define NOTA_F1 44
#define NOTA_FS1 46
#define NOTA_G1 49
#define NOTA_GS1 52
#define NOTA_A1 55
#define NOTA_AS1 58
#define NOTA_B1 62
#define NOTA_C2 65
#define NOTA_CS2 69
#define NOTA_D2 73
#define NOTA_DS2 78
#define NOTA_E2 82
#define NOTA_F2 87
#define NOTA_FS2 93
#define NOTA_G2 98
#define NOTA_GS2 104
#define NOTA_A2 110
#define NOTA_AS2 117
#define NOTA_B2 123
#define NOTA_C3 131
#define NOTA_CS3 139
#define NOTA_D3 147
#define NOTA_DS3 156
#define NOTA_E3 165
#define NOTA_F3 175
#define NOTA_FS3 185
#define NOTA_G3 196
#define NOTA_GS3 208
#define NOTA_A3 220
#define NOTA_AS3 233
#define NOTA_B3 247
#define NOTA_C4 262
#define NOTA_CS4 277
#define NOTA_D4 294
#define NOTA_DS4 311
#define NOTA_E4 330
#define NOTA_F4 349
#define NOTA_FS4 370
#define NOTA_G4 392
#define NOTA_GS4 415
#define NOTA_A4 440
#define NOTA_AS4 466
#define NOTA_B4 494
#define NOTA_C5 523
#define NOTA_CS5 554
#define NOTA_D5 587
#define NOTA_DS5 622
#define NOTA_E5 659
#define NOTA_F5 698
#define NOTA_FS5 740
#define NOTA_G5 784
#define NOTA_GS5 831
#define NOTA_A5 880
#define NOTA_AS5 932
#define NOTA_B5 988
#define NOTA_C6 1047
#define NOTA_CS6 1109
#define NOTA_D6 1175
#define NOTA_DS6 1245
#define NOTA_E6 1319
#define NOTA_F6 1397
#define NOTA_FS6 1480
#define NOTA_G6 1568
#define NOTA_GS6 1661
#define NOTA_A6 1760
#define NOTA_AS6 1865
#define NOTA_B6 1976
#define NOTA_C7 2093
#define NOTA_CS7 2217
#define NOTA_D7 2349
#define NOTA_DS7 2489
#define NOTA_E7 2637
#define NOTA_F7 2794
#define NOTA_FS7 2960
#define NOTA_G7 3136
#define NOTA_GS7 3322
#define NOTA_A7 3520
#define NOTA_AS7 3729
#define NOTA_B7 3951
#define NOTA_C8 4186
#define NOTA_CS8 4435
#define NOTA_D8 4699
#define NOTA_DS8 4978

#define SIZE_MENU 144

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;

/* USER CODE BEGIN PV */
// Aproximación monofónica de Floral Fury (riff principal)
// 0 = silencio

uint8_t RxData[1];

int melody[] = {
    440, 523, 587, 698, 659, 587, 523, 440,
    440, 523, 587, 698, 659, 587, 523, 440,
    587, 698, 880, 784, 698, 659, 587, 523,
    440, 523, 587, 659, 698, 587, 440, 0
};

int melodia1[] = {
    // Parte 1
    NOTA_E5, NOTA_E5, NOTA_D5, NOTA_E5, NOTA_C5, NOTA_A4, NOTA_D5, NOTA_D5,

    // Parte 2 (x3)
    NOTA_C5, NOTA_C5, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_FS5,
    NOTA_B4, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_C5, NOTA_A4, NOTA_FS5,

    NOTA_C5, NOTA_C5, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_FS5,
    NOTA_B4, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_C5, NOTA_A4, NOTA_FS5,

    NOTA_C5, NOTA_C5, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_FS5,
    NOTA_B4, NOTA_B4, NOTA_C5, NOTA_A4, NOTA_C5, NOTA_A4, NOTA_FS5
};

int duration[] = {
    214, 214, 214, 214, 214, 214, 214, 214,
    214, 214, 214, 214, 214, 214, 214, 214,
    214, 214, 429, 214, 214, 214, 214, 214,
    214, 214, 214, 214, 429, 429, 429, 214,
    214, 214, 429, 214, 214, 214, 214, 214,
    214, 214, 214, 214, 429, 429, 429
};

int tones[] = {
    NOTA_C5, NOTA_E5, NOTA_G5, NOTA_A5, NOTA_G5, NOTA_E5, NOTA_C5, 0,
	NOTA_D5, NOTA_F5, NOTA_A5, NOTA_G5, NOTA_F5, NOTA_D5, NOTA_C5, 0,
	NOTA_E5, NOTA_G5, NOTA_A5, NOTA_C5, NOTA_A5, NOTA_G5, NOTA_E5, 0,
	NOTA_F5, NOTA_E5, NOTA_D5, NOTA_C5, NOTA_G4, NOTA_C5, 0, 0,

	NOTA_C5, NOTA_D5, NOTA_E5, NOTA_G5, NOTA_E5, NOTA_C5, NOTA_D5, 0,
	NOTA_E5, NOTA_F5, NOTA_G5, NOTA_A5, NOTA_G5, NOTA_F5, NOTA_E5, 0,
	NOTA_G5, NOTA_E5, NOTA_C5, NOTA_D5, NOTA_E5, NOTA_C5, NOTA_A4, 0,
	NOTA_C5, NOTA_G4, NOTA_C5, NOTA_E5, NOTA_D5, NOTA_C5, 0, 0
};

int durations[] = {
    180, 180, 180, 300, 180, 180, 300, 120,
    180, 180, 180, 300, 180, 180, 300, 120,
    180, 180, 180, 300, 180, 180, 300, 120,
    180, 180, 180, 300, 240, 360, 180, 180,

    180, 180, 180, 300, 180, 180, 300, 120,
    180, 180, 180, 300, 180, 180, 300, 120,
    180, 180, 180, 180, 180, 300, 360, 120,
    180, 180, 300, 300, 180, 420, 180, 180
};

int melodia[] = {
  NOTA_E7, NOTA_E7, 0, NOTA_E7,
  0, NOTA_C7, NOTA_E7, 0,
  NOTA_G7, 0, 0, 0,
  NOTA_G6, 0, 0, 0,

  NOTA_C7, 0, 0, NOTA_G6,
  0, 0, NOTA_E6, 0,
  0, NOTA_A6, 0, NOTA_B6,
  0, NOTA_AS6, NOTA_A6, 0,

  NOTA_G6, NOTA_E7, NOTA_G7,
  NOTA_A7, 0, NOTA_F7, NOTA_G7,
  0, NOTA_E7, 0, NOTA_C7,
  NOTA_D7, NOTA_B6, 0, 0,

  NOTA_C7, 0, 0, NOTA_G6,
  0, 0, NOTA_E6, 0,
  0, NOTA_A6, 0, NOTA_B6,
  0, NOTA_AS6, NOTA_A6, 0,

  NOTA_G6, NOTA_E7, NOTA_G7,
  NOTA_A7, 0, NOTA_F7, NOTA_G7,
  0, NOTA_E7, 0, NOTA_C7,
  NOTA_D7, NOTA_B6, 0, 0
};

int tiempo[] = {
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,

  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,

  9, 9, 9,
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,

  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,

  9, 9, 9,
  12, 12, 12, 12,
  12, 12, 12, 12,
  12, 12, 12, 12,
};

uint8_t Menu[] = {
66,105,101,110,118,101,110,105,100,111,32,115,101,108,101,99,99,105,111,110,97,32,117,110,97,32,111,112,99,105,243,110,58,13,10,
49,46,32,82,101,112,114,111,100,117,99,105,114,32,116,101,109,97,32,100,101,32,77,97,114,105,111,66,114,111,115,32,99,111,110,32,80,87,77,13,10,
50,46,32,82,101,112,114,111,100,117,99,105,114,32,116,101,109,97,32,100,101,32,77,97,114,105,111,66,114,111,115,32,99,111,110,32,80,87,77,32,40,110,111,32,105,109,112,108,101,109,101,110,116,97,100,111,41
}; //Bienvenido selecciona una opción:\r\n1. Reproducir tema de MarioBros con PWM\r\n2. Reproducir tema de MarioBros con PWM (no implementado)

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */
int presForFrecuency (int frecuency);
void playTone(int *tone, int *durations, int *pause, int size);
void noTone(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int presForFrecuency (int frecuency){
	if (frecuency == 0)
		return 0;
	return ((TIM_FREQ / (ARR * frecuency)) - 1);
}

void playTone(int *tone, int *duration, int *pause, int size){
	for (int i =0; i < size; i++){
		int prescaler = presForFrecuency(tone[i]);
		int dur = 1500/tiempo[i];
		//int dur = duration[i];
		int pauseBetweenTones = 0;
		if (pause != NULL)
			pauseBetweenTones = pause[i] - duration[i];

		__HAL_TIM_SET_PRESCALER(&htim1, prescaler);
		HAL_Delay(dur);
		noTone();
		HAL_Delay(pauseBetweenTones);
	}
}

void noTone(void){
	__HAL_TIM_SET_PRESCALER(&htim1, 0);
}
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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  UART_Start_Receive_DMA(&huart2, (uint8_t *)RxData, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);

  //playTone(melody, duration, NULL, ((sizeof(melody))/(sizeof(melody[0]))));
  //playTone(melodia1, durations, NULL, ((sizeof(tones))/(sizeof(tones[0]))));
  //playTone(melodia, tiempo, NULL, ((sizeof(melodia))/(sizeof(melodia[0]))));

  noTone();

  HAL_UART_Transmit(&huart2, Menu, sizeof(Menu), 5000);
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	//playTone(melody, duration, NULL, ((sizeof(melody))/(sizeof(melody[0]))));
	 if (RxData[0] == '1'){
		 playTone(melodia, tiempo, NULL, ((sizeof(melodia))/(sizeof(melodia[0]))));
		 RxData[0] = '0';
		 HAL_UART_Transmit(&huart2, Menu, sizeof(Menu), 5000);
	 }
	//noTone();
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 100-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 50;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	UART_Start_Receive_DMA(&huart2, (uint8_t *)RxData, 1);
}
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
#ifdef USE_FULL_ASSERT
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
