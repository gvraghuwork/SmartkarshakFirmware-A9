/*
 * IVRS.c
 *
 *  Created on: Dec 17, 2018
 *      Author: Raghavendra
 */
#include "SystemConf.h"

#if (!OnChipAudio)
GPIO_config_t wt588_Reset,wt588_MOSI,wt588_SCK,wt588_CS,wt588_Busy;
GPIO_LEVEL wt588_Busy_Level;
#else
#define sndbufsize			128000
#define MicBufSize			320
int16_t sndbuf[sndbufsize/2];
//uint8_t wavraw[sndbufsize/2];
#if(RDBG)
	void (*vpp_SpeechSetProcessMicEnableFlag_p)(int16_t) 	= 	(void *)0xffffffff881027d5;
	int16_t*(*vpp_SpeechGetTxPcmBuffer_p)(void) 			= 	(void *)0xffffffff88102499;
	volatile uint32_t * TrameCntPtr 						=  	(uint32_t *)0xa201727c;
#else
	void (*vpp_SpeechSetProcessMicEnableFlag_p)(int16_t) 	= 	(void *)0xffffffff880f0c1d;
	int16_t*(*vpp_SpeechGetTxPcmBuffer_p)(void) 			= 	(void *)0xffffffff880f08e1;
	volatile uint32_t * TrameCntPtr 						=  	(uint32_t *)0xa201694C;

#endif
	extern msgary audmsgs[];
