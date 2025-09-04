

#include "common.h"


volatile ST_OPR 		stOPR;
volatile ST_GAS			stGAS[5];

volatile ST_SET 		stSET,stSETPREV;

//==============================================================================
//
//	INIT_Manager
//
//==============================================================================

void INIT_Manager(void)
{
	EEP_Read(0,(u8*)&stSET,sizeof(stSET));
	stSETPREV = stSET;		//READ 상태를 확인 후 초기화 할 때 dummy가 반영되지 않는 오류 해결

	if(stSET.init_code != INIT_CODE)
	{
		INIT_EEP_Proc();
	}

	stSETPREV = stSET;
}

void INIT_EEP_Proc(void)
{
	memset((u8*)&stSET,0,sizeof(stSET));

	stSET.init_code = INIT_CODE;
	stSET.ch = 1;
	//-----------------------------------
	stSET.hs_lv = 0;
	stSET.hs_hv = 0.966;		//황화수소 		(460nA ± 140nA)/ppm -> (0.00000046 * 300) * 7000
	stSET.hs_range = 300;
	//-----------------------------------
	stSET.co_lv = 0;
	stSET.co_hv = 0.98;			//일산화탄소 	( 70nA ±  20nA)/ppm -> (0.00000007 * 2000) * 7000
	stSET.co_range = 2000;
	//-----------------------------------
	stSET.o2_lv = 0;			//산소		회로 변경 91002 사용안함
	stSET.o2_hv = 0.408;		//산소
	stSET.o2_range = 20.9;
	//-----------------------------------
	stSET.mt_lv =  0;			//메탄 		메탄 5% -> 1%당  49 ± 5 mV => 센서 출력 245mV
	stSET.mt_hv =  -0.1225;		//메탄 		회로에 의해  1/2 값으로 나타난다.(주의 : -출력이 나온다 )
	stSET.mt_range = 100;
	//-----------------------------------
	stSET.th_ofs = 0;


	//-----------------------------------

	stOPR.eep_write = 1;

	while(stOPR.eep_write)								//테스트 중 라이트 생략
	{
		EEP_Manager();
	}
}

//==============================================================================
//
//	EEP_Manager
//
//==============================================================================
void EEP_Manager(void)
{
	u8 *p,*q;
	u8 chk = 0;
	u16 i;

	//------------------------------------------------------------------
	// 플래시 메모리 write 조건
	switch(stOPR.eep_write)
	{
	case 0:break;
	// 시간 할당
	case 1:
		stOPR.eep_dly1ms = 1000;									// 여러차례 저장하는 것을 방지 (1초동안 안정화)
		stOPR.eep_write = 2;
		break;
	// 시간 대기
	case 2:
		if(stOPR.eep_dly1ms) break;
		stOPR.eep_write = 3;
		break;
	case 3:
		if(stOPR.eep_dly1ms) break;									// 연속 데이터 처리 시 wait time으로 사용됨.

		p=(u8*)&stSETPREV;
		q=(u8*)&stSET;

		//----------------------------------------------------------
		for(i=0;i<sizeof(stSETPREV);i++)
		{
			if(p[i]!=q[i])
			{
				chk=1;
				//(i/8)*8 -> 연산순서로 인해 8로 나누고 다시 8로 곱하면 i값의 의미가  달라진다.
				memcpy(&p[(i/8)*8],&q[(i/8)*8],8);		// 데이터 그룹 복사 8byte씩 관리한다
				EEP_WP_L;
				delay_loop(10);
				EEP_Write((i/8)*8,&p[(i/8)*8],8);		// p[i]로 라이팅하는 이유는 stSET은 운영중에 값이 변경될 수 있다.(인터럽트에서)
				delay_loop(10);
				EEP_WP_H;
				stOPR.eep_dly1ms = 30; 		// re-write time 10ms
				break;
			}
		}
		if(chk==1) break;
		//----------------------------------------------------------

		// eeprom write 완료
		stOPR.eep_write = 0;
		break;
	default:break;
	}
	//------------------------------------------------------------------
}

