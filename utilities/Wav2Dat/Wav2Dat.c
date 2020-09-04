#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */
/*-----------------------------------------------------------------------------------------------------
	Program to convert all wav files, of 8-bit 8kHz, in a folder and convert into comma separated hex values
					into 8-bit 4kHz and save as .dat files
					
					if any file not found will be created as empty .dat file.
				
				arg1 : path of the source .wav files
				arg2 : path of the destination .dat files
				
				Created by G.V.R. Prasad
					C.T.O Smart Karshak
				Date : 31-08-2020
*/

	struct WaveHeader {
		unsigned char riff[4];				// RIFF string
		unsigned int overall_size	;		// overall size of file in bytes
		unsigned char wave[4];				// WAVE string
		unsigned char fmt_chunk_marker[4];	// fmt string with trailing null char
		unsigned int length_of_fmt;			// length of the format data
		unsigned int format_type;			// format type. 1-PCM, 3- IEEE float, 6 - 8bit A law, 7 - 8bit mu law
		unsigned int channels;				// no.of channels
		unsigned int sample_rate;			// sampling rate (blocks per second)
		unsigned int byterate;				// SampleRate * NumChannels * BitsPerSample/8
		unsigned int block_align;			// NumChannels * BitsPerSample/8
		unsigned int bits_per_sample;		// bits per sample, 8- 8bits, 16- 16 bits etc
		unsigned char data_chunk_header[4];	// DATA string or FLLR string
		unsigned int data_size;				// NumSamples * NumChannels *
		// BitsPerSample/8 - size of the
		// next chunk that will be read

	};

void strip_ext(char *fname)   //Strip the extension of the file
{
    char *end = fname + strlen(fname);

    while (end > fname && *end != '.') {
        --end;
    }

    if (end > fname) {
        *end = '\0';
    }
}	

void createemptyfile(char * filename)
{
	FILE *fd;
	fd = fopen(filename,"w");
	fclose(fd);
}
int main(int argc, char *argv[]) {
	char srcfilepath[200],srcfilename[20],srcfilenamepath[250]; 				//input file would be .wav file
	char dstfilepath[200],dstfilename[20],dstfilenamepath[250];
	uint32_t srcdatasize,dstdatasize;
	uint8_t *filsrcptr,*datalocptr;
	FILE *filesrc,*filedst;
	long int datacnt,filecnt;
	
	if(argc < 3)
	{
		printf("\nPlease mention the source and destination path .....");
		return 0;
	}
			
	strcpy(srcfilepath,argv[1]);	//copy source file path
	strcpy(dstfilepath,argv[2]);	//copy the destination file path2
	
	for(filecnt=0;filecnt<150;filecnt++ )
	{
		sprintf(srcfilename,"%03d.wav",filecnt);
		sprintf(dstfilename,"%03d.dat",filecnt);
		strcpy(srcfilenamepath,srcfilepath);
		strcat(srcfilenamepath,srcfilename);
		strcpy(dstfilenamepath,dstfilepath);
		strcat(dstfilenamepath,dstfilename);
		
		filesrc = fopen(srcfilenamepath,"rb");
	
		if(filesrc == NULL)
		{
		//	printf("\nCannot Open the file %s",srcfile);
		//	return 0;
		createemptyfile(dstfilenamepath);
		continue;
		}
	
	
	////   Open file and find the size of the file and allocate memory for and variable
	fseek(filesrc, 0L, SEEK_END); 
      // calculating the size of the file 
    long int fssize = ftell(filesrc);
   // printf("\nFile Size = %d",fssize);
    if(fssize != 0)
    {
    	filsrcptr = (char *)malloc(fssize+1);
    	if(filsrcptr == NULL)
    		printf("\n Memory not allocated");
  
    	rewind(filesrc);
    	filedst = fopen(dstfilenamepath,"wb");
    	if(filedst == NULL)
    	{
   // 		printf("\n Cannot open destination file....");
    		continue;
		}
    }
    else
    {
  //  	printf("\n File is empty ...");
    	createemptyfile(dstfilenamepath);
    	continue;
	}
       
    //// end of file size


	size_t readbytes = fread(filsrcptr,sizeof(uint8_t),fssize,filesrc); // fread()
///	printf("\nNumber of Bytes read is = %d",readbytes);
//	printf("\n Bytes at the file %c%c%c%c",filsrcptr[0],filsrcptr[1],filsrcptr[2],filsrcptr[3]);
//	datalocptr = filsrcptr;
//	datalocptr = strstr(filsrcptr,"data");  


	for(datacnt=0;datacnt<fssize;datacnt++)
	{
		if(filsrcptr[datacnt] == 'd')
			if(filsrcptr[datacnt+1] == 'a')
				if(filsrcptr[datacnt+2] == 't')
					if(filsrcptr[datacnt+3] == 'a')
					{
						datalocptr =filsrcptr+datacnt;
					//	printf("\n Found data...");
						break;
					}				
		
	}     
	if(datalocptr == NULL)
	{
			printf("\nBad file...");
			goto end;
	}
	
//	printf("\ncharacter at %c%c%c%c",datalocptr[0],datalocptr[1],datalocptr[2],datalocptr[3]);
	srcdatasize = (datalocptr[4]) | ((uint32_t)datalocptr[5]<<8) | ((uint32_t)datalocptr[6]<<16) | ((uint32_t)datalocptr[7]<<24);
//	printf("\n Actual Rawdata size is = %d",srcdatasize);

	datalocptr += 8;
	for( datacnt = 0;datacnt < ((srcdatasize/2)-1);datacnt++)
	{		
	//	fprintf(filedst,"0x%x,\n",(unsigned char)(datalocptr[2*datacnt+8]));
//		printf("0x%x,\n",(unsigned char)*(datalocptr+datacnt+8));
	//	datacnt= datacnt+2;
	fprintf(filedst,"0x%x,\n",(unsigned char)*datalocptr);
	datalocptr +=2 ;
//	if(*datalocptr == 0xd)
//		printf("\n%p",datalocptr);
	}

//	fprintf(filedst,"0x%x\n",(unsigned char)(datalocptr[2*datacnt+8]));
	fprintf(filedst,"0x%x\n",(unsigned char)*datalocptr);
	fclose(filesrc);
	fclose(filedst);
end:
	free(filsrcptr);
	}	
	return 0;
}
