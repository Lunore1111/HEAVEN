#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include<lexer.h>
#include<parser.h>
#include<CTemp.h>
#include<flags.h>
#include<inttypes.h>

i32 output_flag_pos = 0;
char output_flag_name[64];


int main(int argc,char **argv)
{
   char commands_buff[128];

  if(argc<2)
  {
     printf("pls pass enough argument !!!");
     exit(EXIT_FAILURE);
  }
 

  FILE *in = nullptr;
  in = fopen(argv[1],"r");
  if(in == nullptr)
  {
    perror("UNABLE TO OPEN FILE TRY AGAIN  !!");
    exit(EXIT_FAILURE);
  } 
   
  tokens = give_tokens(in);
  
  size_t tkn_cnt = token_cnt();

 for(int i=0;i<tkn_cnt;i++)
  {
 
     printf("[ No. : %d, type : %d , value : %s ]\n",i,tokens[i].type,tokens[i].value);
 

  } 


 //  printf("total token cnt %d\n",token_cnt());
  // printf("%s\n",enum_strings[1]);
    

  fclose(in);
    
   
    
     for(i32 i=0;i<argc;i++) 
   {

    if(strcmp(argv[i],"-o") == 0) 
    {
      output_flag_pos = i;
      strcpy(output_flag_name,argv[i+1]);
    }

   }

   printf("%"PRId32"\n",output_flag_pos);
   printf("%s\n",output_flag_name);
    
   
  /*
      Tthis is to generate output 
     */

   char* out_flag_name = nullptr;     // this is not very nice way to do 
out_flag_name = output_flag_name;  // pls change if you found good solution

if(out_flag_name == nullptr)
{
  free(tokens);
  exit(EXIT_FAILURE);
}

 snprintf(commands_buff,sizeof(commands_buff),"touch %s.c",out_flag_name);
 system(commands_buff);
 snprintf(commands_buff,sizeof(commands_buff),"%s.c",out_flag_name);

FILE *out = nullptr;
out = fopen(commands_buff,"w");

if(out == nullptr) perror("fopen");

parse(out);
  

fclose(out);

// till this useful part 


/*  printf("\n");
 for(int i=0;i<1;i++)
 {
   printf("identifier  |    type    |      value \n");
  printf("%s  %s  %s\n",table[0].identifier,table[0].type,table[0].value);
}*/
 

// this is useful part 

  printf("%s\n",out_flag_name); 
  snprintf(commands_buff,sizeof(commands_buff),"gcc-15 -std=c23 %s.c -o %s",out_flag_name,out_flag_name);
  
   system(commands_buff);

  // snprintf(commands_buff,sizeof(commands_buff),"rm %s.c",out_flag_name);
 
 // system(commands_buff);
  


  free(tokens);
  return 0;

  }