//==============================================================================
//
//	EEPROM
//
//==============================================================================
int EEP_Write(u16 addr,u8 *buffer,u16 length)
{
	volatile HAL_StatusTypeDef status = HAL_OK;

	u8	dev_addr;
	u16 mem_addr;
	//--------------------------------------------------------------------------
	//datasheet : 0xa2(W),0xa3(R)
	//1010 A2 A1 A0 0

	dev_addr = 0xa2;
	mem_addr = addr;

	status = HAL_I2C_Mem_Write(&hi2c2,dev_addr,mem_addr, I2C_MEMADD_SIZE_8BIT,buffer,length,0x3000);

	/* Check the communication status */
	if(status != HAL_OK) return -1;

	return length;
}


int EEP_Read(u16 addr,u8 *buffer,u16 length)
{
	volatile HAL_StatusTypeDef status = HAL_OK;

	u8	dev_addr;
	u16 mem_addr;

	//--------------------------------------------------------------------------
	//datasheet : 0xa2(W),0xa3(R)
	//1010 A2 A1 A0 0

	dev_addr = 0xa2;
	mem_addr = addr;

	status = HAL_I2C_Mem_Read(&hi2c2,dev_addr,mem_addr, I2C_MEMADD_SIZE_8BIT,buffer,length,0x3000);

	/* Check the communication status */
	if(status != HAL_OK) return -1;

	return length;
}

//==============================================================================
//
// OPR_Manager
//
//==============================================================================

void OPR_Manager(void)
{

}

//==============================================================================
//
// TIMER_Manager
//
//==============================================================================

void TIMER_1msManager(void)
{
	stOPR.opr_1ms++;

	stOPR.base1_1ms++;
	stOPR.base2_1ms++;

	stOPR.sys_1ms++;

	stCOM485.isr_rx_byte_1ms++;
	if(stCOM485.txup_1ms) stCOM485.txup_1ms--;

	stADS1115.opr_1ms++;

	if(stOPR.eep_dly1ms) stOPR.eep_dly1ms--;


	if(stOPR.base1_1ms >= 10) 		TIMER_10msManager();
	if(stOPR.base2_1ms >= 1000) 	TIMER_1000msManager();
}


void TIMER_10msManager(void)
{
	stOPR.base1_1ms = 0;

	stOPR.test_1ms+=10;

	stCOM485.opr_1ms+=10;

	stOPR.blink_1ms+=10;


	if	(stOPR.blink_1ms < 250)
	{
		stOPR.blink_250 = 1;
		stOPR.blink_500 = 1;
	}
	else if	(stOPR.blink_1ms < 500)
	{
		stOPR.blink_250 = 0;
		stOPR.blink_500 = 1;
	}
	else if	(stOPR.blink_1ms < 750)
	{
		stOPR.blink_250 = 1;
		stOPR.blink_500 = 0;
	}
	else if	(stOPR.blink_1ms < 1000)
	{
		stOPR.blink_250 = 0;
		stOPR.blink_500 = 0;
	}
	else stOPR.blink_1ms = 0;
}


void TIMER_1000msManager(void)
{
	stOPR.base2_1ms = 0;

	stOPR.sen_1sec++;
}


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// * ADS1115 별도의 함수 구현
//   I2C2 사용
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// * AFE 별도의 함수 구현
//   I2C1 사용
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++


