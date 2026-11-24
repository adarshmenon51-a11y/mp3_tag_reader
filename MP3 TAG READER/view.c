#include<stdio.h>
#include "mp3.h"
#include<string.h>

void view_mp3_tags(const char *sample_mp3)
{
    FILE *fp = fopen(sample_mp3,"rb");//open file in readbinary mode
    if(!fp)
    {
        //file validation
        printf("Error: cannot open file %s\n",sample_mp3);
        return;
    }

    fseek(fp,10,SEEK_SET);//skipping first 10 bytes ID3 header
    printf("<--------------------------MP3 TAG VIEW-------------------------->\n");

    for(int i = 0 ; i < 6 ; i++)
    {
        //ID3V2 has 6 frame title,artist etc..,so we need to run loop 6 times
        char frame_id[5] = {0};//created 5 sized array beacuse of \0 at end
        unsigned char size_bytes[4];//4 bytes for size
        unsigned char flags[2];//2 bytes for flag
        unsigned char encoding;//nxt 1 byte for encoding 

        if(fread(frame_id, 1, 4, fp) != 4)
        {
            //each frame id 4 chars like TIT2,we read 4 bytes
            break;
        }
        frame_id[4] = '\0';// putting \0 at 4 th index,now frame_id become proper string 
        
        if(fread(size_bytes, 1, 4, fp) != 4)
        {
            break;
        }
        int size = convert_be_to_le(size_bytes);//size in big endian converted to little.
        fread(flags,1,2,fp);//reading flag just to move file pointer forwrd
        fread(&encoding,1,1,fp);//&encoding = addrss of variable ,because encoding is single unsigned char not array.

        char data[100];
        int to_read = size-1;//size include encoding data also so real size = size-1.
        if(to_read > 99)
        {
            //reading only limited text,to prvent buffer overflow
            to_read = 99;
        }
        if(to_read <0)
        {
            //making it as 0 when negative
            to_read =0;
        }

        fread(data, 1, to_read, fp);//reading actual data 
        data[to_read] = '\0';//putting \0 at end to make it printable string.

        if(size-1>to_read)
        {
            //skiping 401 bytes to avoid taking as next frame id by the next loop(avoid garbage)
            fseek(fp, (size-1 - to_read), SEEK_CUR);//that is 500-99=401 skip,now file pointer iis at start of nxt freame.
        }
        //ID to readable label;
        if(strcmp(frame_id,"TIT2") == 0)
        {
            printf("Title : %s\n",data);
        }
        else if(strcmp(frame_id,"TPE1") == 0)
        {
            printf("Artist : %s\n",data);
        }
        else if(strcmp(frame_id,"TALB") == 0)
        {
            printf("Album : %s\n",data);
        }
        else if(strcmp(frame_id,"TYER") == 0)
        {
            printf("Year : %s\n",data);
        }
        else if(strcmp(frame_id,"TCON") == 0)
        {
            printf("Genere : %s\n",data);
        }
        else if(strcmp(frame_id,"COMM") == 0)
        {
            printf("Comment : %s\n",data);
        }
        else
        {    
            //unknown file just printing ID 
            printf("%s : %s\n",frame_id,data);
        }

    }

    fclose(fp);

}