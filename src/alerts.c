/*
 * alerts.c
 *
 *  Created on: Dec 21, 2018
 *      Author: Raghavendra
 */

#include "SystemConf.h"
uint8_t alertscallfile[50];
uint32_t alertscallfilelen;
uint8_t alertssmsfile[50];
uint32_t alertssmsfilelen;
HANDLE AlertsTaskHandle = NULL;

void ALERTS_Task(void* pData)
{
	static bool OldPwrStat,NewPwrStat,OldMotStat,NewMotStat;
	uint8_t* unicode = NULL;
	uint32_t unicodeLen;
	uint8_t Smsdata[50];
	SMS_Parameter_t smsParam = {
	        .fo = 17 ,
	        .vp = 167,
	        .pid= 0  ,
	        .dcs= 8  ,//0:English 7bit, 4:English 8 bit, 8:Unicode 2 Bytes
	};
	SMS_SetParameter(&smsParam,SIM0);
	OS_Sleep(60000);
	if((PhA == true)&&(PhB == true) && (PhC == true))
			OldPwrStat = NewPwrStat = true;
	else
		OldPwrStat = NewPwrStat = false;
	OldMotStat = NewMotStat = MStatus;
	while(1)
	{
		OS_Sleep(AlertsCheckInterval);
		if((PhA == true)&&(PhB == true) && (PhC == true))
			NewPwrStat = true;
		else
			NewPwrStat = false;
		NewMotStat = MStatus;
		if((OldPwrStat != NewPwrStat)||(OldMotStat!=NewMotStat))
		{	//Start of Power Status Change
			if(AlertsCallEn == true)
			{
				if(RegNumCheck()>0)
					CALL_Dial(RegNumbers[0]);
			}
			if(AlertsSmsEn == true)
			{
				if(RegNumCheck()>0)
				{
					SMS_SetFormat(SMS_FORMAT_TEXT,SIM0);
					if((PhA == true) && (PhB == true) && (PhC == true))
						strcpy(Smsdata,"Power Ok\n");
					else
						strcpy(Smsdata,"Power Fail\n");
					if(MStatus == true)
						strcat(Smsdata,"Motor Running");
					else
						strcat(Smsdata,"Motor Not Running");
					SMS_LocalLanguage2Unicode(Smsdata,strlen(Smsdata),SMS_ENCODE_TYPE_UNICODE,&unicode,&unicodeLen);
					if(SMS_SendMessage(RegNumbers[0],unicode,unicodeLen,SIM0))
						Trace(1,"Send message success");
					else
						Trace(1,"Message sent fail");
					OS_Free(unicode);
					SMS_DeleteMessage(1,SMS_STATUS_ALL,SIM0);
				}
			}
			OldPwrStat = NewPwrStat;
			OldMotStat = NewMotStat;
		}	//end of Power Status change
	}
}