//==============================================================================
//
//	WAR_Manager
//
//==============================================================================
void WAR_Manager(void)
{
	if(stGAS[eGAS_HS].real >= 10000) stGAS[eGAS_HS].state = eGAS_STATE_NONE;
	else
	{
		if 		(stGAS[eGAS_HS].real >= stGAS[eGAS_HS].war2) stGAS[eGAS_HS].state = eGAS_STATE_WARNING2;
		else if	(stGAS[eGAS_HS].real >= stGAS[eGAS_HS].war1) stGAS[eGAS_HS].state = eGAS_STATE_WARNING1;
		else	 											 stGAS[eGAS_HS].state = eGAS_STATE_NONE;
	}

	if(stGAS[eGAS_CO].real >= 10000) stGAS[eGAS_CO].state = eGAS_STATE_NONE;
	else
	{
		if 		(stGAS[eGAS_CO].real >= stGAS[eGAS_CO].war2) stGAS[eGAS_CO].state = eGAS_STATE_WARNING2;
		else if	(stGAS[eGAS_CO].real >= stGAS[eGAS_CO].war1) stGAS[eGAS_CO].state = eGAS_STATE_WARNING1;
		else	 											 stGAS[eGAS_CO].state = eGAS_STATE_NONE;
	}

	if(stGAS[eGAS_O2].real >= 10000) stGAS[eGAS_O2].state = eGAS_STATE_NONE;
	else
	{
		// 산소는 수치가 낮을 수록 경고
		if 		(stGAS[eGAS_O2].real <= stGAS[eGAS_O2].war2) stGAS[eGAS_O2].state = eGAS_STATE_WARNING2;
		else if	(stGAS[eGAS_O2].real <= stGAS[eGAS_O2].war1) stGAS[eGAS_O2].state = eGAS_STATE_WARNING1;
		else	 											 stGAS[eGAS_O2].state = eGAS_STATE_NONE;
	}

	if(stGAS[eGAS_MT].real >= 10000) stGAS[eGAS_MT].state = eGAS_STATE_NONE;
	else
	{
		if 		(stGAS[eGAS_MT].real >= stGAS[eGAS_MT].war2) stGAS[eGAS_MT].state = eGAS_STATE_WARNING2;
		else if	(stGAS[eGAS_MT].real >= stGAS[eGAS_MT].war1) stGAS[eGAS_MT].state = eGAS_STATE_WARNING1;
		else	 											 stGAS[eGAS_MT].state = eGAS_STATE_NONE;
	}
}

//==============================================================================
//
//	LED_Manager
//
//==============================================================================
//#define	SYS_LED_L				HAL_GPIO_WritePin(SYS_LED_GPIO_Port,SYS_LED_Pin,GPIO_PIN_RESET)
//#define	SYS_LED_H				HAL_GPIO_WritePin(SYS_LED_GPIO_Port,SYS_LED_Pin,GPIO_PIN_SET)
//#define	LED1_GRN_L				HAL_GPIO_WritePin(LED1_GRN_GPIO_Port,LED1_GRN_Pin,GPIO_PIN_RESET)
//#define	LED1_GRN_H				HAL_GPIO_WritePin(LED1_GRN_GPIO_Port,LED1_GRN_Pin,GPIO_PIN_SET)
//#define	LED1_RED_L				HAL_GPIO_WritePin(LED1_RED_GPIO_Port,LED1_RED_Pin,GPIO_PIN_RESET)
//#define	LED1_RED_H				HAL_GPIO_WritePin(LED1_RED_GPIO_Port,LED1_RED_Pin,GPIO_PIN_SET)
//#define	LED2_GRN_L				HAL_GPIO_WritePin(LED2_GRN_GPIO_Port,LED2_GRN_Pin,GPIO_PIN_RESET)
//#define	LED2_GRN_H				HAL_GPIO_WritePin(LED2_GRN_GPIO_Port,LED2_GRN_Pin,GPIO_PIN_SET)
//#define	LED2_RED_L				HAL_GPIO_WritePin(LED2_RED_GPIO_Port,LED2_RED_Pin,GPIO_PIN_RESET)
//#define	LED2_RED_H				HAL_GPIO_WritePin(LED2_RED_GPIO_Port,LED2_RED_Pin,GPIO_PIN_SET)

