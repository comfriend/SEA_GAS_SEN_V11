
#ifndef __COM485_H
#define __COM485_H


#define	COM485_TXBUF_SIZE	20
#define	COM485_RXBUF_SIZE	40
typedef union
{
/*	struct
	{

	}ST;*/
	u8	buf[COM485_TXBUF_SIZE];
}UN_COM485TX;
typedef union
{
/*	struct
	{

	}ST;*/
	u8	buf[COM485_RXBUF_SIZE];
}UN_COM485RX;
extern volatile UN_COM485RX	unCOM485RX;
extern volatile UN_COM485TX	unCOM485TX;


typedef struct
{
	u8 	isr_rx_dummy;
	u8 	isr_rx_seq;
	u8 	isr_rx_byte_1ms;
	u16	isr_rx_cnt;

	u16 opr_1ms;
	u16 opr_rx_len;
	u16 opr_seq;

	u16 txup_1ms;

	u8 	tx_cmd;

}__attribute__((__packed__)) ST_COM485;
extern volatile ST_COM485 stCOM485;


void COM485_Manager(void);
void COM485_TXUP_Manager(void);
//-----------------------------------
void COM485_RxReadyInit(u16 clearBufSize);
void COM485_RxParsing_Proc(void);
//-----------------------------------
void COM485_Tx(u8 data);
void COM485_String(u8* pBuf);
void COM485_BufTx(u8* pBuf,u16 size);

void COM485_Transmit(u8 size);
#endif
