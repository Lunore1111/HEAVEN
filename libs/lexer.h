#pragma once
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<CTemp.h> 
typedef enum
{

TKN_RANDOM_IDEN, // 0
TKN_WRITELN, // 1
TKN_INT_LIT, // 2
TKN_FLOAT_LIT,
TKN_BOOL_VALUE,
TKN_SEMI, // 3
TKN_STRING,
TKN_CHAR,// 4
TKN_OPERATOR, // 5
TKN_LPAREN, // 6
TKN_RPAREN, // 7
TKN_CURLY_L, // 8
TKN_CURLY_R,
TKN_SQAURE_L,
TKN_SQAURE_R,// 9
TKN_RETURN, //  10
TKN_AT_SIGN, // 11
TKN_UNIQUE_NAME, // 12
TKN_VAR, // 13
TKN_COLON, // 14
TKN_ASSIGN,
TKN_I32,
TKN_I64,
TKN_F32,
TKN_F64,
TKN_VAR_STRING,
TKN_B1,
TKN_C1,// 16
TKN_MODULE, //17
TKN_IO, // 18
TKN_READLN,
TKN_DIVISION,
TKN_ASTERISK,
TKN_MINUS,
TKN_PLUS,
TKN_MODULUS,
TKN_DOT,
TKN_PIPE,
TKN_GREATER,
TKN_LESSER,
TKN_UNDERSCORE,
TKN_AMPERSAND,
TKN_COMMA,
TKN_EXCLAMATION,
TKN_LET, // keywords special one
TKN_ELET,
TKN_WHILE,
TKN_EWHILE,
TKN_FOR,
TKN_EFOR,
TKN_IF,
TKN_ELIF,
TKN_ELSE,
TKN_EIF,
TKN_STRUCT,
TKN_ESTRUCT,
TKN_ALIAS,
TKN_VOID,
TKN_GLOBAL,
TKN_DEFER,
TKN_NL
}Tokens;

typedef struct 
{
   Tokens type;
   char value[64];
   
}Token;


extern Token *tokens;
extern size_t tkn_count;


extern b8 float_flag;


Token *give_tokens(FILE *in);
size_t token_cnt();

extern const char *enum_strings[];
