//
// Created by Volodymyr Avvakumov on 31.10.2025.
//

#ifndef GEOM_VEC2RANDGENERATOR_H
#define GEOM_VEC2RANDGENERATOR_H

#include <cstddef>
#include <vector>
#include "../structs/vec2.h"


class Vec2RandGenerator {
public:
    static std::vector<vec2> generate(std::size_t count,
                                      float minCoord = -100.0f,
                                      float maxCoord = 100.0f);
};


#endif //GEOM_VEC2RANDGENERATOR_H
