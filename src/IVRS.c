/*
 * IVRS.c
 *
 *  Created on: Dec 17, 2018
 *      Author: Raghavendra
 */
#include "SystemConf.h"

GPIO_config_t wt588_Reset,wt588_MOSI,wt588_SCK,wt588_CS,wt588_Busy;
GPIO_LEVEL wt588_Busy_Level;
volatile bool Call_Status;
DTMF_Event_t* dtmfEvent;
HANDLE 	IVRS_Task_Handle;
volatile uint8_t dtmfrcvd;
uint8_t autofile[50];
uint32_t autofilelen;
bool AutoEn;
void IVRS_Task(void* pData)
{
//	DTMF_Event_t* IVRS_Request = NULL;  //as OS_WaitEvent does not have timout used a global variable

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
					OS_Sleep(VMSG_Interval);
				}
				else if((PhA == true)&&(PhB == true)&&(PhC==true)&&(MStatus==false))
				{	//if power is available and motor is not running
					Play_wt588(VMSG_MSTART_Req);
					OS_Sleep(VMSG_Interval);
				}
				else
				{//if power is not available and motor is not running.
					Play_wt588(VMSG_NoSupply);
					OS_Sleep(VMSG_Interval);
				}
//				OS_Sleep(1000);
				switch(IVRS_ReqWait(IVRS_TimMax))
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
						IVRS_Settings();
						break;
					default:
						Play_wt588(VMSG_SettingsMenu);
						break;
				}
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
//function for IVRS Settings page
void IVRS_Settings()
{
	uint8_t IVRS_SubMenuResp;
	Play_wt588(VMSG_SettingsWlcme);
	while(1)
	{
		IVRS_SettingsMenu();
		switch(IVRS_ReqWait(IVRS_TimMax))
		{
			case '1':
				IVRS_SubMenuResp = IVRS_AutoSettings();
				if((IVRS_SubMenuResp == 42) || (IVRS_SubMenuResp == 35))  //* = 42 or # = 35
					return;
				break;
			case '2':
				IVRS_SubMenuResp = IVRS_SecuritySettings();
				if((IVRS_SubMenuResp == 42) || (IVRS_SubMenuResp == 35))  //* = 42 or # = 35
					return;
				break;
			case '3':
				break;
			case '#':
				return;
				break;
			case '*':
				return;
				break;
			case '9':
				break;
			default:
				return;
				break;
		}
	}
}
//function to read all Menu options in Settings page
void IVRS_SettingsMenu()
{
	GobackKeyRcvd;
	Play_wt588(VMSG_AutoStartMenu);
	GobackKeyRcvd;
	Play_wt588(VMSG_SecurityMenu);
	GobackKeyRcvd;
	Play_wt588(VMSG_AlertsMenu);
	GobackKeyRcvd;
	IVRS_NavigationMenu();
}
//function to read navigation options
void IVRS_NavigationMenu(void)
{
	GobackKeyRcvd;
	Play_wt588(VMSG_GotoPrevMenu);
	GobackKeyRcvd;
	Play_wt588(VMSG_GotoMainMenu);
	GobackKeyRcvd;
	Play_wt588(VMSG_ReadMenu);
}
//function for IVRS Auto Start Settings Page
uint8_t IVRS_AutoSettings(void)
{
	static uint8_t IVRS_AutoUsrReq;
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_AutoStartWlcme);
    int32_t fd;
    int32_t ret;
    bool FileWriteStat = true;
	while(1)
	{
		if(AutoStartCheck())
		{
			OS_Sleep(VMSG_Interval);
			Play_wt588(VMSG_AutoStartEn_Resp);
			OS_Sleep(VMSG_Interval);
			Play_wt588(VMSG_AutoStartDis_Req);
		}
		else
		{
			OS_Sleep(VMSG_Interval);
			Play_wt588(VMSG_AutoStartDis_Resp);
			OS_Sleep(VMSG_Interval);
			Play_wt588(VMSG_AutoStartEn_Req);
		}
		IVRS_NavigationMenu();
		IVRS_AutoUsrReq = IVRS_ReqWait(IVRS_TimMax);
		switch(IVRS_AutoUsrReq)
		{
			case '1':		//if user request to enable auto Start create autostart.conf file with

				fd = API_FS_Open(autofile, FS_O_RDWR | FS_O_CREAT, 0);	//"AutoStart" JSON Object value as true
				if ( fd < 0)
				{
			        Trace(1,"Open file failed:%d",fd);
			        FileWriteStat = false;
				}
				ret = API_FS_Write(fd, (uint8_t*)AutoEn_JSON, strlen(AutoEn_JSON));
				API_FS_Close(fd);
				if(ret<=0)
					FileWriteStat = false;
				if(FileWriteStat)
					Play_wt588(VMSG_AutoStartEn_Resp);
				else
					Play_wt588(VMSG_AutoStartUpFail);
				ReadCfg();	//Update configuration global variables.
				break;
			case '2':
				fd = API_FS_Open(autofile, FS_O_RDWR | FS_O_CREAT, 0);	//"AutoStart" JSON Object value as true
				if ( fd < 0)
				{
			        Trace(1,"Open file failed:%d",fd);
			        FileWriteStat = false;
				}
				ret = API_FS_Write(fd, (uint8_t*)AutoDis_JSON, strlen(AutoDis_JSON));
				API_FS_Close(fd);
				if(ret<=0)
					FileWriteStat = false;
				if(FileWriteStat)
					Play_wt588(VMSG_AutoStartDis_Resp);
				else
					Play_wt588(VMSG_AutoStartUpFail);
				ReadCfg();	//Update configuration global variables.
				break;
			case '*':
			case '#':
				return IVRS_AutoUsrReq;
				break;
			case '9':
				break;
			default :
				return 0xff;
				break;
		}
		if(IVRS_AutoUsrReq == 0xff)
			return IVRS_AutoUsrReq;
	}
	return IVRS_AutoUsrReq;
}

