#pragma once

#include<ctype.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<errno.h>
#include "./lexer.h"
#include<stdbool.h>
#include<CTemp.h>
typedef struct
{

  char* identifier;
  Tokens type;
  char* value;

}info_table;


extern info_table table[64];
extern int table_pos;
extern char universal_value[64];

extern bool check_var_syntax;


// formats and global_type to check which is the current type
extern i32 global_type;
extern char* i32_format;
extern char* i64_format;
extern char* f32_format;
extern char* string_format;
extern char* char_format;


void include_header(FILE* out);
void upper_part(FILE *out);
void lower_part(FILE *out);
void expect(Tokens type);
void expect_any_write(Tokens any_type);
void expect_any_read(Tokens any_type);
void expect_any_var_type(Tokens any_type);
bool expect_any_syntax_var(Tokens any_type);
void parse_write(FILE *out,Tokens type);
void parse_nl(FILE *out);
void parse_read(FILE *out);
void parse_main(FILE *out);
void parse_statement(FILE *out);
void parse_lower_main(FILE *out);
void parse(FILE *out);
