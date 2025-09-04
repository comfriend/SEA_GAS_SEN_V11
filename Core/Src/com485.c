
#include "common.h"



volatile UN_COM485RX 	unCOM485RX;
volatile UN_COM485TX 	unCOM485TX;
volatile ST_COM485 		stCOM485;

const u8 aucCRCHi[] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40
};

const u8 aucCRCLo[] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7,
    0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E,
    0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9,
    0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32,
    0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D,
    0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF,
    0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1,
    0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB,
    0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA,
    0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97,
    0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E,
    0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89,
    0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83,
    0x41, 0x81, 0x80, 0x40
};

u16 ModbusCRC16( u8 * pucFrame, u16 usLen )
{
	u8           ucCRCHi = 0xFF;
	u8           ucCRCLo = 0xFF;
    int             iIndex;

    while( usLen-- )
    {
        iIndex = ucCRCLo ^ *( pucFrame++ );
        ucCRCLo = ( u8 )( ucCRCHi ^ aucCRCHi[iIndex] );
        ucCRCHi = aucCRCLo[iIndex];
    }
    return ( u16 )( ucCRCHi << 8 | ucCRCLo );
}

//==============================================================================
//
//	COM_Manager
//
//==============================================================================

#define		COM485_TX_TIMEOUT 		3000

void COM485_Tx(u8 data) {
	HAL_UART_Transmit(&huart1, (u8*) &data, 1, COM485_TX_TIMEOUT);
}

void COM485_String(u8* pBuf) {
	HAL_UART_Transmit(&huart1, pBuf, strlen((char const *) pBuf),
			COM485_TX_TIMEOUT);
}

void COM485_BufTx(u8* pBuf, u16 size) {
	HAL_UART_Transmit(&huart1, pBuf, size, COM485_TX_TIMEOUT);
}

//------------------------------------------------------------------------------

void COM485_Manager(void)
{
	switch (stCOM485.opr_seq)
	{
	case eCOM_RX_INIT:
		COM485_RxReadyInit(sizeof(unCOM485RX.buf));
		stCOM485.opr_seq = eCOM_RX_WAIT;
		break;
	case eCOM_RX_WAIT:
		switch (stCOM485.isr_rx_seq)
		{
		case eISR_COM_RX_READY:	break;
		case eISR_COM_RX_START:
			if (stCOM485.isr_rx_byte_1ms >= 5)	stCOM485.isr_rx_seq = eISR_COM_RX_END;
			break;
		case eISR_COM_RX_END:
			COM485_RxParsing_Proc();
			stCOM485.opr_seq = eCOM_RX_INIT;
			break;
		default:
			stCOM485.opr_seq = eCOM_RX_INIT;
			break;
		}
		break;
	}
}

//------------------------------------------------------------------------------

