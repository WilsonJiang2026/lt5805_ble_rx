/*---------------------------------------------------------------------------------------------------------*/
/*                                                                                                         */
/* Copyright(c) NST Technology Limited Co.,Ltd. All rights reserved.                                       */
/*                                                                                                         */
/*---------------------------------------------------------------------------------------------------------*/


//***********************************************************************************************************
//  NST Technology Limited Co.,Ltd.
//  Website: http://www.nst-ic.com
//  E-Mail : peter.guo@nst-ic.com / ae@nst-ic.com
//  sales  : salesgroup@nst-ic.com
//  Date   : 2023年6月22日 05:12:22
//  Chip   : LT8960L + PY32F002B
//  Version: V1
//  Author : NST-Peter
//
// IIC_DAT  >>>  PB7
// IIC_CLK  >>>  PC1
//
// SWDIO    >>>  PB6
// SWCLK    >>>  PA2
// nRST     >>>  PC0
//
//                           LT5805A
//                   XTAL  1-|*\__/ |-20 ANTb
//                    PB4  2-|      |-19 ANTb
//                    PB3  3-|      |-18 VSS
//                    PB2  4-|      |-17 VDD
//                    PB1  5-|      |-16 PB6
//                    PB0  6-|      |-15 PB7
//                    PA1  7-|      |-14 PC0
//                    PA2  8-|      |-13 PA7
//                    PA3  9-|      |-12 PA6
//                    PA4 10-|______|-11 PA5
//***********************************************************************************************************
/*
PIN ASIGN

                     ------LT5805E----SSOP24-------
                    |01|ANTb                 VDD|20|
                    |02|ANT                  GND|19|
                    |03|GND                  PA4|18|
                    |04|XTAL                 PA3|17|
                    |05|PA5            SWCLK/PA2|16|
           UART1_RX |06|PA6                  PA1|15|
           UART1_TX |07|PA7                  PA0|14| KEY_1
                    |08|PC0                  PB0|13| KEY_2
                    |09|PB6/SWDIO            PB1|16| KEY_3
                    |10|PB5                  PB2|15| LED_1
                    |11|GND                  PB3|14| LED_2
                    |12|VDD                  PB4|13| LED_3
                     ------------------------------

Jlink PIN ASIGN         JLink Original
------                  --------
  VDD | V3V3           | VCC
  GND | GND            | SWDIO
  PA2 | SWCLK          | SWCLK
  PB6 | SWDIO          | GND
------                  --------

*/

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "LT8960Ldrv.h"
#include "oled.h"



unsigned char GEN;
unsigned char Work_mode;
uint8_t RF_DATA[64];
uint8_t TimeOver;
uint8_t Work;
uint8_t renew;

uint8_t ble_data[]={0X02, 0X25,  									//header
					0x06, 0x05, 0x04, 0x03, 0x02, 0x01,     //mac address
					0x02, 0x01, 0x1A,    										//flags
					0x03, 0x19, 0xc1, 0x03,   							//device
					0x08, 0x16, 0x11, 0x11, 0x11, 0xb0, 0xb0, 0xb0,0x00,   //uuid
					0x0E, 0x09, 0x4C, 0x54, 0x38, 0x39, 0x36, 0x30,0x4C,0x76,0x61,0x6C,0x3D,0x78,0x78, //name
				};
enum{
LOW=0, // 37
MID=24, //38
HIGH=78 //39
}ble_chanel;

uint16_t Counter;

const char hex2char[] = {
    '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
};

/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint8_t aTxBuffer[] = "UART Test";
uint8_t aRxBuffer[30];

uint8_t *TxBuff = NULL;
__IO uint16_t TxCount = 0;

uint8_t *RxBuff = NULL;
__IO uint16_t RxCount = 0;

/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void APP_SystemClockConfig(void);
static void APP_ConfigUsart(USART_TypeDef *USARTx,uint32_t bound);
static void APP_UsartTransmit(USART_TypeDef *USARTx, uint8_t *pData, uint16_t Size);
static void APP_UsartReceive(USART_TypeDef *USARTx, uint8_t *pData, uint16_t Size);
/**
  * @brief  GPIO配置函数
  * @param  无
  * @retval 无
  */
