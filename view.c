#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int whichtag( char* tag) // this is to showing only required tags
{
  if (strcmp(tag,"TALB") == 0)
  {
    return 1;
  }
  if (strcmp(tag,"TPE1") == 0)
  {
    return 1;
  }
  if (strcmp(tag,"TCON") == 0)
  {
    return 1;
  }
  if (strcmp(tag,"COMM") == 0)
  {
    return 1;
  }
  if (strcmp(tag,"TIT2") == 0)
  {
    return 1;
  }
  if (strcmp(tag,"TYER") == 0)
  {
    return 1;
  }
  return 0;
}

void writer(char* tag,char* data) // this is to write the name when printing for users to understand
{
  if (strcmp(tag,"TALB") == 0)
  {
    printf("ALBUM       : %s\n",data); 
  }
  if (strcmp(tag,"TPE1") == 0)
  {
    printf("Lead Artist : %s\n",data); 
  }
  if (strcmp(tag,"TCON") == 0)
  {
    printf("Genre       : %s\n",data); 
  }
  if (strcmp(tag,"COMM") == 0)
  {
    printf("Comments    : %s\n",data); 
  }
  if (strcmp(tag,"TIT2") == 0)
  {
    printf("Title       : %s\n",data); 
  }
  if (strcmp(tag,"TYER") == 0)
  {
    printf("Year        : %s\n",data);
  }
}

void mp3view(FILE* fptr,int tagsize) // this is the main displaying file
{
  while ( ftell(fptr) < tagsize + 10 ) // the tagsize will only contain after the main header file
  {                                    // we are running whole actually i need to check this part 
    unsigned char tag[5];              // once more theres some unnecessery things here
    fread(tag,1,4,fptr); // this one reads the tag
    tag[4] = '\0'; // for making the end part null
    
    unsigned char bsize[4]; // this is the size of the data
    fread(bsize,1,4,fptr); // reading size of data
    int framesize = (bsize[0]<<24)|(bsize[1]<<16)|(bsize[2]<<8)|(bsize[3]); // conerting it into integer
    
    if ( framesize == 0 )
    {
      break;
    }
    
    if (whichtag((char*)tag) == 1 )
    {
      unsigned char* data = malloc(framesize+1);
      fseek(fptr,2,SEEK_CUR); // for skipping 2 byte flags
      fread(data,1,framesize,fptr); // storing the frame data to our dynamic data string
      data[framesize] = '\0';
      
 // this is to handle that fucking comment case
      if (strcmp((char*)tag,"COMM") == 0)
      {
        // this is the format of comment frame COMM: [encoding][lang:3][short_desc\0][comment]
        // here i want to fucking skip that language and short description for that iterating till null 
        // skip encoding (1) + language (3) = 4 bytes
        unsigned char* comment_ptr = data + 4;
        
        // Skip short description by finding null terminator
        while (*comment_ptr != '\0' && comment_ptr < data + framesize)
        {
          comment_ptr++; // our hero is trying to find the end of that short descripiton
        }
        comment_ptr++; // move past null terminator
        
        writer((char*)tag,(char*)comment_ptr);
      }
      else
      {
        writer((char*)tag,(char*)(data+1));
        //data + 1 is used to skip that fucking encoding bit bullshit before data
      }
      
      free(data);
    }
    else 
    {
      fseek(fptr,framesize+2,SEEK_CUR); // this +2 are those idiot flags before frame date 
                                      // [Frame ID: 4 bytes][Size: 4 bytes][Flags: 2 bytes][Frame Data: framesize bytes]
    }
  }
}
