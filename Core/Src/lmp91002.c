
#include "common.h"

volatile ST_LMP91002	stLMP91002;

//--------------------------------------------------
//		VREF			RTIA			FET
//--------------------------------------------------
//HS	20%(00)		 14K ohm(100)	DISABLE(0)
//CO	20%(00)		 14K ohm(100)	DISABLE(0)
//O2	67%(10)		350K ohm(111)	DISABLE(0)
//MT	-				-				-
//--------------------------------------------------

//#define	H2S_MEMB_L				HAL_GPIO_WritePin(H2S_MEMB_GPIO_Port,H2S_MEMB_Pin,GPIO_PIN_RESET)
//#define	H2S_MEMB_H				HAL_GPIO_WritePin(H2S_MEMB_GPIO_Port,H2S_MEMB_Pin,GPIO_PIN_SET)
//#define	CO_MEMB_L				HAL_GPIO_WritePin(CO_MEMB_GPIO_Port,CO_MEMB_Pin,GPIO_PIN_RESET)
//#define	CO_MEMB_H				HAL_GPIO_WritePin(CO_MEMB_GPIO_Port,CO_MEMB_Pin,GPIO_PIN_SET)
//#define	O2_MEMB_L				HAL_GPIO_WritePin(O2_MEMB_GPIO_Port,O2_MEMB_Pin,GPIO_PIN_RESET)
//#define	O2_MEMB_H				HAL_GPIO_WritePin(O2_MEMB_GPIO_Port,O2_MEMB_Pin,GPIO_PIN_SET)


//example
//#define TI_LMP91000_TIACN_REG_VALUE                    (0x10)                  /* TIA_GAIN = 14kohm, RLOAD = 10ohm  */
//#define TI_LMP91000_TIACN_REG_VALUE                    (0x0C)                  /* TIA_GAIN = 7kohm, RLOAD = 10ohm  */
//#define TI_LMP91000_REFCN_REG_VALUE                    (0xC0)                  /* External Ref, INT_Z 67%, 0% bias  */
//#define TI_LMP91000_MODECN_REG_VALUE                   (0x03)                  /* 3lead  */

void LMP91002_Manager(void)
{
	static u8 m_ch 	= 0;


	switch(m_ch)
	{
	case eLMP91002_HS:	LMP91002_HS_Proc(); m_ch++; break;
	case eLMP91002_CO:	LMP91002_CO_Proc(); m_ch++; break;
	case eLMP91002_O2:	LMP91002_O2_Proc(); m_ch++; break;				//tia를 많이 내린상태
	case eLMP91002_MT:	LMP91002_MT_Proc(); m_ch=0; break;
	}
}

void LMP91002_HS_Proc(void)
{
	u8	tx_buf[2]={0};
	u8	rx_buf[2]={0};

	if(stLMP91002.hs_ready == 1)
	{

	}
	else
	{
		HS_MEMB_L;
		delay_loop(1);

		//--------------------------------------------------------------------
		// 상태 체크
		tx_buf[0]=LMP91000_STATUS_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]==LMP91000_NOT_READY){HS_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		// write-unlock
//		// 현재상태 확인(정상확인)
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		tx_buf[1]=LMP91000_WRITE_UNLOCK;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]!=LMP91000_WRITE_UNLOCK){HS_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// TIACN_REG	: 	7K ohm(011)		bit4-bit2
		//				:	0000 1100
		tx_buf[0]=LMP91000_TIACN_REG;
		tx_buf[1]=(0x03)<<2;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_TIACN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){HS_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// REFCN_REG	: 	bit7-ref_source(0-internal),bit6~5-int_z(00-20%),bit4-0,bit3~0-diagnostic(0000)
		//				:	0000 0000
		tx_buf[0]=LMP91000_REFCN_REG;
		tx_buf[1]=0x00;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_REFCN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){HS_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// MODECN_REG	: 	bit7-fet_short(0-disable),bit6~3-0,bit2~0-cell(011)
		//				:	0000 0011
		tx_buf[0]=LMP91000_MODECN_REG;
		tx_buf[1]=0x03;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_MODECN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){HS_MEMB_H; return;}
		//--------------------------------------------------------------------



		//--------------------------------------------------------------------
		// write-lock
