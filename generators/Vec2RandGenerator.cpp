#include "Vec2RandGenerator.h"
#include <random>

std::vector<vec2> Vec2RandGenerator::generate(std::size_t count,
                                              float minCoord,
                                              float maxCoord) {
    if (minCoord > maxCoord) {
        float tmp = minCoord;
        minCoord = maxCoord;
        maxCoord = tmp;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(minCoord, maxCoord);

    std::vector<vec2> points;
    points.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        points.emplace_back(dist(gen), dist(gen));
    }

    return points;
}
