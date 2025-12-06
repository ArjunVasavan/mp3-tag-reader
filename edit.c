#include<stdio.h>
#include <string.h>

const char* whattag(char* tag) // to check what tag are we going to edit and its returned for checking purposes
{
  if (strcmp(tag,"-t") == 0)
  {
    return "TIT2";
  }
  else if (strcmp(tag,"-a") == 0)
  {
    return "TPE1";
  }
  else if (strcmp(tag,"-A") == 0)
  {
    return "TALB";
  }
  else if (strcmp(tag,"-c") == 0)
  {
    return "COMM";
  }
  else if (strcmp(tag,"-m") == 0)
  {
    return "TCON";
  }
  else if (strcmp(tag,"-y") == 0)
  {
    return "TYER";
  }
  return NULL;
}

void edit(FILE* fptr, int tagsize, char* tagtoedit, char* editthis) // this is editing function
{
  const char* actualtag = whattag(tagtoedit); // this will store the tag we need to find

  if (actualtag == NULL)
  {
    printf("Invalid tag\n");
    return;
  }
  
  while ( ftell(fptr) < tagsize + 10 ) // run the whole loop
  {

    long frame_start = ftell(fptr); // well get the startinf of frame
    unsigned char tag[5]; // for reading iterating tag
    fread(tag, 1, 4, fptr);
    tag[4] = '\0';
    
    unsigned char bsize[4]; // for reading size
    fread(bsize, 1, 4, fptr);
    int framesize = (bsize[0] << 24) | (bsize[1] << 16) | (bsize[2] << 8) | (bsize[3]);
    
    if (framesize == 0)
    {
      break;
    }
    
    fseek(fptr, 2, SEEK_CUR); // skipping that idiot flags
    long data_start = ftell(fptr); // for storing where data has been started
    
    if ( strcmp(actualtag, (char*)tag) == 0)  // actual tag is what we need to find when iterating
    {
      if ( strcmp(actualtag, "COMM") == 0 ) // this is an fucking edge case
      {
        // COMM frame has some edge shit fuck
        unsigned char encoding;
        fread(&encoding, 1, 1, fptr);
        
        unsigned char lang[3];
        fread(lang, 1, 3, fptr);
        
        unsigned char c;
        int desc_len = 0;
        do {
          fread(&c, 1, 1, fptr);
          desc_len++;
        } while (c != '\0'); // skipping that idiot short description
        
        int used_bytes = 1 + 3 + desc_len; // this much byte is unnecessery for editing
        int maxTextLen = framesize - used_bytes; // we need this much only to edit
        int newTextLen = strlen(editthis); // to check if the comment is more or less
        
        if (newTextLen > maxTextLen)
        {
          printf("Warning: Text truncated to fit frame size\n");
          newTextLen = maxTextLen;
        }
        
        fwrite(editthis, 1, newTextLen, fptr);
        
        if (newTextLen < maxTextLen) // newTextLen - maxTextLen zeros are added 
        {
          unsigned char zero = 0; // we are putting zeros on emppy spaces if comment is small
          for (int i = newTextLen; i < maxTextLen; i++)
          {
            fwrite(&zero, 1, 1, fptr); // adding those zeros
          }
        }
      }
      else
      {
        unsigned char encoding;
        fread(&encoding, 1, 1, fptr);
        
        int maxTextLen = framesize - 1; // removing those encoding nigga
        int newTextLen = strlen(editthis); // for checking if small or less the new editing text is
        
        if (newTextLen > maxTextLen)
        {
          printf("Warning: Text truncated to fit frame size\n");
          newTextLen = maxTextLen;
        }
        
        fseek(fptr, data_start, SEEK_SET); // we are going to that data starting part because we fucking iterated those comment shit over there
        fwrite(&encoding, 1, 1, fptr);
        fwrite(editthis, 1, newTextLen, fptr);
        
        if (newTextLen < maxTextLen)
        {
          unsigned char zero = 0;
          for (int i = newTextLen; i < maxTextLen; i++)
          {
            fwrite(&zero, 1, 1, fptr);
          }
        }
      }
      
      printf("Edited Successfully\n");
      break;
    }
    else
    {
      fseek(fptr, data_start + framesize, SEEK_SET); 
      // skip that if its not the tag that we are intending data_start is used to restore after comment
      // nigga iteation
    }
  }
}
