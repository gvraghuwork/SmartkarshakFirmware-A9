/*
 * IVRS.c
 *
 *  Created on: Dec 17, 2018
 *      Author: Raghavendra
 */
#include "SystemConf.h"

#define IVRS_TimMax		30
GPIO_config_t wt588_Reset,wt588_MOSI,wt588_SCK,wt588_CS,wt588_Busy;
GPIO_LEVEL wt588_Busy_Level;
volatile bool Call_Status;
DTMF_Event_t* dtmfEvent;
HANDLE 	IVRS_Task_Handle;
volatile uint8_t IVRS_ReqNum;

void IVRS_Task(void* pData)
{
//	DTMF_Event_t* IVRS_Request = NULL;  //as OS_WaitEvent does not have timout used a global variable
	int8_t IVRS_Timout;

	dtmfEvent = (DTMF_Event_t *)OS_Malloc(sizeof(DTMF_Event_t));
					//allocate memory for global unit
	PM_PowerEnable(POWER_TYPE_VPAD,true);

	wt588_Reset 	= 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
										.mode = GPIO_MODE_OUTPUT,
										.pin = wt588_Reset_Pin};
	wt588_MOSI 		= 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
										.mode = GPIO_MODE_OUTPUT,
										.pin = wt588_MOSI_Pin};
	wt588_SCK 		=	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_HIGH,
										.mode = GPIO_MODE_OUTPUT,
										.pin = wt588_SCK_Pin};
	wt588_CS 		= 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_HIGH,
										.mode = GPIO_MODE_OUTPUT,
										.pin = wt588_CS_Pin};
	wt588_Busy		= 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_HIGH,
										.mode = GPIO_MODE_INPUT,
										.pin = wt588_Busy_Pin};
	GPIO_Init(wt588_Reset);
	GPIO_Init(wt588_MOSI);
	GPIO_Init(wt588_SCK);
	GPIO_Init(wt588_CS);
	GPIO_Init(wt588_Busy);
	while(1)
	{
		if(Call_Status)			//Call is progress
		{
			GPIO_SetLevel(wt588_Reset,GPIO_LEVEL_HIGH);
			OS_Sleep(1000);
			Play_wt588(VMSG_Welcome);
			OS_Sleep(1000);
			while(1)		//Call Loop
			{
				if((PhA == true)&&(PhB == true)&&(PhC==true)&&(MStatus==true))
				{	//if power is available and motor is running
					Play_wt588(VMSG_MSTOP_Req);
					OS_Sleep(1000);
				}
				else if((PhA == true)&&(PhB == true)&&(PhC==true)&&(MStatus==false))
				{	//if power is available and motor is not running
					Play_wt588(VMSG_MSTART_Req);
					OS_Sleep(1000);
				}
				else
				{//if power is not available and motor is not running.
					Play_wt588(VMSG_NoSupply);
					OS_Sleep(1000);
				}
				Play_wt588(VMSG_SettingsMenu);
				OS_Sleep(1000);
				IVRS_Timout = 0;
				while(1)
				{
					if(IVRS_ReqNum != 0xff)
						break;
					else
					{
						OS_Sleep(500);
						if(IVRS_Timout++ > IVRS_TimMax)
							break;
					}
				}
				switch(IVRS_ReqNum)
				{
					case '1':
						if((PhA == true)&&(PhB == true)&&(PhC==true))
							MotorOn();
						Play_wt588(VMSG_MRequest_Wait);
						OS_Sleep(4000);
						if(MStatus == true)
							Play_wt588(VMSG_MSTART_Resp);
						else
							Play_wt588(VMSG_MFAIL_Resp);
						break;
					case '2':
						MotorOff();
						Play_wt588(VMSG_MRequest_Wait);
						OS_Sleep(4000);
						if(MStatus == false)
							Play_wt588(VMSG_MSTOP_Resp);
						else
							Play_wt588(VMSG_MFAIL_Resp);
						break;
					case '3':
						break;
					default:
						break;
				}
				IVRS_ReqNum = 0xff;
			//	OS_Free(IVRS_Request);
				if(!Call_Status)
					break;
			}  //End of call loop

		}	//End call is progress
		else	//if call is not progress
		{
			OS_Sleep(2000);
			GPIO_SetLevel(wt588_Reset,GPIO_LEVEL_LOW);
		}
	}
}
void Play_wt588(uint8_t PlayNum)
{
	uint8_t tempNum,BusyTmout;
	GPIO_SetLevel(wt588_CS,GPIO_LEVEL_LOW);
	OS_Sleep(10);
	for(tempNum = 0;tempNum <8;tempNum++)
	{
		GPIO_SetLevel(wt588_SCK,GPIO_LEVEL_LOW);
		if((PlayNum & (1<<tempNum))!= 0)
			GPIO_SetLevel(wt588_MOSI,GPIO_LEVEL_HIGH);
		else
			GPIO_SetLevel(wt588_MOSI,GPIO_LEVEL_LOW);
		OS_SleepUs(150);
		GPIO_SetLevel(wt588_SCK,GPIO_LEVEL_HIGH);
		OS_SleepUs(150);
	}
	OS_Sleep(20);
	GPIO_SetLevel(wt588_CS,GPIO_LEVEL_HIGH);
	BusyTmout=0;
	do
	{
		OS_Sleep(500);
		GPIO_Get(wt588_Busy_Pin,&wt588_Busy_Level);

		if(BusyTmout++>60)
			break;
	}while(!wt588_Busy_Level);
}
