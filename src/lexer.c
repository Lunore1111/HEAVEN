#include<lexer.h>

const char *enum_strings[] = 
{ 

"TKN_RANDOM_IDEN", 
"TKN_WRITELN", 
"TKN_INT_LIT", 
"TKN_SEMI", 
"TKN_STRING", 
"TKN_OPERATOR", 
"TKN_LPAREN", 
"TKN_RPAREN", 
"TKN_CURLY_L", 
"TKN_CURLY_R",
"TKN_SQAURE_L",
"TKN_SQAURE_R",
"TKN_RETURN", 
"TKN_AT_SIGN",
"TKN_UNIQUE_NAME",
"TKN_VAR",
"TKNE_COLON",
"TKN_ASSIGN",
"TKN_I32",
"TKN_I64",
"TKN_f32",
"TKN_f64",
"TKN_VAR_STRING",
"TKN_B8",
"TKN_C8",// 16
"TKN_MODULE", //17
"TKN_IO", // 18
"TKN_READLN",
"TKN_DIVISION",
"TKN_ASTERISK",
"TKN_MINUS",
"TKN_PLUS",
"TKN_MODULUS",
"TKN_DOT",
"TKN_PIPE",
"TKN_UNDERSCORE",
"TKN_AMPERSAND",
"TKN_EXCLAMATION",
"TKN_GREATER",
"TKN_LESSER"
};

Token *tokens = nullptr;
size_t tkn_count = 0;

char buff[128];
size_t i = 0;

b8 float_flag = 0;

