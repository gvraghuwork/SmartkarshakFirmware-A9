/*
 * utilities.c
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */
/*  Function to Object value from JSON string
 * 		Inputs : json - json string
 * 				tok - pointer to token list
 * 				name	- pointer to the object name
 * 				value	- pointer to the object value to store
 * 				cnt		- total number of tokens available
 * 		Output : returns integer if success returns 0
 * 		        if the name of object is not found returns -1
 *
 *
 */
#include "systemconf.h"

uint8_t dtmfList[20][2] = {	{1,3},	//'0'
							{0,0},  //'1'
							{1,0},  //'2'
							{2,0},	//'3'
							{0,1},	//'4'
							{1,1},	//'5'
							{2,1},	//'6'
							{0,2},	//'7'
							{1,2},	//'8'
							{2,2},	//'9'
							{3,0},	//'A'
							{3,1},	//'B'
							{3,2},	//'C'
							{3,3},	//'D'
							{1,3},	//'*'
							{1,2},	//'#'
							{0,0},	// Single Tone 425Hz
							{1,0},	//Single Tone 950Hz
							{2,0},	//Single Tone 1400Hz
							{3,0},	//single Tone 1800Hz
									};

int jsonget(const char *json, jsmntok_t *tok, const char *name, char *value, int cnt)
{
	int i;
	for(i= 0;i<cnt;i++)
	{
		if ((tok+i)->type != JSMN_STRING)
			continue;
		else if( (int) strlen(name) != ((tok+i)->end - (tok+i)->start))
			continue;
		else if(strncmp(json + (tok+i)->start, name, ((tok+i)->end - (tok+i)->start)) != 0)
			continue;
		else
		{
			strncpy(value, json+(tok+i+1)->start,((tok+i+1)->end - (tok+i+1)->start));
			*(value+((tok+i+1)->end - (tok+i+1)->start)) = 0;	//end of string
			return 0;
		}
	}

	return -1; //if object name not found return -1
}
//Function to play dtmf tone
// Param1: dtmf tone number
// param2: playRemote true to play remote, false play local
// param3: Duration in ms
void dtmfPlayTone(uint8_t dtmf, bool playRemote,uint32_t Duration)
{
	uint32_t hwptonebk = hwp_aif->tone;
	uint32_t hwpctlbk = hwp_aif->ctrl;
	if(hwp_aif->tone & 1)  //if unfortunately enabled disable it
	{
		hwp_aif->tone &= ~1;
		OS_Sleep(1000);
	}

	if(dtmf<16)
	{
		hwp_aif->tone = (hwp_aif->tone & ~(0xf<<4))
						|( AIF_DTMF_FREQ_COL(dtmfList[dtmf][0])<<4)
						| 	(AIF_DTMF_FREQ_ROW(dtmfList[dtmf][1]) <<6);
		hwp_aif->tone &= ~(1<<1);		//Select DTMF mode
	}
	else if((dtmf>=16)&&(dtmf<20))
	{
		hwp_aif->tone = (hwp_aif->tone & ~(3<<8)) | (AIF_COMFORT_FREQ(dtmfList[dtmf][0])<<8);
		hwp_aif->tone |= (1<<1);  //select comfort tone
	}  //above 20 there are no tones to play on RDA8955
	hwp_aif->tone &= ~(3<<12);		//gain maximum
	if(playRemote)
		hwp_aif->ctrl |= (1<<31);
	hwp_aif->tone |= 1;	//enable dtmf tone
	OS_Sleep(Duration);
	hwp_aif->tone &= ~1;	//disable dtmf tone if unfortunately enabled

	hwp_aif->tone = hwptonebk;	//restore reg configuration
	hwp_aif->ctrl = hwpctlbk;

	hwp_aif->tone &= ~1;	//disable dtmf tone if unfortunately enabled

}

//C substring function definition
void substring(char *s, char *sub, int p, int l)
{
   int c = 0;

   while (c < l) {
      sub[c] = s[p+c-1];
      c++;
   }
   sub[c] = '\0';
}
