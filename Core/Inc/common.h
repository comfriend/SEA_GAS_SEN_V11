
#ifndef __COMMON_H
#define __COMMON_H

#include "stm32f1xx_hal.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

//----------------------------------------------------------
typedef	signed char				s8;
typedef signed short			s16;
typedef signed int				s32;
typedef signed long long		s64;

typedef unsigned char			u8;
typedef unsigned short			u16;
typedef unsigned int			u32;
typedef unsigned long long		u64;

typedef union
{
	u8 byte;
	struct
	{
		u8 	b0 : 1,
		   	b1 : 1,
			b2 : 1,
			b3 : 1,
			b4 : 1,
			b5 : 1,
			b6 : 1,
			b7 : 1;
	}BIT;
}UN_BYTE;


typedef union
{
	u16 word;
	struct
	{
		u8 	byte0;
		u8 	byte1;
	}BYTE;
}UN_WORD;

typedef union
{
	u32 dWord;
	float f;
	struct
	{
		u16	word0;
		u16 word1;
	}WORD;
	struct
	{
		u8 	byte0;
		u8 	byte1;
		u8 	byte2;
		u8 	byte3;
	}BYTE;
}UN_DWORD;
//----------------------------------------------------------
//@ user include
#include "main.h"

//----------------------------------------------------------
#include "com485.h"
#include "ads1115.h"
#include "lmp91002.h"
//----------------------------------------------------------
//@ user defines
/*


*/

//------------------------------------------------------------------------------
//# ADC
//#define ADC_TEMP_Pin GPIO_PIN_0
//#define ADC_TEMP_GPIO_Port GPIOA


//# ADS1115
//#define RDY_HC_Pin GPIO_PIN_12
//#define RDY_HC_GPIO_Port GPIOB
//#define RDY_OC_Pin GPIO_PIN_13
//#define RDY_OC_GPIO_Port GPIOB

//------------------------------------------------------------------------------
//# COM
//#define RS485_DIR_Pin GPIO_PIN_8
//#define RS485_DIR_GPIO_Port GPIOA
//#define RS485_TX_Pin GPIO_PIN_9
//#define RS485_TX_GPIO_Port GPIOA
//#define RS485_RX_Pin GPIO_PIN_10
//#define RS485_RX_GPIO_Port GPIOA

#define	RS485_DIR_L					HAL_GPIO_WritePin(RS485_DIR_GPIO_Port,RS485_DIR_Pin,GPIO_PIN_RESET)
#define	RS485_DIR_H					HAL_GPIO_WritePin(RS485_DIR_GPIO_Port,RS485_DIR_Pin,GPIO_PIN_SET)

//------------------------------------------------------------------------------
//# I2C
//-I2C1
//#define ADC_I2C_SCL_Pin GPIO_PIN_10
//#define ADC_I2C_SCL_GPIO_Port GPIOB
//#define ADC_I2C_SDA_Pin GPIO_PIN_11
//#define ADC_I2C_SDA_GPIO_Port GPIOB
#define EEP_WP_Pin GPIO_PIN_14
#define EEP_WP_GPIO_Port GPIOB

#define	EEP_WP_L				HAL_GPIO_WritePin(EEP_WP_GPIO_Port,EEP_WP_Pin,GPIO_PIN_RESET)
#define	EEP_WP_H				HAL_GPIO_WritePin(EEP_WP_GPIO_Port,EEP_WP_Pin,GPIO_PIN_SET)


//-I2C2
//#define AFE_I2C_SCL_Pin GPIO_PIN_6
//#define AFE_I2C_SCL_GPIO_Port GPIOB
//#define AFE_I2C_SDA_Pin GPIO_PIN_7
//#define AFE_I2C_SDA_GPIO_Port GPIOB

//------------------------------------------------------------------------------
//# SENSOR
//#define H2S_MEMB_Pin GPIO_PIN_0
//#define H2S_MEMB_GPIO_Port GPIOB
//#define CO_MEMB_Pin GPIO_PIN_1
//#define CO_MEMB_GPIO_Port GPIOB
//#define O2_MEMB_Pin GPIO_PIN_2
//#define O2_MEMB_GPIO_Port GPIOB

