/*
 * audio.c
 *
 *  Created on: 31-Aug-2020
 *      Author: Raghu
 */
#include "SystemConf.h"

#if (OnChipAudio)

#include "stdint.h"

#define	MKSTR(a)		#a
#define	PATHSTR(s) 	MKSTR(s)



#ifdef ENGLISH
#define	DIR 		Audio/English/DAT
#endif
#ifdef HINDI
#define	DIR			Audio/Hindi/DAT
#endif
#ifdef TELUGU
#define DIR			Audio/Telugu/DAT
#endif

		//				Messages 0 to 9
const uint8_t msg000[]	=	{
								#include PATHSTR(DIR/000.dat)
																};

const uint8_t msg001[]	=	{
								#include PATHSTR(DIR/001.dat)
																};
const uint8_t msg002[]	=	{
								#include PATHSTR(DIR/002.dat)
																};

const uint8_t msg003[]	=	{
								#include PATHSTR(DIR/003.dat)
																};
const uint8_t msg004[]	=	{
								#include PATHSTR(DIR/004.dat)
																};
const uint8_t msg005[]	=	{
								#include PATHSTR(DIR/005.dat)
																};
const uint8_t msg006[]	=	{
								#include PATHSTR(DIR/006.dat)
																};
const uint8_t msg007[]	=	{
								#include PATHSTR(DIR/007.dat)
																};
const uint8_t msg008[]	=	{
								#include PATHSTR(DIR/008.dat)
																};
const uint8_t msg009[]	=	{
								#include PATHSTR(DIR/009.dat)
																};

//				Messages 10 to 19

const uint8_t msg010[]	=	{
								#include PATHSTR(DIR/010.dat)
																};
const uint8_t msg011[]	=	{
								#include PATHSTR(DIR/011.dat)
																};
const uint8_t msg012[]	=	{
								#include PATHSTR(DIR/012.dat)
																};
const uint8_t msg013[]	=	{
								#include PATHSTR(DIR/013.dat)
																};
const uint8_t msg014[]	=	{
								#include PATHSTR(DIR/014.dat)
																};
const uint8_t msg015[]	=	{
								#include PATHSTR(DIR/015.dat)
																};
const uint8_t msg016[]	=	{
								#include PATHSTR(DIR/016.dat)
																};
const uint8_t msg017[]	=	{
								#include PATHSTR(DIR/017.dat)
																};
const uint8_t msg018[]	=	{
								#include PATHSTR(DIR/018.dat)
																};
const uint8_t msg019[]	=	{
								#include PATHSTR(DIR/019.dat)
																};

//				Messages 20 to 29
const uint8_t msg020[]	=	{
								#include PATHSTR(DIR/020.dat)
																};
const uint8_t msg021[]	=	{
								#include PATHSTR(DIR/021.dat)
																};
const uint8_t msg022[]	=	{
								#include PATHSTR(DIR/022.dat)
																};
const uint8_t msg023[]	=	{
								#include PATHSTR(DIR/023.dat)
																};
const uint8_t msg024[]	=	{
								#include PATHSTR(DIR/024.dat)
																};
const uint8_t msg025[]	=	{
								#include PATHSTR(DIR/025.dat)
																};
const uint8_t msg026[]	=	{
								#include PATHSTR(DIR/026.dat)
																};
const uint8_t msg027[]	=	{
								#include PATHSTR(DIR/027.dat)
																};
const uint8_t msg028[]	=	{
								#include PATHSTR(DIR/028.dat)
																};
const uint8_t msg029[]	=	{
								#include PATHSTR(DIR/029.dat)
																};
//				Messages 30 to 39
const uint8_t msg030[]	=	{
								#include PATHSTR(DIR/030.dat)
																};
const uint8_t msg031[]	=	{
								#include PATHSTR(DIR/031.dat)
																};
const uint8_t msg032[]	=	{
								#include PATHSTR(DIR/032.dat)
																};
const uint8_t msg033[]	=	{
								#include PATHSTR(DIR/033.dat)
																};
const uint8_t msg034[]	=	{
								#include PATHSTR(DIR/034.dat)
																};
const uint8_t msg035[]	=	{
								#include PATHSTR(DIR/035.dat)
																};
