#ifndef MP3_H  
#define MP3_H

// because we use file_ inside function,so need stdio
void view_mp3_tags(const char *sample_mp3);//declartion of view function
void edit_mp3_tags(const char *sample_mp3,const char *selected_id,const char *new_text);//declaration of edit function
int convert_be_to_le(unsigned char*size_bytes);// endianess convertion
void convert_le_to_be(int size,unsigned char *out_bytes);// back to big endiann
int is_mp3_file(const char *sample_mp3);//valid mp3 file
void print_help();// for user support

#endif
