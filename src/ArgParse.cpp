#include "AshUtil/ArgParse.h"
#include <algorithm>
#include <iterator>
#include <iostream>

namespace AU {

    ArgParse::ArgParse(int argumentCount, char *argumentArray[], std::string flagString) {
        this->argumentCount = argumentCount;
        this->argumentArray = argumentArray;
        this->flagString = flagString;
        this->ParseFlagString();
    }

    void ArgParse::ParseFlagString() {
        size_t stringLength = this->flagString.length();
        for (size_t i = 0; i < stringLength; i++) {
            if (this->flagString[i + 1] != ':') {
                this->boolFlags.push_back(this->flagString[i]);
                continue;
            } else {
                this->fileFlags.push_back(this->flagString[i]);
                i += 3; // skip ':', '{', '}'
            }
        }
    }

    void ArgParse::Parse() {
        std::vector<std::string> args(this->argumentArray + 1, this->argumentArray + this->argumentCount);

        for (char c : this->boolFlags) {
            std::string needle = std::string("-") + c;
            bool found = std::find(args.begin(), args.end(), needle) != args.end();
            this->returnMap[c] = found;
        }

        for (char c : this->fileFlags) {
            std::string needle = std::string("-") + c;
            auto it = std::find(args.begin(), args.end(), needle);
            if (it != args.end() && std::next(it) != args.end()) {
                this->returnMap[c] = *std::next(it);
            } else {
                this->returnMap[c] = std::string{};
            }
        }
    }

    std::map<char, AshType> ArgParse::GetResults() const {
        return this->returnMap;
    }

    void ArgParse::Test() const {
        std::cout << "Test String: " << this->flagString << "\n";
        for (int i = 0; i < this->argumentCount; i++) {
            std::cout << this->argumentArray[i] << "\n";
        }
        for (char c : this->fileFlags) std::cout << "File Flags: " << c << "\n";
        for (char c : this->boolFlags) std::cout << "Bool Flags: " << c << "\n";
    }
}