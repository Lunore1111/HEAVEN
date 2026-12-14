#include "./parser.h"

#include<ctype.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<errno.h>
#include<stdbool.h>
#include "./lexer.h"

info_table table[64];
int table_pos = 0;

char universal_value[64];
int current = 0;

int store_type = 0;
char temp_var_name[10];


bool check_var_syntax = false;

//formats
i32 global_type = 0;
char* i32_format = "PRId32";
char* i64_format = "PRId64";
char* float_format = "f";
char* string_format = "s";
char* char_format = "c";

void upper_part(FILE *out)
{
char str[] = "#include<inttypes.h>\n \
#include<stdio.h>\n \
int main(){\n\n";
   fputs(str,out);
}
void lower_part(FILE *out)
{
    char str[] ="\n}\n";
    fputs(str,out);
}

void expect(Tokens type)
{
    if(tokens[current].type == type)
    {   
        // printf("%s\n",tokens[current].value);
        current++;
    }
    else if(tokens[current].type != type)
    {
        
         printf("!!!!    ERROR    !!!!\n") ;
         printf("ERROR : \
you forget : %s at %d token\n",enum_strings[type],current);
        
        // printf("%d\n",current);
        // printf("%d\n",tokens[current].type);
        return;
    }
}
void expect_any_write(Tokens any_type)
{
  // printf("\n");
  // printf("parser.c :  currently in expect_any");
 if(tokens[current].type == TKN_VAR)
 {   
  // printf("\n");
   //printf("parser.c : if part is running ");
   // printf("\n");
   // printf("parser.c : current token value %s\n",tokens[current].value);
   for(int i=0;i<table_pos;i++) 
     {

      /* printf("\n");
       printf("parser.h : expect_any_write outer if %s is current token value\n",tokens[current].value);
       printf("parser.h : expect_any_write outer if %s table identifier value\n",table[i].identifier);
       printf("\n");  
      */ 
       if(strcmp(tokens[current].value,table[i].identifier) == 0) 
       { 
       // printf("expect any current token value : %s\n",  tokens[current].value);
        // printf("\n");
        //  printf("the expect_any_write inner store_type if have runned !\n"); 
          printf("table[i].type = %d",table[i].type);
         store_type = table[i].type;
         printf("store type is %d",store_type);
         // printf("\n");
         // printf("expect_any_write , store_type is %d->\n",store_type);
         
         strcpy(temp_var_name,tokens[current].value);
         strcpy(universal_value,table[i].value);

         // printf("variable value for that same current : %s\n",table[i].value);
       }
     //  else  printf("this variable does not exist !!!");
       
       
     }
 }
 else 
 {
   // this generally for string 
   // it is for simple string like 
   // "hello world" inside writeLn 
   strcpy(universal_value,tokens[current].value);
   store_type = 0;
 }
 
 current++;
}
void expect_any_read(Tokens any_type)
{
  // printf("expect_any_read run");
   if(tokens[current].type == TKN_VAR)
   {
     for(int i=0;i<table_pos;i++)
     {
       if(strcmp(tokens[current].value,table[i].identifier) == 0)
       {
         store_type = table[i].type;
         strcpy(temp_var_name,tokens[current].value);
         // printf("parser.c : inside expect_any %s\n",temp_var_name);
        // universal_value = nullptr;
       }
     }
   }
  else
  {
    printf("!!! invalid variable inside readLn !!! ");
  }
   current++;
}

void expect_any_var_type(Tokens any_type)
{
  if(tokens[current].type == TKN_I32) 
  {
    global_type = TKN_I32;
    table[table_pos].type = TKN_I32;
  }
  else if(tokens[current].type == TKN_I64) 
  { 
    global_type = TKN_I64;
    table[table_pos].type = TKN_I64;
  }
  else if(tokens[current].type == TKN_F32)
  {
  global_type = TKN_F32;
  table[table_pos].type = TKN_F32;
  }
  else if(tokens[current].type == TKN_F64) 
  { 
    global_type = TKN_F64;
    table[table_pos].type = TKN_F64;
  }
  else if(tokens[current].type == TKN_VAR_STRING) 
  { 
    global_type = TKN_VAR_STRING;
    table[table_pos].type = TKN_VAR_STRING;
  } 
  else if(tokens[current].type == TKN_C1) 
  {
    global_type = TKN_C1;
    table[table_pos].type = TKN_C1;
  }
  else if(tokens[current].type == TKN_B1) 
  { 
    global_type = TKN_B1;
    table[table_pos].type = TKN_B1;
  }
  else
  {

  }
  current++;
}

