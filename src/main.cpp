#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include "Process.h"
#include "Policies.h"
#include "MultilevelQueue.h"
#include "FileParser.h"
#include "ReportWriter.h"

namespace fs = std::filesystem;

/**
 * Fábrica de esquemas MLQ.
 *
 * El enunciado propone tres esquemas posibles de colas; esta clase permite
 * seleccionar cualquiera de ellos por nombre (útil para comparar resultados
 * entre políticas usando el mismo archivo de entrada, y para justificar
 * técnicamente las diferencias observadas en el informe).
 *
 * Esquema 1: RR(1), RR(3), SJF
 * Esquema 2: RR(3), RR(5), Priority
 * Esquema 3: RR(2), RR(3), STCF
 *
 * En todos los casos la cola 1 es la de mayor prioridad y la cola 3 la de
 * menor prioridad; una cola de mayor prioridad siempre expropia a una de
 * menor prioridad.
 */
class SchedulerFactory {
public:
    static MultilevelQueue build(const std::string& schemeName) {
        MultilevelQueue mlq;
        if (schemeName == "esquema1") {
            mlq.addQueueLevel(1, std::make_unique<RoundRobinPolicy>(1.0));
            mlq.addQueueLevel(2, std::make_unique<RoundRobinPolicy>(3.0));
            mlq.addQueueLevel(3, std::make_unique<SJFPolicy>());
        } else if (schemeName == "esquema2") {
            mlq.addQueueLevel(1, std::make_unique<RoundRobinPolicy>(3.0));
            mlq.addQueueLevel(2, std::make_unique<RoundRobinPolicy>(5.0));
            mlq.addQueueLevel(3, std::make_unique<PriorityPolicy>());
        } else if (schemeName == "esquema3") {
            mlq.addQueueLevel(1, std::make_unique<RoundRobinPolicy>(2.0));
            mlq.addQueueLevel(2, std::make_unique<RoundRobinPolicy>(3.0));
            mlq.addQueueLevel(3, std::make_unique<STCFPolicy>());
        } else {
            throw std::invalid_argument("Esquema desconocido: " + schemeName +
                " (use esquema1, esquema2 o esquema3)");
        }
        return mlq;
    }

    static std::vector<std::string> allSchemeNames() {
        return {"esquema1", "esquema2", "esquema3"};
    }
};

void processFile(const std::string& inputPath, const std::string& outputPath,
                  const std::string& schemeName) {
    std::vector<Process> processes = FileParser::parse(inputPath);
    if (processes.empty()) {
        std::cerr << "  [Advertencia] No se encontraron procesos validos en " << inputPath << std::endl;
        return;
    }

    MultilevelQueue mlq = SchedulerFactory::build(schemeName);
    mlq.loadProcesses(processes);
    mlq.run();

    std::string fileName = fs::path(inputPath).filename().string();
    ReportWriter::write(outputPath, fileName, mlq.getFinishOrder());

    std::cout << "  [" << schemeName << "] " << inputPath << " -> " << outputPath
              << " (" << processes.size() << " procesos)" << std::endl;
}

void printUsage(const char* prog) {
    std::cout << "Uso:\n"
              << "  " << prog << "                                 "
              << "Procesa todos los inputs/*.txt con esquema1 (por defecto)\n"
              << "  " << prog << " --esquema <esquema1|esquema2|esquema3>  "
              << "Procesa inputs/*.txt con el esquema indicado\n"
              << "  " << prog << " --todos                         "
              << "Procesa inputs/*.txt con los 3 esquemas (comparativa)\n"
              << "  " << prog << " <entrada.txt> <salida.txt> [esquema]    "
              << "Procesa un solo archivo\n"
              << "\nEsquemas disponibles:\n"
              << "  esquema1: RR(1), RR(3), SJF\n"
              << "  esquema2: RR(3), RR(5), Priority\n"
              << "  esquema3: RR(2), RR(3), STCF\n";
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);

    // Modo: un solo archivo de entrada -> un solo archivo de salida
    if (args.size() >= 2 && args[0].rfind("--", 0) != 0) {
        std::string scheme = (args.size() >= 3) ? args[2] : "esquema1";
        try {
            processFile(args[0], args[1], scheme);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
        return 0;
    }

    if (!args.empty() && (args[0] == "--help" || args[0] == "-h")) {
        printUsage(argv[0]);
        return 0;
    }

    std::string inputDir = "inputs";
    std::string outputDir = "outputs";

    if (!fs::exists(inputDir)) {
        std::cerr << "No existe la carpeta '" << inputDir << "'.\n";
        printUsage(argv[0]);
        return 1;
    }
    fs::create_directories(outputDir);

    std::vector<std::string> schemesToRun;
    if (!args.empty() && args[0] == "--todos") {
        schemesToRun = SchedulerFactory::allSchemeNames();
    } else if (!args.empty() && args[0] == "--esquema" && args.size() >= 2) {
        schemesToRun = {args[1]};
    } else {
        schemesToRun = {"esquema1"}; // por defecto
    }

    bool any = false;
    for (const auto& entry : fs::directory_iterator(inputDir)) {
        if (entry.path().extension() != ".txt") continue;
        any = true;
        for (const auto& scheme : schemesToRun) {
            std::string suffix = (schemesToRun.size() > 1) ? ("_" + scheme) : "";
            std::string outName = entry.path().stem().string() + suffix + "_out.txt";
            std::string outPath = (fs::path(outputDir) / outName).string();
            try {
                processFile(entry.path().string(), outPath, scheme);
            } catch (const std::exception& e) {
                std::cerr << "Error procesando " << entry.path() << " con " << scheme
                          << ": " << e.what() << std::endl;
            }
        }
    }

    if (!any) {
        std::cout << "No se encontraron archivos .txt en '" << inputDir << "'." << std::endl;
    }

    return 0;
}