const uint8_t msg036[]	=	{
								#include PATHSTR(DIR/036.dat)
																};
const uint8_t msg037[]	=	{
								#include PATHSTR(DIR/037.dat)
																};
const uint8_t msg038[]	=	{
								#include PATHSTR(DIR/038.dat)
																};
const uint8_t msg039[]	=	{
								#include PATHSTR(DIR/039.dat)
																};
//				Messages 40 to 49
const uint8_t msg040[]	=	{
								#include PATHSTR(DIR/040.dat)
																};
const uint8_t msg041[]	=	{
								#include PATHSTR(DIR/041.dat)
																};
const uint8_t msg042[]	=	{
								#include PATHSTR(DIR/042.dat)
																};
const uint8_t msg043[]	=	{
								#include PATHSTR(DIR/043.dat)
																};
const uint8_t msg044[]	=	{
								#include PATHSTR(DIR/044.dat)
																};
const uint8_t msg045[]	=	{
								#include PATHSTR(DIR/045.dat)
																};
const uint8_t msg046[]	=	{
								#include PATHSTR(DIR/046.dat)
																};
const uint8_t msg047[]	=	{
								#include PATHSTR(DIR/047.dat)
																};
const uint8_t msg048[]	=	{
								#include PATHSTR(DIR/048.dat)
																};
const uint8_t msg049[]	=	{
								#include PATHSTR(DIR/049.dat)
																};
//				Messages 50 to 59
const uint8_t msg050[]	=	{
								#include PATHSTR(DIR/050.dat)
																};
const uint8_t msg051[]	=	{
								#include PATHSTR(DIR/051.dat)
																};
const uint8_t msg052[]	=	{
								#include PATHSTR(DIR/052.dat)
																};
const uint8_t msg053[]	=	{
								#include PATHSTR(DIR/053.dat)
																};
const uint8_t msg054[]	=	{
								#include PATHSTR(DIR/054.dat)
																};
const uint8_t msg055[]	=	{
								#include PATHSTR(DIR/055.dat)
																};
const uint8_t msg056[]	=	{
								#include PATHSTR(DIR/056.dat)
																};
const uint8_t msg057[]	=	{
								#include PATHSTR(DIR/057.dat)
																};
const uint8_t msg058[]	=	{
								#include PATHSTR(DIR/058.dat)
																};
const uint8_t msg059[]	=	{
								#include PATHSTR(DIR/059.dat)
																};
//				Messages 60 to 69
const uint8_t msg060[]	=	{
								#include PATHSTR(DIR/060.dat)
																};
const uint8_t msg061[]	=	{
								#include PATHSTR(DIR/061.dat)
																};
const uint8_t msg062[]	=	{
								#include PATHSTR(DIR/062.dat)
																};
const uint8_t msg063[]	=	{
								#include PATHSTR(DIR/063.dat)
																};
const uint8_t msg064[]	=	{
								#include PATHSTR(DIR/064.dat)
																};
const uint8_t msg065[]	=	{
								#include PATHSTR(DIR/065.dat)
																};
const uint8_t msg066[]	=	{
								#include PATHSTR(DIR/066.dat)
																};
const uint8_t msg067[]	=	{
								#include PATHSTR(DIR/067.dat)
																};
const uint8_t msg068[]	=	{
								#include PATHSTR(DIR/068.dat)
																};
const uint8_t msg069[]	=	{
								#include PATHSTR(DIR/069.dat)
																};
//				Messages 70 to 79
const uint8_t msg070[]	=	{
								#include PATHSTR(DIR/070.dat)
																};
const uint8_t msg071[]	=	{
								#include PATHSTR(DIR/071.dat)
																};
const uint8_t msg072[]	=	{
								#include PATHSTR(DIR/072.dat)
																};
const uint8_t msg073[]	=	{
								#include PATHSTR(DIR/073.dat)
																};
const uint8_t msg074[]	=	{
								#include PATHSTR(DIR/074.dat)
																};
const uint8_t msg075[]	=	{
								#include PATHSTR(DIR/075.dat)
																};
const uint8_t msg076[]	=	{
								#include PATHSTR(DIR/076.dat)
																};