Token *give_tokens(FILE *in)
{
 tokens = malloc(64*sizeof(Token));     
 int c = fgetc(in);
 while(c != EOF)
 {
  switch(c)
  {
    case '@':
    
    buff[i] = (char)c;
    i++;
    buff[i] = '\0';
    i=0;
    tokens[tkn_count].type = TKN_AT_SIGN;
    strcpy(tokens[tkn_count].value,buff);
    tkn_count++;
    c = fgetc(in);
    
    if(isalpha(c))
    {
      while(isalpha(c))
            {
               buff[i] = (char)c;
               i++;
               c=fgetc(in);
            }
            buff[i] = '\0';
            i=0;
            tokens[tkn_count].type = TKN_UNIQUE_NAME;
            strcpy(tokens[tkn_count].value,buff);
            tkn_count++;
   }
    break;
    
    case ' ':
    break;

    case 'a'...'z':
    case 'A'...'Z':
    
    buff[i++] = (char)c;
         // printf("current_c : %c\n",current_c);
         c = fgetc(in);
         if(isdigit(c))
         {
           // c = fgetc(in);
           while(isdigit(c))
           {
             buff[i] = (char)c;
             i++;
             c = fgetc(in); 
           }
           buff[i] ='\0';
           i = 0;
           if(strcmp("i32",buff) == 0)
           {
             tokens[tkn_count].type = TKN_I32;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
           else if(strcmp("i64",buff) == 0)
           {
             tokens[tkn_count].type = TKN_I64;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
           else if(strcmp("f32",buff) == 0)
           {
             tokens[tkn_count].type = TKN_F32;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
           else if(strcmp("f64",buff) == 0)
           {
             tokens[tkn_count].type = TKN_F64;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
           else if(strcmp("c1",buff) == 0)
           {
             tokens[tkn_count].type = TKN_C1;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
            else if(strcmp("b1",buff) == 0)
           {
             tokens[tkn_count].type = TKN_B1;
             strcpy(tokens[tkn_count].value,buff);
             tkn_count++;
           }
           
           ungetc(c,in); //  i32
         }
          // FOR READING NORMAL ALPHABETS  
        else { 
           
        while(isalpha(c) || c == '_'){
             buff[i] = (char)c;
               i++;
            c =  fgetc(in);
            }
            buff[i] = '\0';
            i = 0;
            ungetc(c,in);

         if(strcmp("writeLn",buff) == 0)
         {
            tokens[tkn_count].type = TKN_WRITELN;
            strcpy(tokens[tkn_count].value,buff);
            tkn_count++;

         }
         else if(strcmp("return",buff) == 0)
         {
            tokens[tkn_count].type = TKN_RETURN;
            strcpy(tokens[tkn_count].value,buff);
            tkn_count++;
         }
         else if(strcmp("module",buff) == 0)
         {
           tokens[tkn_count].type = TKN_MODULE;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
        else if(strcmp("io",buff) == 0)
         {
           tokens[tkn_count].type = TKN_IO;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("readLn",buff) == 0)
         {
           tokens[tkn_count].type = TKN_READLN;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         
         }
         else if(strcmp("string",buff) == 0)
         {
           tokens[tkn_count].type = TKN_VAR_STRING;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("true",buff) == 0 || strcmp("false",buff) == 0)
         {
           tokens[tkn_count].type = TKN_BOOL_VALUE;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("let",buff) == 0)
         {
           tokens[tkn_count].type = TKN_LET;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("elet",buff) == 0)
         {
           tokens[tkn_count].type = TKN_ELET;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
          else if(strcmp("if",buff) == 0)
         {
           tokens[tkn_count].type = TKN_IF;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
          else if(strcmp("elif",buff) == 0)
         {
           tokens[tkn_count].type = TKN_ELIF;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("else",buff) == 0)
         {
           tokens[tkn_count].type = TKN_ELSE;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
          else if(strcmp("eif",buff) == 0)
         {
           tokens[tkn_count].type = TKN_EIF;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         
          else if(strcmp("void",buff) == 0)
         {
           tokens[tkn_count].type = TKN_VOID;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }

          else if(strcmp("global",buff) == 0)
         {
           tokens[tkn_count].type = TKN_GLOBAL;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }

         else if(strcmp("defer",buff) == 0)
         {
           tokens[tkn_count].type = TKN_DEFER;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }
         else if(strcmp("nl",buff) == 0)
         {
           tokens[tkn_count].type = TKN_NL;
           strcpy(tokens[tkn_count].value,buff);
           tkn_count++;
         }

         else{
            tokens[tkn_count].type = TKN_VAR;
            strcpy(tokens[tkn_count].value,buff);
            tkn_count++;
           }
        
       }
       break;
       
       case '"':
         
         c = fgetc(in);
         while(c != '"' && c!=EOF)
         {
            buff[i] = (char)c;
            i++;
            c = fgetc(in);
         }
         buff[i] = '\0';
         i=0;
         tokens[tkn_count].type = TKN_STRING;
         strcpy(tokens[tkn_count].value,buff);
         tkn_count++;
         
        break;

       case '\'':
       
        c = fgetc(in);
    
        while( c != '\'' && c != EOF)
        {
        buff[i] = (char)c;
        i++;
        c =fgetc(in);
      
        }
        buff[i] = '\0';
        i=0;
        tokens[tkn_count].type = TKN_CHAR;
        strcpy(tokens[tkn_count].value,buff);
        tkn_count++;
        
        break;

       case '0'...'9':
        
        while(isdigit(c) || c == '.')
           {
          
            if(c == '.') float_flag = 1; 
            buff[i] = (char)c;
            i++;
            c= fgetc(in); 
          
          
           }

           buff[i] = '\0';
           i = 0;
           ungetc(c,in);
        
        if(float_flag)
        {
        tokens[tkn_count].type = TKN_FLOAT_LIT;
        strcpy(tokens[tkn_count++].value,buff);
        }
        else
      {
        tokens[tkn_count].type = TKN_INT_LIT;
        strcpy(tokens[tkn_count].value,buff);
        tkn_count++;
      }
        break;

       case ';':
       
       tokens[tkn_count].type = TKN_SEMI;
       tokens[tkn_count].value[0] =';';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
        
       break;

       case '(':
        
       tokens[tkn_count].type = TKN_LPAREN;
       tokens[tkn_count].value[0] ='(';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++; 
      
       break;

       case ')':

       printf("RPAREN this case did run ");  
       tokens[tkn_count].type = TKN_RPAREN;
       tokens[tkn_count].value[0] =')';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;  

        break;
 
      
       case '{':
       
       tokens[tkn_count].type = TKN_CURLY_L;
       tokens[tkn_count].value[0] ='{';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
        
       break;

      case '}':
       
       tokens[tkn_count].type = TKN_CURLY_R;
       tokens[tkn_count].value[0] ='}';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
      
      case '[':

       tokens[tkn_count].type = TKN_SQAURE_L;
       tokens[tkn_count].value[0] ='[';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
       
      case ']':

       tokens[tkn_count].type = TKN_SQAURE_R;
       tokens[tkn_count].value[0] =']';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '.':

       tokens[tkn_count].type = TKN_DOT;
       tokens[tkn_count].value[0] ='.';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '_':

       tokens[tkn_count].type = TKN_UNDERSCORE;
       tokens[tkn_count].value[0] ='_';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case ',':

       tokens[tkn_count].type = TKN_COMMA;
       tokens[tkn_count].value[0] =',';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
 
      case '/':

       tokens[tkn_count].type = TKN_DIVISION;
       tokens[tkn_count].value[0] ='/';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '*':

       tokens[tkn_count].type = TKN_ASTERISK;
       tokens[tkn_count].value[0] ='*';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
 
      case '-':

       tokens[tkn_count].type = TKN_MINUS;
       tokens[tkn_count].value[0] ='-';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '+':

       tokens[tkn_count].type = TKN_PLUS;
       tokens[tkn_count].value[0] ='+';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '%':

       tokens[tkn_count].type = TKN_MODULUS;
       tokens[tkn_count].value[0] ='%';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
       
      case '|':

       tokens[tkn_count].type = TKN_PIPE;
       tokens[tkn_count].value[0] ='|';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

      case '&':

       tokens[tkn_count].type = TKN_AMPERSAND;
       tokens[tkn_count].value[0] ='&';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
       
       case '!':

       tokens[tkn_count].type = TKN_EXCLAMATION;
       tokens[tkn_count].value[0] ='!';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;
   
      case '>':

       tokens[tkn_count].type = TKN_GREATER;
       tokens[tkn_count].value[0] ='>';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

       case '<':

       tokens[tkn_count].type = TKN_LESSER;
       tokens[tkn_count].value[0] ='<';
       tokens[tkn_count].value[1] ='\0';
       tkn_count++;
       
       break;

       case '=':

       tokens[tkn_count].type = TKN_ASSIGN;
       tokens[tkn_count].value[0] = '=';
       tokens[tkn_count++].value[1] = '\0';

       break;

       case ':':

       tokens[tkn_count].type = TKN_COLON;
       tokens[tkn_count].value[0] = ':';
       tokens[tkn_count++].value[1] = '\0';
  }
       
  c = fgetc(in);
 }
  return tokens;
}


size_t token_cnt()
{
  return tkn_count;
}
