//Program to generate .lod file to be used with A9 GSM Module
//it takes a text file as source and generate .log file

#include<stdio.h>
#include<string.h>

#define BufSize 	0x10000
	
#define startstr		"#$mode=flsh_spi32m \n"\
						"#$sectormap=(16 x 4k, 57 x 64k, 96 x 4k) \n"\
						"#$base=0x08000000 \n#$spacesize=0x08000000 \n"\
						"#$FLSH_MODEL=flsh_spi32m \n"\
						"#$FLASH_SIZE=0x400000 \n#$RAM_SIZE=0x00265000 \n"\
						"#$RAM_PHY_SIZE=0x00400000 \n"\
						"#$CALIB_BASE=0x3FA000 \n"\
						"#$FACT_SETTINGS_BASE=0x3FE000 \n"\
						"#$CODE_BASE=0x00000000 \n"\
						"#$USER_DATA_BASE=0x00361000 \n"\
						"#$USER_DATA_SIZE=0x00099000 \n"\
						"#$USER_BASE=0x00240000 \n"\
						"#$USER_SIZE=0x00100000 \n"\

#define flashAddr 		0x08250000

int main( int argc, char *argv[] ) 
{
	int i;
	size_t FileSize;
	long cnt;
	char TxtFileName[40],LodFileName[40],temp[40];
	char TxtFileStr[BufSize],LodFileStr[2*BufSize+500],*LodStrPtr;
	FILE *tFile,*lFile;
	long LodStrCnt;
	strcpy(TxtFileName,argv[1]);
	//removing extention of file name
	for(i=0;i<strlen(TxtFileName);i++)
		{
			if(TxtFileName[i]=='.')
				break;
			temp[i] = TxtFileName[i];
		}
		temp[i]=0;
	strcpy(LodFileName,temp);
	strcat(LodFileName,".lod");
	printf("\n Welcome to .lod file generator \nCreated By G.V.R. Prasad \n IoTeky \n07-10-18");
	printf("\n\nThe %s file is converted into %s",TxtFileName,LodFileName);
	tFile = fopen((const char *)TxtFileName,"r");
	lFile = fopen((const char *)LodFileName,"w");
	FileSize = fread((void *)TxtFileStr,1,BufSize,tFile);	//Read Entire file
	printf("%d Bytes read from file %s and file is \n%s\n",i,TxtFileName,TxtFileStr);
	strcpy(LodFileStr,startstr); //copy initial string
	strcat(LodFileStr,"@");
	sprintf(temp,"%08x",flashAddr);
	strcat(LodFileStr,temp);	//add address to string
	strcat(LodFileStr,"\n");

	for(cnt=0;cnt<FileSize;)
	{
		if(cnt+4 <=FileSize)
			sprintf(temp,"%02x%02x%02x%02x\n",TxtFileStr[cnt+3],TxtFileStr[cnt+2],TxtFileStr[cnt+1],TxtFileStr[cnt+0]);
		else
		{
			i = FileSize - cnt;
			switch(i)
			{
				case 0:
					break;
				case 1:
					sprintf(temp,"%02x%02x%02x%02x\n",0,0,0,TxtFileStr[cnt+0]);	
					printf("%02x%02x%02x%02x\n",0,0,0,TxtFileStr[cnt+0]);	
					break;
				case 2:
					sprintf(temp,"%02x%02x%02x%02x\n",0,0,TxtFileStr[cnt+1],TxtFileStr[cnt+0]);
					printf("%02x%02x%02x%02x\n",0,0,TxtFileStr[cnt+1],TxtFileStr[cnt+0]);
					break;
				case 3:
					sprintf(temp,"%02x%02x%02x%02x\n",0,TxtFileStr[cnt+2],TxtFileStr[cnt+1],TxtFileStr[cnt+0]);
					printf("%02x%02x%02x%02x\n",0,TxtFileStr[cnt+2],TxtFileStr[cnt+1],TxtFileStr[cnt+0]);
					break;
			}
			
		}
		strcat(LodFileStr,temp);
		cnt=cnt+4;
	}
	printf("\n Main File contents successfully converted....");
	sprintf(temp,"%08x\n",0); //add one 0 string for end of line
	strcat(LodFileStr,temp);
	cnt+=4;
	printf("\n Added zeros characters for end of contenents");
	printf("\n Filling fffffff for unsed 64kB bytes....");
	LodStrCnt = strlen(LodFileStr);
	LodStrPtr = LodFileStr+LodStrCnt;
	for(;cnt<(0x10000);)
	{
	//	strcat(LodFileStr,"ffffffff\n");
		memcpy((void *)LodStrPtr,(void *)"ffffffff\n",9); 
		cnt=cnt+4;
		LodStrPtr+=9;
	//	strcat(LodFileStr,"\n");
	}
	strcat(LodFileStr,"\0");
	printf("\n Saving .lod file");
	for(cnt=0;;cnt++)
		if(LodFileStr[cnt]==0)
			break;
	printf("\n Number of Bytes in lod file is %ld",cnt);
	fwrite(LodFileStr,1,cnt,lFile);
	printf("\n %s File successfully saved.... ",LodFileName);
	fclose(tFile);
	fclose(lFile);
	
}