const uint8_t msg077[]	=	{
								#include PATHSTR(DIR/077.dat)
																};
const uint8_t msg078[]	=	{
								#include PATHSTR(DIR/078.dat)
																};
const uint8_t msg079[]	=	{
								#include PATHSTR(DIR/079.dat)
																};
//				Messages 80 to 89
const uint8_t msg080[]	=	{
								#include PATHSTR(DIR/080.dat)
																};
const uint8_t msg081[]	=	{
								#include PATHSTR(DIR/081.dat)
																};
const uint8_t msg082[]	=	{
								#include PATHSTR(DIR/082.dat)
																};
const uint8_t msg083[]	=	{
								#include PATHSTR(DIR/083.dat)
																};
const uint8_t msg084[]	=	{
								#include PATHSTR(DIR/084.dat)
																};
const uint8_t msg085[]	=	{
								#include PATHSTR(DIR/085.dat)
																};
const uint8_t msg086[]	=	{
								#include PATHSTR(DIR/086.dat)
																};
const uint8_t msg087[]	=	{
								#include PATHSTR(DIR/087.dat)
																};
const uint8_t msg088[]	=	{
								#include PATHSTR(DIR/088.dat)
																};
const uint8_t msg089[]	=	{
								#include PATHSTR(DIR/089.dat)
																};
//				Messages 90 to 100
const uint8_t msg090[]	=	{
								#include PATHSTR(DIR/090.dat)
																};
const uint8_t msg091[]	=	{
								#include PATHSTR(DIR/091.dat)
																};
const uint8_t msg092[]	=	{
								#include PATHSTR(DIR/092.dat)
																};
const uint8_t msg093[]	=	{
								#include PATHSTR(DIR/093.dat)
																};
const uint8_t msg094[]	=	{
								#include PATHSTR(DIR/094.dat)
																};
const uint8_t msg095[]	=	{
								#include PATHSTR(DIR/095.dat)
																};
const uint8_t msg096[]	=	{
								#include PATHSTR(DIR/096.dat)
																};
const uint8_t msg097[]	=	{
								#include PATHSTR(DIR/097.dat)
																};
const uint8_t msg098[]	=	{
								#include PATHSTR(DIR/098.dat)
																};
const uint8_t msg099[]	=	{
								#include PATHSTR(DIR/099.dat)
																};
//				Messages 100 to 109
const uint8_t msg100[]	=	{
								#include PATHSTR(DIR/100.dat)
																};
const uint8_t msg101[]	=	{
								#include PATHSTR(DIR/101.dat)
																};
const uint8_t msg102[]	=	{
								#include PATHSTR(DIR/102.dat)
																};
const uint8_t msg103[]	=	{
								#include PATHSTR(DIR/103.dat)
																};
const uint8_t msg104[]	=	{
								#include PATHSTR(DIR/104.dat)
																};
const uint8_t msg105[]	=	{
								#include PATHSTR(DIR/105.dat)
																};
const uint8_t msg106[]	=	{
								#include PATHSTR(DIR/106.dat)
																};
const uint8_t msg107[]	=	{
								#include PATHSTR(DIR/107.dat)
																};
const uint8_t msg108[]	=	{
								#include PATHSTR(DIR/108.dat)
																};
const uint8_t msg109[]	=	{
								#include PATHSTR(DIR/109.dat)
																};
//				Messages 110 to 119

const uint8_t msg110[]	=	{
								#include PATHSTR(DIR/110.dat)
																};
const uint8_t msg111[]	=	{
								#include PATHSTR(DIR/111.dat)
																};
const uint8_t msg112[]	=	{
								#include PATHSTR(DIR/112.dat)
																};
const uint8_t msg113[]	=	{
								#include PATHSTR(DIR/113.dat)
																};
const uint8_t msg114[]	=	{
								#include PATHSTR(DIR/114.dat)
																};
const uint8_t msg115[]	=	{
								#include PATHSTR(DIR/115.dat)
																};
const uint8_t msg116[]	=	{
								#include PATHSTR(DIR/116.dat)
																};
const uint8_t msg117[]	=	{
								#include PATHSTR(DIR/117.dat)
																};
