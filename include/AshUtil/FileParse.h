#pragma once
#include <string>
#include <vector>
namespace AU {
    class FileParse {
        public:
        FileParse(std::string filePath);
        private:
        std::string filePath;
        std::vector<std::string> lineArray;

    };
}