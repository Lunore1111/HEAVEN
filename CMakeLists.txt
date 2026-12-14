cmake_minimum_required(VERSION 4.0)

project(HEAVEN)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(CTemp_lib 
  STATIC 
  src/parser.c
  src/lexer.c
)

target_include_directories(CTemp_lib
   PUBLIC
   libs
   include/libs
)

add_executable(hvnc
compiler/hvnc.c
)

target_link_libraries(hvnc 
PRIVATE 
CTemp_lib
)
