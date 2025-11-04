#include "FileWriter.h"

void FileWriter::write(std::stack<vec2> data, const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open file: " + filePath);
    }

    while (!data.empty()) {
        writeValue(out, data.top());
        data.pop();
    }
}

void FileWriter::write(const vec2& value, const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open file: " + filePath);
    }

    writeValue(out, value);
}

void FileWriter::write(std::vector<vec2> vec, const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open file: " + filePath);
    }

    for (const auto& value : vec) {
        writeValue(out, value);
    }
}

void FileWriter::writeValue(std::ofstream& out, const vec2& value) {
    out << value.x << ' ' << value.y << '\n';
}
