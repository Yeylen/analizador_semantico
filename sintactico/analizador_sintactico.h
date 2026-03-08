#ifndef ANALIZADOR_SINTACTICO_H
#define ANALIZADOR_SINTACTICO_H

#include "contexto_parseo.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Devuelve 0 si la sintaxis es válida, distinto de 0 si hay errores */
int analizar_archivo_c(const char* ruta_archivo, ContextoParseo* contexto);

#ifdef __cplusplus
}
#endif

#endif /* ANALIZADOR_SINTACTICO_H */
