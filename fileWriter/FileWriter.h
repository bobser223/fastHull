#ifndef GEOM_FILEWRITER_H
#define GEOM_FILEWRITER_H

#include <fstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "../structs/vec2.h"

class FileWriter {
public:
    template <typename Container>
    static void write(const Container& container, const std::string& filePath) {
        using ValueType = typename Container::value_type;
        static_assert(std::is_same_v<ValueType, vec2>, "FileWriter::write expects a container of vec2");

        std::ofstream out(filePath);
        if (!out.is_open()) {
            throw std::runtime_error("Unable to open file: " + filePath);
        }

        for (const auto& value : container) {
            writeValue(out, value);
        }
    }

    static void write(std::stack<vec2> data, const std::string& filePath);
    static void write(const vec2& value, const std::string& filePath);
    static void write(std::vector<vec2> vec, const std::string& filePath);

private:
    static void writeValue(std::ofstream& out, const vec2& value);
};

#endif //GEOM_FILEWRITER_H