void LED_Manager(void)
{
	//------------------------------------------------
	stOPR.led_sys_on = 0;		// 전류 소모
	//------------------------------------------------

	LED1_Proc();
	LED2_Proc();
	//------------------------------------------------
//	stOPR.led1_red_on = 1;
//	stOPR.led2_grn_on = 1;
//	stOPR.led2_red_on = 1;

	// *****************************************
	(stOPR.led_sys_on)?SYS_LED_L:SYS_LED_H;
	(stOPR.led1_grn_on)?LED1_GRN_L:LED1_GRN_H;
	(stOPR.led1_red_on)?LED1_RED_L:LED1_RED_H;
	(stOPR.led2_grn_on)?LED2_GRN_L:LED2_GRN_H;
	(stOPR.led2_red_on)?LED2_RED_L:LED2_RED_H;
	// *****************************************
}

void LED1_Proc(void)
{
	//경고 LED
	if(stOPR.sen_init == 0)
	{
		stOPR.led1_red_on = 0;
		stOPR.led1_grn_on = 0;
	}
	else
	{
		if(	stGAS[eGAS_HS].state == eGAS_STATE_WARNING2 ||
			stGAS[eGAS_CO].state == eGAS_STATE_WARNING2 ||
			stGAS[eGAS_O2].state == eGAS_STATE_WARNING2 ||
			stGAS[eGAS_MT].state == eGAS_STATE_WARNING2 )
		{
			stOPR.led1_grn_on = 0;
			if(stOPR.blink_500)	stOPR.led1_red_on = 1;
			else 				stOPR.led1_red_on = 0;
		}
		else if(stGAS[eGAS_HS].state == eGAS_STATE_WARNING1 ||
				stGAS[eGAS_CO].state == eGAS_STATE_WARNING1 ||
				stGAS[eGAS_O2].state == eGAS_STATE_WARNING1 ||
				stGAS[eGAS_MT].state == eGAS_STATE_WARNING1 )
		{
			stOPR.led1_grn_on = 0;
			stOPR.led1_red_on = 1;
		}
		else
		{
			stOPR.led1_grn_on = 0;
			stOPR.led1_red_on = 0;
		}
	}
}

void LED2_Proc(void)
{
	//전원 LED
	if(stOPR.sen_init == 0)
	{
		stOPR.led2_red_on = 0;
		if(stOPR.blink_500)	stOPR.led2_grn_on = 1;
		else 				stOPR.led2_grn_on = 0;
	}
	else
	{
		stOPR.led2_red_on = 0;
		stOPR.led2_grn_on = 1;
	}

//  추후 필터 점멸
//	if(stOPR.blink_500)	stOPR.led2_grn_on = 1;
//	else 				stOPR.led2_grn_on = 0;
}

//==============================================================================
//
//
// * CALLBACK FUNTION
//
//
//==============================================================================

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	u8 dummy = 0;


	if(huart->Instance == USART1)		// RS485
	{
		dummy = stCOM485.isr_rx_dummy;

		switch (stCOM485.isr_rx_seq)
		{
		case eISR_COM_RX_READY:
			if(dummy != '>') break;					// 485 tx rx 변경중에 데이터 수신 가능성 있음.

			stCOM485.isr_rx_cnt = 0;
			stCOM485.isr_rx_seq = eISR_COM_RX_START;
			//break;
		case eISR_COM_RX_START:
			stCOM485.isr_rx_byte_1ms = 0;
			unCOM485RX.buf[stCOM485.isr_rx_cnt] = dummy;
			if (++stCOM485.isr_rx_cnt >= sizeof(unCOM485RX.buf)) {
				stCOM485.isr_rx_seq= eISR_COM_RX_END;
			}
			break;
		default:
			break;
		}

		HAL_UART_Receive_IT(&huart1, (uint8_t*) &stCOM485.isr_rx_dummy,
				sizeof(stCOM485.isr_rx_dummy));
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance==TIM1)
	{
		TIMER_1msManager();
	}
}




