/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stdio.h"
#include "math.h"
#include "stdlib.h"
#include "main.h"

uint16_t adc_value;
uint32_t arac_hizi;
uint32_t toplam_batarya = 75;
uint32_t batarya_sicaklik = 75;
uint32_t hiz_ibresiderece;


/*Hücre değişkenlerini oluşturduk nextion parametresini Hücre parametresi olarak kullandık  */
char  H1 []= "h1"  ; //Hucre 1
char  H2 []= "h2" ; //Hucre 2
char  H3 []= "h3" ; //Hucre 3
char  H4 []= "h4" ; //Hucre 4
char  H5 []= "h5" ; //Hucre 5
char  H6 []= "h6"  ; //Hucre 6
char  H7 []= "h7"  ; //Hucre 7
char  H8 []= "h8"  ; //Hucre 8
char  H9 []= "h9"  ; //Hucre 9
char  H10[]= "h10"  ; //Hucre 10
char  H11[]= "h11" ; //Hucre 11
char  H12[]= "h12"  ; //Hucre 12
char  H13[]= "h13"  ; //Hucre 13
char  H14[]= "h14"  ; //Hucre 14
char  H15[]= "h15"  ; //Hucre 15
char  H16[]= "h16" ; //Hucre 16
char  H17[]= "h17" ; //Hucre 17
char  H18[]= "h18" ; //Hucre 18
char  H19[]= "h19" ; //Hucre 19
char  H20[]= "h20" ; //Hucre 20
char  H21[]= "h21" ; //Hucre 21
char  H22[]= "h22" ; //Hucre 22


/*Tam şarja kalan süre,Batarya toplam gerilim,Kalan enerji Miktarı,�?arj gücü değişkenlerini
                  *  oluşturduk nextion parametresini anlaşılabilir olarak kullandık  */


char  tsks[]= "t61" ; //Tam şarja kalan süre
char  btg[]= "t65" 	;  //Batarya toplam gerilim
char  kem[]= "t63"	;  //Kalan enerji Miktarı
char  sg[]= "t64" 	;   //�?arj gücü
char  ms[]= "t62" 	;	  //motor sicakligi
char  bs[]= "t60" 	;	  //batarya sicakligi
char  arac_modu []= "t80" 	;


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
UART_HandleTypeDef huart4;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_UART4_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t Cmd_End[3] = {0xFF,0xFF,0xFF}; //gönderileriminizin en sondaki 3 basamağı
void NEXTION_SendString (char *ID,char *string)
{
	char buf[50]; // göndereceğimiz mesajın boyutu
	int len= sprintf(buf,"%s.txt=\"%s\"",ID,string); // hangi bloğun içine yollacaksak onun txt sini yazıyoruz
	HAL_UART_Transmit(&huart4,(uint8_t *)buf,len,1000); //mesajımızı göndermek için(sol kısım)
	HAL_UART_Transmit(&huart4,Cmd_End,3,100); // 3 elemanlı yazımızın geri kalan sağ kısmı için
}
void NEXTION_SendNum(char *obj,int32_t num)
{
	uint8_t *buffer=malloc(30*sizeof(char));
	int len =sprintf((char *)buffer,"%s.val=%d",obj,num); //göndereceğimiz derin sayısal değerlerini ve diğer parametleri yazıyoruz
	HAL_UART_Transmit(&huart4,buffer,len,1000);
	HAL_UART_Transmit(&huart4,Cmd_End,3,100);
	free(buffer);
}
void SendtoPB(char *obj,uint16_t value)
{
	char buf[30];
	int len=sprintf(buf,"%s=%u",obj,value);
	HAL_UART_Transmit(&huart4,(uint8_t *)buf,len,1000);
	HAL_UART_Transmit(&huart4,Cmd_End,3,1000);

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
  MX_UART4_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


		  if(arac_hizi <= 5)
		  		  {
		  hiz_ibresiderece = ((arac_hizi*3)+337);

		  }
		  if(arac_hizi > 5 && arac_hizi < 7)
						  		  {
						  hiz_ibresiderece = ((arac_hizi*5)+325);

						  }

		  if(arac_hizi >= 7 && arac_hizi < 10)
							  		  {
							  hiz_ibresiderece = (((arac_hizi*5)+326)-360);

							  }

		  if(arac_hizi >= 10)
							  		  {
							  hiz_ibresiderece = (arac_hizi*5)-37;

							  }

	 // NEXTION_SendString(&srsmod, "SURUS"); //testtt
	  //NEXTION_SendString(&kms, "km/s"); //testtt


NEXTION_SendString(&H1, "80"); //Hucre 1
NEXTION_SendString(&H2, "100"); //Hucre 2
NEXTION_SendString(&H3, "100"); //Hucre 3
NEXTION_SendString(&H4, "100"); //Hucre 4
NEXTION_SendString(&H5, "100"); //Hucre 5
NEXTION_SendString(&H6,  "100"); //Hucre 6
NEXTION_SendString(&H7,  "100"); //Hucre 7
NEXTION_SendString(&H8,  "100"); //Hucre 8
NEXTION_SendString(&H9,  "100"); //Hucre 9
NEXTION_SendString(&H10, "100"); //Hucre 10
NEXTION_SendString(&H11, "100"); //Hucre 11
NEXTION_SendString(&H12, "100"); //Hucre 12
NEXTION_SendString(&H13, "100"); //Hucre 13
NEXTION_SendString(&H14, "100"); //Hucre 14
NEXTION_SendString(&H15, "100"); //Hucre 15
NEXTION_SendString(&H16, "100"); //Hucre 16
NEXTION_SendString(&H17, "100"); //Hucre 17
NEXTION_SendString(&H18, "100"); //Hucre 18
NEXTION_SendString(&H19, "100"); //Hucre 19
NEXTION_SendString(&H20, "100"); //Hucre 20
NEXTION_SendString(&H21, "100"); //Hucre 21
NEXTION_SendString(&H22, "100"); //Hucre 22

NEXTION_SendString(&tsks, "100"); //Tam şarja kalan süre
NEXTION_SendString(&btg,  "100");  //Batarya toplam gerilim
NEXTION_SendString(&kem,  "100");  //Kalan enerji miktarı
NEXTION_SendString(&sg,   "100");  //�?arj gücü
NEXTION_SendString(&arac_modu,	"SURUS");  //Araç modu
NEXTION_SendString(&bs,   "100");  //batarya sicakligi
NEXTION_SendString(&ms,   "100");  //motor sicakligi

NEXTION_SendNum("z0",hiz_ibresiderece);
SendtoPB("j1.val",toplam_batarya); // Kalan batarya yüzdesi
SendtoPB("j0.val",batarya_sicaklik); // Batarya Sıcaklığı


		  NEXTION_SendNum("n0",arac_hizi); //dijital hız
		  //HAL_Delay(100);


  }}
  /* USER CODE END 3 */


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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief UART4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART4_Init(void)
{

  /* USER CODE BEGIN UART4_Init 0 */

  /* USER CODE END UART4_Init 0 */

  /* USER CODE BEGIN UART4_Init 1 */

  /* USER CODE END UART4_Init 1 */
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 9600;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

  /* USER CODE END UART4_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();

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