#define	HS_MEMB_L				HAL_GPIO_WritePin(H2S_MEMB_GPIO_Port,H2S_MEMB_Pin,GPIO_PIN_RESET)
#define	HS_MEMB_H				HAL_GPIO_WritePin(H2S_MEMB_GPIO_Port,H2S_MEMB_Pin,GPIO_PIN_SET)
#define	CO_MEMB_L				HAL_GPIO_WritePin(CO_MEMB_GPIO_Port,CO_MEMB_Pin,GPIO_PIN_RESET)
#define	CO_MEMB_H				HAL_GPIO_WritePin(CO_MEMB_GPIO_Port,CO_MEMB_Pin,GPIO_PIN_SET)
#define	O2_MEMB_L				HAL_GPIO_WritePin(O2_MEMB_GPIO_Port,O2_MEMB_Pin,GPIO_PIN_RESET)
#define	O2_MEMB_H				HAL_GPIO_WritePin(O2_MEMB_GPIO_Port,O2_MEMB_Pin,GPIO_PIN_SET)

//------------------------------------------------------------------------------
//# LED
//#define SYS_LED_Pin GPIO_PIN_1
//#define SYS_LED_GPIO_Port GPIOA
//#define LED1_GRN_Pin GPIO_PIN_4
//#define LED1_GRN_GPIO_Port GPIOA
//#define LED1_RED_Pin GPIO_PIN_5
//#define LED1_RED_GPIO_Port GPIOA
//#define LED2_GRN_Pin GPIO_PIN_6
//#define LED2_GRN_GPIO_Port GPIOA
//#define LED2_RED_Pin GPIO_PIN_7
//#define LED2_RED_GPIO_Port GPIOA

#define	SYS_LED_L				HAL_GPIO_WritePin(SYS_LED_GPIO_Port,SYS_LED_Pin,GPIO_PIN_RESET)
#define	SYS_LED_H				HAL_GPIO_WritePin(SYS_LED_GPIO_Port,SYS_LED_Pin,GPIO_PIN_SET)
#define	LED1_GRN_L				HAL_GPIO_WritePin(LED1_GRN_GPIO_Port,LED1_GRN_Pin,GPIO_PIN_RESET)
#define	LED1_GRN_H				HAL_GPIO_WritePin(LED1_GRN_GPIO_Port,LED1_GRN_Pin,GPIO_PIN_SET)
#define	LED1_RED_L				HAL_GPIO_WritePin(LED1_RED_GPIO_Port,LED1_RED_Pin,GPIO_PIN_RESET)
#define	LED1_RED_H				HAL_GPIO_WritePin(LED1_RED_GPIO_Port,LED1_RED_Pin,GPIO_PIN_SET)
#define	LED2_GRN_L				HAL_GPIO_WritePin(LED2_GRN_GPIO_Port,LED2_GRN_Pin,GPIO_PIN_RESET)
#define	LED2_GRN_H				HAL_GPIO_WritePin(LED2_GRN_GPIO_Port,LED2_GRN_Pin,GPIO_PIN_SET)
#define	LED2_RED_L				HAL_GPIO_WritePin(LED2_RED_GPIO_Port,LED2_RED_Pin,GPIO_PIN_RESET)
#define	LED2_RED_H				HAL_GPIO_WritePin(LED2_RED_GPIO_Port,LED2_RED_Pin,GPIO_PIN_SET)

//==============================================================================
// * STM32F HAL관련 정의
//extern ADC_HandleTypeDef 	hadc1;


extern UART_HandleTypeDef 	huart1;
extern UART_HandleTypeDef 	huart2;

extern TIM_HandleTypeDef 	htim1;

extern I2C_HandleTypeDef	hi2c1;	//afe
extern I2C_HandleTypeDef	hi2c2;	//adc,eeprom

extern void Error_Handler(void);

//==============================================================================
// * USER define

//#define EEP_ADDR_INIT			0xf0
//#define EEP_ADDR_RTD1_00		0x10
//#define EEP_ADDR_RTD1_50		0x20
//#define EEP_ADDR_RTD2_00		0x30
//#define EEP_ADDR_RTD2_50		0x40
//#define EEP_ADDR_RTD1_GAIN	0x50
//#define EEP_ADDR_RTD2_GAIN	0x60
//#define EEP_ADDR_RTD1_OFFSET	0x70
//#define EEP_ADDR_RTD2_OFFSET	0x80

//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// 공통 uart
#define		COMM_TX_TIMEOUT 	3000

enum
{
	eCOM_RX_INIT,
	eCOM_RX_WAIT,
	eCOM_RX_END
};

enum
{
	eISR_COM_RX_STOP,
	eISR_COM_RX_READY,
	eISR_COM_RX_START,
	eISR_COM_RX_END
};

