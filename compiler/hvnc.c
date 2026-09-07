#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include<lexer.h>
#include<parser.h>
#include<CTemp.h>

int main(int argc,char **argv)
{
   

  if(argc < 2)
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
    
  
   FILE *out = nullptr;
  out = fopen("codegen/out.c","w");
if(out == nullptr)
  {
    printf("you messed up file cant be open");
  }
  

  parse(out);
  
/*  printf("\n");
 for(int i=0;i<1;i++)
 {
   printf("identifier  |    type    |      value \n");
  printf("%s  %s  %s\n",table[0].identifier,table[0].type,table[0].value);
}*/
 // fclose(in);
   
  
  free(tokens);
  return 0;

  }
