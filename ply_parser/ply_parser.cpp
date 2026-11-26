#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <sstream>
#include <string>
#include <vector>

using namespace emscripten;

class PlyParser {
public:
    std::vector<float> vertices_a;  // Brandenburg / Mesh A
    std::vector<float> vertices_b;  // Alexanderplatz / Mesh B

private:
    void parse_ply(const std::string& content, std::vector<float>& out) {
        std::istringstream stream(content);
        std::string line;

        int vertex_count = 0;
        while (std::getline(stream, line)) {
            if (line.substr(0, 14) == "element vertex") {
                std::istringstream ss(line.substr(15));
                ss >> vertex_count;
            }
            if (line == "end_header") break;
        }

        out.reserve(vertex_count * 3);

        float x, y, z;
        int read = 0;
        while (read < vertex_count && std::getline(stream, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            if (ss >> x >> y >> z) {
                out.push_back(x);
                out.push_back(y);
                out.push_back(z);
                read++;
            }
        }
    }

public:
    void parse_mesh_a(const std::string& content) {
        vertices_a.clear();
        parse_ply(content, vertices_a);
    }

    void parse_mesh_b(const std::string& content) {
        vertices_b.clear();
        parse_ply(content, vertices_b);
    }

    val get_vertices_a() {
        return val(typed_memory_view(vertices_a.size(), vertices_a.data()));
    }

    val get_vertices_b() {
        return val(typed_memory_view(vertices_b.size(), vertices_b.data()));
    }

    int count_a() { return (int)(vertices_a.size() / 3); }
    int count_b() { return (int)(vertices_b.size() / 3); }
};

EMSCRIPTEN_BINDINGS(ply_parser_module) {
    class_<PlyParser>("PlyParser")
        .constructor<>()
        .function("parse_mesh_a", &PlyParser::parse_mesh_a)
        .function("parse_mesh_b", &PlyParser::parse_mesh_b)
        .function("get_vertices_a", &PlyParser::get_vertices_a)
        .function("get_vertices_b", &PlyParser::get_vertices_b)
        .function("count_a", &PlyParser::count_a)
        .function("count_b", &PlyParser::count_b);
}