#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include <string>
#include <vector>
#include "Process.h"

/**
 * FileParser
 * Se encarga de leer los archivos de entrada con el formato:
 *   # comentarios (ignorados)
 *   etiqueta; BT; AT; Q; Prioridad
 * y construir la lista de objetos Process correspondiente.
 */
class FileParser {
public:
    // Lee el archivo en `path` y retorna el vector de procesos parseados.
    // Las líneas que comienzan con '#' o están vacías se ignoran.
    static std::vector<Process> parse(const std::string& path);
};

#endif // FILE_PARSER_H
