
#ifndef __ADS1115_H
#define __ADS1115_H

#define ADS1115_0_ADDRESS 	0x48
#define ADS1115_1_ADDRESS 	0x49

#define	ADS1115_SAMPLE		2	//16

extern const float ADS1115_VOLT_CONV;

enum
{
	eADS1115_HS,
	eADS1115_CO,
	eADS1115_O2,
	eADS1115_MT,
};

typedef struct
{
	u16 opr_1ms;
	u8 update;
}ST_ADS1115;
extern	volatile ST_ADS1115	stADS1115;

typedef struct
{
	u16	Vx10000;
	float gap;
}ST_NTC;

void ADS1115_Manager(void);
void SEN_Manager(void);
#endif
