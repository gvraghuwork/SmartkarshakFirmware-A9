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
#include "api_fs.h"
#include "customtypes.h"
#include "api_charset.h"

#include "reg8955/global_macros.h"
#include "reg8955/aif.h"
#include "reg8955/timer.h"
#include "reg8955/sys_Ifc2.h"
#include "reg8955/global_macros.h"
#include "jsmn.h"

#define OnChipAudio 1

#include "ReqProc.h"
#include "IVRS.h"
#include "call.h"
#include "alerts.h"

#define ApnName "airtelgprs.com"
#define NetworkRetryDelay 60 // in Seconds Seconds
#define DataStartAddr 0x88350000UL
#define SYSTEM_ERR_CNTR_MAX 10;
#define DiagBlinkTime 10000

#define SmartKarshakNum1 "93463XXXXX" #Backdoor Numbers in case user locked up.can use any other number in place
#define SmartKarshakNum2 "63002XXXXX"
#define SmartKarshakNum3 "80082XXXXX"
#define SmartKarshakNumInt1 "919346XXXXX"
#define SmartKarshakNumInt2 "916300XXXXX"
#define SmartKarshakNumInt3 "918008XXXXX"

#define MQTT_PORT 1883
#define FilBufSize 1024

#define OnRelayPin 28
#define OffRelayPin 30
#define PhAPin 5
#define PhBPin 6
#define PhCPin 7
#define MotStatPin 2
#define DiagLedPin 27

#if (!OnChipAudio)
#define wt588_Reset_Pin 25
#define wt588_MOSI_Pin 3
#define wt588_SCK_Pin 0
#define wt588_CS_Pin 1
#define wt588_Busy_Pin 4
#endif

#define STRCAT(buf, name, val, coma) \
	strcat(buf, " \"");              \
	strcat(buf, name);               \
	strcat(buf, "\" : \"");          \
	strcat(buf, val);                \
	strcat(send_buf, "\" " coma)

#define AutoStartFile "/AutoStart.cfg"
#define SecurityFile "/Security.cfg"
#define RegNumbersFile "/RegNumbers.cfg"
#define AlertsCallFile "/AlertsCall.cfg"
#define AlertsSmsFile "/AlertsSms.cfg"
#define VoltStngFile "/VoltStng.cfg"

#define AlertsCheckInterval 60000UL

extern uint8_t autofile[50];	   // declared in IVRS.c
extern uint32_t autofilelen;	   // declared in IVRS.c
extern uint8_t securityfile[50];   // declared in CALL.c
extern uint32_t securityfilelen;   // declared in CALL.c
extern uint8_t regnumfile[50];	   // declared in CALL.c
extern uint32_t regnumfilelen;	   // declared in CALL.c
extern uint8_t alertscallfile[50]; // declared in alerts.c
extern uint32_t alertscallfilelen; // declared in alerts.c
extern uint8_t alertssmsfile[50];  // declared in alerts.c
extern uint32_t alertssmsfilelen;  // declared in alerts.c
extern uint8_t voltstngfile[50];   // declared in IVRS.c
extern uint32_t voltstngfilelen;   // declared in IVRS.c

extern bool AutoEn;				   // declared in IVRS.c
extern bool SecEn;				   // declared in CALL.c
extern bool AlertsCallEn;		   // declared in IVRS.c
extern bool AlertsSmsEn;		   // declared in IVRS.c
extern uint8_t RegNumbers[10][20]; // declared in CALL.c
extern int8_t VoltSens;			   // declared in IVRS.c

typedef struct
{
	uint8_t DTMFTone;
} DTMF_Event_t;

extern bool MStatus, PhA, PhB, PhC; // Power Status Variables, these are declared in StartDiag.c

// System Configuration Variables, all are declared in StartDiag.c
extern char SysUser[];
extern char SysPass[];
extern char StatPass[];
extern char ConPass[];
extern char TCPPortNum[];
extern uint16_t TCPportNum;
extern char MqttServer[];
extern char MqttUserName[];
extern char MqttUserPass[];
extern char SerialNum[];
extern char ClientID[];
extern char SubTopic[];
extern char PubTopic[];

