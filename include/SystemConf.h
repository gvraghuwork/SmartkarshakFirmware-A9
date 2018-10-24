/*
 * systemconf.h
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */

#ifndef SYSTEMCONF_H_
#define SYSTEMCONF_H_

#include "stdbool.h"
#include "stdio.h"
#include "stdint.h"
#include "string.h"
#include "stdlib.h"

#include "api_os.h"
#include "api_hal_gpio.h"
#include "api_event.h"
#include "api_hal_pm.h"
#include "api_debug.h"
#include "api_call.h"
#include "api_sms.h"
#include "api_mqtt.h"
#include "api_network.h"
#include "api_socket.h"
#include "api_info.h"
#include "api_audio.h"
#include "customtypes.h"

#include "reg8955/global_macros.h"
#include "reg8955/aif.h"

#include "jsmn.h"

#include "ReqProc.h"

#define ApnName				"airtelgprs.com"
#define NetworkRetryDelay	60				//in Seconds Seconds
#define DataStartAddr  	0x88250000UL
#define SYSTEM_ERR_CNTR_MAX 10;
#define DiagBlinkTime 10000

#define		MQTT_PORT		1883
#define 	FilBufSize		1024

#define OnRelayPin		3
#define OffRelayPin		2
#define PhAPin			6
#define PhBPin			7
#define PhCPin			26
#define MotStatPin		29
#define DiagLedPin		25

#define		STRCAT(buf,name,val,coma)	strcat(buf," \"");strcat(buf,name);strcat(buf,"\" : \"");strcat(buf,val);strcat(send_buf,"\" "coma)

typedef struct{
	uint8_t DTMFTone;
}DTMF_Event_t;

extern bool MStatus,PhA,PhB,PhC;  //Power Status Variables, these are declared in StartDiag.c

//System Configuration Variables, all are declared in StartDiag.c
extern char 	SysUser[];
extern char 	SysPass[];
extern char		StatPass[];
extern char		ConPass[];
extern char		TCPPortNum[];
extern uint16_t TCPportNum;
extern char		MqttServer[];
extern char		MqttUserName[];
extern char 	MqttUserPass[];
extern char 	SerialNum[];
extern char 	ClientID[];
extern char		SubTopic[];
extern char		PubTopic[];

extern HANDLE 	semClearRelay;
extern HANDLE 	diagLedTaskHandle;
extern HANDLE 	mqttTaskHandle;
extern HANDLE	semMqttStart;	//declared in MQTT.c
extern HANDLE 	systemStartHandle; //declared in StartDiag.c
extern HANDLE 	pwrMonitorHandle;		//declared in StartDiag.c
extern HANDLE 	clearRelaysHandle;	//declared in StartDiag.c
extern HANDLE	NetworkMonitorTaskHandle;	//declared in StartDiag.c

extern MQTT_Client_t* MQTTclient;  //declared in MQTT.c

//These are GPIO pin configuration structures declared in StartDiag.c
extern GPIO_config_t OnRelayCfg,OffRelayCfg,PhACfg,PhBCfg,PhCCfg,MotStatCfg,DiagLedCfg;
extern int SystemErrNo;  //The error number is stored in this value, various system events changes this number,
						//The diagnostic LED is pulsed the number of times of System Error, so that one can
						//understand the Error type.  This variable is declared in StartDiag.c
extern char rcv_buffer[];  //declared in MqttClient.c
extern char send_buffer[]; //Declared in MqttClient.c

void SysStart();					//defined in StartDiag.c
void HardwareMainInit(void);			//defined in StartDiag.c
void SysMainStart(void);				//defined in StartDiag.c
void ClearRelays(void *);				//defined in ReqProc.c
void PwrStatRead(void *);				//defined in Smart_Irrig_main.c
void DiagTask(void *);					//defined in StartDiag.c
void MQTTTask(void *);					//defined in MQTT.c
void MotorOn(void);						//defined in StartDiag.c
void MotorOff(void);					//defined in StartDiag.c
int jsonget(const char *, jsmntok_t *, const char *, char *v, int );//defined in utilities.h
void DTMF_Task(void *);					//defined in demo_smartkarshak.c
void SMS_Task(void *);					//defined in demo_smartkarshak.c
void dtmfPlayTone(uint8_t , bool ,uint32_t ); //defined in utilities.c
void substring(char *, char *, int , int );

#endif /* SYSTEMCONF_H_ */
