
#include "common.h"
//
////******************************************************************************
volatile ST_ADS1115	stADS1115;

//const float ADS1115_VOLT_CONV = 6.114/32768.0;
const float ADS1115_VOLT_CONV1 = 2.048/32768.0;
const float ADS1115_VOLT_CONV2 = 4.096/32768.0;
////******************************************************************************
//#define	NTC1355_0C_VOLT		25402
//#define	NTC1355_49C_VOLT	9144
//
//#define	NTC3000_0C_VOLT		26968
//#define	NTC3000_49C_VOLT	11165

void ADS1115_Manager(void)
{
	static u8 mSeq = 0;
	static u8 mCh = 0;
	u8	ads1115_wrbuf[6]= {0};

	static double m_stack_volt[4]={0};
	float	ads_volt;

	//-------------------------------------------
	// eeprom과 i2c를 공유함
	if(stOPR.eep_write){mSeq=0; return;}
	//-------------------------------------------

	switch(mSeq)
	{
	case 0:
		ads1115_wrbuf[0]= 0x01;					//pointer register -> config register
		switch(mCh)
		{
		case eADS1115_HS:	ads1115_wrbuf[1] = 0x85;break;	//ain0(+)-ain1(-)		ads1115 1번	bit3-1 : gain 2.048V
		case eADS1115_CO:	ads1115_wrbuf[1] = 0xb5;break;	//ain2(+)-ain3(-)
//		case eADS1115_O2:	ads1115_wrbuf[1] = 0x85;break;	//ain0(+)-ain1(-)		ads1115 2번	bit3-1 : gain 4.096V
		case eADS1115_O2:	ads1115_wrbuf[1] = 0xc5;break;	//ain0(+)-gnd(-)		single-ended (test)
		case eADS1115_MT:	ads1115_wrbuf[1] = 0xb5;break;	//ain2(+)-ain3(-)
//		case eADS1115_MT:	ads1115_wrbuf[1] = 0xe5;break;	//ain3(+)-gnd(-)		single-ended (test)
		}
		ads1115_wrbuf[2] = 0x83;				//sample : 128sps

		//ch 0,1
		if(mCh <= 1)
		{
			HAL_I2C_Master_Transmit(&hi2c2, ADS1115_0_ADDRESS << 1, ads1115_wrbuf, 3, 100);
			ads1115_wrbuf[0] = 0x00; //pointer
			HAL_I2C_Master_Transmit(&hi2c2, ADS1115_0_ADDRESS << 1, ads1115_wrbuf, 1, 100);
		}
		//ch 2,3
		else
		{
			HAL_I2C_Master_Transmit(&hi2c2, ADS1115_1_ADDRESS << 1, ads1115_wrbuf, 3, 100);
			ads1115_wrbuf[0] = 0x00; //pointer
			HAL_I2C_Master_Transmit(&hi2c2, ADS1115_1_ADDRESS << 1, ads1115_wrbuf, 1, 100);
		}
		stADS1115.opr_1ms = 0;
		mSeq = 1;
		//break;

	case 1:
		if(stADS1115.opr_1ms < 20) break;			//대기시간 20ms : conversion
		mSeq = 2;
		//break;
	case 2:
		//ch 0,1
		if(mCh <= 1) HAL_I2C_Master_Receive(&hi2c2, ADS1115_0_ADDRESS << 1, ads1115_wrbuf, 2, 100);
		//ch 2,3
		else		 HAL_I2C_Master_Receive(&hi2c2, ADS1115_1_ADDRESS << 1, ads1115_wrbuf, 2, 100);

		stGAS[mCh].adc = (ads1115_wrbuf[0] << 8 | ads1115_wrbuf[1]);

//---------------------------------------------------------------------------------------------------
// 		single ended 타입 일때는 0 이하의 값이 나올 수 없으나 현재를 difference mode 이기 떄문에 양쪽 데이터가 나올 수 있음
//		if (siADS1115_ReadVal < 0)
//		{
//			siADS1115_ReadVal = 0;
//		}
//---------------------------------------------------------------------------------------------------

		if(mCh <= 1) 	ads_volt = ADS1115_VOLT_CONV1;	//2.048;
		else			ads_volt = ADS1115_VOLT_CONV1;	//4.096;

		//@jg : 버퍼없이 50개 샘플링
		m_stack_volt[mCh] += stGAS[mCh].adc * ads_volt;
		stGAS[mCh].volt = m_stack_volt[mCh]/50;
		m_stack_volt[mCh] -= stGAS[mCh].volt;

		if(mCh < 3) mCh++;
		else
		{
			mCh = 0;
			stADS1115.update = 1;
		}

		mSeq = 0;
		break;
	}
}

//// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//1. 1도 단위로 정의되어 있는 테이블에서 1도 단위의 온도값을 찾은 후
//2. 1도 사이의 단위를 100분위 한 값으로 소수부를 찾는다.
//- 습도 산출 알고리즘
//1. 습도 데이터 시트 상 0.5V ~ 2.5V 의 범위에서 0% ~ 95% 의 습도를 갖는다.
//2. 습도 1% 당 0.021V 로 계산
//// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//
void SEN_Manager(void)
{
	float	a0, a1, ax, range;


	// ---------------------------------------------------
	if(stOPR.sen_1sec >= 120)
	{
		stOPR.sen_init = 1;
	}
	// ---------------------------------------------------

	if(stADS1115.update==0) return;
	stADS1115.update = 0;


//---------------------------------------------------------------------------------------------
//	stSET.hs_lv = 0;
//	stSET.hs_hv = 0.966;		//황화수소 		(460nA ± 140nA)/ppm -> (0.00000046 * 300) * 7000
//	stSET.hs_range = 300;
//	//-----------------------------------
//	stSET.co_lv = 0;
//	stSET.co_hv = 0.98;			//일산화탄소 	( 70nA ±  20nA)/ppm -> (0.00000007 * 2000) * 7000
//	stSET.co_range = 2000;
//	//-----------------------------------
//	stSET.o2_lv = -0.11504;		//산소 		low  volt 설정데이터 값을 양수로 변환 후 사용한다.
//	stSET.o2_hv = -1.381;		//산소 		high volt 설정데이터 값을 양수로 변환 후 사용한다.
//	stSET.o2_range = 20.9;
//	//-----------------------------------
//	stSET.mt_lv =  0.0032;		//메탄 		메탄 5% -> 1%당  49 ± 5 mV => 센서 출력 245mV
//	stSET.mt_hv =  0.1225;		//메탄 		회로에 의해  1/2 값으로 나타난다.
//	stSET.mt_range = 100;
	//---------------------------------------------------------------------------------------------



	//---------------------------------------------------------------------------------------------
	//HS : 0-300ppm
	a0 = stSET.hs_lv;
	a1 = stSET.hs_hv;
	ax = stGAS[eGAS_HS].volt;
	range = stSET.hs_range;		//기본 : 300 (cal 범위임.)

	//stGAS[eGAS_HS].real = (s16)(((ax-a0)*300)/(a1-a0));
	if(a1!=a0)
	{
		if(stOPR.sen_init == 0) stGAS[eGAS_HS].real = 10000;
		else
		{
			stGAS[eGAS_HS].real = (s16)(((ax-a0)*range)/(a1-a0));
			//limit
			if 			(stGAS[eGAS_HS].real <   0) stGAS[eGAS_HS].real =   0;
			else if		(stGAS[eGAS_HS].real > 500) stGAS[eGAS_HS].real = 10005;
		}
	}
	else 	stGAS[eGAS_HS].real = 10009;
	//---------------------------------------------------------------------------------------------
	//CO : 0-2000ppm -> 기능상 0-999ppm
	a0 = stSET.co_lv;
	a1 = stSET.co_hv;
	ax = stGAS[eGAS_CO].volt;
	range = stSET.co_range;		//기본 : 2000 (cal 범위임.)

	//stGAS[eGAS_CO].real = (s16)(((ax-a0)*2000)/(a1-a0));
	if(a1!=a0)
	{
		if(stOPR.sen_init == 0) stGAS[eGAS_CO].real = 10000;
		else
		{
			stGAS[eGAS_CO].real = (s16)(((ax-a0)*range)/(a1-a0));
			//limit
			if 			(stGAS[eGAS_CO].real <    0) stGAS[eGAS_CO].real =    0;
			else if		(stGAS[eGAS_CO].real >  999) stGAS[eGAS_CO].real = 10005;
		}
	}
	else 	stGAS[eGAS_CO].real = 10009;
	//------------------------------------------------------------------------------------------
	// * O2와 MT는 소수점 1자리 정수화

	//O2
	// (((AX-A0)*20.9)/(A1-A0))*100
	a0 = stSET.o2_lv;				// 값을 양수로 변환 후 사용한다.
	a1 = stSET.o2_hv;				// 값을 양수로 변환 후 사용한다.
	ax = stGAS[eGAS_O2].volt;		// 값을 양수로 변환 후 사용한다.
	range = stSET.o2_range;			//기본 : 20.9 (cal 범위임.)

	//stGAS[eGAS_O2].real = (s16)((((ax-a0)*20.9)/(a1-a0))*10); //x10 해서 정수형(소수점 1자리처리) 으로 변경
	if(a1!=a0)
	{
		if(stOPR.sen_init == 0) stGAS[eGAS_O2].real = 10000;
		else
		{
			stGAS[eGAS_O2].real = (s16)((((ax-a0)*range)/(a1-a0))*10); //x10 해서 정수형(소수점 1자리처리) 으로 변경
			//limit
			if 			(stGAS[eGAS_O2].real <   0) stGAS[eGAS_O2].real =     0;
			else if		(stGAS[eGAS_O2].real > 300) stGAS[eGAS_O2].real = 10005;		// 센서 최대 산소 30%
		}
	}
	else 	stGAS[eGAS_O2].real = 10009;
	//---------------------------------------------------------------------------------------------

	//MT
	a0 = stSET.mt_lv*-1;				// 값을 반전하여 사용한다.* 오염시키면 떨어짐
	a1 = stSET.mt_hv*-1;				// 값을 반전하여 사용한다.* 오염시키면 떨어짐
	ax = stGAS[eGAS_MT].volt*-1;		// 값을 양수로 변환 후 사용한다.* 오염시키면 떨어짐
	range = stSET.mt_range;				//기본 : 100 (cal 범위임.)

	//stGAS[eGAS_MT].real = (s16)((((ax-a0)*100)/(a1-a0))*10);  //x10 해서 정수형(소수점 1자리처리) 으로 변경
	if(a1!=a0)
	{
		if(stOPR.sen_init == 0) stGAS[eGAS_MT].real = 10000;
		else
		{
			stGAS[eGAS_MT].real = (s16)((((ax-a0)*range)/(a1-a0))*10);  //x10 해서 정수형(소수점 1자리처리) 으로 변경
			//limit
			if 			(stGAS[eGAS_MT].real <    0) stGAS[eGAS_MT].real =    0;
			else if		(stGAS[eGAS_MT].real > 2000) stGAS[eGAS_MT].real =10005;	// 최대 표시 200% -> LEL 단위라서 100 이상이 될 수 있음
		}
	}
	else 	stGAS[eGAS_MT].real = 10009;

	//---------------------------------------------------------------------------------------------
}