extern HANDLE semClearRelay;
extern HANDLE diagLedTaskHandle;
extern HANDLE mqttTaskHandle;
extern HANDLE semMqttStart;				// declared in MQTT.c
extern HANDLE systemStartHandle;		// declared in StartDiag.c
extern HANDLE pwrMonitorHandle;			// declared in StartDiag.c
extern HANDLE clearRelaysHandle;		// declared in StartDiag.c
extern HANDLE NetworkMonitorTaskHandle; // declared in StartDiag.c
extern HANDLE AutoStartTaskHandle;		// declared in StartDiag.c
extern HANDLE AlertsTaskHandle;			// declared in alerts.c

extern HANDLE IVRS_Task_Handle; // declared in IVRS.c

extern DTMF_Event_t *dtmfEvent;	  // declared in IVRS.c
extern volatile uint8_t dtmfrcvd; // declared in IVRS.c as OS_WaitEvent does not have timeout so global variable is used.

extern volatile bool Call_Status; // declared in IVRS.c

extern MQTT_Client_t *MQTTclient; // declared in MQTT.c

// These are GPIO pin configuration structures declared in StartDiag.c
extern GPIO_config_t OnRelayCfg, OffRelayCfg, PhACfg, PhBCfg, PhCCfg, MotStatCfg, DiagLedCfg;
extern int SystemErrNo; // The error number is stored in this value, various system events changes this number,
						// The diagnostic LED is pulsed the number of times of System Error, so that one can
						// understand the Error type.  This variable is declared in StartDiag.c
extern char rcv_buffer[];  // declared in MqttClient.c
extern char send_buffer[]; // Declared in MqttClient.c

// Functions
void SysStart();													// defined in StartDiag.c
void HardwareMainInit(void);										// defined in StartDiag.c
void SysMainStart(void);											// defined in StartDiag.c
int jsonget(const char *, jsmntok_t *, const char *, char *v, int); // defined in utilities.h
void MotorOn(void);													// defined in StartDiag.c
void MotorOff(void);												// defined in StartDiag.c
void dtmfPlayTone(uint8_t, bool, uint32_t);							// defined in utilities.c
void substring(char *, char *, int, int);
bool AutoStartCheck(void);		   // defined in StartDiag.c
uint8_t AlertsCheck(void);		   // defined in alerts.c
bool SecurityEnCheck(void);		   // defined in call.c
bool SecurityCheck(API_Event_t *); // defined in call.c
int8_t RegNumCheck(void);		   // defined in call.c
void RegNewNum(void);			   // defined in call.c
void UnRegNum(void);			   // defined in call.c
uint8_t ReadNum(void);			   // defined in call.c
bool Answer_Call(API_Event_t *);   // defined in call.c
void ReadCfg(void);				   // defined in CALL.c

// Tasks
void AutoStart_Task(void *);   // defined in StartDiag.c
void ClearRelays_Task(void *); // defined in ReqProc.c
void PwrStatRead_Task(void *); // defined in StartDiag.c
void DTMF_Task(void *);		   // defined in demo_smartkarshak.c
void SMS_Task(void *);		   // defined in demo_smartkarshak.c
void IVRS_Task(void *);		   // defined in IVRS.c
void Diag_Task(void *);		   // defined in StartDiag.c
void MQTT_Task(void *);		   // defined in MQTT.c
void ALERTS_Task(void *);	   // defined in alerts.c

#define AutoStart_Task_prio 40
#define ClearRelays_Task_prio 26
#define PwrStatRead_Task_prio 25
#define DTMF_Task_prio 28
#define SMS_Task_prio 35
#define IVRS_Task_prio 27
#define Diag_Task_prio 39
#define MQTT_Task_prio 36
#define NetworkMonitor_Task_prio 15
#define ALERTS_Task_prio 41
#endif /* SYSTEMCONF_H_ */