void userGPIO_Init(void)//====LL_GPIO_SetPinMode&LL_GPIO_SetPinPull
{
	LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
	LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOB);
	LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOC);

	//LED B2
	LL_GPIO_SetPinMode(GPIOB, GPIO_PIN_2, LL_GPIO_MODE_OUTPUT);
	LL_GPIO_SetPinMode(GPIOB, GPIO_PIN_3, LL_GPIO_MODE_OUTPUT);
	LL_GPIO_SetPinMode(GPIOB, GPIO_PIN_4, LL_GPIO_MODE_OUTPUT);

}
void Delay_us(unsigned int z)
{
  unsigned int x;
  for(x=z;x>0;x--)
  {
	  for(char y=0;y<2;y++)
		{
			__nop();
			__nop();
			__nop();
			//__nop();
			//__nop();
		}
  }
}
void Delay_ms(uint32_t ms)   //1.00MS  1S??0.17ms
{
__IO uint32_t  tmp = SysTick->CTRL;  /* Clear the COUNTFLAG first */
  uint32_t tmpDelay; /* MISRAC2012-Rule-17.8 */
  /* Add this code to indicate that local variable is not used */
  ((void)tmp);
  tmpDelay  = ms;
  /* Add a period to guaranty minimum wait */
  if (tmpDelay  < LL_MAX_DELAY)
  {
    tmpDelay ++;
  }

  while (tmpDelay  != 0U)
  {
    if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0U)
    {
      tmpDelay --;
    }
  }
}


/**
  * @brief  应用程序入口函数.
  * @param  无
  * @retval int
  */
int main(void)
{
	unsigned int i;
	unsigned char len,checksum;
	/* 配置系统时钟 */
	HAL_Init();

	userGPIO_Init();

	LT8960L_INIT();

	APP_ConfigUsart(USART1,UART_BaudRate);

	//Work定义程序要运行在发射还是接收
	Work=Work_Type;			//1:T  0:R

	//-----------------------------BleTx MODE----------------------------------------
	if(Work==4)
	{

		LT8960L_BLE_INIT();

		while(1)
		{
			if(GEN<Tx_Interval_mS)			continue;
			GEN=0;

			//Counter++;
/*
			ble_data[20]=Counter&0xff;
			ble_data[23]=Counter>>8;

			ble_data[37]=hex2char[(ble_data[20]&0xf0)>>4];
			ble_data[38]=hex2char[(ble_data[20]&0X0f)];
*/

			LT8960L_Tx_BLE_Data(ble_data,sizeof(ble_data),7);
			T1S_Count++;
			if(++TimeOver>(200/Tx_Interval_mS))
			{
				TimeOver=0;
				LED_CPL;
			}

			if(renew)
			{
				renew=0;
				OLED_ShowNum(12*8,2,T1S_value,3,16);
			}
		}
	}
	//-----------------------------BleRx MODE----------------------------------------
	if(Work==5)
	{
		LT8960L_BLE_INIT();
		while(1)
		{
		//	PIN14_SWAP;	//1us

			if(GEN==0)	continue;
			GEN=0;

			len = LT8960L_Rx_BLE_Data(RF_DATA,Packet_Length,7);
			if(len)
			{
				if((RF_DATA[15]==0x02&&(RF_DATA[16]==0x15)))	//app ctrl
				{
					static uint8_t olddata;
					if(olddata!=RF_DATA[19])
					{
						olddata=RF_DATA[19];

						if(RF_DATA[20]==0X01)
						{
							//"开"按钮
							//ON
							LED_ON;
							//printf("\n开 \r\n");
						}
						if(RF_DATA[20]==0X02)
						{
							//"关"按钮
							//OFF
							LED_OFF;
							//printf("\n关 \r\n");
						}
						if(RF_DATA[20]==0X03)
						{
							//"切换"按钮
							//Switch
							LED_CPL;
							//printf("\n切换 \r\n");
						}
					}
					//printf("\nRx from APP");
				}

				if(RF_DATA[2]==0x06 && RF_DATA[3]==0x05 && RF_DATA[4]==0x04 & RF_DATA[5]==0x03 && RF_DATA[6]==0x02 && RF_DATA[7]==0x01) //MAC = 0x010203040506
				{
					//printf("\nRx from Chip");
					//LED_CPL;
					PIN13_SWAP;
					T1S_Count++;
				}
				//------------ data ok
				//Todo:处理逻辑
			}

			if(renew)
			{
				renew=0;
				OLED_ShowNum(12*8,2,T1S_value,3,16);
			}
		}
	}
}

/**
  * @brief  系统时钟配置函数
  * @param  无
  * @retval 无
  */
static void APP_SystemClockConfig(void)
{
	/* 使能HSI */
	LL_RCC_HSI_Enable();
	while(LL_RCC_HSI_IsReady() != 1)
	{
	}

	/* 设置 AHB 分频*/
	LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);

	/* 配置HSISYS作为系统时钟源 */
	LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSISYS);
	while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSISYS)
	{
	}

	/* 设置 APB1 分频*/
	LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
	LL_Init1msTick(24000000);

	/* 更新系统时钟全局变量SystemCoreClock(也可以通过调用SystemCoreClockUpdate函数更新) */
	LL_SetSystemCoreClock(24000000);

}