//		// 현재상태 확인(정상확인)
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		tx_buf[1]=LMP91000_WRITE_LOCK;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]!=LMP91000_WRITE_LOCK){HS_MEMB_H; return;}
		//--------------------------------------------------------------------

		delay_loop(1);
		HS_MEMB_H;

		stLMP91002.hs_ready=1;		//setting 완료
	}
}

void LMP91002_CO_Proc(void)
{
	u8	tx_buf[2]={0};
	u8	rx_buf[2]={0};

	if(stLMP91002.co_ready == 1)
	{

	}
	else
	{
		CO_MEMB_L;
		delay_loop(1);

		//--------------------------------------------------------------------
		// 상태 체크
		tx_buf[0]=LMP91000_STATUS_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]==LMP91000_NOT_READY){CO_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		// write-unlock
//		// 현재상태 확인(정상확인)
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		tx_buf[1]=LMP91000_WRITE_UNLOCK;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]!=LMP91000_WRITE_UNLOCK){CO_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// TIACN_REG	: 	7K ohm(011)		bit4-bit2
		//				:	0000 1100
		tx_buf[0]=LMP91000_TIACN_REG;
		tx_buf[1]=(0x03)<<2;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_TIACN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){CO_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// REFCN_REG	: 	bit7-ref_source(0-internal),bit6~5-int_z(00-20%),bit4-0,bit3~0-diagnostic(0000)
		//				:	0000 0000
		tx_buf[0]=LMP91000_REFCN_REG;
		tx_buf[1]=0x00;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_REFCN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){CO_MEMB_H; return;}
		//--------------------------------------------------------------------


		//--------------------------------------------------------------------
		//--------------------------------------------------
		//		VREF			RTIA			FET
		//--------------------------------------------------
		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
		//O2	67%(10)		14K ohm(100)	DISABLE(0)
		//MT	-				-				-
		//--------------------------------------------------

		// MODECN_REG	: 	bit7-fet_short(0-disable),bit6~3-0,bit2~0-cell(011)
		//				:	0000 0011
		tx_buf[0]=LMP91000_MODECN_REG;
		tx_buf[1]=0x03;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_MODECN_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		// tx_data == rx_data
		if(tx_buf[1]!=rx_buf[0]){CO_MEMB_H; return;}
		//--------------------------------------------------------------------



		//--------------------------------------------------------------------
		// write-lock
//		// 현재상태 확인(정상확인)
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		tx_buf[1]=LMP91000_WRITE_LOCK;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
		__NOP();

		tx_buf[0]=LMP91000_LOCK_REG;
		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);

		if(rx_buf[0]!=LMP91000_WRITE_LOCK){CO_MEMB_H; return;}
		//--------------------------------------------------------------------

		delay_loop(1);
		CO_MEMB_H;

		stLMP91002.co_ready=1;		//setting 완료
	}
}

