#include "analizador_sintactico.h"
#include "contexto_lexico.h"

#include <stdio.h>
#include <stdlib.h>

/* Importante: primero parser.tab.h (define YYSTYPE/YYLTYPE), luego lexer.yy.h */
#include "parser.tab.h"
#include "lexer.yy.h"

int analizar_archivo_c(const char* ruta_archivo, ContextoParseo* contexto)
{
    if (!ruta_archivo || !contexto) return 2;

    FILE* f = fopen(ruta_archivo, "rb");
    if (!f) {
        Ubicacion u = {0, 0, 0, 0};
        errores_agregar(&contexto->errores, u, "No se pudo abrir el archivo de entrada.");
        return 2;
    }

    yyscan_t scanner;
    if (yylex_init(&scanner) != 0) {
        fclose(f);
        Ubicacion u = {0, 0, 0, 0};
        errores_agregar(&contexto->errores, u, "No se pudo inicializar el lexer.");
        return 2;
    }

    ContextoLexico* lex = (ContextoLexico*)calloc(1, sizeof(ContextoLexico));
    if (!lex) {
        yylex_destroy(scanner);
        fclose(f);
        Ubicacion u = {0, 0, 0, 0};
        errores_agregar(&contexto->errores, u, "Memoria insuficiente para el estado del lexer.");
        return 2;
    }

    lex->linea = 1;
    lex->columna = 1;

    yyset_in(f, scanner);
    yyset_extra(lex, scanner);

    /* Parseo */
    int r = yyparse(scanner, contexto);

    /*
      Si Bison detecta un error (r != 0) pero nuestras reglas de recuperación
      no registraron un mensaje, el usuario termina viendo:
        "Se encontraron 0 error(es) sintáctico(s)."
      Agregamos un error genérico para los casos típicos (EOF inesperado,
      llaves/paréntesis/corchetes desbalanceados, etc.).
    */
    if (r != 0 && contexto->errores.cantidad == 0) {
        Ubicacion u;
        u.linea_inicio   = lex ? lex->linea : 0;
        u.columna_inicio = lex ? lex->columna : 0;
        u.linea_fin      = u.linea_inicio;
        u.columna_fin    = u.columna_inicio;
        errores_agregar(&contexto->errores, u,
                        "Error de sintaxis: estructura incompleta o delimitador faltante (ej: '}', ')', ']').");
    }

    free(lex);
    yylex_destroy(scanner);
    fclose(f);

    return r;
}
