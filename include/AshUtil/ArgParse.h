#pragma once
#include <string>
#include <vector>
#include <map>
#include <variant>

// User passes a string containing all the flags they want to check for:
// "abcd:{}" -> a, b, c are bool flags; d takes a following value (a file path etc.)
namespace AU {

    using AshType = std::variant<bool, std::string>;

    class ArgParse {
        public:
            ArgParse(int argumentCount, char *argumentArray[], std::string flagString);
            void ParseFlagString();
            void Parse();
            std::map<char, AshType> GetResults() const;
            void Test() const;

        private:
            int argumentCount;
            char **argumentArray;
            std::string flagString;
            std::map<char, AshType> returnMap;
            std::vector<char> boolFlags;
            std::vector<char> fileFlags;
    };
}