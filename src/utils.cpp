#include <fstream>
#include <iostream>
#include <filesystem>
#include "../include/utils.h"

void writeFile(const std::string &path, const std::string &value) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed writing: " << path << std::endl;
        return;
    }
    file << value;
    file.close();
}

bool fileExists(const std::string &path) {
    return std::filesystem::exists(path);
}