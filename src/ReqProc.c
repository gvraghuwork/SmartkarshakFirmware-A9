/*
 * ReqProc.c
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */

#include "SystemConf.h"

jsmn_parser jparse;
jsmntok_t jtokens[50]; /* We expect no more than 128 tokens */
char jsonObjVal[25];
int16_t	MotTmOutCntr;	//Motor timeout counter.
bool OnbyApp;

#if 0
void SafeStopMotor(void *pvParameters)
{
	while(1)
	{
		MotTmOutCntr++;
		if(MotTmOutCntr>720)	//The Motor is not attended for One Hour
		{
			if((MStatus == true) && (OnbyApp == true))  //Motor is on and turned on by App.
			{
	//		gpio_write(StopRelay,1);
	//		xTaskNotifyGive(xHandleClrRlys);
			Trace(1,"\nMotor is turned Off as it is not attended by the App....");
			OnbyApp = false;
			}
			MotTmOutCntr=0;
		}
		SysDelayMs(5000);
	}
}
#endif
void ReqProc(char *rcv_buf,char *send_buf, int len)
{
	int r;
	jsmn_init(&jparse);	//initialize the JSON Object
	r = jsmn_parse(&jparse, rcv_buf, len,jtokens,sizeof(jtokens)/sizeof(jtokens[0]));

	if( (r<1) || jtokens[0].type != JSMN_OBJECT)
	{
	     strcpy(send_buf,"ERROR");
	}
	else
	{
	  	//check for request type
	   	if(jsonget(rcv_buf,jtokens,"ReqType",jsonObjVal,r)!=-1)  //if the ReqType exists in
	   	{
	   		if(strcmp(jsonObjVal,"Status")==0)
	   		{
	   			if((jsonget(rcv_buf,jtokens,"StatPass",jsonObjVal,r)!=-1)&&
	       					(strcmp(jsonObjVal,StatPass)==0))
	   			{
	   				strcpy(send_buf,"{ \"ReqResp\":\"Status\"");
	   				MStatus?strcat(send_buf,",\"MotStatus\":\"On\""):
	   						strcat(send_buf,",\"MotStatus\":\"Off\"");
	   				PhA?strcat(send_buf,",\"PhA\":\"On\""):
	        				strcat(send_buf,",\"PhA\":\"Off\"");
	        		PhB?strcat(send_buf,",\"PhB\":\"On\""):
	        				 strcat(send_buf,",\"PhB\":\"Off\"");
	        		PhC?strcat(send_buf,",\"PhC\":\"On\""):
	        				  strcat(send_buf,",\"PhC\":\"Off\"");
	        		strcat(send_buf,"}");
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}
	        }
	        else if(strcmp(jsonObjVal,"Control")==0)
	        {
	        	if((jsonget(rcv_buf,jtokens,"ConPass",jsonObjVal,r)!=-1)&&
	        				(strcmp(jsonObjVal,ConPass)==0))
	        	{
	        		if(jsonget(rcv_buf,jtokens,"OnOff",jsonObjVal,r)!=-1)
	        		{
	        			strcpy(send_buf,"{ \"ReqResp\":\"Control\"");
	        			if(strcmp(jsonObjVal,"On")==0)
	        			{
	        				if((MStatus == false) && (PhA == true) && (PhB == true) && (PhC == true))
	        				{
	        					strcat(send_buf,",\"MotStatus\":\"Updating\"");
	        					MotTmOutCntr = 0;		//it will be reset while starting the Motor.
	        					OnbyApp = true;		//Motor is turned on App
	        					MotorOn();
	        					//GPIO_SetLevel(OnRelayCfg,GPIO_LEVEL_HIGH);
	        					//OS_ReleaseSemaphore(semClearRelay);
	        				}
	        				else
	        				{
	        					MStatus?strcat(send_buf,",\"MotStatus\":\"On\""):
	        						    strcat(send_buf,",\"MotStatus\":\"Off\"");
	        				}
		        			PhA?strcat(send_buf,",\"PhA\":\"On\""):
		        				strcat(send_buf,",\"PhA\":\"Off\"");
		        			PhB?strcat(send_buf,",\"PhB\":\"On\""):
		        				strcat(send_buf,",\"PhB\":\"Off\"");
		        			PhC?strcat(send_buf,",\"PhC\":\"On\""):
		        				strcat(send_buf,",\"PhC\":\"Off\"");
		        			strcat(send_buf,"}");

	        			}
	        			else if (strcmp(jsonObjVal,"Off")==0)
	        			{
	        				MotorOff();
	        				//GPIO_SetLevel(OffRelayCfg,GPIO_LEVEL_HIGH);
	        				//OS_ReleaseSemaphore(semClearRelay);
	           				if(MStatus == true)
	        				{
	        					OnbyApp = false;
	        					strcat(send_buf,",\"MotStatus\":\"Updating\"");
	        				}
	        				else
	        					strcat(send_buf,",\"MotStatus\":\"Off\"");

		        			PhA?strcat(send_buf,",\"PhA\":\"On\""):
		        				strcat(send_buf,",\"PhA\":\"Off\"");
		        			PhB?strcat(send_buf,",\"PhB\":\"On\""):
		        				strcat(send_buf,",\"PhB\":\"Off\"");
		        			PhC?strcat(send_buf,",\"PhC\":\"On\""):
		        				strcat(send_buf,",\"PhC\":\"Off\"");
		        			strcat(send_buf,"}");
	        			}
	        			else
	        			{
	        				strcpy(send_buf,"Unknown Control Request");
	        			}

	        		}
	        		else
	        		{
	        			strcpy(send_buf,"Unknown Control Operation");
	        		}
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}

	        }//End of Control Request
	        else if(strcmp(jsonObjVal,"Update")==0)
	        {
	        	if((jsonget(rcv_buf,jtokens,"SysPass",jsonObjVal,r)!=-1)
	        			||(strcmp(jsonObjVal,SysPass)==0))
	        	{
	        		if((jsonget(rcv_buf,jtokens,"SysUser",SysUser,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"SysNewPass",SysPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"TCPPortNum",TCPPortNum,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"StatPass",StatPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ConPass",ConPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"MqttServer",MqttServer,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"MqttUserName",MqttUserName,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"MqttUserPass",MqttUserPass,r)==-1)
						)
	        		{

	        			strcpy(send_buf,"Insufficient Configuration Data");
	          			OS_Sleep(500);
	        			//SysDelayMs(500);
	           		}
	        		else
	        		{
	        			strcpy(send_buf,"{ \"");strcat(send_buf,"ReqResp");strcat(send_buf,"\" : \"");strcat(send_buf,"Update");strcat(send_buf,"\" ," );
	        			STRCAT(send_buf,"SysUser",SysUser,",");
	        			STRCAT(send_buf,"SysPass",SysPass,",");
	        			STRCAT(send_buf,"StatPass",StatPass,",");
	        			STRCAT(send_buf,"ConPass",ConPass,",");
	        			STRCAT(send_buf,"TCPPortNum",TCPPortNum,",");
	        			STRCAT(send_buf,"MqttServer",MqttServer,",");
	        			STRCAT(send_buf,"MqttUserName",MqttUserName,",");
	        			STRCAT(send_buf,"MqttUserPass",MqttUserPass," } ");

	        			printf("\nNew System Configuration = %s",send_buf);
	           			if((jsonget(rcv_buf,jtokens,"SerialNum",SerialNum,r)!=-1))
	        			{
	        				printf("\n Serial Number is being loaded....");
	        				strcpy(send_buf,"{ \"SerialNum\":\"");strcat(send_buf,SerialNum);strcat(send_buf,"\" }");
	        			}
	        			printf("\n New configuration is updated...");

	        		}
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}
    			printf("\n System is restarting......");
    	//		SysDelayMs(1000);
    		//	sdk_system_restart();
    			PM_Restart();

	        }//End of Update Request
	        else if(strcmp(jsonObjVal,"SysInfo")==0)//System Info Request
	        {
	        	if((jsonget(rcv_buf,jtokens,"StatPass",jsonObjVal,r)!=-1)&&
   					(strcmp(jsonObjVal,StatPass)==0))
	        	{
	        		//send system information value
	        		strcpy(send_buf,"{ \"ReqResp\":\"SysInfo\"");
	        		STRCAT(send_buf,"HWVer",HWVER,",");
	        		STRCAT(send_buf,"FWVer",FWVER,",");
	        		STRCAT(send_buf,"SerialNum",SerialNum,"}");
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}

	        }
	        else
	        {
	        	strcpy(send_buf,"Unknown Request");
	         }
	   }
	   else
	   {
	        strcpy(send_buf,"Invalid Request");
	   }
}
}


