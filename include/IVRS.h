/*
 * IVRS.h
 *
 *  Created on: Dec 17, 2018
 *      Author: Raghavendra
 */

#ifndef IVRS_H_
#define IVRS_H_

#define	VMSG_Welcome			0				//000	- 	Welcome To Smart Karshak.  Smart control of your Pump Set
#define VMSG_MSTOP_Req			1				//001	-	Pump Set is running, Press 2 to stop
#define VMSG_MSTART_Req			2				//002	- 	Power Supply Available, Pump Set is not running, Press 1 to Start
#define VMSG_NoSupply			3				//003	- 	No Power Supply
#define VMSG_SettingsMenu		4				//004	- 	Goto settings Menu, Press 3
#define VMSG_MSTART_Resp		5				//005	- 	Pump set is successfully Started
#define VMSG_MSTOP_Resp			6				//006	- 	Pump Set is Successfully Stopped
#define VMSG_MFAIL_Resp			7				//007	-	Failed to complete the Operation
#define VMSG_MRequest_Wait		8				//008	-	Your Request is processing, Please Wait
												//009	-
#define	VMSG_SettingsWlcme		10				//010	-	Welcome to Settings Page
#define	VMSG_AutoStartMenu		11				//011	-	Goto Auto Start Menu, Press 1
#define VMSG_SecurityMenu		12				//012	-	Goto Security Menu, Press 2
#define VMSG_AlertsMenu			13				//013	-	Goto Auto Alerts Menu, Press 3
#define VMSG_VoltStngMenu		14				//014	-	Goto Voltage Settings Menu, Press 4
												//015	-
												//016	-
												//017	-
												//018	-
												//019	-
#define VMSG_AutoStartWlcme		20				//020	-	Welcome to Auto Start Configuration
#define VMSG_AutoStartEn_Resp	21				//021	-	Auto Start is Enabled
#define VMSG_AutoStartDis_Resp	22				//022	-	Auto Start is Disabled
#define VMSG_AutoStartEn_Req	23				//023	-	To Enable Auto Start, Press 1
#define	VMSG_AutoStartDis_Req	24				//024	-	To Disable Auto Start, Press 2
#define VMSG_AutoStartConf		25				//025	-	Press 1, to confirm Auto Start Enable
#define VMSG_AutoStartUpFail	26				//026	-	AutoStart Update is failed
												//027	-
												//028	-
												//029	-
#define VMSG_SecurityWlcme		30				//030	-	Welcome to Security Configuration
#define VMSG_SecurityEn_Resp	31				//031	-	Your Device is Secured
#define VMSG_SecurityDis_Resp	32				//032	-	Your Device is Not Secured
#define VMSG_SecurityEn_Req		33				//033	-	Press 1, to Enable Security
#define VMSG_SecurityDis_Req	34				//034	-	Press 2, to Disable Security
#define VMSG_RegNewNum_Req		35				//035	-	Press 3, to Register a New Number
#define VMSG_UnRegNum_Req		36				//036	-	Press 4, to Delete Number
#define VMSG_ReadRegNumbers_Req	37				//037	-	Press 5, to Read the Numbers Present
#define VMSG_RegNoNums_Resp		38				//038	-	No Numbers Registered, Please Register atleast one Phone Number to enable security
#define VMSG_SecUpFail			39				//039	-	Security Updation Failed
#define VMSG_GotoPrevMenu		40				//040	-	To goto Previous Menu, Press Hash
#define VMSG_GotoMainMenu		41				//041	-	To goto main menu, press star
#define VMSG_ReadMenu			42				//042	-	To Read the Menu Again, Press 9
												//043	-
												//044	-
												//045	-
												//046	-
												//047	-
#define VMSG_0					48				//048	-	Zero
#define VMSG_1					49				//049	-	One
#define VMSG_2					50				//050	-	Two
#define VMSG_3					51				//051	-	Three
#define VMSG_4					52				//052	-	Four
#define VMSG_5					53				//053	-	Five
#define VMSG_6					54				//054	- 	Six
#define VMSG_7					55				//055	-	Seven
#define VMSG_8					56				//056	-	Eight
#define VMSG_9					57				//057	-	Nine
												//058	-
												//059	-
#define VMSG_RegNewNum_Resp		60				//060	-	Please Enter a New Number followed by hash
#define VMSG_RegNewNum_Read		61				//061	-	The Number you have entered is
#define VMSG_RegNewNum_Confrm	62				//062	-	To confirm, Press 1
#define VMSG_RegNewNum_New_Req	63				//063	-	To Enter a new Number, Press 2
#define VMSG_RegNewNum_Suc		64				//064	-	Your Number is successfully Registered
#define VMSG_RegNewNum_Fail		65				//065	-	Fail to register number
#define VMSG_NumOfReg			66				//066	-	Numbers were Registered
												//067	-
												//068	-
												//069	-
