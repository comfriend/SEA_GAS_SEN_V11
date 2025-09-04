
#ifndef __LMP91002_H
#define __LMP91002_H

#define LMP91002_ADDRESS                          	(0x48)                  // Device Address  1001 000x <- 100 1000 << 1

#define LMP91000_STATUS_REG                         (0x00)                  /* Read only status register */
#define LMP91000_LOCK_REG                           (0x01)                  /* Protection Register */
#define LMP91000_TIACN_REG                          (0x10)                  /* TIA Control Register */
#define LMP91000_REFCN_REG                          (0x11)                  /* Reference Control Register*/
#define LMP91000_MODECN_REG                         (0x12)                  /* Mode Control Register */

#define LMP91000_WRITE_LOCK                         (0x01)
#define LMP91000_WRITE_UNLOCK                       (0x00)
#define LMP91000_READY                              (0x01)
#define LMP91000_NOT_READY                          (0x00)

enum
{
	eLMP91002_HS,
	eLMP91002_CO,
	eLMP91002_O2,
	eLMP91002_MT,
};

typedef struct
{
	u16	opr_1ms;

	u8 hs_ready;
	u8 co_ready;
	u8 o2_ready;
	u8 mt_ready;		//위의 센서들과는 달리 기본적으로 ready 상태유지
}ST_LMP91002;
extern	volatile ST_LMP91002 st_LMP91002;


void LMP91002_Manager(void);
void LMP91002_HS_Proc(void);
void LMP91002_CO_Proc(void);
void LMP91002_O2_Proc(void);
void LMP91002_MT_Proc(void);
#endif
