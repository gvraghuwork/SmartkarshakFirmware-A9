/*
 * StartDiag.c
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */
#include "SystemConf.h"

bool MStatus,PhA,PhB,PhC,MStatusP1,MStatusP2,PhAP,PhBP,PhCP;
char MStat,PhAStat,PhBStat,PhCStat;
GPIO_config_t OnRelayCfg,OffRelayCfg,PhACfg,PhBCfg,PhCCfg,MotStatCfg,DiagLedCfg;
int PwrStatCnt;
int TaskType;
int SystemErrNo;
//System Configuration Variables
char 	SysUser[25];
char 	SysPass[25];
char	StatPass[25];
char	ConPass[25];
char	TCPPortNum[6];
uint16_t TCPportNum;
char	MqttServer[25];
char	MqttUserName[25];
char	MqttUserPass[25];
char	SerialNum[25];
char	ClientID[25];
char	SubTopic[25];
char	PubTopic[25];

HANDLE diagLedTaskHandle = NULL;
HANDLE pwrMonitorHandle = NULL;
HANDLE clearRelaysHandle = NULL;
HANDLE semClearRelay	= NULL;
HANDLE systemStartHandle = NULL;
HANDLE NetworkMonitorTaskHandle = NULL;
HANDLE 	AutoStartTaskHandle = NULL;

GPIO_LEVEL PhALevel,PhBLevel,PhCLevel,MotStatLevel;

