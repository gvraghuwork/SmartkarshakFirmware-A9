/*
 * call.c
 *
 *  Created on: Dec 21, 2018
 *      Author: Raghavendra
 */


#include "SystemConf.h"

uint8_t securityfile[50];	//declared in CALL.c
uint32_t securityfilelen;	//declared in CALL.c
uint8_t regnumfile[50];			//declared in CALL.c
uint32_t regnumfilelen;		//declared in CALL.c
uint8_t alertsfile[50];			//declared in alerts.c
uint32_t alertsfilelen;
bool SecEn;
uint8_t RegNumbers[10][20];

bool SecurityEnCheck(void)
{
	/*
	bool SecEn = false;
	int32_t fd;
	int32_t ret;
	uint8_t Secconf[200];
	jsmn_parser Secjparse;
	jsmntok_t Secjtokens[10]; // We expect no more than 128 tokens
	char SecjsonObjVal[25];
	int r;

	fd = API_FS_Open(securityfile, FS_O_RDONLY, 0);
	if(fd < 0)	//if file open fails
	{
		return SecEn;
		Trace(1,"Error opening Security Enable conf file as read only");
	}
	ret = API_FS_Read(fd,Secconf,200);
	Secconf[ret] = 0;	//to ensure end of the string to zero
	Trace(1,"Security Enable conf file contents = %s",Secconf);

	jsmn_init(&Secjparse);	//initialize the JSON Object
	r = jsmn_parse(&Secjparse, Secconf, ret,Secjtokens,sizeof(Secjtokens)/sizeof(Secjtokens[0]));
	if( !((r<1) || Secjtokens[0].type != JSMN_OBJECT))
	{
		if(jsonget(Secconf,Secjtokens,"Security",SecjsonObjVal,r)!=-1)
		{
			if(strcmp(SecjsonObjVal,"TRUE")==0)
			{
				SecEn = true;
			}
		}
	}
	API_FS_Close(fd);
*/
	return SecEn;
}

