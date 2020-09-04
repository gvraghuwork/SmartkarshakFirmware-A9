/*
 * practice_firstled.c
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */

#include "systemconf.h"

static HANDLE systemTasks = NULL;
//static HANDLE DTMF_Task_Handle = NULL;
static HANDLE SMS_Task_Handle = NULL;
static HANDLE WatchDogKick_Handle = NULL;

void GSMfunction(API_Event_t *systemEvent)
{
	switch(systemEvent->id)
	{
    case API_EVENT_ID_NO_SIMCARD:
    	SystemErrNo = 10;
        Trace(1,"!!NO SIM CARD%d!!!!",systemEvent->param1);
        break;

    case API_EVENT_ID_SYSTEM_READY:
    	SystemErrNo = 9;
        Trace(1,"system initialize complete");
        break;

    case API_EVENT_ID_NETWORK_REGISTERED_HOME:
    case API_EVENT_ID_NETWORK_REGISTERED_ROAMING:
    {
    	SystemErrNo = 8;
        uint8_t status;
        Trace(2,"network register success");
        bool ret = Network_GetAttachStatus(&status);
        if(!ret)
            Trace(1,"get attach staus fail");
        Trace(1,"attach status:%d",status);
        if(status == 0)
        {
            ret = Network_StartAttach();
            if(!ret)
            {
                Trace(1,"network attach fail");
            }
        }
        else
        {
            Network_PDP_Context_t context = {
                .apn        = ApnName ,
                .userName   = ""    ,
                .userPasswd = ""
            };
            Network_StartActive(context);
        }
    }
        break;
    case API_EVENT_ID_NETWORK_ATTACHED:
    	SystemErrNo = 7;
        Trace(1,"network attach success");
        Network_PDP_Context_t context = {
            .apn        =ApnName,
            .userName   = ""    ,
            .userPasswd = ""
        };
        Network_StartActive(context);
        break;
    case API_EVENT_ID_NETWORK_ACTIVATED:
    	SystemErrNo = 6;
        Trace(1,"network activate success..");
        OS_ReleaseSemaphore(semMqttStart);
        break;

    case API_EVENT_ID_SOCKET_CONNECTED:
        Trace(1,"socket connected");
        break;

    case API_EVENT_ID_SOCKET_CLOSED:
        Trace(1,"socket closed");
        break;

    case API_EVENT_ID_SIGNAL_QUALITY:
        Trace(1,"CSQ:%d",systemEvent->param1);
        break;
	case API_EVENT_ID_SMS_RECEIVED:
		Trace(1,"SMS received message = %s",systemEvent->pParam2);
		Trace(1,"SMS received Message header = %s",systemEvent->pParam1);
		OS_SendEvent(SMS_Task_Handle,systemEvent,OS_TIME_OUT_WAIT_FOREVER,OS_EVENT_PRI_NORMAL);
		break;
	case API_EVENT_ID_CALL_INCOMING:
        Trace(1,"Receive a call, number:%s, number type:%d",systemEvent->pParam1,systemEvent->param1);
        OS_Sleep(5000);
        if(!Answer_Call(systemEvent))
			Trace(1,"answer fail");
		break;
	case API_EVENT_ID_CALL_ANSWER:
		Call_Status = true;
		break;
	case API_EVENT_ID_CALL_HANGUP:
		Call_Status = false;
		break;
	case API_EVENT_ID_CALL_DIAL:
		Call_Status = true;
		break;
	case API_EVENT_ID_CALL_DTMF:
		Trace(1,"Received para11 = %d, para12 = %d , pParam1 = %s, pParam2 = %s",
				systemEvent->param1,systemEvent->param2,systemEvent->pParam1,systemEvent->pParam2);
	//	dtmfEvent->DTMFTone = systemEvent->param1;
	//	OS_SendEvent(IVRS_Task_Handle,dtmfEvent,OS_TIME_OUT_WAIT_FOREVER,OS_EVENT_PRI_NORMAL);
		dtmfrcvd = systemEvent->param1;
		break;
	default:
		break;
	}
}
void SystemTasks(void *pData)
{
	API_Event_t* SystemEvent = NULL;

	while(1)
	{
		if(OS_WaitEvent(systemTasks,(void **)&SystemEvent,OS_TIME_OUT_WAIT_FOREVER))
		{
			GSMfunction(SystemEvent);
			OS_Free(SystemEvent->pParam1);
			OS_Free(SystemEvent->pParam2);
			OS_Free(SystemEvent);
		}
		OS_Sleep(50);
	}
}
void WatchDogKick(void *pvParameters)
{
	OS_Sleep(30000);
	hwp_timer->WDTimer_LoadVal = 1000000;
	hwp_timer->WDTimer_Ctrl = (TIMER_START);
	while(1)
	{
		OS_Sleep(5000);
		hwp_timer->WDTimer_Ctrl = TIMER_RELOAD;
	}
}
void smartkarshak_Main()
{
	SystemErrNo = 10;
	Call_Status = false;

	WatchDogKick_Handle = OS_CreateTask(WatchDogKick,NULL,NULL,128,0,0,0,"This is Watch Dog Task");

	LocalLanguage2UnicodeBigEndian(AutoStartFile,strlen(AutoStartFile),CHARSET_UTF_8,(uint8_t **)&autofile,&autofilelen);
	LocalLanguage2UnicodeBigEndian(SecurityFile,strlen(SecurityFile),CHARSET_UTF_8,(uint8_t **)&securityfile,&securityfilelen);
	LocalLanguage2UnicodeBigEndian(RegNumbersFile,strlen(RegNumbersFile),CHARSET_UTF_8,(uint8_t **)&regnumfile,&regnumfilelen);
	LocalLanguage2UnicodeBigEndian(AlertsCallFile,strlen(AlertsCallFile),CHARSET_UTF_8,(uint8_t **)&alertscallfile,&alertscallfilelen);
	LocalLanguage2UnicodeBigEndian(AlertsSmsFile,strlen(AlertsSmsFile),CHARSET_UTF_8,(uint8_t **)&alertssmsfile,&alertssmsfilelen);
	LocalLanguage2UnicodeBigEndian(VoltStngFile,strlen(VoltStngFile),CHARSET_UTF_8,(uint8_t **)&voltstngfile,&voltstngfilelen);
	ReadCfg();	//Update User configuration global variables.

	systemTasks = OS_CreateTask(SystemTasks,NULL,NULL,4096,0,0,0,"This is the Main System Interface Task");
	diagLedTaskHandle = OS_CreateTask(Diag_Task,NULL,NULL,512,Diag_Task_prio,0,0,
						"This task shows the system status on Diagnostic Led");
//	mainTaskHandle = OS_CreateTask(MainTask,NULL,NULL,2048,1,0,0,"This is Main Task");

	OS_SetUserMainHandle(&systemTasks);
	HardwareMainInit();
	OS_Sleep(100);
	pwrMonitorHandle = OS_CreateTask(PwrStatRead_Task,NULL,NULL,1024,PwrStatRead_Task_prio,0,0,"This Task monitors Power");
	clearRelaysHandle = OS_CreateTask(ClearRelays_Task,NULL,NULL,256,ClearRelays_Task_prio,0,0,"This Task Clears Relay");
//	SysStart();
	systemStartHandle = OS_CreateTask(SysStart,NULL,NULL,2048,6,0,0,"This tasks starts Hardware");
//	DTMF_Task_Handle = OS_CreateTask(DTMF_Task,NULL,NULL,512,9,0,0,"This tasks handles DTMF codes");
	SMS_Task_Handle =  OS_CreateTask(SMS_Task,NULL,NULL,2048,SMS_Task_prio,0,0,"This task handles SMS events");
	IVRS_Task_Handle = OS_CreateTask(IVRS_Task,NULL,NULL,8192,IVRS_Task_prio,0,0,"This task Handles IVRS");
	AlertsTaskHandle = OS_CreateTask(ALERTS_Task,NULL,NULL,1024,ALERTS_Task_prio,0,0,"This task Handles Alerts");
}

