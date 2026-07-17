#include "FileManager.h"
#include <fstream>
#include <sstream>

std::vector<std::string> FileManager::readLines(const std::string& filename) {
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (!file.is_open()) return lines;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    file.close();
    return lines;
}

void FileManager::writeLines(const std::string& filename, const std::vector<std::string>& lines) {
    std::ofstream file(filename, std::ios::trunc);
    for (const auto& line : lines) {
        file << line << "\n";
    }
    file.close();
}

void FileManager::appendLine(const std::string& filename, const std::string& line) {
    std::ofstream file(filename, std::ios::app);
    file << line << "\n";
    file.close();
}

std::vector<std::string> FileManager::split(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

void FileManager::ensureFileExists(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.good()) {
        std::ofstream newFile(filename);
        newFile.close();
    }
}