#endif
volatile bool Call_Status;
DTMF_Event_t* dtmfEvent;
HANDLE 	IVRS_Task_Handle;
volatile uint8_t dtmfrcvd;
uint8_t autofile[50];
uint32_t autofilelen;
uint8_t voltstngfile[50];
uint32_t voltstngfilelen;
bool AutoEn;
bool AlertsCallEn;
bool AlertsSmsEn;
int8_t VoltSens = 80;
void IVRS_Task(void* pData)
{
//	DTMF_Event_t* IVRS_Request = NULL;  //as OS_WaitEvent does not have timout used a global variable

	dtmfEvent = (DTMF_Event_t *)OS_Malloc(sizeof(DTMF_Event_t));
					//allocate memory for global unit
#if (!OnChipAudio)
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
#endif
	while(1)
	{
		if(Call_Status)			//Call is progress
		{
#if (!OnChipAudio)
			GPIO_SetLevel(wt588_Reset,GPIO_LEVEL_HIGH);
			OS_Sleep(1000);
#else
		hwp_sysIfc2->ch[0].control = SYS_IFC2_DISABLE;
		hwp_sysIfc2->ch[0].start_addr = hwp_sysIfc2->ch[1].start_addr;
		hwp_sysIfc2->ch[0].control = SYS_IFC2_ENABLE;
#endif

			Play_wt588(VMSG_Welcome);
#if (!OnChipAudio)
			OS_Sleep(1000);
#endif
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
						OS_Sleep(VMSG_Interval);
						break;
				}
				if(!Call_Status)
					break;
			}  //End of call loop

		}	//End call is progress
		else	//if call is not progress
		{
		OS_Sleep(2000);
#if (!OnChipAudio)

			GPIO_SetLevel(wt588_Reset,GPIO_LEVEL_LOW);
#endif
		}
		OS_Sleep(500);
	}
}
#if (!OnChipAudio)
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
#else
void Play_Msg(uint8_t PlayNum)
{
	int32_t FilSize,TrameCnt;
	int16_t *sendMic;
	vpp_SpeechSetProcessMicEnableFlag_p(false);
//	Trace(1,"Play File Size = %ld",sizeof(audmsgs));
	sendMic = (int16_t*)(UINT32)vpp_SpeechGetTxPcmBuffer_p();

		//round of file size to near by multiples of MicBufCnt
	FilSize = (((audmsgs[PlayNum].Size)/MicBufSize)+2)*MicBufSize;
		memset(sndbuf,0,sndbufsize);
		Trace(1,"modified file size is %d",FilSize);

	   	if(!Call_Status)
	   		return;
	   	if((FilSize > sndbufsize/2) || (FilSize == 0))
	   		return;
	   	for(int pcnt = 0;pcnt<FilSize;pcnt++)
		{
	   		if(pcnt<(audmsgs[PlayNum].Size))
	   			sndbuf[pcnt*2]= (int16_t)((audmsgs[PlayNum].data[pcnt])-0x80)<<5;
	   		else
	   		{
	   			sndbuf[pcnt*2]= 0;
	   		}
	   		if(pcnt)
	   			sndbuf[pcnt*2-1] = (sndbuf[pcnt*2]+sndbuf[pcnt*2-2])/2;
	   	}

	   	TrameCnt = *TrameCntPtr;

	   	for(int i = 0; i<FilSize*4;)
	   	{

	   		while(TrameCnt == *TrameCntPtr)
	   		    OS_Sleep(2);
	   		TrameCnt = *TrameCntPtr;
	   		memcpy(((void *)sendMic),((void *)sndbuf)+i,MicBufSize*2);
	   		if((TrameCnt)%2==0)
	   			i = i+MicBufSize*2;
	   		if(!Call_Status)
	   		    break;
	   	}
	   	while(TrameCnt == *TrameCntPtr)
	   		   		    OS_Sleep(2);
	 //  	OS_Sleep(1000);
}
#endif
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
				if(IVRS_SubMenuResp == 42)   //* = 42 or # = 35
					return;
				break;
			case '2':
				IVRS_SubMenuResp = IVRS_SecuritySettings();
				if(IVRS_SubMenuResp == 42)  //* = 42 or # = 35
					return;
				break;
			case '3':
				IVRS_SubMenuResp = IVRS_AlertsSettings();
				if(IVRS_SubMenuResp == 42)  //* = 42 or # = 35
					return;
				break;
			case '4':
				IVRS_SubMenuResp = IVRS_VoltSettings();
				if(IVRS_SubMenuResp == 42)   //* = 42 or # = 35
					return;
				break;
			case '#':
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
	Play_wt588(VMSG_VoltStngMenu);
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
    			if(SubMenuResp != 42) //* = 42
    				return SubMenuResp;
    			break;
    		case '#':
    		case '*':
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
	OS_Sleep(100);
	return IVRS_ReqNum;
}
//Function to Enable Alerts Settings of Call and SMS.
uint8_t IVRS_AlertsSettings(void)
{
	uint8_t IVRS_AlertsReqNum = 0xff;
	while(1)
	{
		IVRS_AlertsSettingsMenu();
		OS_Sleep(VMSG_Interval);
		IVRS_NavigationMenu();
		IVRS_AlertsReqNum = IVRS_ReqWait(IVRS_TimMax);
		switch(IVRS_AlertsReqNum)
		{
			case '1':
				if(AlertsCallEn == true )
				{
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsCallWlcme);
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsCallEnReq);
					if(IVRS_ReqWait(IVRS_TimMax)== '2')	//if a Disable Call Alerts Request is received
						CallAlertsCh(false);
				}
				else
				{
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsCallWlcme);
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsCallDisReq);
					if(IVRS_ReqWait(IVRS_TimMax)== '1')	//if Enable Call Alerts Request is received
						CallAlertsCh(true);
				}
				break;
			case '2':
				if(AlertsSmsEn == true )
				{
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsSmsWlcme);
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsSmsEnReq);
					if(IVRS_ReqWait(IVRS_TimMax)== '2')	//if a Disable SMS Alerts Request is received
						SmsAlertsCh(false);
				}
				else
				{
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsSmsWlcme);
					OS_Sleep(VMSG_Interval);
					Play_wt588(VMSG_AlertsSmsDisReq);
					if(IVRS_ReqWait(IVRS_TimMax)== '1')	//if Enable SMS Alerts Request is received
						SmsAlertsCh(true);
				}
				break;
			case '*':
			case '#':
				return IVRS_AlertsReqNum;
				break;
			case '9':
				break;
			default :
				return 0xff;	//if no request is received goto previous menu
				break;
		}
	}
}
////function to play alerts menu settings
void IVRS_AlertsSettingsMenu(void)
{
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_AlertsWlcme);
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_AlertsCallResp);
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_AlertsSmsResp);
	OS_Sleep(VMSG_Interval);
	IVRS_NavigationMenu();
}
///////////Function to write CALL Alerts value to file
void CallAlertsCh(bool EnDis)
{
	int32_t fd;
	int32_t ret;
	bool FileWriteStat = true;
	fd = API_FS_Open(alertscallfile, FS_O_RDWR | FS_O_CREAT, 0);	//"AlertsCall" JSON Object value as true
	if ( fd < 0)
	{
		Trace(1,"Open file failed:%d",fd);
		FileWriteStat = false;
	}
	if(EnDis)	//If Call Alerts Enable Request is received
		ret = API_FS_Write(fd, (uint8_t*)AlertsCallEn_JSON, strlen(AlertsCallEn_JSON));
	else		//If Call Alerts Disable Request is received
		ret = API_FS_Write(fd, (uint8_t*)AlertsCallDis_JSON, strlen(AlertsCallDis_JSON));
	API_FS_Close(fd);
	if(ret<=0)
		FileWriteStat = false;
	if(FileWriteStat)
	{
		if(EnDis)
			Play_wt588(VMSG_AlertsCallEnResp);
		else
			Play_wt588(VMSG_AlertsCallDisResp);
	}
	else
		Play_wt588(VMSG_AlertsCallUpFail);
	ReadCfg();	//Update configuration global variables.
}

