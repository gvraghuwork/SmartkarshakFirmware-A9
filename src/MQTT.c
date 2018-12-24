/*
 * MQTT.c
 *
 *  Created on: Oct 12, 2018
 *      Author: Raghavendra
 */
#include "SystemConf.h"

typedef enum{
    MQTT_EVENT_CONNECTED = 0,
    MQTT_EVENT_DISCONNECTED ,
    MQTT_EVENT_DATARECEIVED ,
    MQTT_EVENT_DATAPUBLISHED ,
    MQTT_EVENT_MAX
}MQTT_Event_ID_t;

typedef struct {
    MQTT_Event_ID_t id;
    MQTT_Client_t* client;
    uint8_t *mqtt_data;
}MQTT_Event_t;

typedef enum{
    MQTT_STATUS_DISCONNECTED = 0,
    MQTT_STATUS_CONNECTED       ,
    MQTT_STATUS_MAX
}MQTT_Status_t;

HANDLE mqttTaskHandle = NULL;
HANDLE semMqttStart = NULL;
MQTT_Status_t mqttStatus = MQTT_STATUS_DISCONNECTED;

MQTT_Client_t*  MQTTclient=NULL;

char rcv_buffer[FilBufSize];
char send_buffer[FilBufSize];

char willMsg[50] = "GPRS 123456789012345 disconnected!";


void OnMqttReceived(void* arg, const char* topic, uint32_t payloadLen)
{
	SystemErrNo = 2;		//Diagnostic LED Blinking times
	Trace(1,"MQTT received publish data request, topic:%s, payload length:%d",topic,payloadLen);
}
void OnPublish(void* arg, MQTT_Error_t err)
{
    if(err == MQTT_ERROR_NONE)
    {
       Trace(1,"MQTT publish success");
       SystemErrNo = 1;		//Diagnostic LED Blinking times
    }
    else
    {
        SystemErrNo = 3;
    	Trace(1,"MQTT publish error, error code:%d",err);
    }
}
void OnMqttReceiedData(void* arg, const uint8_t* data, uint16_t len, MQTT_Flags_t flags)
{
	MQTT_Event_t *mqtt_data_rcvEvnt = (MQTT_Event_t*)OS_Malloc(sizeof(MQTT_Event_t));
	int datacnt;
	Trace(1,"MQTT received publish data,  length:%d,data:%s",len,data);
	for(datacnt=0;datacnt<len;datacnt++)
		rcv_buffer[datacnt] = data[datacnt];	//copy received data
	rcv_buffer[datacnt]=0;			//End of string is NULL
    if(flags == MQTT_FLAG_DATA_LAST)
        Trace(1,"MQTT data is last frame");
    mqtt_data_rcvEvnt->id = MQTT_EVENT_DATARECEIVED;
    mqtt_data_rcvEvnt->mqtt_data = rcv_buffer;
    OS_SendEvent(mqttTaskHandle,mqtt_data_rcvEvnt,OS_TIME_OUT_WAIT_FOREVER,OS_EVENT_PRI_NORMAL);
}

 void OnMqttSubscribed(void* arg, MQTT_Error_t err)
 {
     if(err != MQTT_ERROR_NONE)
        Trace(1,"MQTT subscribe fail,error code:%d",err);
     else
        Trace(1,"MQTT subscribe success,topic:%s",(const char*)arg);
 }

void OnMqttConnection(MQTT_Client_t *conclient, void *arg, MQTT_Connection_Status_t status)
{
    Trace(1,"MQTT connection status:%d",status);
    MQTT_Event_t* mqttevent = (MQTT_Event_t*)OS_Malloc(sizeof(MQTT_Event_t));
    if(!mqttevent)
    {
        Trace(1,"MQTT no memory");
        return ;
    }
    if(status == MQTT_CONNECTION_ACCEPTED)
    {
    	SystemErrNo = 4;		//Diagnostic LED Blinking times
    	Trace(1,"MQTT succeed connect to broker");
        //!!! DO NOT suscribe here(interrupt function), do MQTT suscribe in task, or it will not excute
        mqttevent->id = MQTT_EVENT_CONNECTED;
        mqttevent->client = conclient;
        OS_SendEvent(mqttTaskHandle,mqttevent,OS_TIME_OUT_WAIT_FOREVER,OS_EVENT_PRI_NORMAL);
    }
    else
    {
        mqttevent->id = MQTT_EVENT_DISCONNECTED;
        mqttevent->client = conclient;
        OS_SendEvent(mqttTaskHandle,mqttevent,OS_TIME_OUT_WAIT_FOREVER,OS_EVENT_PRI_NORMAL);
        Trace(1,"MQTT connect to broker fail,error code:%d",status);
        SystemErrNo = 5;		//Diagnostic LED Blinking times
    }
    Trace(1,"MQTT OnMqttConnection() end");
}

