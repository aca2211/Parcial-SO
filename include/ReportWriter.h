#ifndef REPORT_WRITER_H
#define REPORT_WRITER_H

#include <string>
#include <vector>
#include "Process.h"

/**
 * ReportWriter
 * Genera el archivo de salida con el formato requerido:
 *   # archivo: <nombre>
 *   # etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT
 *   A;6; 0; 1; 5; 3; 9; 0; 9
 *   ...
 *   # WT=...; CT=...; RT=...; TAT=...;
 *
 * Extension personalizada: ademas de las cuatro metricas exigidas por
 * el enunciado, se agrega una linea de comentario adicional con el
 * Throughput de la simulacion (procesos completados por unidad de
 * tiempo). Esta linea no forma parte del formato base especificado en
 * el parcial, por lo que se agrega DESPUES de la linea de promedios
 * para no alterar la estructura original del archivo de salida.
 */
class ReportWriter {
public:
    // Escribe el reporte a `outputPath`. `sourceFileName` es el nombre
    // que se imprime en el encabezado "# archivo: ...".
    // Los procesos deben imprimirse en el orden en que terminaron
    // su ejecución (orden de finalización), tal como en el ejemplo del enunciado.
    static void write(const std::string& outputPath,
                       const std::string& sourceFileName,
                       const std::vector<Process*>& processesInFinishOrder);
};

#endif // REPORT_WRITER_H