///////////Function to write SMS Alerts value to file
void SmsAlertsCh(bool EnDis)
{
	int32_t fd;
	int32_t ret;
	bool FileWriteStat = true;
	fd = API_FS_Open(alertssmsfile, FS_O_RDWR | FS_O_CREAT, 0);	//"AlertsSMS" JSON Object value as true
	if ( fd < 0)
	{
		Trace(1,"Open file failed:%d",fd);
		FileWriteStat = false;
	}
	if(EnDis)	//If Call Alerts Enable Request is received
		ret = API_FS_Write(fd, (uint8_t*)AlertsSmSEn_JSON, strlen(AlertsSmSEn_JSON));
	else		//If Call Alerts Disable Request is received
		ret = API_FS_Write(fd, (uint8_t*)AlertsSmSDis_JSON, strlen(AlertsSmSDis_JSON));
	API_FS_Close(fd);
	if(ret<=0)
		FileWriteStat = false;
	if(FileWriteStat)
	{
		if(EnDis)
			Play_wt588(VMSG_AlertsSmsEnResp);
		else
			Play_wt588(VMSG_AlertsSmsDisResp);
	}
	else
		Play_wt588(VMSG_AlertsSmsUpFail);
	ReadCfg();	//Update configuration global variables.
}
////////////function to update the voltage sensitivity ////////////////////
uint8_t IVRS_VoltSettings(void)
{
	int32_t fd;
	int32_t ret;
	bool FileWriteStat = true;
	uint8_t FilBuf[50];
	uint8_t SensVolt;
	Play_wt588(VMSG_VoltStngWlcme);
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_VoltStngResp);
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_0+VoltSens/10);		//play Voltage sensitivity value in number
	OS_Sleep(VMSG_Interval);
	Play_wt588(VMSG_VoltStngReq);
	SensVolt = IVRS_ReqWait(IVRS_TimMax);
	if((SensVolt>='1')&&(SensVolt<='9'))
	{
		sprintf(FilBuf," { \"VoltSens\" : \"%2d\" } ",(SensVolt-'0')*10);
		fd = API_FS_Open(voltstngfile, FS_O_RDWR | FS_O_CREAT, 0);	//"AlertsSMS" JSON Object value as true
		if ( fd < 0)
		{
			Trace(1,"Open Voltage Setting file failed:%d",fd);
			FileWriteStat = false;
		}
		ret = API_FS_Write(fd, (uint8_t*)FilBuf, strlen(FilBuf));
		API_FS_Close(fd);
		if(ret<=0)
			FileWriteStat = false;
		if(FileWriteStat)
			Play_wt588(VMSG_VoltStngRespUp);
		else
			Play_wt588(VMSG_VoltStngRespUpFail);
		ReadCfg();
	}
	else
		return SensVolt;
	return 0xff;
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
	/////////////////// Check CALL Alerts Status  ////////////////////////////////////////
		AlertsCallEn = false;
		fd = API_FS_Open(alertscallfile, FS_O_RDONLY, 0);
		if(fd < 0)	//if file open fails
		{
			AlertsCallEn = false;
			Trace(1,"Error opening Call Alerts conf file as read only");
		}
		ret = API_FS_Read(fd,FilBuf,200);
		FilBuf[ret] = 0;	//to ensure end of the string to zero
		Trace(1,"Call Alerts file contents = %s",FilBuf);

		jsmn_init(&Cfgjparse);	//initialize the JSON Object
		r = jsmn_parse(&Cfgjparse, FilBuf, ret,Cfgjtokens,sizeof(Cfgjtokens)/sizeof(Cfgjtokens[0]));
		if( !((r<1) || Cfgjtokens[0].type != JSMN_OBJECT))
		{
			if(jsonget(FilBuf,Cfgjtokens,"AlertsCall",CfgjsonObjVal,r)!=-1)
			{
				if(strcmp(CfgjsonObjVal,"TRUE")==0)
				{
					AlertsCallEn = true;
				}
			}
		}
		API_FS_Close(fd);
		/////////////////// Check SMS Alerts Status  ////////////////////////////////////////
		AlertsSmsEn = false;
		fd = API_FS_Open(alertssmsfile, FS_O_RDONLY, 0);
		if(fd < 0)	//if file open fails
		{
			AlertsSmsEn = false;
			Trace(1,"Error opening SMS Alerts conf file as read only");
		}
		ret = API_FS_Read(fd,FilBuf,200);
		FilBuf[ret] = 0;	//to ensure end of the string to zero
		Trace(1,"SMS Alerts file contents = %s",FilBuf);

		jsmn_init(&Cfgjparse);	//initialize the JSON Object
		r = jsmn_parse(&Cfgjparse, FilBuf, ret,Cfgjtokens,sizeof(Cfgjtokens)/sizeof(Cfgjtokens[0]));
		if( !((r<1) || Cfgjtokens[0].type != JSMN_OBJECT))
		{
			if(jsonget(FilBuf,Cfgjtokens,"AlertsSMS",CfgjsonObjVal,r)!=-1)
			{
				if(strcmp(CfgjsonObjVal,"TRUE")==0)
				{
					AlertsSmsEn = true;
				}
			}
		}
		API_FS_Close(fd);
/////////////////// Read Voltage Sensitivity  ////////////////////////////////////////
		fd = API_FS_Open(voltstngfile, FS_O_RDONLY, 0);
		if(fd < 0)	//if file open fails
		{
			Trace(1,"Error opening Voltage Settings file as read only");
		}
		ret = API_FS_Read(fd,FilBuf,200);
		FilBuf[ret] = 0;	//to ensure end of the string to zero
		Trace(1,"Voltage settings file contents = %s",FilBuf);
		jsmn_init(&Cfgjparse);	//initialize the JSON Object
		r = jsmn_parse(&Cfgjparse, FilBuf, ret,Cfgjtokens,sizeof(Cfgjtokens)/sizeof(Cfgjtokens[0]));
		if( !((r<1) || Cfgjtokens[0].type != JSMN_OBJECT))
		{
			if(jsonget(FilBuf,Cfgjtokens,"VoltSens",CfgjsonObjVal,r)!=-1)
				VoltSens = atoi(CfgjsonObjVal);
			Trace(1,"Voltage Sensitivity is %d",VoltSens);
		}
		API_FS_Close(fd);
}
