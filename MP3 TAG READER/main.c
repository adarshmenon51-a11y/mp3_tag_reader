/*
  Name: Adarsh Menon
  Batch: 26018F_369
  Description: MP3 Tag Reader

*/

#include<stdio.h>
#include<string.h>
#include"mp3.h"

int main(int argc,char *argv[])
{  //argc = argumentcount how many words typed,argv = argument values,array of strings.
    if(argc==2 && strcmp(argv[1],"-h")==0 || strcmp(argv[1],"--help")==0)//if argc only ./a.out -h argc is 2 and second word is -h or --help
    {
        print_help();// if above condition then call help function.
        return 0;
    }
    if(argc>=3 && strcmp(argv[1],"-v")==0)// if second word -v then view mode
    {
        if(!is_mp3_file(argv[2]))// checking filename contain .mp3 if not show error.
        {
            printf("Error: File must be .mp3\n");
            return 1;
        }
        view_mp3_tags(argv[2]);//passing sample.mp3 to function.
        return 0;
    }
    if(argc>=5 && strcmp(argv[1],"-e")==0)//edit will need minimum 5 words.
    {
        char *mp3_file = argv[2];//sample.mp3
        char *option = argv[3];//-t
        if(!is_mp3_file(mp3_file))//again checking .mp3 extension.
        {
            printf("Error: File must be .mp3\n");
            return 1;
        }
        
        char frame_id[5];
        if(strcmp(option,"-t")==0)
        {
            strcpy(frame_id,"TIT2");//title
        }
        else if(strcmp(option,"-a")==0)
        {
            strcpy(frame_id,"TPE1");//artist
        }
        else if(strcmp(option,"-A")==0)
        {
            strcpy(frame_id,"TALB");//album
        }
        else if(strcmp(option,"-y")==0)
        {
            strcpy(frame_id,"TYER");//year
        }
        else if(strcmp(option,"-G")==0 || strcmp(option,"-g")==0)
        {
            strcpy(frame_id,"TCON");//genere
        }
        else if(strcmp(option,"-c")==0)
        {
            strcpy(frame_id,"COMM");//comment
        }
        else
        {
            printf("Invalid edit option. Use -t -a -A -y -g -c\n");//if used other than given. 
            return 1;
        }
//char *new_text = argv[4];
//edit_mp3_tag(mp3_file,frame_id,new_text);
//printf("Edited %s to %s\n",frame_id,new_text);
//return 0;
            

        char new_text[200] = "";
        for(int i = 4 ; i < argc ; i++)
        {
            //starts from 4 that is my. goes till end of command.
            strcat(new_text,argv[i]);//that is in first iteration  newtxt ="" + "my", so on...... 
            if(i!=argc-1)
            {
                // ie if i is not last add space to it,till argc-1 to avoid space at last.this is to avoid mynew instead of my new.
                strcat(new_text," ");
            }
        }

        edit_mp3_tags(mp3_file,frame_id,new_text);//calling edit function. 
        return 0;
    }
    printf("Invalid arguments\n");//if none of -h,-v,-e so call help;
    print_help();
    return 1;

}

int is_mp3_file(const char *sample_mp3)
{
    return strstr(sample_mp3,".mp3")!=NULL;//validation
}

void print_help(){
    printf("--------------------------------------------------\n"); 
    printf("              MP3 TAG REAGDER AND EDITOR          \n");
    printf("---------------------------------------------------\n");
    printf("How to use:\n");
    printf("./a.out -h : Help\n");
    printf("./a.out -v sample.mp3 : View tags\n");
    printf("./a.out -e sample.mp3 -t <new_title> : Edit title\n");
    printf("Options for edit:\n");
    printf(" -t TIT2 Title\n");
    printf(" -a TPE1 Artist\n");
    printf(" -A TALB Album\n");
    printf(" -y TYER YEAR\n");
    printf(" -g TCON Genere\n");
    printf(" -c COMM comment\n");
}

int convert_be_to_le(unsigned char *b)
{
    //converting to little endian,unsigned used because size bytes are not letters,they are binry,so prevent negative value problem. 
    return (b[0]<<24)|(b[1]<<16)|(b[2]<<8)|b[3];

}

void convert_le_to_be(int size,unsigned char *out)
{
    out[0] = (size >> 24)& 0XFF;// that is out[0] = b0;
    out[1] = (size >> 16)& 0XFF;//out[1] = b1;
    out[2] = (size << 8)&  0XFF;//out[2] = b2;
    out[3] = size & 0XFF;//out[3] = b3;                      
}
        
    

        