void RegNewNum(void)
{
	uint8_t NumToReg[20],cnt,cnttemp,num;
	for(cnttemp=0;cnttemp<20;cnttemp++)
		NumToReg[cnttemp] = 0;		//Clear garbage
	Play_wt588(VMSG_RegNewNum_Resp);
	cnt=0;
    int32_t fd;
    int32_t ret;
    bool RegStat = true;
//    uint8_t PhoneNumbers[10][20];
    memset(NumToReg,0,20);
	while(1)
	{
		num = IVRS_ReqWait(IVRS_TimMax);
		if(num == '#')
			break;
		else if((num >= '0') && (num <= '9'))
			NumToReg[cnt++] = num;
		else if(cnt>15)
		{
			Play_wt588(VMSG_RegNewNum_Fail);
			return;
		}
		if(num == 0xff)
			return;
	}
	Play_wt588(VMSG_RegNewNum_Read);
	OS_Sleep(VMSG_Interval);
	for(cnttemp = 0;cnttemp<cnt;cnttemp++)
	{
		Play_wt588(NumToReg[cnttemp]);
		OS_Sleep(VMSG_Interval);
	}
	Play_wt588(VMSG_RegNewNum_Confrm);
	if(IVRS_ReqWait(IVRS_TimMax) != '1')		//if not confirmed within time	by pressing '1'
		RegStat = false;
	else
	{
		/*
		fd = API_FS_Open(regnumfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
		if ( fd < 0)
		{
			Trace(1,"Open file failed:%d",fd);
			RegStat = false;
		}
		ret = API_FS_Read(fd,(uint8_t *)PhoneNumbers,200);

		for(cnttemp=0;cnttemp<10;cnttemp++)
		{
			Trace(1,"Number at location %d is %s",cnttemp,PhoneNumbers[cnttemp]);
			OS_Sleep(50);
		}

		API_FS_Close(fd);
		*/
		if(RegNumCheck()!=0)
		{
			for(cnttemp=0;cnttemp<10;cnttemp++)
			{
				if((strcmp(RegNumbers[cnttemp],"")==0)||(strcmp(RegNumbers[cnttemp],NumToReg)==0))
				{
					strcpy(RegNumbers[cnttemp],NumToReg);
					break;
				}
			}
		}
		else
		{
			strcpy(RegNumbers[0],NumToReg);
			for(cnttemp=1;cnttemp<10;cnttemp++)
				strcpy(RegNumbers[cnttemp],"");
		}
		fd = API_FS_Open(regnumfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
		if ( fd < 0)
		{
			Trace(1,"Open file failed:%d",fd);
			RegStat = false;
		}
		ret = API_FS_Write(fd, (uint8_t*)RegNumbers, 200);
		if(ret<=0)
			RegStat = false;
		API_FS_Close(fd);
	}
	if(RegStat == true)
		Play_wt588(VMSG_RegNewNum_Suc);
	else
		Play_wt588(VMSG_RegNewNum_Fail);
	ReadCfg();	//Update configuration global variables.
}
//function to to read total number of contacts present in the phone book
int8_t RegNumCheck(void)
{
	uint8_t cnt,cnttemp;
/*
	fd = API_FS_Open(regnumfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
	if ( fd < 0)
	{
		Trace(1,"Open file failed:%d",fd);
		return 0;
	}
	ret = API_FS_Read(fd,(uint8_t *)PhoneNumbers,200);
	API_FS_Close(fd);
	if(ret == 0)
		return 0;
*/
	cnt =0;
	for(cnttemp=0;cnttemp<10;cnttemp++)
	{
		if(!(strcmp(RegNumbers[cnttemp],"")==0))
			cnt++;
	}

	return cnt;//TODO
}

//function to unregister a number from phone book

void UnRegNum(void)
{
	uint8_t NumToUnReg[20],cnt,cnttemp,num;
	bool UnRegStat = true;
	bool NumPresent = false;
//	uint8_t PhoneNumbers[10][20];
    int32_t fd;
    int32_t ret;
	Play_wt588(VMSG_UnRegNum_resp);
	cnt = 0;
	memset(NumToUnReg,0,20);
	while(1)
	{
		num = IVRS_ReqWait(IVRS_TimMax);
		if(num == '#')
			break;
		else if((num >= '0') && (num <= '9'))
			NumToUnReg[cnt++] = num;
		else if(cnt>15)
		{
			Play_wt588(VMSG_UnRegNum_Fail);
			return;
		}
		if(num == 0xff)
			return;
	}
	Play_wt588(VMSG_RegNewNum_Read);
	for(cnttemp = 0;cnttemp<cnt;cnttemp++)
	{
		Play_wt588(NumToUnReg[cnttemp]);
		OS_Sleep(VMSG_Interval);
	}
	Play_wt588(VMSG_RegNewNum_Confrm);
	if(IVRS_ReqWait(IVRS_TimMax) != '1')		//if not confirmed within time	by pressing '1'
		UnRegStat = false;
	else
	{
		/*
		fd = API_FS_Open(regnumfile, FS_O_RDWR | FS_O_CREAT, 0);	//"Security" JSON Object value as true
		if ( fd < 0)
		{
			Trace(1,"Open file failed:%d",fd);
			UnRegStat = false;
		}
		ret = API_FS_Read(fd,(uint8_t *)PhoneNumbers,200);
		for(cnttemp=0;cnttemp<10;cnttemp++)
		{
			Trace(1,"Number at location %d is %s",cnttemp,PhoneNumbers[cnttemp]);
			OS_Sleep(50);
		}
		API_FS_Close(fd);
		*/
		for(cnttemp=0;cnttemp<10;cnttemp++)
		{
			if(strcmp(RegNumbers[cnttemp],NumToUnReg) == 0)
			{
				strcpy(RegNumbers[cnttemp],"");
				NumPresent = true;
				break;
			}
		}
		fd = API_FS_Open(regnumfile, FS_O_RDWR | FS_O_CREAT, 0);	//Open Phone numbers files
#if(RDBG)
		for(cnttemp=0;cnttemp<10;cnttemp++)
			Trace(1,"Number present at %d = %s",cnttemp,RegNumbers[cnttemp]);
#endif
		if ( fd < 0)
		{
			Trace(1,"Open file failed:%d",fd);
			UnRegStat = false;
		}
		ret = API_FS_Write(fd, (uint8_t*)RegNumbers, 200);
		if(ret<=0)
			UnRegStat = false;
		API_FS_Close(fd);
	}
	if(NumPresent == true)
	{
		if(UnRegStat == true)
			Play_wt588(VMSG_UnRegNum_Suc);
		else
			Play_wt588(VMSG_UnRegNum_Fail);
	}
	else
		Play_wt588(VMSG_UnRegNum_NoNum);

	ReadCfg();	//Update configuration global variables.
}

//function to read a phone number at particular location

uint8_t ReadNum(void)
{
	uint8_t cnt,UsrReq;
	while(1)
	{
		Play_wt588(VMSG_ReadRegNums_Resp);
		IVRS_NavigationMenu();
		UsrReq = IVRS_ReqWait(IVRS_TimMax);
		if((UsrReq == 42) || (UsrReq == 35)) //* = 42 or # = 35
			return UsrReq;
		if((UsrReq>='0') && (UsrReq <= '9'))
		{
			/*
			fd = API_FS_Open(regnumfile, FS_O_RDONLY|FS_O_CREAT, 0);	//"Security" JSON Object value as true
			if ( fd < 0)
			{
				Trace(1,"Open file failed:%d",fd);
				Play_wt588(VMSG_ReadRegNums_Fail);
				return 0xff;
			}
			ret = API_FS_Read(fd,(uint8_t *)PhoneNumbers,200);
			for(cnttemp=0;cnttemp<10;cnttemp++)
			{
				Trace(1,"Number at location %d is %s",cnttemp,PhoneNumbers[cnttemp]);
				OS_Sleep(50);
			}
			*/
			Play_wt588(VMSG_ReadRegNums_Start);
			OS_Sleep(VMSG_Interval);
			Play_wt588(UsrReq);
			OS_Sleep(VMSG_Interval);
			Play_wt588(VMSG_ReadRegNums_Loc);
			if(strcmp(RegNumbers[UsrReq-0x30],"")==0)
			{
				Play_wt588(VMSG_ReadRegNums_Fail);
			}
			else
			{
				cnt=0;
				while(1)
				{
					if((RegNumbers[UsrReq-0x30][cnt]!=0)&&(cnt<20))
					{
						Play_wt588(RegNumbers[UsrReq-0x30][cnt]);
						cnt++;
						OS_Sleep(VMSG_Interval);
					}
					else
						break;
				}
				break;
			}
		}
		if(UsrReq == 0xff)
			return 0xff;
	}
	return 0xff;
}
bool SecurityCheck(API_Event_t *CallSMSEvent)
{
	uint8_t cnttemp,UsrNumTemp1[20],UsrNumTemp2[20];
	bool AnsReject = false;
	if(!SecurityEnCheck())
	{
	///	CALL_Answer();
		return true;
	}
	else
	{
		if((strcmp(CallSMSEvent->pParam1,SmartKarshakNum1)==0) ||
			(strcmp(CallSMSEvent->pParam1,SmartKarshakNum2)==0) ||
			(strcmp(CallSMSEvent->pParam1,SmartKarshakNum3)== 0) ||
			(strcmp(CallSMSEvent->pParam1,SmartKarshakNumInt1)==0) ||
			(strcmp(CallSMSEvent->pParam1,SmartKarshakNumInt2)==0) ||
			(strcmp(CallSMSEvent->pParam1,SmartKarshakNumInt3)==0) )
		{
				//CALL_Answer();
			return true;
		}
		else
		{
				/*
				fd = API_FS_Open(regnumfile, FS_O_RDONLY|FS_O_CREAT, 0);	//"Security" JSON Object value as true
				if ( fd < 0)
					AnsReject = true;	//if file opening fails
				ret = API_FS_Read(fd,(uint8_t *)PhoneNumbers,200);
				if(ret == 0)
					AnsReject = true;	//if there are no registered numbers.
				API_FS_Close(fd);	//close file
				*/
			for(cnttemp=0;cnttemp<10;cnttemp++)
			{
				strcpy(UsrNumTemp1,"+91");
				strcpy(UsrNumTemp2,"91");
				strcat(UsrNumTemp1,RegNumbers[cnttemp]);
				strcat(UsrNumTemp2,RegNumbers[cnttemp]);
				if((strcmp(CallSMSEvent->pParam1,UsrNumTemp1)==0) ||
					(strcmp(CallSMSEvent->pParam1,UsrNumTemp2)==0) ||
					(strcmp(CallSMSEvent->pParam1,RegNumbers[cnttemp])==0)
					)
				{
					AnsReject = true;
					break;
				}
			}
		}
		}
return AnsReject;
}
//This function checks the Incoming Call if security is enabled it checks for registered numbers
//if matches only it answers the call or else it will ignore the call
bool Answer_Call(API_Event_t *CallEvent)
{
	if(SecurityCheck(CallEvent))
		return CALL_Answer();
	else
		return CALL_HangUp();
}
