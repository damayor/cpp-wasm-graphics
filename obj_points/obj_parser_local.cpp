// #include <emscripten/bind.h>
// #include <emscripten/val.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// using namespace emscripten; 
class CityParser {
public:
    std::vector<float> vertices;

    void parse_obj(std::string filename) {

        // std::string filename = argv[1];
        std::ifstream file(filename);

        if (!file.is_open()) {
            std::cerr << "Error: No se pudo abrir el archivo " << filename << std::endl;
            
        }

        std::string line;
        float x, y, z;
        float offsetX = 389488.30; 
        float offsetY = 5819674.91;
        
        std::cout << "--- Iniciando lectura de vertices ---" << std::endl;

        vertices.reserve(445000);
        while (std::getline(file, line)) {
            // En los archivos .obj, los vertices empiezan con "v "

            // std::cout << "_" << line  << std::endl;

            if (line.substr(0, 2) == "v ") {
                std::stringstream ss(line.substr(2));
                
                if (ss >> x >> y >> z) {
                    

                    vertices.push_back(x - offsetX);
                    vertices.push_back(y - offsetY);
                    vertices.push_back(z);         

                    std::cout << "X=" << x - offsetX << " Y=" << y - offsetY << " Z=" << z << std::endl;
                }           
            }
        }

        std::cout << "--- Lectura finalizada. Total: " << vertices.size() << " vertices ---" << std::endl;
        std::cout << "--- Lectura finalizada." << std::endl;
        file.close();
    }

    // val get_vertices_view() {
    //     return val(typed_memory_view(vertices.size(), vertices.data()));
    // }
    
};


int main(int argc, char* argv[]) {

    CityParser *n = new CityParser();
    n->parse_obj(argv[1]);
    return 0;
}

// EMSCRIPTEN_BINDINGS(city_parser_module) {
//     class_<CityParser>("CityParser")
//         .constructor<>()
//         .function("parse_obj", &CityParser::parse_obj)
//         .function("get_vertices_view", &CityParser::get_vertices_view);
// }