const uint8_t msg118[]	=	{
								#include PATHSTR(DIR/118.dat)
																};
const uint8_t msg119[]	=	{
								#include PATHSTR(DIR/119.dat)
																};
//				Messages 120 to 129
const uint8_t msg120[]	=	{
								#include PATHSTR(DIR/110.dat)
																};
const uint8_t msg121[]	=	{
								#include PATHSTR(DIR/121.dat)
																};
const uint8_t msg122[]	=	{
								#include PATHSTR(DIR/122.dat)
																};
const uint8_t msg123[]	=	{
								#include PATHSTR(DIR/123.dat)
																};
const uint8_t msg124[]	=	{
								#include PATHSTR(DIR/124.dat)
																};
const uint8_t msg125[]	=	{
								#include PATHSTR(DIR/125.dat)
																};
const uint8_t msg126[]	=	{
								#include PATHSTR(DIR/126.dat)
																};
const uint8_t msg127[]	=	{
								#include PATHSTR(DIR/127.dat)
																};
const uint8_t msg128[]	=	{
								#include PATHSTR(DIR/128.dat)
																};
const uint8_t msg129[]	=	{
								#include PATHSTR(DIR/129.dat)
																};
//				Messages 130 to 139
const uint8_t msg130[]	=	{
								#include PATHSTR(DIR/130.dat)
																};
const uint8_t msg131[]	=	{
								#include PATHSTR(DIR/131.dat)
																};
const uint8_t msg132[]	=	{
								#include PATHSTR(DIR/132.dat)
																};
const uint8_t msg133[]	=	{
								#include PATHSTR(DIR/133.dat)
																};
const uint8_t msg134[]	=	{
								#include PATHSTR(DIR/134.dat)
																};
const uint8_t msg135[]	=	{
								#include PATHSTR(DIR/135.dat)
																};
const uint8_t msg136[]	=	{
								#include PATHSTR(DIR/136.dat)
																};
const uint8_t msg137[]	=	{
								#include PATHSTR(DIR/137.dat)
																};
const uint8_t msg138[]	=	{
								#include PATHSTR(DIR/138.dat)
																};
const uint8_t msg139[]	=	{
								#include PATHSTR(DIR/139.dat)
																};
//				Messages 139 to 140
const uint8_t msg140[]	=	{
								#include PATHSTR(DIR/140.dat)
																};
const uint8_t msg141[]	=	{
								#include PATHSTR(DIR/141.dat)
																};
const uint8_t msg142[]	=	{
								#include PATHSTR(DIR/142.dat)
																};
const uint8_t msg143[]	=	{
								#include PATHSTR(DIR/143.dat)
																};
const uint8_t msg144[]	=	{
								#include PATHSTR(DIR/144.dat)
																};
const uint8_t msg145[]	=	{
								#include PATHSTR(DIR/145.dat)
																};
const uint8_t msg146[]	=	{
								#include PATHSTR(DIR/146.dat)
																};
const uint8_t msg147[]	=	{
								#include PATHSTR(DIR/147.dat)
																};
const uint8_t msg148[]	=	{
								#include PATHSTR(DIR/148.dat)
																};
const uint8_t msg149[]	=	{
								#include PATHSTR(DIR/149.dat)
																};