bool expect_any_syntax_var(Tokens any_type)
{
  if(tokens[current].type == TKN_ASSIGN)
  { 
    current++; 
  if(tokens[current].type == TKN_INT_LIT) current++;
  else if(tokens[current].type == TKN_INT_LIT) current++;
  else if(tokens[current].type == TKN_FLOAT_LIT) current++;
  else if(tokens[current].type == TKN_FLOAT_LIT) current++;
  else if(tokens[current].type == TKN_STRING) current++;
  else if(tokens[current].type == TKN_CHAR) current++;
  else if(tokens[current].type == TKN_BOOL_VALUE) current++;
    
    check_var_syntax = true;
    return check_var_syntax;
  }
  return check_var_syntax;
}



void parse_write(FILE *out,Tokens type)
{
printf("writeln part is running");
expect(TKN_WRITELN);
expect(TKN_LPAREN);
// printf("parser.c  : token is : %d",tokens[current].type);
// store_type = tokens[current].type;
// printf("parser.c : the store_tynpe is ->  %d",store_type);
// printf("\n");
// printf("which type is passed -> %d\n",tokens[current].type);

// printf("\n");

expect_any_write(tokens[current].type);

char *data = tokens[current-1].value;
expect(TKN_RPAREN);
expect(TKN_SEMI);
// printf("my data is : %s",data);
printf("store type is %d\n",store_type);
if(store_type == TKN_I32) fprintf(out,"printf(\"%%\"%s,%s);\n",i32_format,temp_var_name); 
  
else if(store_type == TKN_I64) fprintf(out,"printf(\"%%\"%s,%s);\n",i64_format,temp_var_name);

else if(store_type == TKN_F32) fprintf(out,"printf(\"%%%s\",%s);\n",float_format,temp_var_name);

else if(store_type == TKN_F64) fprintf(out,"printf(\"%%%s\",%s);\n",float_format,temp_var_name);

else if(store_type == TKN_VAR_STRING) fprintf(out,"printf(\"%%%s\",%s);\n",string_format,temp_var_name);

else if(store_type == TKN_C1) 
{ 
NL;
printf("that print fot char type did happen");
  fprintf(out,"printf(\"%%%s\",%s);\n",char_format,temp_var_name);
}
else 
{ 
  printf("else part of parse_write runs");
  fprintf(out,"printf(\"%%s\\n\",\"%s\");\n",universal_value); 
  // printf("parser.c :  else part run in write ");
}

}

void parse_nl(FILE* out)
{
  expect(TKN_NL);
  expect(TKN_SEMI);
  fprintf(out,"printf(\"\\n\");\n");
}

void parse_read(FILE* out)
{
   expect(TKN_READLN);
   expect(TKN_LPAREN);
   expect_any_read(tokens[current].type);
   expect(TKN_RPAREN);
   expect(TKN_SEMI);
   // printf("parser.c : temp_var_name is -> %s\n",temp_var_name);
   if(store_type == TKN_I32)fprintf(out,"scanf(\"%%\"%s,&%s);\n",i32_format,temp_var_name);
     
   else if(store_type == TKN_I64) fprintf(out,"scanf(\"%%\"%s,&%s);\n",i64_format,temp_var_name);

   else if(store_type == TKN_F32) fprintf(out,"scanf(\"%%%s\",&%s);\n",float_format,temp_var_name);

   else if(store_type == TKN_F64) fprintf(out,"scanf(\"%%%s\",&%s);\n",float_format,temp_var_name);

   else if(store_type == TKN_VAR_STRING) { fprintf(out,"int32_t c_vaccum;\n\
while((c_vaccum =getchar()) != \'\\n\' && c_vaccum != EOF);\n\
fgets(%s,sizeof(%s),%s);\n",temp_var_name,temp_var_name,"stdin");   
}

   else if(store_type == TKN_C1) fprintf(out,"scanf(\"%%%s\",&%s);\n",char_format,temp_var_name);
}


