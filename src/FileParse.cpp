#include "../include/AshUtil/FileParse.h"

namespace AU {
    FileParse::FileParse(std::string filePath) {
        this->filePath = filePath;
        this->file.open(this->filePath, std::ios::in | std::ios::out | std::ios::app);
    }

    bool FileParse::canOpen() {
        return this->file.is_open();
    }

    std::vector<std::string> FileParse::getFileDataLines() {
        if (!this->lineArray.empty()) {
            this->lineArray.clear();
        }

        if (!this->canOpen()) {
            std::cerr << "Error: Cannot open " << this->filePath << "\n";
            exit(0);
        }
        std::string line;
        while (getline(this->file, line)) {
            std::cout << line << "\n";
            this->lineArray.push_back(line);
        }
        return this->lineArray;
    }

    void FileParse::Write(const std::string &data) {
        if (!this->canOpen()) {
            std::cerr << "Error: Cannot open " << this->filePath << "\n";
            exit(0);
        }
        this->file << data;
    }
}