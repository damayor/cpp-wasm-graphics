#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace emscripten; 
class CityParser {
public:
    std::vector<float> vertices;

    void parse_obj(std::string obj_content) {

        // std::string filename = argv[1];
        std::istringstream file_stream(obj_content);

        std::string line;
        float x, y, z;
        float offsetX = 389488.30; 
        float offsetY = 5819674.91;
        
        std::cout << "--- Iniciando lectura de verticessss ---" << std::endl;

        vertices.reserve(445000);
        while (std::getline(file_stream, line)) {
            // En los archivos .obj, los vertices empiezan con "v "

            // std::cout << "_" << line  << std::endl;

            if (line.substr(0, 2) == "v ") {
                std::stringstream ss(line.substr(2));
                
                if (ss >> x >> y >> z) {
                    

                    vertices.push_back(x - offsetX);
                    vertices.push_back(y - offsetY);
                    vertices.push_back(z);         
                }           
            }
        }

        std::cout << "--- Lectura finalizada. Total: " << vertices.size() << " vertices ---" << std::endl;
        std::cout << "--- Lectura finalizada." << std::endl;
    }

    val get_vertices_view() {
        return val(typed_memory_view(vertices.size(), vertices.data()));
    }
    
};


int main(int argc, char* argv[]) {

    CityParser *n = new CityParser();
    n->parse_obj(argv[1]);
    return 0;
}

EMSCRIPTEN_BINDINGS(city_parser_module) {
    class_<CityParser>("CityParser")
        .constructor<>()
        .function("parse_obj", &CityParser::parse_obj)
        .function("get_vertices_view", &CityParser::get_vertices_view);
}