void SysStart(void *pData)
{
	jsmn_parser SysConfParser,SerialNumParser;
	jsmntok_t	SysConfTokens[50],SerialNumTokens[20];
	char 	SysConfString[FilBufSize+1],SerialNumString[FilBufSize+1];
	static int numofBytes, SerialNumofBytes;
	int jsonstat;
//	while(SystemErrNo >6)
	//	OS_Sleep(2000);		//Wait for Network registration and data connection
	strcpy(SysConfString,(uint8_t *)DataStartAddr);

	numofBytes = strlen(SysConfString);
	SysConfString[numofBytes] = 0;	//End of the string
//	Trace(1,"%s",SysConfString);
	if(numofBytes == 0)
		Trace(1,"\nNew Hardware....\nPlease Configure the SystemSetup");
	else if(SysConfString[0]!='{')
		Trace(1,"\nSystem Configuration data not found....\nEntering into System Setup");
	else
	{
		jsmn_init(&SysConfParser);
		jsonstat = jsmn_parse(&SysConfParser,(const char *)SysConfString,numofBytes,SysConfTokens,
							(sizeof(SysConfTokens)/sizeof(SysConfTokens[0])));
		if((jsonstat<1)||(SysConfTokens[0].type != JSMN_OBJECT))
			Trace(1,"\nCorrupted System Configuration...\nPlease update the system configuration...");
		else
		{
			if((jsonget(SysConfString,SysConfTokens,"SysUser",SysUser,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"SysPass",SysPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"TCPPortNum",TCPPortNum,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"StatPass",StatPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ConPass",ConPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttServer",MqttServer,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttUserName",MqttUserName,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttUserPass",MqttUserPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"SerialNum",SerialNum,jsonstat)==-1)
	    			)
			{
				Trace(1,"Data : %s",SysConfString);
			}
			else
			{
				jsmn_init(&SerialNumParser);
				jsonstat = jsmn_parse(&SerialNumParser,(const char *)SerialNumString,SerialNumofBytes,SerialNumTokens,
											(sizeof(SerialNumTokens)/sizeof(SerialNumTokens[0])));
				jsonget((const char *)SerialNumString,SerialNumTokens,"SerialNum",SerialNum,jsonstat);
				sprintf(ClientID,"%s_Hard",SerialNum);
				sprintf(SubTopic,"%s_Con",SerialNum);
				sprintf(PubTopic,"%s_Info",SerialNum);
			//	HardwareMainInit();
				SysMainStart();
			}
		}
	}
	while(1)
		OS_Sleep(100000);
	OS_DeleteTask(systemStartHandle);
}
void ClearRelays_Task(void *pvParameters)
{
	semClearRelay = OS_CreateSemaphore(0);
	while(1)
	{
	GPIO_SetLevel(OnRelayCfg,GPIO_LEVEL_LOW);
	GPIO_SetLevel(OffRelayCfg,GPIO_LEVEL_LOW);
	OS_WaitForSemaphore(semClearRelay,OS_WAIT_FOREVER);
//	OS_Free(semClearRelay);
	OS_Sleep(2000);
	}
}
void Diag_Task(void *pvParameters)
{
	int LedPulCnt;
	PM_PowerEnable(POWER_TYPE_VPAD,true);
	DiagLedCfg.defaultLevel = GPIO_LEVEL_LOW;
	DiagLedCfg.mode = GPIO_MODE_OUTPUT;
	DiagLedCfg.pin = DiagLedPin;
	GPIO_Init(DiagLedCfg);
	while(1)
	{
		for(LedPulCnt=0;LedPulCnt<SystemErrNo;LedPulCnt++)
		{
			GPIO_SetLevel(DiagLedCfg,GPIO_LEVEL_HIGH);
			OS_Sleep(250);
			GPIO_SetLevel(DiagLedCfg,GPIO_LEVEL_LOW);
			OS_Sleep(250);
		}
		OS_Sleep(DiagBlinkTime);
	}
}
//This task monitors Network if failed connect automatically
void NetworkMonitor_Task(void *pParameters)
{
	uint8_t NetAttachStatus,NetActiveStatus;
	uint16_t MqttTimOutCntr=0,SystemErrCntr=0;
	OS_Sleep(600000);
	while(1)
	{
		NetActiveStatus = Network_GetActiveStatus(&NetActiveStatus);
		if(NetActiveStatus == 0)
		{
			Trace(1,"Network is not attached......");
			SystemErrNo = 7;
			SystemErrCntr++;
			NetAttachStatus = Network_GetAttachStatus(&NetAttachStatus);
			if(NetAttachStatus == 0)
			{
				Trace(1,"Network is not attached...");
				SystemErrNo = 8;
				Network_StartAttach();
				OS_Sleep(NetworkRetryDelay*1000);
				SystemErrCntr++;
			}
			else
			{
	            SystemErrNo = 7;
	            Network_StartDetach();
	            OS_Sleep(10000);
	            SystemErrCntr++;
			}
		}
		else if((NetActiveStatus != 0) && !MQTT_IsConnected(MQTTclient))
		{		//if network is active but MQTT is not connected
			MqttTimOutCntr++;
			Trace(1,"Network active, but MQTT is not connected....");
			if(MqttTimOutCntr > 5)
			{
				Network_StartDeactive(0);
				OS_Sleep(10000);
				Network_StartDetach();
				OS_Sleep(10000);
				MqttTimOutCntr = 0;
				SystemErrNo = 8;
			}
			SystemErrCntr++;
		}
		else
			SystemErrCntr=0;
		if(SystemErrCntr>10)
		{
			Trace(1,"System is restarting.... as there are several errors....");
			if(!Call_Status)
				PM_Restart();

		}
		OS_Sleep(NetworkRetryDelay*1000);
		Trace(1,"Network Monitor Task is active....");
	}
}
void HardwareMainInit(void)
{
	PM_PowerEnable(POWER_TYPE_VPAD,true);

	OnRelayCfg = 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_OUTPUT,
									.pin = OnRelayPin};
	OffRelayCfg = 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_OUTPUT,
									.pin = OffRelayPin};

	PhACfg = 		(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_INPUT,
									.pin = PhAPin};
	PhBCfg = 		(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_INPUT,
									.pin = PhBPin};
	PhCCfg = 		(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_INPUT,
									.pin = PhCPin};
	MotStatCfg = 	(GPIO_config_t){.defaultLevel = GPIO_LEVEL_LOW,
									.mode = GPIO_MODE_INPUT,
									.pin = MotStatPin};

	GPIO_Init(OnRelayCfg);
	GPIO_Init(OffRelayCfg);
	GPIO_Init(PhACfg);
	GPIO_Init(PhBCfg);
	GPIO_Init(PhCCfg);
	GPIO_Init(MotStatCfg);

	MStatus = false;
	PhA = false;
	PhB = false;
	PhC = false;

	MStat = PhAStat = PhBStat = PhCStat =0;
	PwrStatCnt = 0;
}

