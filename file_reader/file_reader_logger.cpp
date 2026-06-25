#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    // Verificamos si se pasó el nombre del archivo como argumento
    if (argc < 2) {
        std::cerr << "Uso: ./obj_parser <archivo.obj>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << filename << std::endl;
        return 1;
    }

    std::string line;

    std::cout << "--- Iniciando lectura de vertices ---" << std::endl;

    while (std::getline(file, line)) {
        // En los archivos .obj, los vertices empiezan con "v "
        std::cout << "_" << line  << std::endl;
    }

    file.close();
    std::cout << "--- Lectura finalizada." << std::endl;
    return 0;
}