void MQTTTaskEventDispatch(MQTT_Event_t* pEvent)
{
    switch(pEvent->id)
    {
        case MQTT_EVENT_CONNECTED:
        	mqttStatus = MQTT_STATUS_CONNECTED;
            Trace(1,"MQTT connected, now subscribe topic:%s",SubTopic);
            MQTT_Error_t err;
            MQTT_SetInPubCallback(pEvent->client, OnMqttReceived, OnMqttReceiedData, NULL);
            err = MQTT_Subscribe(pEvent->client,SubTopic,2,OnMqttSubscribed,(void*)SubTopic);
            if(err != MQTT_ERROR_NONE)
                Trace(1,"MQTT subscribe error, error code:%d",err);
            else
            	SystemErrNo = 3;		//Diagnostic LED Blinking times
         //   StartTimerPublish(PUBLISH_INTERVAL,pEvent->client);
            break;
        case MQTT_EVENT_DISCONNECTED:
        	SystemErrNo = 4;		//Diagnostic LED Blinking times
            mqttStatus = MQTT_STATUS_DISCONNECTED;
            break;
        case MQTT_EVENT_DATARECEIVED:
        	ReqProc(pEvent->mqtt_data,send_buffer,strlen(pEvent->mqtt_data));
        	err = MQTT_Publish(pEvent->client,PubTopic,send_buffer,strlen(send_buffer),1,1,0,OnPublish,NULL);
        	if(err != MQTT_ERROR_NONE)
        	{
        		SystemErrNo = 2;
        		Trace(1,"Error in Publishing data...");
        	}
        	else
        	{
        		SystemErrNo = 1;
        		Trace(1,"MQTT data Published successfully...");
        	}
        	break;
        default:
            break;
    }
}

void MQTT_Task(void *pData)
{
    MQTT_Event_t* mqttevent=NULL;
	char truefalse = 1;

 //   INFO_GetIMEI(imei);
//    Trace(1,"IMEI:%s",imei);

 //   semMqttStart = OS_CreateSemaphore(0);
    OS_WaitForSemaphore(semMqttStart,OS_WAIT_FOREVER);
//    OS_DeleteSemaphore(semMqttStart);
	Trace(1,"start mqtt test");
	while(1)
	{
	MQTTclient = MQTT_ClientNew();
    MQTT_Connect_Info_t ci;
    MQTT_Error_t err;
    memset(&ci,0,sizeof(MQTT_Connect_Info_t));
    ci.client_id = ClientID;
    ci.client_user = MqttUserName;
    ci.client_pass = MqttUserPass;
    ci.keep_alive = 60;
    ci.clean_session = 0;
    ci.use_ssl = false;
    ci.will_qos = 2;
    ci.will_topic = "will";
    ci.will_retain = 1;
    memcpy(strstr(willMsg,"GPRS")+5,ClientID,15);
    ci.will_msg = willMsg;

    err = MQTT_Connect(MQTTclient,MqttServer,atoi(TCPPortNum),OnMqttConnection,NULL,&ci);
    if(err != MQTT_ERROR_NONE)
    {
        Trace(1,"MQTT connect fail,error code:%d",err);
        SystemErrNo = 6;
    }
    else
    	SystemErrNo = 5;
    while(1)
    {
        if(OS_WaitEvent(mqttTaskHandle, (void**)&mqttevent, OS_TIME_OUT_WAIT_FOREVER))
        {
			if(mqttevent->id == MQTT_EVENT_DATARECEIVED)
			{
				mqttevent->client = MQTTclient;

			}
        	MQTTTaskEventDispatch(mqttevent);
        	if(mqttevent->id == MQTT_EVENT_DISCONNECTED)
        	{
				truefalse = 0;
				break;
        	}
        	OS_Free(mqttevent->client);
        	OS_Free(mqttevent->mqtt_data);
        	OS_Free(mqttevent);
		//	if(truefalse==0)
			//	break;
        }
        OS_Sleep(100);
    }
	}
}
