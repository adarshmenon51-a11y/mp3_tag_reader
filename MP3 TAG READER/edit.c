#include<stdio.h>
#include "mp3.h"
#include<string.h>
#include<stdlib.h>

void edit_mp3_tags(const char *sample_mp3,const char *selected_id,const char *new_text)
{
    FILE *src = fopen(sample_mp3,"rb");
    FILE *temp = fopen("temp.mp3","wb");
    if(!src || !temp)
    {
        printf("Error opening file.\n");
        return;
    }

    //copy 10 byte header
    unsigned char header[10];
    fread(header, 1, 10, src);
    fwrite(header, 1, 10, temp);

    for(int i = 0 ; i < 6 ; i++)
    {
        char frame_id[5] = {0};
        unsigned char size_bytes[4];
        unsigned char flags[2];
        unsigned char encoding;

        if(fread(frame_id, 1, 4, src) != 4)
        {
            break;
        }

        frame_id[4] = '\0';
        fread(size_bytes, 1, 4, src);
        int old_size = convert_be_to_le(size_bytes);
        fread(flags, 1, 2, src);
        fread(&encoding, 1, 1, src);

        if(strcmp(frame_id,selected_id) == 0)
        {
            int new_size = strlen(new_text) + 1;//+1 for encoding byte
            unsigned char new_size_bytes[4];
            convert_le_to_be(new_size,new_size_bytes);

            fwrite(frame_id, 1, 4, temp);
            fwrite(new_size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            unsigned char enc = 0;
            fwrite(&enc, 1, 1, temp);
            fwrite(new_text, 1, strlen(new_text), temp);

            //skip old data in src
            fseek(src, old_size-1, SEEK_CUR);
            printf("Edited %s successfully\n", selected_id);
        }
        else
        {
            //copying unchanged frame
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            fwrite(&encoding, 1, 1, temp);

            //copy old frame data using malloc
            char *buffer = (char*)malloc(old_size);
            if(buffer)
            {
                fread(buffer, 1, old_size-1, src);
                fwrite(buffer, 1, old_size-1, temp);
                free(buffer);
            }
        }
    }

    // copying remaning audio bytes
    int ch;
    while((ch = fgetc(src)) != EOF)
    {
        fputc(ch,temp);
    }
    fclose(src);
    fclose(temp);

    // replacing original with temp
    remove(sample_mp3);
    rename("temp.mp3", sample_mp3);
    printf("File %s updated succesfully\n", sample_mp3);

}