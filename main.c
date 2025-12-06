#include <stdio.h>
#include <string.h>

void mp3view(FILE* fptr,int tagsize);
void edit(FILE* fptr,int tagsize,char* tagtoedit,char* editthis);

void error() // i dont want to repeatedly print error thus i added this
{

  printf("Error: ./a.out : INVALID ARGUMENTS\n");
  printf("USAGE: \n");
  printf("To view please pass like: ./a.out -v songname.mp3\n");
  printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text songname.mp3\n");
  printf("To get help please pass like: ./a.out --help\n");

}

int editcheck(char* mode) // this is for checking editing argument user entered
{
  if ( strcmp(mode,"-t") == 0 )
  {
    return 1;
  }
  if ( strcmp(mode,"-a") == 0 )
  {
    return 1;
  }
  if ( strcmp(mode,"-A") == 0 )
  {
    return 1;
  }
  if ( strcmp(mode,"-m") == 0 )
  {
    return 1;
  }
  if ( strcmp(mode,"-y") == 0 )
  {
    return 1;
  }
  if ( strcmp(mode,"-c") == 0 )
  {
    return 1;
  }

  return 0;

}

int main(int argc , char* argv[])
{

  if ( !(argc == 3 || argc == 5 || argc == 2 ))  // only 3 possibilities are there
  {
    error();
    return 0;
  }


  int mp3check = 0;  // for checking .mp3 extension

  if (strcmp(argv[1],"--help") == 0 )  // for printing help menu
  {

    printf("1. -v => to view mp3 file contents\n");
    printf("2. -e => to edit mp3 file contents\n");
    printf("         2.1. -t => to edit song title\n");
    printf("         2.2. -a => to edit artist name\n");
    printf("         2.3. -A => to edit album name\n");
    printf("         2.4. -y => to edit year\n");
    printf("         2.5. -m => to edit genre\n");
    printf("         2.6. -c => to edit comment\n");

    return 0;
  }
  if (argc == 3 && (strcmp(argv[1],"-v") == 0 ) && ( strstr(argv[2],".mp3") != NULL ))
  {
    mp3check = 1;
  }
  else if ( argc == 5 && (strcmp(argv[1],"-e") == 0 ) && (strstr(argv[4],".mp3") != NULL ) )
  {
    mp3check = 1;
  }

  if ( argc == 5 && (strcmp(argv[1],"-e") == 0 ))
  {
    FILE* fptr = fopen(argv[4],"rb+");
    if ( !fptr )
    {
      printf("Error Opening file \n");
      error();
      return 1;
    }
    unsigned char header[10];

    fread(header,1,10,fptr);
    if ( header[0] == 'I' && header [1] == 'D' && header[2] == '3' )
    {
      if ( mp3check == 1  && header[3] == 0x03 )
      {
        unsigned char size[4];

        for ( int i = 6 ; i < 10 ; i++ )
        {
          size[i-6] = header[i];
        }

        int tagsize = (size[0]<<21)|(size[1]<<14)|(size[2]<<7)|(size[3]); // this is that bullshit synchsafe
        edit(fptr,tagsize,argv[2],argv[3]); // calling edit function to edit
        return 0; // stop the code after edit
      }
    }


    error(); // if anything faulty is written by user
    return 1; // return ing 1 for indicating error


  }
  FILE* fptr = fopen(argv[2],"rb"); // this is for viewing

  if ( !fptr )
  {
    printf("Error Opening file \n");
    error();
    return 1;
  }

  unsigned char header[10] ;

  fread(header,1,10,fptr);


  if ( header[0] == 'I' && header [1] == 'D' && header[2] == '3' )
  {
    if ( mp3check == 1  && header[3] == 0x03 )
    {
      unsigned char size[4];

      for ( int i = 6 ; i < 10 ; i++ )
      {
        size[i-6] = header[i];
      }

      int tagsize = (size[0]<<21)|(size[1]<<14)|(size[2]<<7)|(size[3]);

      if ( argc == 3)
      {
        mp3view(fptr,tagsize); // go to the viewing function
      }
      return 0;
    }
  }


  error();
  return 1;
}


