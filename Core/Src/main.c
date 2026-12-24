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
#include "fatfs.h"
#include <string.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define SIZE 512
#define BUF_SIZE 2*4096
#define BIG_BUF_SIZE 30054
#define TIMEOUT 5000
#define BPB_RsvdSecCnt 0xbbe
#define BPB_FATSz32 0x3a21
#define BPB_SecPerClus 8
#define N 2

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

SD_HandleTypeDef hsd1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SDMMC1_SD_Init(void);
/* USER CODE BEGIN PFP */
uint8_t dst[SIZE];
uint32_t Addr=BPB_RsvdSecCnt+2*BPB_FATSz32+(N-2)*BPB_SecPerClus;
FATFS fileSystem;
FIL filetest;
uint8_t filetext[12] = "I Love STM32";
UINT testbyte;
UINT bytes_read = 0;
UINT bytes_written = 0;
FRESULT result;
uint8_t buffer[BUF_SIZE];
uint8_t big_buf[BIG_BUF_SIZE];

//защита
uint8_t dop_buffer[SIZE];
uint8_t file_name[6][20];
//uint8_t file_name1[9];
//uint8_t file_name2[11];
//uint8_t changed_f_name1[9];
//uint8_t changed_f_name2[11];
//uint8_t RGB;
//uint8_t changed_color[3];
uint8_t BUFFER[BIG_BUF_SIZE];
uint8_t c_offset=0;//сдвиг для изменения цвета(RGB) пикселя
DWORD file_size=0;//размер файла
uint8_t color=0;//значения записываемое в выбранный байт(RGB)
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//void ChangeFile(FIL* obj,char* file_name1,char* file_name2);
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
  Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
timeout = 0xFFFF;
while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
if ( timeout < 0 )
{
Error_Handler();
}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
//  if(f_mount(&fileSystem, SDPath, 1) == FR_OK) //Монтирование
//  //рабочей области
//   {
//   uint8_t path[8] = "red.bmp"; //Объявление строки,
//  //содержащей имя файла
//   path[7] = '\0'; //Задание атрибута конца строки
//   result = f_open(&filetest, (char*)path, FA_READ); //Открытие файла
//   result = f_read(
//		   &filetest, 	/* Pointer to the file object */
//			buffer,	/* Pointer to data buffer */
//			BUF_SIZE,	/* Number of bytes to read */
//			&testbyte	/* Pointer to number of bytes read */);
//   //result = f_write(&filetest, filetext, 12, &testbyte); //Запись
//  //данных в файл
//   result = f_close(&filetest); //Закрытие файла
//   }
//  if(f_mount(&fileSystem, SDPath, 1) == FR_OK) //Монтирование
//    //рабочей области
//     {
//     uint8_t path[8] = "red.bmp"; //Объявление строки,
//    //содержащей имя файла
//     path[7] = '\0'; //Задание атрибута конца строки
//
//     const uint8_t square_size = 67; //Размер квадрата
//     const uint8_t start_x = (100 - square_size) / 2;
//     const uint8_t start_y = (100 - square_size) / 2;
//     const uint8_t blue[3]={0xFF,0x00,0x00};
//	 uint16_t remain=0;
//     result = f_open(&filetest, (char*)path, FA_READ); //Открытие файла
//     if(result==FR_OK)
//     {
//    	 for(uint16_t i = 0; i * 512 < 30054; i++) {
//    		 uint16_t byte_read=0;
//    		 remain=30054-i*512;
//    		 if(remain>=512)byte_read=512;
//    		 else byte_read=remain;
//    	      result = f_read(&filetest, &big_buf[i * 512], byte_read, &testbyte);
//    	         }
//     }
//     result = f_close(&filetest); //Закрытие файла
//     for (uint8_t y = start_y; y < start_y + square_size; y++)
//     {
//            for (uint8_t x = start_x; x < start_x + square_size; x++)
//            {
//                uint32_t offset = 54 + (y * 300) + (x * 3);
//                big_buf[offset]     = blue[0];
//                big_buf[offset + 1] = blue[1];
//                big_buf[offset + 2] = blue[2];
//            }
//     }
//     result = f_open(&filetest, "red&blue.bmp", FA_WRITE | FA_CREATE_ALWAYS|FA_READ);
//     if(result == FR_OK) {
//         for(uint16_t i = 0; i * 512 < 30054; i++) {
//     		 uint16_t byte_write=0;
//             remain=30054-i*512;
//        	 if(remain>=512)byte_write=512;
//        	 else byte_write=remain;
//             result = f_write(&filetest, &big_buf[i * 512], byte_write, &testbyte);
//         }
//         for(uint16_t i = 0; i * 512 < 30054; i++) {
//             uint16_t byte_read=0;
//             remain=30054-i*512;
//             if(remain>=512)byte_read=512;
//             else byte_read=remain;
//             result = f_read(&filetest, &big_buf[i * 512], byte_read, &testbyte);
//        }
//     }
//     result = f_close(&filetest); //Закрытие файла
//     }

  //смещения