void PwrStatRead_Task(void *pvParameters)
{
	GPIO_EnablePower(PhAPin, true);
	while(1)
	{
		GPIO_Get(PhAPin,&PhALevel);
		GPIO_Get(PhBPin,&PhBLevel);
		GPIO_Get(PhCPin,&PhCLevel);
		GPIO_Get(MotStatPin,&MotStatLevel);
		PhAStat += (char)PhALevel;
		PhBStat += (char)PhBLevel;
		PhCStat += (char )PhCLevel;
		MStat += (char )MotStatLevel;

		PwrStatCnt++;
		if(PwrStatCnt >100)
		{
			MStatusP2 = MStatusP1;
			MStatusP1 = MStatus;
			PhAP  = PhA;
			PhBP  = PhB;
			PhCP  = PhC;
			MStatus = (MStat<VoltSens)?true:false;
			PhA = (PhAStat<VoltSens)?true:false;
			PhB = (PhBStat<VoltSens)?true:false;
			PhC = (PhCStat<VoltSens)?true:false;

			PwrStatCnt = MStat = PhAStat = PhBStat = PhCStat = 0;
			//if any of the phase fails and the Motor was on then stop sequence is initiated.
			if((PhA==false)||(PhB==false)||(PhC==false))
			{
				if((MStatusP1 == true) || (MStatusP2 == true))
				{
					MotorOff();
				//	gpio_write(StopRelay,1);
				//	xTaskNotifyGive(xHandleClrRlys);
				}
			}
		}
		OS_Sleep(17);
	}
}

void SysMainStart(void)
{
	semMqttStart = OS_CreateSemaphore(0);
	mqttTaskHandle = OS_CreateTask(MQTT_Task,NULL,NULL,8192,MQTT_Task_prio,0,0,"This Task Handles MQTT events");
	NetworkMonitorTaskHandle = OS_CreateTask(NetworkMonitor_Task,NULL,NULL,512,NetworkMonitor_Task_prio,0,0,"This Task checks Network is attached or Not");
//	xTaskCreate(&MqttTask,"MQTT Client Start", 2048,NULL,2,NULL);
	AutoStartTaskHandle = OS_CreateTask(AutoStart_Task,NULL,NULL,1024,AutoStart_Task_prio,0,0,"This Task operates the AutoStart");
}

void MotorOn(void)
{
#if 0   // For Demonstration Board
	GPIO_SetLevel(OnRelayCfg,GPIO_LEVEL_HIGH);
#else
	GPIO_SetLevel(OnRelayCfg,GPIO_LEVEL_HIGH);
	OS_ReleaseSemaphore(semClearRelay);
#endif

}

void MotorOff(void)
{
#if 0	//For Demonstration Board
	GPIO_SetLevel(OnRelayCfg,GPIO_LEVEL_LOW);
#else
	GPIO_SetLevel(OffRelayCfg,GPIO_LEVEL_HIGH);
	OS_ReleaseSemaphore(semClearRelay);
#endif
}

void AutoStart_Task(void *pvParameters)
{

	uint32_t randTim;
	while(1)
	{
		OS_Sleep(300000);	//Check for every 5 Minutes.
		Trace(1,"Auto Start task is running");
		if(!Call_Status)
		{
			if(AutoStartCheck())
			{
				if((PhA == true)&&(PhB == true)&&(PhC==true)&&(MStatus==false))
				{
					randTim = rand();
					randTim *= 10;
					OS_Sleep(randTim);
					if((PhA == true)&&(PhB == true)&&(PhC==true)&&(MStatus==false))
						MotorOn();
				}
			}
		}
	}
}

bool AutoStartCheck(void)
{
	/*
	bool autoen = false;
	int32_t fd;
	int32_t ret;
	uint8_t autoconf[200];
	jsmn_parser autojparse;
	jsmntok_t autojtokens[10]; /// We expect no more than 128 tokens
	char autojsonObjVal[25];
	int r;

	fd = API_FS_Open(autofile, FS_O_RDONLY, 0);
	if(fd < 0)	//if file open fails
	{
		return autoen;
		Trace(1,"Error opening AutoStart conf file as read only");
	}
	ret = API_FS_Read(fd,autoconf,200);
	autoconf[ret] = 0;	//to ensure end of the string to zero
	Trace(1,"AutoStart conf file contents = %s",autoconf);

	jsmn_init(&autojparse);	//initialize the JSON Object
	r = jsmn_parse(&autojparse, autoconf, ret,autojtokens,sizeof(autojtokens)/sizeof(autojtokens[0]));
	if( !((r<1) || autojtokens[0].type != JSMN_OBJECT))
	{
		if(jsonget(autoconf,autojtokens,"AutoStart",autojsonObjVal,r)!=-1)
		{
			if(strcmp(autojsonObjVal,"TRUE")==0)
			{
				autoen = true;
			}
		}
	}
	API_FS_Close(fd);
 */
	return AutoEn;
}
