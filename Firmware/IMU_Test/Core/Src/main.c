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
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Imu.h"
#include "button.h"
#include <stdio.h>
#include <inttypes.h>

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

/* USER CODE BEGIN PV */
Button_t user_btn;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */


 
 MX_I2C1_Init();

 // 2 blinks after I2C init
  for(int i=0; i<2; i++){
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(100);
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(100);
  }

		
		if (!IMU_Init(&hi2c1)) {
    // sensor not found or failed to wake — 5 blinks then halt
    for(int i=0; i<5; i++){
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(100);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(100);
    }
    while(1);
}
printf("IMU initialized\r\n");

    // Data structures
    IMU_RawData data;
int32_t gyro_offsets[3]  = {0};
int32_t accel_offsets[3] = {0};

// -- Wait for button before gyro calibration -------------------
printf("Place board FLAT and STILL, then press USER button\r\n");
printf("to start gyro calibration...\r\n");
Button_WaitForPress(&user_btn);
printf("Calibrating gyro... do NOT move!\r\n");

// Blink rapidly to show calibration in progress
for(int i = 0; i < 5; i++){
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(100);
}

IMU_CalibrateGyro(&hi2c1, gyro_offsets, 500);
printf("Gyro offsets: %" PRId32" %" PRId32" %" PRId32"\r\n",
       gyro_offsets[0], gyro_offsets[1], gyro_offsets[2]);

// -- Wait for button before accel calibration ------------------
printf("Keep board FLAT and STILL, then press USER button\r\n");
printf("to start accel calibration...\r\n");
Button_WaitForPress(&user_btn);
printf("Calibrating accel... do NOT move!\r\n");

// Blink rapidly to show calibration in progress
for(int i = 0; i < 5; i++){
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(100);
}

int32_t ax_sum = 0, ay_sum = 0, az_sum = 0;
for(int i = 0; i < 500; i++){
    IMU_ReadAll(&hi2c1, &data);
    ax_sum += data.ax;
    ay_sum += data.ay;
    az_sum += data.az;
    HAL_Delay(5);
}
accel_offsets[0] = ax_sum / 500;
accel_offsets[1] = ay_sum / 500;
accel_offsets[2] = (az_sum / 500) - 8192;

printf("Accel offsets: %" PRId32" %" PRId32" %" PRId32"\r\n",
       accel_offsets[0], accel_offsets[1], accel_offsets[2]);

// 2 slow blinks = all calibration complete
for(int i = 0; i < 2; i++){
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(400);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(400);
}
printf("Calibration complete! Starting data stream...\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */       
     
    		HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        HAL_Delay(500);

        IMU_ReadAll(&hi2c1, &data);
		    
		    IMU_FilterAccel(&data); //smooth accel
		    IMU_FilterGyro(&data);  // smooth gyro
		
		
		    // Apply calibration offsets 
        int32_t ax_cal = (int32_t)data.ax - accel_offsets[0];
        int32_t ay_cal = (int32_t)data.ay - accel_offsets[1];
        int32_t az_cal = (int32_t)data.az - accel_offsets[2];

        int32_t gx_cal = (int32_t)data.gx - gyro_offsets[0];
        int32_t gy_cal = (int32_t)data.gy - gyro_offsets[1];
        int32_t gz_cal = (int32_t)data.gz - gyro_offsets[2];
		
		
       // Converting to real world data
       float ax_g  = ax_cal /  8192.0f; // g force (±2g range)
       float ay_g  = ay_cal /  8192.0f;
       float az_g  = az_cal /  8192.0f;
       float gx_ds = gx_cal / 65.5f;   // degrees/sec (±250°/s range)
       float gy_ds = gy_cal / 65.5f;
       float gz_ds = gz_cal / 65.5f;
		   float temp_c = (data.temp / 340.0f) + 36.53f;

    printf("Ax=%6.3fg Ay=%6.3fg Az=%6.3fg | " "Gx=%6.2f Gy=%6.2f Gz=%6.2f deg/s | " "Temp=%.1fC\r\n", ax_g, ay_g, az_g, gx_ds, gy_ds, gz_ds, temp_c);
        
			 HAL_Delay(500);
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