void LMP91002_O2_Proc(void)
{
	stLMP91002.o2_ready=1;			//91002 사용안함



//	u8	tx_buf[2]={0};
//	u8	rx_buf[2]={0};
//
//	if(stLMP91002.o2_ready == 1)
//	{
//
//	}
//	else
//	{
//		O2_MEMB_L;
//		delay_loop(1);
//
//		//--------------------------------------------------------------------
//		// 상태 체크
//		tx_buf[0]=LMP91000_STATUS_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		if(rx_buf[0]==LMP91000_NOT_READY){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//
//		//--------------------------------------------------------------------
//		// write-unlock
////		// 현재상태 확인(정상확인)
////		tx_buf[0]=LMP91000_LOCK_REG;
////		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
////		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
////		__NOP();
//
//		tx_buf[0]=LMP91000_LOCK_REG;
//		tx_buf[1]=LMP91000_WRITE_UNLOCK;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
//		__NOP();
//
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		if(rx_buf[0]!=LMP91000_WRITE_UNLOCK){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//
//		//--------------------------------------------------------------------
//		//--------------------------------------------------
//		//		VREF			RTIA			FET
//		//--------------------------------------------------
//		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
//		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
//		//O2	67%(10)		14K ohm(100)	DISABLE(0)
//		//MT	-				-				-
//		//--------------------------------------------------
//
//		// TIACN_REG	: 	14K ohm(100)	bit4-bit2
//		//				:	0001 0000
//		tx_buf[0]=LMP91000_TIACN_REG;
//		tx_buf[1]=(0x04)<<2;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
//		__NOP();
//
//		tx_buf[0]=LMP91000_TIACN_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		// tx_data == rx_data
//		if(tx_buf[1]!=rx_buf[0]){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//
//		//--------------------------------------------------------------------
//		//--------------------------------------------------
//		//		VREF			RTIA			FET
//		//--------------------------------------------------
//		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
//		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
//		//O2	67%(10)		14K ohm(100)	DISABLE(0)
//		//MT	-				-				-
//		//--------------------------------------------------
//
//		// REFCN_REG	: 	bit7-ref_source(0-internal),bit6~5-int_z(10-67%),bit4-0,bit3~0-diagnostic(0000)
//		//				:	0100 0000
//		tx_buf[0]=LMP91000_REFCN_REG;
//		tx_buf[1]=0x40;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
//		__NOP();
//
//		tx_buf[0]=LMP91000_REFCN_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		// tx_data == rx_data
//		if(tx_buf[1]!=rx_buf[0]){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//
//		//--------------------------------------------------------------------
//		//--------------------------------------------------
//		//		VREF			RTIA			FET
//		//--------------------------------------------------
//		//HS	20%(00)		 7K ohm(011)	DISABLE(0)
//		//CO	20%(00)		 7K ohm(011)	DISABLE(0)
//		//O2	67%(10)		14K ohm(100)	DISABLE(0)
//		//MT	-				-				-
//		//--------------------------------------------------
//
//		// MODECN_REG	: 	bit7-fet_short(0-disable),bit6~3-0,bit2~0-cell(011)
//		//				:	0000 0011
//		tx_buf[0]=LMP91000_MODECN_REG;
//		tx_buf[1]=0x03;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
//		__NOP();
//
//		tx_buf[0]=LMP91000_MODECN_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		// tx_data == rx_data
//		if(tx_buf[1]!=rx_buf[0]){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//
//
//		//--------------------------------------------------------------------
//		// write-lock
////		// 현재상태 확인(정상확인)
////		tx_buf[0]=LMP91000_LOCK_REG;
////		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
////		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
////		__NOP();
//
//		tx_buf[0]=LMP91000_LOCK_REG;
//		tx_buf[1]=LMP91000_WRITE_LOCK;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,2,100);
//		__NOP();
//
//		tx_buf[0]=LMP91000_LOCK_REG;
//		HAL_I2C_Master_Transmit	(&hi2c1, LMP91002_ADDRESS << 1,tx_buf,1,100);
//		HAL_I2C_Master_Receive	(&hi2c1, LMP91002_ADDRESS << 1,rx_buf,1,100);
//
//		if(rx_buf[0]!=LMP91000_WRITE_LOCK){O2_MEMB_H; return;}
//		//--------------------------------------------------------------------
//
//		delay_loop(1);
//		O2_MEMB_H;
//
//		stLMP91002.o2_ready=1;		//setting 완료
//	}
}

void LMP91002_MT_Proc(void)
{

	stLMP91002.mt_ready=1;			//setting 완료
}

