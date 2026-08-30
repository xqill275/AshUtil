#pragma once
#include <iostream>
#include <variant>
#include <vector>
#include <map>
#include <algorithm>
#include <iterator>

// users passes a string containing all the flags they want to check for:
// user -> "abcd:{}"
// if a flag wants to return a file path the string should have the flag name and :{}
// the class then should return a true/flase for the flags and the file path
namespace AU {

    using AshType = std::variant<bool, std::string>;
    class ArgParse {
        public:
            ArgParse(int argumentCount, char *argumentArray[], std::string flagString);
            void ParseFlagString();
            void Parse();
            std::map<char, AU::AshType> getResults();
            void test();
        private:
        int argumentCount;
        char **argumentArray;
        std::string flagString;
        std::map<char, AU::AshType> returnMap;
        std::vector<char> boolFlags;
        std::vector<char> fileFlags;


    };
}