//  uint8_t offset1=9;//сдвиг до имени второго файла
//  uint8_t offset2=34;//сдвиг до нового имени второго файла
//  uint8_t offset3=25;//сдвиг до нового имени первоо файла


  //Считывание данных из файла
  if(f_mount(&fileSystem, SDPath, 1) == FR_OK)
  {
	 uint8_t path[9] = "LAB3.txt";
     path[8] = '\0';
     result = f_open(&filetest, (char*)path, FA_READ); //Открытие файла
     if(result==FR_OK)
     {
	     result = f_read(&filetest, dop_buffer, SIZE, &testbyte);
	     uint8_t j=0;
	     uint8_t counter=0;
	     for(uint16_t i=0;i<testbyte;i++)
	     {
	    	 if(dop_buffer[i]!=',' && dop_buffer[i]!='\0')
	    	 {
	    		 file_name[j][counter] = dop_buffer[i];
	    		 counter++;
	    	 }
	    	 else
	    	 {
	    		 file_name[j][counter] = '\0';
	    		 counter = 0;
	    		 j++;
	    	 }
	     }
//	     memcpy(file_name1,dop_buffer,8);
//	     memcpy(changed_f_name1,dop_buffer+offset3,8);
//	     memcpy(file_name2,dop_buffer+offset1,10);
//	     memcpy(changed_f_name2,dop_buffer+offset2,10);
//	     memcpy(&RGB,dop_buffer+20,1);
//	     memcpy(changed_color,dop_buffer+22,2);
//
//	     file_name1[8]='\0';
//	     file_name2[10]='\0';
//	     changed_f_name1[8]='\0';
//	     changed_f_name2[10]='\0';
//	     changed_color[2]='\0';
	     f_close(&filetest);
     }
     color=(file_name[3][0]-'0')*10+(file_name[3][1]-'0');
     switch(file_name[2][0])
     {
     case 'B':
    	 c_offset=0;
    	 break;
     case 'G':
    	 c_offset=1;
    	 break;
     case 'R':
    	 c_offset=2;
    	 break;
     default:
    	 c_offset=0;
    	 break;
     }

     //Первый файл(blue.bmp)
     result=f_open(&filetest,(char*)file_name[0],FA_READ);
     if(result==FR_OK)
     {
         file_size=f_size(&filetest);
         if(file_size<=BIG_BUF_SIZE)
         {
             f_read(&filetest, BUFFER, file_size, &bytes_read);
             f_close(&filetest);
             result=f_open(&filetest,(char*)file_name[4],FA_WRITE | FA_CREATE_ALWAYS);
                 if(result==FR_OK)
                 {
                   for(int i=54;i<file_size;i+=3)
                    {
                        BUFFER[i+c_offset]=color;
                    }
                    f_write(&filetest, BUFFER , file_size, &bytes_written);
                 }
         }
         else
         {
        	 result=FR_INVALID_PARAMETER;
         }
         f_close(&filetest);
     }


     //Второй файл(orange.bmp)
     result=f_open(&filetest,(char*)file_name[1],FA_READ);
     if(result==FR_OK)
     {
         file_size=f_size(&filetest);
         if(file_size<=BIG_BUF_SIZE)
         {
             f_read(&filetest, BUFFER, file_size, &bytes_read);
             f_close(&filetest);
             result=f_open(&filetest,(char*)file_name[5],FA_WRITE | FA_CREATE_ALWAYS);
                 if(result==FR_OK)
                 {
                   for(int i=54;i<file_size;i+=3)
                    {
                        BUFFER[i+c_offset]=color;
                    }
                    f_write(&filetest, BUFFER , file_size, &bytes_written);
                 }
         }
         else
         {
        	 result=FR_INVALID_PARAMETER;
         }
         f_close(&filetest);
     }
  }

  	  uint8_t dst2[512] = {0};
  	  HAL_SD_ReadBlocks(&hsd1, dst2, 0, 1, 1000);

  	  HAL_SD_WriteBlocks(&hsd1, dst2, 0, 1, 1000);

  	  HAL_SD_ReadBlocks(&hsd1, dst2, 0, 1, 1000);

	//HAL_StatusTypeDef e=HAL_SD_ReadBlocks(&hsd1, dst, Addr,1, TIMEOUT);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 10;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 9;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */
//void ChangeFile(FIL* obj,char* file_name1,char* file_name2)
//{
//	   result=f_open(&obj,(char*)file_name1,FA_READ);
//	     if(result==FR_OK)
//	     {
//	         file_size=f_size(&obj);
//	         if(file_size<=BIG_BUF_SIZE)
//	         {
//	             f_read(&obj, BUFFER, file_size, &bytes_read);
//	             f_close(&obj);
//	             result=f_open(&obj,(char*)file_name2,FA_WRITE | FA_CREATE_ALWAYS);
//	                 if(result==FR_OK)
//	                 {
//	                   for(int i=54;i<file_size;i+=3)
//	                    {
//	                        BUFFER[i+c_offset]=color;
//	                    }
//	                    f_write(&obj, BUFFER , file_size, &bytes_written);
//	                 }
//	         }
//	         else
//	         {
//	        	 result=FR_INVALID_PARAMETER;
//	         }
//	         f_close(&obj);
//	     }
//}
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