void SMS_Task(void* pData)
{
    uint8_t* unicode = NULL;
    SMS_Storage_Info_t storageInfo;
    uint32_t unicodeLen;
	API_Event_t* SMSevent=NULL;;
	uint8_t Smsdata[50],SMSNum[15];
	SMS_Parameter_t smsParam = {
        .fo = 17 ,
        .vp = 167,
        .pid= 0  ,
        .dcs= 8  ,//0:English 7bit, 4:English 8 bit, 8:Unicode 2 Bytes
    };
    SMS_SetParameter(&smsParam,SIM0);
//    SMS_SetNewMessageStorage(SMS_STORAGE_FLASH);
//	SMS_GetStorageInfo(&storageInfo,SMS_STORAGE_SIM_CARD);
	//        Trace(1,"sms storage sim card info, used:%d,total:%d",storageInfo.used,storageInfo.total);
//	if(storageInfo.used > 10)
//		{
	//		for(int smsind = 1;smsind<10;smsind++)
//				SMS_DeleteMessage(smsind,SMS_STATUS_ALL,SIM0);
	//	}
	while(1)
	{
		if(OS_WaitEvent(SMS_Task_Handle,(void **)&SMSevent,OS_TIME_OUT_WAIT_FOREVER))
		{
			if(SecurityCheck(SMSevent))
			{
				if((strcmp(SMSevent->pParam2,"START")==0)
					||(strcmp(SMSevent->pParam2,"STOP")==0)
					)
				{
					if(strcmp(SMSevent->pParam2,"START")==0)
						MotorOn();
					if(strcmp(SMSevent->pParam2,"STOP")==0)
						MotorOff();
					if((PhA == true) && (PhB == true) && (PhC == true))
						strcpy(Smsdata,"Power Ok\n");
					else
						strcpy(Smsdata,"Power Fail\n");
					if(MStatus == true)
						strcat(Smsdata,"Motor Running");
					else
						strcat(Smsdata,"Motor Not Running");
					SMS_SetFormat(SMS_FORMAT_TEXT,0);
					substring(SMSevent->pParam1,SMSNum,5,10);
					Trace(1,"Received message from Phone number %s, length = %d",SMSNum,strlen(SMSNum));
					Trace(1,"Sending Message data %s, length = %d",Smsdata, strlen(Smsdata));
					SMS_LocalLanguage2Unicode(Smsdata,strlen(Smsdata),SMS_ENCODE_TYPE_UNICODE,&unicode,&unicodeLen);
					if(SMS_SendMessage(SMSNum,unicode,unicodeLen,SIM0))
					Trace(1,"Send message success");
				else
					Trace(1,"Message sent fail");
					//	    Trace(1,"Received message from Phone number %s",SMSNum);
					Trace(1,"Received Msg Header = %s",SMSevent->pParam1);
					Trace(1,"Received Msg data = %s",SMSevent->pParam2);
					OS_Free(unicode);
				}
			}
			OS_Free(SMSevent->pParam1);
			OS_Free(SMSevent->pParam2);
			OS_Free(SMSevent);
			SMS_GetStorageInfo(&storageInfo,SMS_STORAGE_SIM_CARD);
		    Trace(1,"sms storage sim card info, used:%d,total:%d",storageInfo.used,storageInfo.total);
				//for(int smsind = 0;smsind<10;smsind++)
		    SMS_DeleteMessage(1,SMS_STATUS_ALL,SIM0);

		}
		OS_Sleep(250);
	}
}

