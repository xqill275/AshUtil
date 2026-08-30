#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
namespace AU {
    class FileParse {
        public:
        FileParse(std::string filePath);
        void Write(const std::string &data);
        std::vector<std::string> getFileDataLines();
        bool canOpen();
        private:
        std::fstream file;
        std::string filePath;
        std::vector<std::string> lineArray;

    };
}