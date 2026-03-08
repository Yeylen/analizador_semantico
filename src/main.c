#include <stdio.h>

#include "sintactico/analizador_sintactico.h"
#include "sintactico/impresor_ast.h"

#include "semantico/contexto_semantico.h"
#include "semantico/analizador_semantico.h"

static void imprimir_uso(const char* exe)
{
    printf("Uso: %s <archivo.c>\n", exe);
    printf("Ejemplo: %s ejemplos/ok.c\n", exe);
}

int main(int argc, char** argv)
{
    if (argc < 2) {
        imprimir_uso(argv[0]);
        return 2;
    }

    const char* ruta = argv[1];

    /* ===== Fase 1: Sintaxis ===== */
    ContextoParseo ctx;
    contexto_inicializar(&ctx, ruta);

    int r = analizar_archivo_c(ruta, &ctx);

    if (ctx.errores.cantidad > 0 || r != 0) {
        fprintf(stderr, "\nSe encontraron %zu error(es) sintáctico(s).\n", ctx.errores.cantidad);
        errores_imprimir(&ctx.errores);
        contexto_liberar(&ctx);
        return 1;
    }

    printf("OK: Sintaxis válida.\n");

    /* ===== Fase 2: Semántica ===== */
    ContextoSemantico sem;
    contexto_sem_inicializar(&sem, ruta);

    int rs = analizar_semantica(ctx.raiz, &sem);

    if (rs != 0 || sem.errores.cantidad > 0) {
        fprintf(stderr, "\nSe encontraron %zu error(es) semántico(s).\n", sem.errores.cantidad);
        errores_sem_imprimir(&sem.errores);
        contexto_sem_liberar(&sem);
        contexto_liberar(&ctx);
        return 1;
    }

    printf("OK: Semántica válida.\n\n");

    /* AST (opcional) */
    if (ctx.raiz) {
        printf("Árbol Sintáctico (AST):\n");
        ast_imprimir(ctx.raiz);
    }

    contexto_sem_liberar(&sem);
    contexto_liberar(&ctx);
    return 0;
}