#if 0
void DTMF_Task(void *pData)
{
	DTMF_Event_t* dtmfeVent = NULL;
	dtmfEvent = (DTMF_Event_t *)OS_Malloc(sizeof(DTMF_Event_t));
				//allocate memory for global unit
	while(1)
	{
		if(OS_WaitEvent(DTMF_Task_Handle,(void **)&dtmfeVent,OS_TIME_OUT_WAIT_FOREVER))
		{
		//	AUDIO_MicSetMute(true);
			if(dtmfeVent->DTMFTone == '1')
			{
				if((PhA == true)&&(PhB == true)&&(PhC==true))
					MotorOn();
			}
			else if(dtmfeVent->DTMFTone == '2')
			{
				MotorOff();
			}
			if((PhA == true) && (PhB == true) && (PhC == true))
			{	//if power is ok play two beeps
				dtmfPlayTone(16 , true ,100);
				OS_Sleep(200);
				dtmfPlayTone(16 , true ,100);
				if(MStatus == true)
				{ //if Motor is On play one more beep
					OS_Sleep(250);
					dtmfPlayTone(16 , true ,100);
				}
			}
			else //if No Power play one beep
			{
				dtmfPlayTone(16 , true ,100);
				OS_Sleep(250);
			}
		OS_Free(dtmfeVent);
		}
		OS_Sleep(250);
	//	AUDIO_MicSetMute(false);
	}
}
#endif
