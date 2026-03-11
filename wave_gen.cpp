// wave_gen.cpp
#include <emscripten/bind.h>
#include <vector>
#include <cmath>

using namespace emscripten;

class WaveGenerator {
public:
    WaveGenerator() {}

    std::vector<float> updateVertices(int count, float time) {
        std::vector<float> yPositions;

        yPositions.reserve(count);
        for (int i = 0; i < count; i++) {
            
            float x = (float)i * 0.5f;
            yPositions.push_back(std::sin(x + time));
        }
        return yPositions;
    }
};

// Embind: Esto hace que la clase sea accesible desde R3F/JS
EMSCRIPTEN_BINDINGS(my_module) {
    register_vector<float>("VectorFloat");
    class_<WaveGenerator>("WaveGenerator")
        .constructor<>()
        .function("updateVertices", &WaveGenerator::updateVertices);
}