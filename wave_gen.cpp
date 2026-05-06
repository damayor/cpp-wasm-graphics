// wave_gen.cpp
#include <emscripten/bind.h>
#include <vector>
#include <cmath>

using namespace emscripten;

struct SpiralData {
    std::vector<float> yPositions;
    std::vector<float> zPositions;
};

class WaveGenerator {
public:
    WaveGenerator() {}

    SpiralData updateSpiral(int count, float time) {

        SpiralData data;
        data.yPositions.reserve(count);
        data.zPositions.reserve(count);

        for (int i = 0; i < count; i++) {
            
            float x = (float)i * 0.3f;
            data.yPositions.push_back(std::sin(x + time));
            data.zPositions.push_back(std::cos(x + time)); // Crea el efecto espiral            
        }
        return data;
    }
};

// Embind: Esto hace que la clase sea accesible desde R3F/JS
EMSCRIPTEN_BINDINGS(my_module) {
    // register_vector<float>("VectorFloat");
    register_vector<float>("VectorFloat");


    value_object<SpiralData>("SpiralData")
        .field("yPositions", &SpiralData::yPositions)
        .field("zPositions", &SpiralData::zPositions);


    class_<WaveGenerator>("WaveGenerator")
        .constructor<>()
        .function("updateSpiral", &WaveGenerator::updateSpiral);
}