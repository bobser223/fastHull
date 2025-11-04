//
// Created by Volodymyr Avvakumov on 31.10.2025.
//
#include <iostream>
#include <vector>
#include <thread>
#include "structs/vec2.h"
#include "generators/Vec2RandGenerator.h"
#include <map>
#include <unordered_map>
#include <unordered_set>
#include "logger/Logger.h"
#include "fileWriter/FileWriter.h"


namespace std {
    template<>
    struct hash<vec2> {
        size_t operator()(const vec2& v) const noexcept {
            size_t hx = std::hash<double>{}(v.x);
            size_t hy = std::hash<double>{}(v.y);
            return hx ^ (hy << 1);
        }
    };
}

double countTriangleArea(vec2 v1, vec2 v2, vec2 v3) {
    double x1 = v2.x - v1.x;
    double y1 = v2.y - v1.y;
    double x2 = v3.x - v1.x;
    double y2 = v3.y - v1.y;
    return 0.5 * std::abs(x1 * y2 - y1 * x2);
}
static int orientation(vec2 p1,vec2 p2,vec2 p3) {

    auto[x1, y1] = p1;
    auto[x2, y2] = p2;
    auto[x3, y3] = p3;
    double cross = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
    double eps = 1e-12;
    if (cross > eps) return 1;
    if (cross < -eps) return -1;
    return 0;
}

bool isInsideTriangle(vec2 t1, vec2 t2, vec2 t3, vec2 p) {
    // Точка всередині/на межі, якщо вона по одну сторону від усіх трьох ребер
    int o1 = orientation(t1, t2, p);
    int o2 = orientation(t2, t3, p);
    int o3 = orientation(t3, t1, p);

    bool hasNeg = (o1 < 0) || (o2 < 0) || (o3 < 0);
    bool hasPos = (o1 > 0) || (o2 > 0) || (o3 > 0);
    // якщо є і додатні, і від’ємні — точка поза трикутником
    return !(hasNeg && hasPos);
}




std::pair<std::vector<vec2>, std::vector<vec2>> getLeftRightPoints(
    vec2 v1_line,
    vec2 v2_line,
    const std::vector<vec2>& points) {
    std::vector<vec2> l;
    std::vector<vec2> r;
    l.reserve(points.size());
    r.reserve(points.size());

    for (const auto& p3: points) {
        if (orientation(v1_line, v2_line, p3) > 0) l.push_back(p3);
        else r.push_back(p3);
    }


    return std::make_pair(l, r);
}

bool selectKeyPoint(const vec2& a, const vec2& b,
                    const std::vector<vec2>& pts, vec2& out)
{
    if (pts.empty()) return false;
    double best = -1.0; vec2 bestP{};
    for (const auto& p : pts) {
        double a2 = std::abs((b.x-a.x)*(p.y-a.y) - (b.y-a.y)*(p.x-a.x));
        if (a2 > best) { best = a2; bestP = p; }
    }
    out = bestP; return true;
}


static std::pair<vec2, vec2> findFirstLR(const std::vector<vec2>& pts) {
    auto cmpX = [](const vec2& u, const vec2& v){ return u.x < v.x; };
    const vec2& L = *std::min_element(pts.begin(), pts.end(), cmpX); // left = min_x
    const vec2& R = *std::max_element(pts.begin(), pts.end(), cmpX); // right = max_x
    return {L, R};
}

std::vector<vec2> removePoints(std::unordered_set<vec2>& set, const std::vector<vec2>& points, vec2 t1, vec2 t2, vec2 t3) {
    std::vector<vec2> result;
    result.reserve(set.size());

    for (auto& p: points) {
        if (!isInsideTriangle(t1,t2,t3, p))
        {
            result.push_back(p);
        }
        else
        {
            set.erase(p);
        }
    }

    return result;
}

static void QuickHull(const std::vector<vec2>& pts, std::unordered_set<vec2>& hull,
                      const vec2& A, const vec2& B)
{
    vec2 P;
    double best = -1.0;
    for (const auto& p : pts) {
        double a2 = std::abs((B.x-A.x)*(p.y-A.y) - (B.y-A.y)*(p.x-A.x));
        if (orientation(A,B,p) > 0 && a2 > best) { best = a2; P = p; }
    }

    if (best < 0) {
        hull.insert(A);
        hull.insert(B);
        return;
    }

    hull.insert(P);

    std::vector<vec2> S1; S1.reserve(pts.size());
    std::vector<vec2> S2; S2.reserve(pts.size());
    for (const auto& x : pts) {
        if (orientation(A,P,x) > 0) S1.push_back(x);
        else if (orientation(P,B,x) > 0) S2.push_back(x);
    }

    QuickHull(S1, hull, A, P);
    QuickHull(S2, hull, P, B);
}


int main() {
    std::vector<vec2> points = Vec2RandGenerator::generate(999999);


    std::jthread t_points([&]{
        FileWriter::write(points, "../points.txt");
    });

    auto t0 = std::chrono::steady_clock::now();

    auto [left, right] = findFirstLR(points);



    std::unordered_set<vec2> st;
    st.reserve(points.size()*2);

    QuickHull(points, st, left,  right);
    QuickHull(points, st, right, left);

    auto t1 = std::chrono::steady_clock::now();

    std::chrono::duration<double> dt = t1 - t0;
    std::cout << "hull time = " << dt.count() << " sec\n";

    std::jthread t_hull([&] {
        FileWriter::write( st, "../hull.txt");
    });

    std::cout << "finished" << std::endl;
}
