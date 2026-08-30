#include "../include/AshUtil/ArgParse.h"

namespace AU {

    std::map<char, AU::AshType> ArgParse::getResults() {
        return this->returnMap;
    }

    void ArgParse::Parse() {
        // loop over argument array
        // first check if anything in the boolflags is present
        // push it to a map <flag, T/F>
        // then check file flags, if they are present check the next index for the path and then push it to
        // a map<flag, path>
        std::vector<std::string> args(this->argumentArray + 1, this->argumentArray + this->argumentCount);
        for (char c : this->boolFlags) {
            std::string needle = std::string("-") + c;
            bool found = std::find(args.begin(), args.end(), needle) != args.end();
            this->returnMap[c] = found;
        }

        for (char c : this->fileFlags) {
            std::string needle = std::string("-") + c;
            auto itor = std::find(args.begin(), args.end(), needle);
            if (itor != args.end() && std::next(itor) != args.end()) {
                returnMap[c] = *std::next(itor);
            } else {
                returnMap[c] = std::string{};
            }
        }
    }

    void ArgParse::ParseFlagString() {
        // loop over flagString
        // if it is a simple flag (eg: not wanting a path etc):
        //  - we add the letter to a string vector
        // if it does want a file path then we add it a diffrent vector
        size_t stringLength = this->flagString.length();
        for (size_t i = 0; i < stringLength; i++) {
            if (this->flagString[i+1] != ':') {
                this->boolFlags.push_back(this->flagString[i]);
                continue;
            } else {
                this->fileFlags.push_back(this->flagString[i]);
                i += 3;
            }
        }
    }

    void ArgParse::test() {
        std::cout << "Test String: " << this->flagString << "\n";
        for (int i = 0; i < this->argumentCount; i++) {
            std::cout << this->argumentArray[i] << "\n";
        }
        for (size_t y = 0; y < this->fileFlags.size(); y++) {
            std::cout << "File Flags: " << this->fileFlags[y] << "\n";
        }
        for (size_t z = 0; z < this->boolFlags.size(); z++) {
            std::cout << "Bool Flags: " << this->boolFlags[z] << "\n";
        }
    }

    ArgParse::ArgParse(int argumentCount, char *argumentArray[], std::string flagString) {
        this->argumentCount = argumentCount;
        this->argumentArray = argumentArray;
        this->flagString = flagString;
        this->ParseFlagString();
    }


}