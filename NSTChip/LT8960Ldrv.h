#ifndef __LT8960Ldrv_H
#define __LT8960Ldrv_H

#include "main.h"
//LT8960L硬件脚位连接和控制
//CLK输出1/0   DAT输出1/0    DAT电平状态读取  DAT输入输出方向

// IIC_CLK  >>>  PC1
// IIC_DAT  >>>  PB7

///////////////////////////////////////////////////////////////////////////////
#define LT8960L_CLK_H           GPIOC->BSRR = GPIO_PIN_1
#define LT8960L_CLK_L           GPIOC->BRR = GPIO_PIN_1

#define LT8960L_DAT_H           GPIOB->BSRR = GPIO_PIN_7
#define LT8960L_DAT_L           GPIOB->BRR = GPIO_PIN_7
#define LT8960L_DAT_read        (GPIOB->IDR  & GPIO_PIN_7)

#define LT8960L_DAT_Input()			LT8960L_DAT_InputMode()
#define LT8960L_DAT_Output()		LT8960L_DAT_OutputMode()

//#define Slow_Clock	//LT8960L与MCU低速通讯
#define LED_ON     GPIOB->BSRR= GPIO_PIN_2// PB2
#define LED_OFF    GPIOB->BRR = GPIO_PIN_2// PB2
#define LED_CPL    (GPIOB->ODR&GPIO_PIN_2)?(GPIOB->BRR=GPIO_PIN_2):(GPIOB->BSRR = GPIO_PIN_2)

//PB4
#define	PIN13_HIGH	GPIOB->BSRR= GPIO_PIN_4
#define	PIN13_LOW	GPIOB->BRR = GPIO_PIN_4
#define	PIN13_SWAP	(GPIOB->ODR&GPIO_PIN_4)?(GPIOB->BRR=GPIO_PIN_4):(GPIOB->BSRR = GPIO_PIN_4)

//PB3
#define	PIN14_HIGH	GPIOB->BSRR= GPIO_PIN_3
#define	PIN14_LOW	GPIOB->BRR = GPIO_PIN_3
#define	PIN14_SWAP	(GPIOB->ODR&GPIO_PIN_3)?(GPIOB->BRR=GPIO_PIN_3):(GPIOB->BSRR = GPIO_PIN_3)

//PB2
#define	PIN15_HIGH	GPIOB->BSRR= GPIO_PIN_2
#define	PIN15_LOW	GPIOB->BRR = GPIO_PIN_2
#define	PIN15_SWAP	(GPIOB->ODR&GPIO_PIN_2)?(GPIOB->BRR=GPIO_PIN_2):(GPIOB->BSRR = GPIO_PIN_2)


///////////////////////////////////////////////////////////////////////////////
//                  根据用户应用，以下部分可能需要修改                       //
///////////////////////////////////////////////////////////////////////////////
//发射功率设置
#define RF_Power					LT8960L_7dBm

//通讯频点
#define RadioFrequency_user			2478
#define Test_Channel				RadioFrequency_user-2402

//发包长度 最大63Byte
#define Packet_Length				12   //Byte

//发包间隔
#define Tx_Interval_mS				10	 //mS

//模式设置
#define Work_Type					5   //1=Tx 0=Rx 2=单载波 3=休眠与唤醒 4=BLETx  5=BLERx

//速率设置
//#define Air_rate_1M
//#define Air_rate_250K
//#define Air_rate_125K
#define Air_rate_62K5

//通讯同步字
#define SyncWord					0x03,0x80,0x5A,0x5A
//*************************************
//变量与函数声明部分 不建议修改

#define LT8960L_7dBm				0x7830
#define LT8960L_6dBm				0X7930
#define LT8960L_5dBm				0X7A30
#define LT8960L_3_4dBm				0X7B30
#define LT8960L_0_2dBm				0X7C30
#define LT8960L_n1_5dBm				0X7D30
#define LT8960L_n4dBm				0X7E30
#define LT8960L_n7dBm				0X7F30
#define LT8960L_n9dBm				0X3F30
#define LT8960L_n13dBm				0X3FB0
#define LT8960L_n19dBm				0X3FC0

#define UART_BaudRate				115200

extern unsigned char LT8960L_RegH,LT8960L_RegL;


void  LT8960L_ack(void);
void  LT8960L_start(void);
void  LT8960L_Send_Byte(unsigned char reg);
void  LT8960L_stop(void);
void  LT8960L_WriteReg(unsigned char reg, unsigned char H, unsigned char L);
void  LT8960L_ReadReg(unsigned char reg);
void  LT8960L_Carrier_Wave(unsigned char FreqChannel);
void  LT8960L_Sleep(void);
void  LT8960L_Wakeup(void);
unsigned char LT8960L_GetPKT(void);
void  LT8960L_INIT(void);
void LT8960L_BLE_INIT(void);

unsigned char LT8960L_OpenRx(unsigned char FreqChannel);

void  LT8960L_TxData(unsigned char FreqChannel,unsigned char *pBuf,unsigned char length);
unsigned char LT8960L_RxData(unsigned char FreqChannel,unsigned char *pBuf,unsigned char length);
void LT8960L_Tx_BLE_Data(unsigned char *pBuf,unsigned char length,unsigned char ChannelEnable);
unsigned char LT8960L_Rx_BLE_Data(unsigned char *pBuf,unsigned char length,unsigned char ChannelEnable);

void  Delay_us(unsigned int z);
void  Delay_ms(unsigned int  ms);
#endif
