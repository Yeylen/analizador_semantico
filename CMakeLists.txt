cmake_minimum_required(VERSION 3.20)
project(analizador_sintactico_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Flex/Bison
find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)

# Bison: genera parser.tab.c y parser.tab.h
BISON_TARGET(Parser
    ${CMAKE_SOURCE_DIR}/parser/parser.y
    ${CMAKE_BINARY_DIR}/parser.tab.c
    DEFINES_FILE ${CMAKE_BINARY_DIR}/parser.tab.h
)

# Flex: genera lexer.yy.c y lexer.yy.h
FLEX_TARGET(Lexer
    ${CMAKE_SOURCE_DIR}/parser/lexer.l
    ${CMAKE_BINARY_DIR}/lexer.yy.c
    COMPILE_FLAGS "--header-file=${CMAKE_BINARY_DIR}/lexer.yy.h"
)

ADD_FLEX_BISON_DEPENDENCY(Lexer Parser)

add_executable(analizador_sintactico_c
    src/main.c

    sintactico/ast.c
    sintactico/errores_sintacticos.c
    sintactico/contexto_parseo.c
    sintactico/impresor_ast.c
    sintactico/analizador_sintactico.c

    semantico/errores_semanticos.c
    semantico/tipos_dato.c
    semantico/tabla_simbolos.c
    semantico/contexto_semantico.c
    semantico/analizador_semantico.c

    ${BISON_Parser_OUTPUTS}
    ${FLEX_Lexer_OUTPUTS}
)

target_include_directories(analizador_sintactico_c PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}
)

if (MSVC)
    target_compile_options(analizador_sintactico_c PRIVATE /W4)
else()
    target_compile_options(analizador_sintactico_c PRIVATE -Wall -Wextra -Wpedantic)
endif()