const msgary audmsgs[]=
{
		//				Messages 000 to 009
		{.Size=sizeof(msg000),.data=msg000},
		{.Size=sizeof(msg001),.data=msg001},
		{.Size=sizeof(msg002),.data=msg002},
		{.Size=sizeof(msg003),.data=msg003},
		{.Size=sizeof(msg004),.data=msg004},
		{.Size=sizeof(msg005),.data=msg005},
		{.Size=sizeof(msg006),.data=msg006},
		{.Size=sizeof(msg007),.data=msg007},
		{.Size=sizeof(msg008),.data=msg008},
		{.Size=sizeof(msg009),.data=msg009},

		//				Messages 010 to 019
		{.Size=sizeof(msg010),.data=msg010},
		{.Size=sizeof(msg011),.data=msg011},
		{.Size=sizeof(msg012),.data=msg012},
		{.Size=sizeof(msg013),.data=msg013},
		{.Size=sizeof(msg014),.data=msg014},
		{.Size=sizeof(msg015),.data=msg015},
		{.Size=sizeof(msg016),.data=msg016},
		{.Size=sizeof(msg017),.data=msg017},
		{.Size=sizeof(msg018),.data=msg018},
		{.Size=sizeof(msg019),.data=msg019},

		//				Messages 020 to 029
		{.Size=sizeof(msg020),.data=msg020},
		{.Size=sizeof(msg021),.data=msg021},
		{.Size=sizeof(msg022),.data=msg022},
		{.Size=sizeof(msg023),.data=msg023},
		{.Size=sizeof(msg024),.data=msg024},
		{.Size=sizeof(msg025),.data=msg025},
		{.Size=sizeof(msg026),.data=msg026},
		{.Size=sizeof(msg027),.data=msg027},
		{.Size=sizeof(msg028),.data=msg028},
		{.Size=sizeof(msg029),.data=msg029},
		//				Messages 030 to 039
		{.Size=sizeof(msg030),.data=msg030},
		{.Size=sizeof(msg031),.data=msg031},
		{.Size=sizeof(msg032),.data=msg032},
		{.Size=sizeof(msg033),.data=msg033},
		{.Size=sizeof(msg034),.data=msg034},
		{.Size=sizeof(msg035),.data=msg035},
		{.Size=sizeof(msg036),.data=msg036},
		{.Size=sizeof(msg037),.data=msg037},
		{.Size=sizeof(msg038),.data=msg038},
		{.Size=sizeof(msg039),.data=msg039},
		//				Messages 040 to 049
		{.Size=sizeof(msg040),.data=msg040},
		{.Size=sizeof(msg041),.data=msg041},
		{.Size=sizeof(msg042),.data=msg042},
		{.Size=sizeof(msg043),.data=msg043},
		{.Size=sizeof(msg044),.data=msg044},
		{.Size=sizeof(msg045),.data=msg045},
		{.Size=sizeof(msg046),.data=msg046},
		{.Size=sizeof(msg047),.data=msg047},
		{.Size=sizeof(msg048),.data=msg048},
		{.Size=sizeof(msg049),.data=msg049},
		//				Messages 050 to 059
		{.Size=sizeof(msg050),.data=msg050},
		{.Size=sizeof(msg051),.data=msg051},
		{.Size=sizeof(msg052),.data=msg052},
		{.Size=sizeof(msg053),.data=msg053},
		{.Size=sizeof(msg054),.data=msg054},
		{.Size=sizeof(msg055),.data=msg055},
		{.Size=sizeof(msg056),.data=msg056},
		{.Size=sizeof(msg057),.data=msg057},
		{.Size=sizeof(msg058),.data=msg058},
		{.Size=sizeof(msg059),.data=msg059},
		//				Messages 060 to 069
		{.Size=sizeof(msg060),.data=msg060},
		{.Size=sizeof(msg061),.data=msg061},
		{.Size=sizeof(msg062),.data=msg062},
		{.Size=sizeof(msg063),.data=msg063},
		{.Size=sizeof(msg064),.data=msg064},
		{.Size=sizeof(msg065),.data=msg065},
		{.Size=sizeof(msg066),.data=msg066},
		{.Size=sizeof(msg067),.data=msg067},
		{.Size=sizeof(msg068),.data=msg068},
		{.Size=sizeof(msg069),.data=msg069},
		//				Messages 070 to 079
		{.Size=sizeof(msg070),.data=msg070},
		{.Size=sizeof(msg071),.data=msg071},
		{.Size=sizeof(msg072),.data=msg072},
		{.Size=sizeof(msg073),.data=msg073},
		{.Size=sizeof(msg074),.data=msg074},
		{.Size=sizeof(msg075),.data=msg075},
		{.Size=sizeof(msg076),.data=msg076},
		{.Size=sizeof(msg077),.data=msg077},
		{.Size=sizeof(msg078),.data=msg078},
		{.Size=sizeof(msg079),.data=msg079},
		//				Messages 080 to 089
		{.Size=sizeof(msg080),.data=msg080},
		{.Size=sizeof(msg081),.data=msg081},
		{.Size=sizeof(msg082),.data=msg082},
		{.Size=sizeof(msg083),.data=msg083},
		{.Size=sizeof(msg084),.data=msg084},
		{.Size=sizeof(msg085),.data=msg085},
		{.Size=sizeof(msg086),.data=msg086},
		{.Size=sizeof(msg087),.data=msg087},
		{.Size=sizeof(msg088),.data=msg088},
		{.Size=sizeof(msg089),.data=msg089},
		//				Messages 090 to 099
		{.Size=sizeof(msg090),.data=msg090},
		{.Size=sizeof(msg091),.data=msg091},
		{.Size=sizeof(msg092),.data=msg092},
		{.Size=sizeof(msg093),.data=msg093},
		{.Size=sizeof(msg094),.data=msg094},
		{.Size=sizeof(msg095),.data=msg095},
		{.Size=sizeof(msg096),.data=msg096},
		{.Size=sizeof(msg097),.data=msg097},
		{.Size=sizeof(msg098),.data=msg098},
		{.Size=sizeof(msg099),.data=msg099},
		//				Messages 100 to 109
		{.Size=sizeof(msg100),.data=msg100},
		{.Size=sizeof(msg101),.data=msg101},
		{.Size=sizeof(msg102),.data=msg102},
		{.Size=sizeof(msg103),.data=msg103},
		{.Size=sizeof(msg104),.data=msg104},
		{.Size=sizeof(msg105),.data=msg105},
		{.Size=sizeof(msg106),.data=msg106},
		{.Size=sizeof(msg107),.data=msg107},
		{.Size=sizeof(msg108),.data=msg108},
		{.Size=sizeof(msg109),.data=msg109},
		//				Messages 110 to 119
		{.Size=sizeof(msg110),.data=msg110},
		{.Size=sizeof(msg111),.data=msg111},
		{.Size=sizeof(msg112),.data=msg112},
		{.Size=sizeof(msg113),.data=msg113},
		{.Size=sizeof(msg114),.data=msg114},
		{.Size=sizeof(msg115),.data=msg115},
		{.Size=sizeof(msg116),.data=msg116},
		{.Size=sizeof(msg117),.data=msg117},
		{.Size=sizeof(msg118),.data=msg118},
		{.Size=sizeof(msg119),.data=msg119},
		//				Messages 120 to 129
		{.Size=sizeof(msg120),.data=msg120},
		{.Size=sizeof(msg121),.data=msg121},
		{.Size=sizeof(msg122),.data=msg122},
		{.Size=sizeof(msg123),.data=msg123},
		{.Size=sizeof(msg124),.data=msg124},
		{.Size=sizeof(msg125),.data=msg125},
		{.Size=sizeof(msg126),.data=msg126},
		{.Size=sizeof(msg127),.data=msg127},
		{.Size=sizeof(msg128),.data=msg128},
		{.Size=sizeof(msg129),.data=msg129},
		//				Messages 130 to 139
		{.Size=sizeof(msg130),.data=msg130},
		{.Size=sizeof(msg131),.data=msg131},
		{.Size=sizeof(msg132),.data=msg132},
		{.Size=sizeof(msg133),.data=msg133},
		{.Size=sizeof(msg134),.data=msg134},
		{.Size=sizeof(msg135),.data=msg135},
		{.Size=sizeof(msg136),.data=msg136},
		{.Size=sizeof(msg137),.data=msg137},
		{.Size=sizeof(msg138),.data=msg138},
		{.Size=sizeof(msg139),.data=msg139},
		//				Messages 140 to 149
		{.Size=sizeof(msg140),.data=msg140},
		{.Size=sizeof(msg141),.data=msg141},
		{.Size=sizeof(msg142),.data=msg142},
		{.Size=sizeof(msg143),.data=msg143},
		{.Size=sizeof(msg144),.data=msg144},
		{.Size=sizeof(msg145),.data=msg145},
		{.Size=sizeof(msg146),.data=msg146},
		{.Size=sizeof(msg147),.data=msg147},
		{.Size=sizeof(msg148),.data=msg148},
		{.Size=sizeof(msg149),.data=msg149}


};

#endif
