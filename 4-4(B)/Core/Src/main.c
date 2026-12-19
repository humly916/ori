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
#include "can.h"
#include "stdio.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
CAN_HandleTypeDef hcan;

I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
#define OLED (0x3C<<1)
typedef struct{char ch;uint8_t col[16];}OLED_character;
static const OLED_character oled_cmd[]={
{' ', {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}},
{'-', {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x04,0x04,0x04,0x04,0x00,0x00}},
{'.', {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x30,0x30,0x00,0x00,0x00}},
{':', {0x00,0x00,0x00,0x80,0x80,0x00,0x00,0x00, 0x00,0x00,0x00,0x31,0x31,0x00,0x00,0x00}},
{'0', {0x00,0xC0,0x20,0x10,0x10,0x10,0xA0,0xC0, 0x00,0x0F,0x14,0x22,0x23,0x21,0x10,0x0F}},
{'1', {0x00,0x00,0x40,0x20,0xF0,0x00,0x00,0x00, 0x00,0x00,0x20,0x20,0x3F,0x20,0x20,0x20}},
{'2', {0x00,0x20,0x10,0x10,0x10,0x30,0xE0,0x00, 0x00,0x20,0x30,0x28,0x24,0x22,0x21,0x00}},
{'3', {0x00,0x10,0x10,0x10,0x10,0x90,0xE0,0x00, 0x00,0x20,0x21,0x21,0x21,0x13,0x0E,0x00}},
{'4', {0x00,0x00,0x80,0xC0,0x30,0xF0,0x00,0x00, 0x0C,0x0E,0x09,0x08,0x08,0x3F,0x08,0x08}},
{'5', {0x00,0xF0,0x10,0x10,0x10,0x10,0x00,0x00, 0x00,0x21,0x21,0x21,0x13,0x1E,0x00,0x00}},
{'6', {0x00,0xC0,0x20,0x10,0x10,0x10,0x00,0x00, 0x00,0x0F,0x32,0x21,0x21,0x31,0x1E,0x00}},
{'7', {0x00,0x10,0x10,0x10,0x10,0xF0,0x30,0x00, 0x00,0x00,0x30,0x1C,0x07,0x01,0x00,0x00}},
{'8', {0x00,0xE0,0x90,0x10,0x10,0x90,0xE0,0x00, 0x00,0x1C,0x22,0x21,0x21,0x22,0x1C,0x00}},
{'9', {0x00,0xE0,0x30,0x10,0x10,0x30,0xC0,0x00, 0x00,0x01,0x22,0x22,0x22,0x11,0x0F,0x00}},
{'A', {0x00,0x00,0x00,0xF0,0x10,0xF0,0x80,0x00, 0x00,0x38,0x0F,0x08,0x08,0x08,0x0F,0x38}},
{'C', {0x00,0xC0,0x20,0x10,0x10,0x10,0x20,0x00, 0x00,0x0F,0x10,0x20,0x20,0x20,0x10,0x00}},
{'E', {0x00,0xF0,0x10,0x10,0x10,0x10,0x00,0x00, 0x00,0x3F,0x21,0x21,0x21,0x21,0x00,0x00}},
{'F', {0x00,0x00,0xF0,0x10,0x10,0x10,0x10,0x00, 0x00,0x00,0x3F,0x02,0x02,0x02,0x02,0x00}},
{'I', {0x00,0x10,0x10,0xF0,0x10,0x10,0x00,0x00, 0x00,0x20,0x20,0x3F,0x20,0x20,0x00,0x00}},
{'L', {0x00,0x00,0xF0,0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x3F,0x20,0x20,0x20,0x20,0x20}},
{'R', {0x00,0xF0,0x10,0x10,0x10,0xE0,0x00,0x00, 0x00,0x3F,0x01,0x03,0x0F,0x38,0x20,0x00}},
{'T', {0x10,0x10,0x10,0xF0,0x10,0x10,0x10,0x00, 0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00}},
};
volatile uint8_t flag=0;
volatile int16_t rx_temp=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint8_t OLED_Write(const uint8_t *buf,uint16_t len)
{
if(HAL_I2C_Master_Transmit(&hi2c1,OLED,(uint8_t *)buf,len,10)!=HAL_OK){
HAL_I2C_DeInit(&hi2c1);      
MX_I2C1_Init();
return 0;}
return 1;
}
void send(uint8_t com)
{
uint8_t b[2]={0x00,com};
OLED_Write(b,2);
}
void send1(uint8_t com)
{
uint8_t sendbuf[2];
uint8_t b[2]={0x40,com};
OLED_Write(b,2);
}
void OLED_INIT(void)
{
send(0xAE);
send(0xD5);send(0x80);
send(0xA8);send(0x3F);
send(0xD3);send(0x00);
send(0x40);
send(0x8D);send(0x14);
send(0x20);send(0x00);
send(0xA1);
send(0xC8);
send(0xDA);send(0x12);
send(0x81);send(0xCF);
send(0xD9);send(0xF1);
send(0xDB);send(0x40);
send(0xA4);
send(0xA6);
send(0x2E);
send(0xAF); 
}
void OLED_CLEAR()
{
int i;
send(0x21);send(0x00);send(0x7F);
send(0x22);send(0x00);send(0x07);
for(i=0;i<1024;i++){send1(0x00);}
}
void OLED_Data(const uint8_t*d,uint16_t n)
{
uint8_t buf[17];
if(n>16)n=16;
buf[0]=0x40;
for(uint16_t i=0;i<n;i++)buf[i+1]=d[i];
OLED_Write(buf,(uint16_t)(n+1));
}
void OLED_ShowChar(uint8_t x,uint8_t y,char ch)
{
const uint8_t *col=0;
for(uint16_t i=0;i<sizeof(oled_cmd)/sizeof(oled_cmd[0]);i++)
if(oled_cmd[i].ch==ch)
{col=oled_cmd[i].col;
break;}
if(col==0) 
return;
send(0x21);send(x);send(x+7);   
send(0x22);send(y);send(y+1);      
OLED_Data(col,16);
}
void OLED_ShowString(uint8_t x,uint8_t y,const char*s)
{
while(*s&&x<=120)
{OLED_ShowChar(x,y,*s++);x+=8;}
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
  MX_CAN_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
can_filter();
HAL_Delay(50);
OLED_INIT();
OLED_CLEAR();
OLED_ShowString(0, 2, "T:     C  ");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
 {
if(flag==0x01){
int16_t v=rx_temp;
char line[17];
int neg=(v<0);
int a;
if(neg)a=-(int)v;
else a=(int)v;
sprintf(line, "T:%c%3d.%02dC", neg ? '-' : ' ', a / 100, a % 100);
OLED_ShowString(0,2,line);
flag=0;
}else 
if(flag==0xFF){
OLED_ShowString(0, 2, "FAIL      ");
flag=0;
}else{
flag=0;
}
static uint16_t rst_cnt=0;
if(++rst_cnt>=50){NVIC_SystemReset();rst_cnt=0;}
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  * @brief CAN Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 4;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_6TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = DISABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = DISABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN_Init 2 */

  /* USER CODE END CAN_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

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