uint8_t IVRS_SecuritySettings(void)
{
	static uint8_t IVRS_SecUsrReq;
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_SecurityWlcme);
    int32_t fd;
    int32_t ret;
    bool FileWriteStat = true;
    uint8_t SubMenuResp;
    while(1)
    {
    	if(SecurityEnCheck())
    	{
    		Play_wt588(VMSG_SecurityEn_Resp);
    		OS_Sleep(VMSG_Interval);
    		Play_wt588(VMSG_SecurityDis_Req);
    	}
    	else
    	{
    		Play_wt588(VMSG_SecurityDis_Resp);
    		OS_Sleep(VMSG_Interval);
    		Play_wt588(VMSG_SecurityEn_Req);
    	}
    	OS_Sleep(VMSG_Interval);
    	IVRS_SecuritySettingsMenu();
    	IVRS_SecUsrReq = IVRS_ReqWait(IVRS_TimMax);
    	switch(IVRS_SecUsrReq)
    	{
    		case '1':
    			if(RegNumCheck()>0)
    			{
    				fd = API_FS_Open(securityfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
    				if ( fd < 0)
    				{
    					Trace(1,"Open file failed:%d",fd);
    					FileWriteStat = false;
    				}
    				ret = API_FS_Write(fd, (uint8_t*)SecurityEn_JSON, strlen(SecurityEn_JSON));
    				API_FS_Close(fd);
    				if(ret<=0)
    					FileWriteStat = false;
    				if(FileWriteStat)
    					Play_wt588(VMSG_SecurityEn_Resp);
    				else
    					Play_wt588(VMSG_SecUpFail);
    			}
    			else
    				Play_wt588(VMSG_RegNoNums_Resp);
    			ReadCfg();		//update configuration in global variables
				break;
    		case '2':
				fd = API_FS_Open(securityfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
				if ( fd < 0)
				{
					Trace(1,"Open file failed:%d",fd);
					FileWriteStat = false;
				}
				ret = API_FS_Write(fd, (uint8_t*)SecurityDis_JSON, strlen(SecurityDis_JSON));
				API_FS_Close(fd);
				if(ret<=0)
					FileWriteStat = false;
				if(FileWriteStat)
					Play_wt588(VMSG_SecurityDis_Resp);
				else
					Play_wt588(VMSG_SecUpFail);

				ReadCfg();
    			break;
    		case '3':
    			RegNewNum();
    			break;
    		case '4':
    			UnRegNum();
    			break;
    		case '5':
    			SubMenuResp = ReadNum();
    			if(SubMenuResp != 42)//* = 42
    				break;
    		case '*':
    		case '#':
    			return IVRS_SecUsrReq;
    			break;
    		case '9':
    			break;
    		default:
    			return 0xff;
    			break;
    	}
    	if(IVRS_SecUsrReq == 0xff)
    		return IVRS_SecUsrReq;
    }
	return IVRS_SecUsrReq;
}
void IVRS_SecuritySettingsMenu(void)
{
	GobackKeyRcvd;
	Play_wt588(VMSG_RegNewNum_Req);
	GobackKeyRcvd;
	Play_wt588(VMSG_UnRegNum_Req);
	GobackKeyRcvd;
	Play_wt588(VMSG_ReadRegNumbers_Req);
	IVRS_NavigationMenu();
}
//Function to read DTMF response from User
//The function waits for user for specified time
//if DTMF tone is received in specified time it will be returned
//or else 0xff will be returned.
//The dtmfTimout is timout in mSec
uint8_t IVRS_ReqWait(uint16_t dtmfTimout)
{
	uint8_t IVRS_ReqNum = 0xff;
	uint32_t dtmfTimouttemp = dtmfTimout/100;
	uint32_t IVRS_Timout = 0;
//	dtmfrcvd = 0xff;		//flush previous codes
	while(1)
	{
		if(dtmfrcvd != 0xff)
		{
			IVRS_ReqNum = dtmfrcvd;
			Trace(1,"DTMF Received = %d",dtmfrcvd);
			break;
		}
		else
		{
			OS_Sleep(100);
			Trace(1,"DTMF is not received");
			if(IVRS_Timout++ > dtmfTimouttemp)
				break;
		}
	}
	dtmfrcvd = 0xff;	//flush the previous codes
	if(!Call_Status)
		IVRS_ReqNum = 42;		//To goto main menu and disable Voice chip
	return IVRS_ReqNum;
}

void ReadCfg(void)
{
	int32_t fd;
	int32_t ret;
	uint8_t FilBuf[200];
	jsmn_parser Cfgjparse;
	jsmntok_t Cfgjtokens[10]; /* We expect no more than 128 tokens */
	char CfgjsonObjVal[25];
	int r;
	uint8_t cnttemp;
	bool NumPresent = false;
	////////////////////// Auto Enable Check and update global variable//////////////////
	AutoEn = false;
	fd = API_FS_Open(autofile, FS_O_RDONLY, 0);
	if(fd < 0)	//if file open fails
	{
		AutoEn = false;
		Trace(1,"Error opening AutoStart conf file as read only");
	}
	ret = API_FS_Read(fd,FilBuf,200);
	FilBuf[ret] = 0;	//to ensure end of the string to zero
	Trace(1,"AutoStart conf file contents = %s",FilBuf);

	jsmn_init(&Cfgjparse);	//initialize the JSON Object
	r = jsmn_parse(&Cfgjparse, FilBuf, ret,Cfgjtokens,sizeof(Cfgjtokens)/sizeof(Cfgjtokens[0]));
	if( !((r<1) || Cfgjtokens[0].type != JSMN_OBJECT))
	{
		if(jsonget(FilBuf,Cfgjtokens,"AutoStart",CfgjsonObjVal,r)!=-1)
		{
			if(strcmp(CfgjsonObjVal,"TRUE")==0)
			{
				AutoEn = true;
			}
		}
	}
	API_FS_Close(fd);

	/////////////////End of Auto Enable Read////////////////////////////////////////////

	///////////////////// Security Enable Check and update the global variable//////////////
	SecEn = false;
	fd = API_FS_Open(securityfile, FS_O_RDONLY, 0);
		if(fd < 0)	//if file open fails
		{
			SecEn = false;
			Trace(1,"Error opening Security Enable conf file as read only");
		}
		ret = API_FS_Read(fd,FilBuf,200);
		FilBuf[ret] = 0;	//to ensure end of the string to zero
		Trace(1,"Security Enable conf file contents = %s",FilBuf);

		jsmn_init(&Cfgjparse);	//initialize the JSON Object
		r = jsmn_parse(&Cfgjparse, FilBuf, ret,Cfgjtokens,sizeof(Cfgjtokens)/sizeof(Cfgjtokens[0]));
		if( !((r<1) || Cfgjtokens[0].type != JSMN_OBJECT))
		{
			if(jsonget(FilBuf,Cfgjtokens,"Security",CfgjsonObjVal,r)!=-1)
			{
				if(strcmp(CfgjsonObjVal,"TRUE")==0)
				{
					SecEn = true;
				}
			}
		}
		API_FS_Close(fd);
	///////////////// End of Security Enable check//////////////////////////////////////////

	///////////////  Read Registered Numbers	///////////////////////////////////////////
		for(cnttemp=0;cnttemp<10;cnttemp++)
			strcpy(RegNumbers[cnttemp],"");	//clear garbage in the Reg Number variables
		fd = API_FS_Open(regnumfile, FS_O_RDONLY, 0);	//"Security" JSON Object value as true
		if ( fd < 0)
		{
			Trace(1,"Open file failed:%d",fd);
		}
		ret = API_FS_Read(fd,(uint8_t *)RegNumbers,200);
		API_FS_Close(fd);
		for(cnttemp=0;cnttemp<10;cnttemp++)
		{
			if(!(strcmp(RegNumbers[cnttemp],"")==0))
				NumPresent = true;
		}
	/////////////////  End of Read Registered Numbers	////////////////////////////////////
		if(!NumPresent)		//if no registered numbers present security will be disabled.
			SecEn = false;
}