#define VMSG_ReadRegNums_Resp	70				//070	-	Press 0 to 9 to read registered numbers
#define VMSG_ReadRegNums_Start	71				//071	-	The Number at
#define VMSG_ReadRegNums_Loc	72				//072	-	Location is
#define VMSG_ReadRegNums_Fail	73				//073	-	No number is present at location
												//074	-
												//075	-
												//076	-
												//077	-
												//078	-
												//079	-
#define VMSG_UnRegNum_resp		80				//080	-	Press the Number to Unregister followed by Hash
#define VMSG_UnRegNum_Confrm	81				//081	-	To Confirm Deletion, press 1
#define VMSG_UnRegNum_NoNum		82				//082	-	Number is not present to Unregister
#define VMSG_UnRegNum_Suc		83				//083	-	Successfully Unregistered
#define VMSG_UnRegNum_Fail		84				//084	-	Failed to Unregister the Number
												//085	-
												//086	-
												//087	-
												//088	-
												//089	-
												//090	-
#define VMSG_AlertsWlcme		91				//091	-	Welcome to Alerts Menu
#define VMSG_AlertsCallResp		92				//092	-	Goto Call Alerts Menu, Press 1
#define VMSG_AlertsSmsResp		93				//093	-	Goto SMS Alerts Menu, Press 2
												//094	-
												//095	-
												//096	-
												//097	-
												//098	-
												//099	-
#define	VMSG_AlertsCallWlcme	100				//100	-	Welcome to Call Alerts
#define VMSG_AlertsCallEnReq	101				//101	-	Call Alerts are Enabled, To Disable Press 2
#define VMSG_AlertsCallDisReq	102				//102	- 	Call Alerts are Disabled, To Enable Press 1
#define VMSG_AlertsCallEnResp	103				//103	- 	Call Alerts successfully Enabled.
#define VMSG_AlertsCallDisResp	104				//104	-	Call Alerts Successfully Disabled
#define VMSG_AlertsCallUpFail	105				//105	-	Call Alerts Update failed
												//106	-
												//107	-
												//108	-
												//109	-
#define	VMSG_AlertsSmsWlcme		110				//110	-	Welcome to SMS Alerts
#define VMSG_AlertsSmsEnReq		111				//111	-	SMS Alerts are Enabled, To Disable Press 2
#define VMSG_AlertsSmsDisReq	112				//112	- 	SMS Alerts are Disabled, To Enable Press 1
#define VMSG_AlertsSmsEnResp	113				//113	- 	SMS Alerts successfully Enabled.
#define VMSG_AlertsSmsDisResp	114				//114	-	SMS Alerts Successfully Disabled
#define VMSG_AlertsSmsUpFail	115				//115	-	SMS Alerts Update Failed
												//116	-
												//117	-
												//118	-
												//119	-
#define VMSG_VoltStngWlcme		120				//120	-	Welcome to Voltage Settings
#define VMSG_VoltStngResp		121				//121	-	The Present Voltage Setting is
#define VMSG_VoltStngReq		122				//122	-	Press 1 to 9 numbers to set new Voltage setting
#define	VMSG_VoltStngRespUp		123				//123	-	The Voltage setting is successfully updated.
#define VMSG_VoltStngRespUpFail 124				//124	-	Voltage Setting update failed
												//125	-
												//126	-
												//127	-
												//128	-
												//129	-
												//130	-

#define VMSG_Interval			500
#define IVRS_TimMax				15000

#define AutoEn_JSON			"{ \"AutoStart\" : \"TRUE\"  }"
#define AutoDis_JSON		"{ \"AutoStart\" : \"FALSE\" }"
#define AlertsCallEn_JSON	"{ \"AlertsCall\" : \"TRUE\" }"
#define AlertsCallDis_JSON	"{ \"AlertsCall\" : \"FALSE\"}"
#define AlertsSmSEn_JSON	"{ \"AlertsSMS\" : \"TRUE\"  }"
#define AlertsSmSDis_JSON	"{ \"AlertsSMS\" : \"FALSE\" }"

#define 	GobackKeyRcvd	if(dtmfrcvd!=0xff) return; OS_Sleep(VMSG_Interval);

#if (!OnChipAudio)
void Play_wt588(uint8_t );
#else
typedef struct{
			uint32_t Size;
			uint8_t * data;
		}msgary;
void Play_Msg(uint8_t );
#define Play_wt588	Play_Msg
#endif
void IVRS_Settings(void);
void IVRS_SettingsMenu(void);
uint8_t IVRS_AutoSettings(void);
uint8_t IVRS_AlertsSettings(void);
void IVRS_AlertsSettingsMenu(void);
uint8_t IVRS_VoltSettings(void);
void IVRS_NavigationMenu(void);
uint8_t IVRS_ReqWait(uint16_t );
uint8_t IVRS_SecuritySettings(void);
void IVRS_SecuritySettingsMenu(void);
void IVRS_NumReg(void);
uint8_t IVRS_NumUnReg(void);
void CallAlertsCh(bool );
void SmsAlertsCh(bool );

#endif /* IVRS_H_ */