//加入以下代码,支持printf函数,而不需要选择use MicroLIB
#if 0
#pragma import(__use_no_semihosting)
//标准库需要的支持函数
struct __FILE
{
	int handle;
	/* Whatever you require here. If the only file you are using is */
	/* standard output using printf() for debugging, no file handling */
	/* is required. */
};
/* FILE is typedef’ d in stdio.h. */
FILE __stdout;
//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
	x = x;
}
//重定义fputc函数
int fputc(int ch, FILE *f)
{
	while(!((USART1->SR)&(1<<7))){}
  USART1->DR=ch;
  return (ch);
}
#endif

/**
  * @brief  USART配置函数
  * @param  USARTx：USART模块，可以是USART1、USART2
  * @retval 无
  * PA7, PA6
  */
static void APP_ConfigUsart(USART_TypeDef *USARTx,uint32_t bound)
{
	/*使能时钟、初始化引脚*/
	if (USARTx == USART1)
	{
		/*使能GPIOA时钟*/
		LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
		/*使能USART1时钟*/
		LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_USART1);

		/*GPIOA配置*/
		LL_GPIO_InitTypeDef GPIO_InitStruct;
		/*选择2号引脚*/
		GPIO_InitStruct.Pin = LL_GPIO_PIN_7;
		/*选择复用模式*/
		GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
		/*选择输出速度*/
		GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
		/*选择输出模式*/
		GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
		/*选择上拉*/
		GPIO_InitStruct.Pull = LL_GPIO_PULL_UP;
		/*复用为USART1功能*/
		GPIO_InitStruct.Alternate = LL_GPIO_AF1_USART1;
		/*GPIOA初始化*/
		LL_GPIO_Init(GPIOA,&GPIO_InitStruct);

		/*选择3号引脚*/
		GPIO_InitStruct.Pin = LL_GPIO_PIN_6;
		/*复用为USART1功能*/
		GPIO_InitStruct.Alternate = LL_GPIO_AF1_USART1;
		/*GPIOA初始化*/
		LL_GPIO_Init(GPIOA,&GPIO_InitStruct);
	}

	/*配置USART功能*/
	LL_USART_InitTypeDef USART_InitStruct;
	/*设置波特率*/
	USART_InitStruct.BaudRate = bound;
	/*设置数据长度*/
	USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
	/*停止位*/
	USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
	/*设置校验位*/
	USART_InitStruct.Parity = LL_USART_PARITY_NONE;
	USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
	USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
	USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
	/*USART初始化*/
	LL_USART_Init(USARTx, &USART_InitStruct);

	/*配置为全双工异步模式*/
	LL_USART_ConfigAsyncMode(USARTx);

	/*使能UART模块*/
	LL_USART_Enable(USARTx);
}

/**
  * @brief  USART发送函数
  * @param  USARTx：USART模块，可以是USART1、USART2
  * @param  pData：发送缓冲区
  * @param  Size：发送缓冲区大小
  * @retval 无
  */
static void APP_UsartTransmit(USART_TypeDef *USARTx, uint8_t *pData, uint16_t Size)
{
	TxBuff = pData;
	TxCount = Size;

	/*发送数据*/
	while (TxCount > 0)
	{
		/* 等待TXE标志位置位 */
		while(LL_USART_IsActiveFlag_TXE(USARTx) != 1);
		/* 发送数据 */
		LL_USART_TransmitData8(USARTx, *TxBuff);
		TxBuff++;
		TxCount--;
	}

	/*等待TC标志位置位*/
	while(LL_USART_IsActiveFlag_TC(USARTx) != 1);
}


/**
  * @brief  USART接收函数
  * @param  USARTx：USART模块，可以是USART1、USART2
  * @param  pData：接收缓冲区
  * @param  Size：接收缓冲区大小
  * @retval 无
  */
static void APP_UsartReceive(USART_TypeDef *USARTx, uint8_t *pData, uint16_t Size)
{
	RxBuff = pData;
	RxCount = Size;

	/*接收数据*/
	while (RxCount > 0)
	{
		/* 等待RXNE标志位置位 */
		while(LL_USART_IsActiveFlag_RXNE(USARTx) != 1);
		/* 接收数据 */
		*RxBuff = LL_USART_ReceiveData8(USARTx);
		RxBuff++;
		RxCount--;
	}
}

/**
  * @brief  错误执行函数
  * @param  无
  * @retval 无
  */
void APP_ErrorHandler(void)
{
  /* 无限循环 */
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  输出产生断言错误的源文件名及行号
  * @param  file：源文件名指针
  * @param  line：发生断言错误的行号
  * @retval 无
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* 用户可以根据需要添加自己的打印信息,
     例如: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* 无限循环 */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