//---------------------------------------------------------------------------

enum
{
	eOPR_MODE_INIT,		//LOGIN
	eOPR_MODE_PROTO,	//PROTOCOL
};

#define	ADC_SAMPLE_SIZE	50

typedef struct
{
	u16 eep_init_code;

	u16 sys_1ms;
	u16 base1_1ms;
	u16 base2_1ms;
	u16 opr_1ms;
	u16 disp_1ms;

	u8	eep_write;
	u16 eep_dly1ms;

	u8 	test_cnt;
	u16 test_1ms;

	u8 	sen_init;
	u16 sen_1sec;

	u16 blink_1ms;
	u8 blink_250;
	u8 blink_500;

	u8 led_sys_on;
	u8 led1_grn_on;
	u8 led1_red_on;
	u8 led2_grn_on;
	u8 led2_red_on;
}__attribute__((__packed__)) ST_OPR;
extern volatile ST_OPR stOPR;

//---------------------------------------------------------------------------

enum
{
	eGAS_HS,
	eGAS_CO,
	eGAS_O2,
	eGAS_MT,		// 측정방식이 다름
	eGAS_TH,		// 측정방식이 다름
};


enum
{
	eGAS_STATE_NONE,
	eGAS_STATE_WARNING1,
	eGAS_STATE_WARNING2,
};

typedef struct
{
	float volt;
	s16	adc;
	s16	real;
	s16	war1;
	s16	war2;
	u8 state;
}ST_GAS;
extern	volatile ST_GAS	stGAS[5];

//---------------------------------------------------------------------------

typedef struct
{
	u16 sample[3][8];
	u16 dma_buf[3];
	u16 val[3];
 	u8	ch;
	u16 ms1;

}ST_ADC;
extern volatile ST_ADC stADC;

//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
#define INIT_CODE				0x1144


//u16 dummy0;u16 dummy0;
typedef struct
{
	// * 주의사항 8byte 그룹으로 변수를 사용하고 8byte로 떨이지지 않을 경우 dummy로 8byte를 맞춘다.(dummy는 0으로 유지)
	//-----------------------------------
	//16bit 데이터 총 256바이트사용		총 128개
	u16 init_code;
	u16 ch;						//ch
	u16 res1;					//res
	u16 res2;					//res
	//-----------------------------------
	float hs_lv;				//황화수소 		low  volt
	float hs_hv;				//황화수소 		high volt

	float hs_range;				//황화수소 		high - low 의 환산 range
	float co_lv;				//일산화탄소 	low  volt

	float co_hv;				//일산화탄소 	high volt
	float co_range;				//일산화탄소	high - low 의 환산 range

	float o2_lv;				//산소 		low  volt 설정데이터 값을 양수로 변환 후 사용한다.
	float o2_hv;				//산소 		high volt 설정데이터 값을 양수로 변환 후 사용한다.

	float o2_range;				//산소		high - low 의 환산 range
	float mt_lv;				//가연성센서 	low  volt

	float mt_hv;				//가연성센서	high volt
	float mt_range;				//가연성센서	high - low 의 환산 range
	//-----------------------------------
	s16	  th_ofs;				//온도 offset
	u16   dummy1;				//res
	u16   dummy2;				//res
	u16   dummy3;				//res
	//-----------------------------------
	u16	  dummy4;				//res
	u16   dummy5;				//res
	u16   dummy6;				//res
	u16   dummy7;				//res
	//---------------------------------------------
}__attribute__((__packed__)) ST_SET;
extern volatile ST_SET stSET,stSETPREV;
//-----------------------------------------------------------------------------




//-----------------------------------------------------------------------------

__STATIC_INLINE void delay_loop(volatile uint32_t microseconds)
{
  /* Go to number of cycles for system */
  microseconds *= (SystemCoreClock / 1000000);

  /* Delay till end */
  while (microseconds--);
}

void KEY_Manager(void);
void OPR_Manager(void);
void LED_Manager(void);
void LED1_Proc(void);
void LED2_Proc(void);
void WAR_Manager(void);


void TIMER_1msManager(void);
void TIMER_10msManager(void);
void TIMER_1000msManager(void);


void INIT_Manager(void);

int EEP_Write(u16 addr,u8 *buffer,u16 length);
int EEP_Read(u16 addr,u8 *buffer,u16 length);
void INIT_EEP_Proc(void);
void EEP_Manager(void);

#endif