void parse_main(FILE *out)
{
    expect(TKN_AT_SIGN); // +1
    expect(TKN_UNIQUE_NAME); // +2 
    expect(TKN_CURLY_L); //+3
    upper_part(out);
}

void parse_statement(FILE* out)
{
  expect(TKN_VAR);
  char* name = tokens[current-1].value;
  // printf("in int expression -> %s\n",name);
  table[table_pos].identifier = name;
  // printf("in int expression after table get assign -> %s\n",table[table_pos].identifier);
  expect(TKN_COLON);
  expect_any_var_type(tokens[current].type); 
  expect_any_syntax_var(tokens[current].type); 
  char* val = tokens[current-1].value;
  table[table_pos].value = val;
  printf("variable value is %s\n",val);
  expect(TKN_SEMI);
  

  if(check_var_syntax)
  { 
  
    // codegen:  all the type 
    // if it has value 
    // eg.  x : i32 = 10;
    // not for x : i32;

  if(global_type == TKN_I32)
  {
  printf("i32 var generated");
  fprintf(out,"int32_t %s =",name);
  fprintf(out,"%s;\n",val);
  }

  else if(global_type == TKN_I64)
  {
  fprintf(out,"int64_t %s =",name);
  fprintf(out,"%s;\n",val);
  }
  
  else if(global_type == TKN_F32)
  {
  fprintf(out,"float %s =",name);
  fprintf(out,"%sf;\n",val);
  }

  else if(global_type == TKN_F64)
  {
  fprintf(out,"double %s =",name);
  fprintf(out,"%s;\n",val);
  }

  else if(global_type ==  TKN_VAR_STRING)
  {
  fprintf(out,"char %s[256] =",name);
  fprintf(out,"\"%s\";\n",val);
  }
  else if(global_type == TKN_C1)
  {
    fprintf(out,"char %s = ",name);
    fprintf(out,"\'%s\';\n",val);
  }
  else if(global_type == TKN_B1)
  {
  fprintf(out,"bool %s =",name);
  fprintf(out,"%s;\n",val);
  }
 
  }
  
  // this part codegen all types 
  // if declaration without type 
  // eg x : i32;
  
  else
  {

  if(global_type == TKN_I32) fprintf(out,"int32_t %s;\n",name);

  else if(global_type == TKN_I64) fprintf(out,"int64_t %s;\n",name);
  
  else if(global_type == TKN_F32) fprintf(out,"float %s;\n",name);

  else if(global_type == TKN_F64) fprintf(out,"double %s;\n",name);

  else if(global_type ==  TKN_VAR_STRING) fprintf(out,"char %s[256];\n",name);
 
  else if(global_type ==  TKN_C1) fprintf(out,"char %s;\n",name);
  
  else if(global_type == TKN_B1) fprintf(out,"bool %s;\n",name);
  
  }
  table_pos++;
}

// char c = 'c';
//  char c;

void parse_lower_main(FILE *out)
{
    expect(TKN_CURLY_R);
    lower_part(out);
}

void parse(FILE *out)
{
    if(tokens[current].type == TKN_AT_SIGN)
        {
            parse_main(out);
            
        }
    while(current < tkn_count-1) 
    {   
        if(tokens[current].type == TKN_WRITELN) parse_write(out,tokens[current].type);
        else if(tokens[current].type == TKN_VAR) parse_statement(out);
        else if(tokens[current].type == TKN_READLN) parse_read(out);
        else if(tokens[current].type == TKN_NL) parse_nl(out);
        else 
        {
            printf("you messed up: parse function at %d\n",current);
            break;
        }
    }
  /*  printf("\n");
    printf("the variable universal value is %s\n",universal_value);
    printf("\n"); */
 parse_lower_main(out);
}

