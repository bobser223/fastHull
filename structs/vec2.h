//
// Created by Volodymyr Avvakumov on 31.10.2025.
//

#ifndef GEOM_VEC2D_H
#define GEOM_VEC2D_H
#include <string>


class vec2 {
public:
    double x;
    double y;
    vec2() = default;
    vec2(double _x, double _y) : x(_x), y(_y) {}
    ~vec2()= default;

    bool operator==(const vec2& v2)const {
        return x == v2.x && y == v2.y;
    }

    void print();

    [[nodiscard]] std::string toString() const {
        return "(" + std::to_string(x) + "," + std::to_string(y) + ")";
    }
};


#endif //GEOM_VEC2D_H