void COM485_RxParsing_Proc(void)
{
	u16   i;
	char rx_buf[COM485_RXBUF_SIZE]={0};
	char tx_buf[COM485_RXBUF_SIZE]={0};
	char buf[20]={0};
	char *p;

	float f_temp = 0;
	s16   i_temp = 0;

	u16 crc16,crc_l,crc_h;
	u8 error = 0;

	memcpy(rx_buf,(char*)unCOM485RX.buf,COM485_RXBUF_SIZE);

	//------------------------------------------------------------------------------
	//정상 모드
	//------------------------------------------------------------------------------
	if 		(rx_buf[0]=='>' && rx_buf[1]=='Q')
	{
		//채널검사
		if(rx_buf[2]==stSET.ch+'0')
		{
			//crc 검사루틴 필요
			crc16 = ModbusCRC16((u8*)unCOM485RX.buf,13);
			crc_l = (u8)(crc16);
			crc_h = (u8)(crc16>>8);

			if(unCOM485RX.buf[13] != crc_h || unCOM485RX.buf[14] != crc_l) return;


//			stGAS[eGAS_MT].war1 = i_temp;
//			stGAS[eGAS_HS].war2 = 999;
//			stGAS[eGAS_CO].war1 = 999;
//			stGAS[eGAS_CO].war2 = 999;
//			stGAS[eGAS_O2].war1 = 0;		//산소는 경고값보다 낮아야 알람.
//			stGAS[eGAS_O2].war2 = 0;		//산소는 경고값보다 낮아야 알람.
//			stGAS[eGAS_MT].war1 = 2000;		//메탄은 200.0%
//			stGAS[eGAS_MT].war2 = 2000;		//메탄은 200.0%

			// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
			// warning data 적용
			// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
			if 		(rx_buf[3] == 1)
			{
				i_temp  = rx_buf[4]<<8;
				i_temp |= rx_buf[5];
				stGAS[eGAS_HS].war1 = i_temp;
				i_temp  = rx_buf[6]<<8;
				i_temp |= rx_buf[7];
				stGAS[eGAS_CO].war1 = i_temp;
				i_temp  = rx_buf[8]<<8;
				i_temp |= rx_buf[9];
				stGAS[eGAS_O2].war1 = i_temp;
				i_temp  = rx_buf[10]<<8;
				i_temp |= rx_buf[11];
				stGAS[eGAS_MT].war1 = i_temp;
			}
			else if (rx_buf[3] == 2)
			{
				i_temp  = rx_buf[4]<<8;
				i_temp |= rx_buf[5];
				stGAS[eGAS_HS].war2 = i_temp;
				i_temp  = rx_buf[6]<<8;
				i_temp |= rx_buf[7];
				stGAS[eGAS_CO].war2 = i_temp;
				i_temp  = rx_buf[8]<<8;
				i_temp |= rx_buf[9];
				stGAS[eGAS_O2].war2 = i_temp;
				i_temp  = rx_buf[10]<<8;
				i_temp |= rx_buf[11];
				stGAS[eGAS_MT].war2 = i_temp;
			}

			// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
			sprintf(tx_buf,">Q%01d",stSET.ch);
			tx_buf[3]=	(u8)(stGAS[eGAS_HS].real>>8);
			tx_buf[4]=	(u8)(stGAS[eGAS_HS].real);
			tx_buf[5]=	(u8)(stGAS[eGAS_CO].real>>8);
			tx_buf[6]=	(u8)(stGAS[eGAS_CO].real);
			tx_buf[7]=	(u8)(stGAS[eGAS_O2].real>>8);
			tx_buf[8]=	(u8)(stGAS[eGAS_O2].real);
			tx_buf[9]=	(u8)(stGAS[eGAS_MT].real>>8);
			tx_buf[10]=	(u8)(stGAS[eGAS_MT].real);
			tx_buf[11]=	0;	//RES1
			tx_buf[12]=	0;	//RES2
//			tx_buf[11]=	(u8)(stGAS[eGAS_TH].real>>8);
//			tx_buf[12]=	(u8)(stGAS[eGAS_TH].real);

			crc16 = ModbusCRC16((u8*)tx_buf,13);
			crc_l = (u8)(crc16);
			crc_h = (u8)(crc16>>8);
			tx_buf[13]=	crc_h;
			tx_buf[14]=	crc_l;
			// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

			memcpy((char*)unCOM485TX.buf,tx_buf,15);
			COM485_Transmit(15);
		}
		else error = 1;
	}
	//------------------------------------------------------------------------------
	//테스트 모드
	//------------------------------------------------------------------------------
	else if	(rx_buf[0]=='>' && rx_buf[1]=='T' && rx_buf[5]=='?' && rx_buf[6]=='*')
	{
		//채널검사
		if(rx_buf[2]==stSET.ch+'0')
		{
			if		(rx_buf[3]=='H')
			{
				switch(rx_buf[4])
				{
				case 'A':
					sprintf(tx_buf,">T%01dHA=%d*",stSET.ch,stGAS[eGAS_HS].adc);
					break;
				case 'V':
					sprintf(tx_buf,">T%01dHV=%7.5f*",stSET.ch,stGAS[eGAS_HS].volt);
					break;
				case 'R':
					sprintf(tx_buf,">T%01dHR=%d*",stSET.ch,stGAS[eGAS_HS].real);
					break;
				default: error = 1;
				}
			}
			else if	(rx_buf[3]=='C')
			{
				switch(rx_buf[4])
				{
				case 'A':
					sprintf(tx_buf,">T%01dCA=%d*",stSET.ch,stGAS[eGAS_CO].adc);
					break;
				case 'V':
					sprintf(tx_buf,">T%01dCV=%7.5f*",stSET.ch,stGAS[eGAS_CO].volt);
					break;
				case 'R':
					sprintf(tx_buf,">T%01dCR=%d*",stSET.ch,stGAS[eGAS_CO].real);
					break;
				default: error = 1;
				}
			}
			else if	(rx_buf[3]=='O')
			{
				switch(rx_buf[4])
				{
				case 'A':
					sprintf(tx_buf,">T%01dOA=%d*",stSET.ch,stGAS[eGAS_O2].adc);
					break;
				case 'V':
					sprintf(tx_buf,">T%01dOV=%7.5f*",stSET.ch,stGAS[eGAS_O2].volt);
					break;
				case 'R':
					sprintf(tx_buf,">T%01dOR=%d*",stSET.ch,stGAS[eGAS_O2].real);
					break;
				default: error = 1;
				}
			}
			else if	(rx_buf[3]=='M')
			{
				switch(rx_buf[4])
				{
				case 'A':
					sprintf(tx_buf,">T%01dMA=%d*",stSET.ch,stGAS[eGAS_MT].adc);
					break;
				case 'V':
					sprintf(tx_buf,">T%01dMV=%7.5f*",stSET.ch,stGAS[eGAS_MT].volt);
					break;
				case 'R':
					sprintf(tx_buf,">T%01dMR=%d*",stSET.ch,stGAS[eGAS_MT].real);
					break;
				default: error = 1;
				}
			}
			else if	(rx_buf[3]=='T')
			{
				switch(rx_buf[4])
				{
				case 'A':
					sprintf(tx_buf,">T%01dTA=%d*",stSET.ch,stGAS[eGAS_TH].adc);
					break;
				case 'V':
					sprintf(tx_buf,">T%01dTV=%7.5f*",stSET.ch,stGAS[eGAS_TH].volt);
					break;
				case 'R':
					sprintf(tx_buf,">T%01dTR=%d*",stSET.ch,stGAS[eGAS_TH].real);
					break;
				default: error = 1;
				}
			}
			else error=1;

			if(error==0)
			{
				memcpy((char*)unCOM485TX.buf,tx_buf,COM485_TXBUF_SIZE);
				COM485_Transmit(strlen((char*)unCOM485TX.buf));
			}
		}
		else error=1;
	}
	//------------------------------------------------------------------------------
	// CH 설정 관련
	//------------------------------------------------------------------------------
	else if(rx_buf[0]=='>' && rx_buf[1]=='C' && rx_buf[2]=='A')
	{
		if 		(p=strstr((const char*)rx_buf,(const char*)"CH?"))
		{
			sprintf(tx_buf,">C%01dCH=%d*",stSET.ch,stSET.ch);
			memcpy((char*)unCOM485TX.buf,tx_buf,COM485_TXBUF_SIZE);
			COM485_Transmit(strlen((char*)unCOM485TX.buf));
		}
		else if	(p=strstr((const char*)rx_buf,(const char*)"CH="))
		{
			p = &p[3];
			for(i=0;i<sizeof(buf);i++)
			{
				if(p[i]=='*') p[i] = 0;		//strcpy를 하기위해
			}
			strcpy(buf,p);

			i_temp = atoi((const char*)buf);

			if(i_temp >= 1 && i_temp <= 6)
			{
				stSET.ch = (u16)i_temp;
				stOPR.eep_write=1;

				sprintf(tx_buf,">C%01dCH=%d*\n",stSET.ch,stSET.ch);
				memcpy((char*)unCOM485TX.buf,tx_buf,COM485_TXBUF_SIZE);
				COM485_Transmit(strlen((char*)unCOM485TX.buf));
			}
			else error = 1;
		}
		else error=1;
	}
	//설정 모드 -------------------------------------------------------------------------------------------------------
	else if	(rx_buf[0]=='>' && rx_buf[1]=='S' && rx_buf[6]=='?' && rx_buf[7]=='*')
	{
		//채널검사
		if(rx_buf[2]==stSET.ch+'0')
		{
			if		(rx_buf[3]=='H')
			{
				if 		(rx_buf[4]=='V' && rx_buf[5]=='L') sprintf(tx_buf,">S%01dHVL=%f*",stSET.ch,stSET.hs_lv);
				else if	(rx_buf[4]=='V' && rx_buf[5]=='H') sprintf(tx_buf,">S%01dHVH=%f*",stSET.ch,stSET.hs_hv);
				else if	(rx_buf[4]=='R' && rx_buf[5]=='A') sprintf(tx_buf,">S%01dHRA=%f*",stSET.ch,stSET.hs_range);
				else error=1;
			}
			else if (rx_buf[3]=='C')
			{
				if 		(rx_buf[4]=='V' && rx_buf[5]=='L') sprintf(tx_buf,">S%01dCVL=%f*",stSET.ch,stSET.co_lv);
				else if	(rx_buf[4]=='V' && rx_buf[5]=='H') sprintf(tx_buf,">S%01dCVH=%f*",stSET.ch,stSET.co_hv);
				else if	(rx_buf[4]=='R' && rx_buf[5]=='A') sprintf(tx_buf,">S%01dCRA=%f*",stSET.ch,stSET.co_range);
				else error=1;
			}
			else if (rx_buf[3]=='O')
			{
				if 		(rx_buf[4]=='V' && rx_buf[5]=='L') sprintf(tx_buf,">S%01dOVL=%f*",stSET.ch,stSET.o2_lv);
				else if	(rx_buf[4]=='V' && rx_buf[5]=='H') sprintf(tx_buf,">S%01dOVH=%f*",stSET.ch,stSET.o2_hv);
				else if	(rx_buf[4]=='R' && rx_buf[5]=='A') sprintf(tx_buf,">S%01dORA=%f*",stSET.ch,stSET.o2_range);
				else error=1;
			}
			else if (rx_buf[3]=='M')
			{
				if 		(rx_buf[4]=='V' && rx_buf[5]=='L') sprintf(tx_buf,">S%01dMVL=%f*",stSET.ch,stSET.mt_lv);
				else if	(rx_buf[4]=='V' && rx_buf[5]=='H') sprintf(tx_buf,">S%01dMVH=%f*",stSET.ch,stSET.mt_hv);
				else if	(rx_buf[4]=='R' && rx_buf[5]=='A') sprintf(tx_buf,">S%01dMRA=%f*",stSET.ch,stSET.mt_range);
				else error=1;
			}
			else if (rx_buf[3]=='T')
			{
				if 		(rx_buf[4]=='O' && rx_buf[5]=='F') sprintf(tx_buf,">S%01dTFA=%d",stSET.ch,stSET.th_ofs);
				else error=1;
			}
			else error=1;

			if(error==0)
			{
				memcpy((char*)unCOM485TX.buf,tx_buf,COM485_TXBUF_SIZE);
				COM485_Transmit(strlen((char*)unCOM485TX.buf));
			}
		}
		else error=1;
	}
	else if	(rx_buf[0]=='>' && rx_buf[1]=='S' && rx_buf[6]=='=')
	{
		//파라메터 셋팅
		if(rx_buf[2]==stSET.ch+'0')
		{
			// ------------------------------------------------------------------------------------------
			error=1;											// error=1 을 만들고, '*'을 만나면 error=0 정상
			for(i=7;i<sizeof(rx_buf);i++)
			{
				if(rx_buf[i]=='*'){ rx_buf[i]=0;error=0; }		// 데이터 값 뒤에 *을 null 처리함.
			}
			if(error==1) return;
			// ------------------------------------------------------------------------------------------


			// ------------------------------------------------------------------------------------------
			p = &rx_buf[7];

			if(rx_buf[3]=='T')
			{
				if 		(rx_buf[4]=='O' && rx_buf[5]=='F')
				{
					i_temp = (s16)atoi((const char*)p);
					stSET.th_ofs = i_temp;
					stOPR.eep_write=1;

					sprintf(tx_buf,">S%01dTOF=%d*",stSET.ch,stSET.th_ofs);
				}
				else error=1;
			}
			else
			{
				f_temp = atof((const char*)p);

				if		(rx_buf[3]=='H')
				{
					if 		(rx_buf[4]=='V' && rx_buf[5]=='L') stSET.hs_lv 		= f_temp;
					else if	(rx_buf[4]=='V' && rx_buf[5]=='H') stSET.hs_hv 		= f_temp;
					else if	(rx_buf[4]=='R' && rx_buf[5]=='A') stSET.hs_range 	= f_temp;
					else error = 1;
				}
				else if	(rx_buf[3]=='C')
				{
					if 		(rx_buf[4]=='V' && rx_buf[5]=='L') stSET.co_lv 		= f_temp;
					else if	(rx_buf[4]=='V' && rx_buf[5]=='H') stSET.co_hv 		= f_temp;
					else if	(rx_buf[4]=='R' && rx_buf[5]=='A') stSET.co_range 	= f_temp;
					else error = 1;
				}
				else if	(rx_buf[3]=='O')
				{
					if 		(rx_buf[4]=='V' && rx_buf[5]=='L') stSET.o2_lv 		= f_temp;
					else if	(rx_buf[4]=='V' && rx_buf[5]=='H') stSET.o2_hv 		= f_temp;
					else if	(rx_buf[4]=='R' && rx_buf[5]=='A') stSET.o2_range 	= f_temp;
					else error = 1;
				}
				else if	(rx_buf[3]=='M')
				{
					if 		(rx_buf[4]=='V' && rx_buf[5]=='L') stSET.mt_lv 		= f_temp;
					else if	(rx_buf[4]=='V' && rx_buf[5]=='H') stSET.mt_hv 		= f_temp;
					else if	(rx_buf[4]=='R' && rx_buf[5]=='A') stSET.mt_range 	= f_temp;
					else error = 1;
				}
				else error = 1;
			}

			if(error==0)
			{
				stOPR.eep_write=1;
				sprintf(tx_buf,">S%01d%c%c%c=%f*",stSET.ch,rx_buf[3],rx_buf[4],rx_buf[5],f_temp);
				memcpy((char*)unCOM485TX.buf,tx_buf,COM485_TXBUF_SIZE);
				COM485_Transmit(strlen((char*)unCOM485TX.buf));
			}
			// ------------------------------------------------------------------------------------------
		}
		else error = 1;
	}
	else error = 1;
}


//====================================================
void COM485_TXUP_Manager(void)
{
//	static u8 m_seq = 0;
//	char buf[20]={0};
//	if(stCOM485.txup_1ms) return;
//
//
//	stCOM485.txup_1ms = 100;
}


//============================================================================================================================

void COM485_RxReadyInit(u16 clearBufSize) {
	memset((char*) unCOM485RX.buf, 0, clearBufSize);
	stCOM485.opr_1ms = 0;
	stCOM485.isr_rx_seq = eISR_COM_RX_READY;
}

void COM485_Transmit(u8 size)
{
	//[송신데이터]
	RS485_DIR_H;
	COM485_BufTx((u8*)unCOM485TX.buf,size);
	RS485_DIR_L;

	//송신 시 동시에 수신측으로 데이터가 들어오기 떄문에 hal 에서 수신버퍼를 초기화 해야 함.
	//위의 내용을 수신측 메시지 필터로 적용함.
//	HAL_UART_AbortReceive_IT(&huart3);
//	delay_loop(10);
//	HAL_UART_Receive_IT(&huart3,(uint8_t*) &stCOM485.isr_rx_dummy,sizeof(stCOM485.isr_rx_dummy));
}
