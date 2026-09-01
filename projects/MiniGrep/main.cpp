#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <vector>
#include <AshUtil/Ashutil.h>

struct SearchResults {
    std::string line;
    size_t lineNumber;
};

std::vector<SearchResults> findWord(const std::string& word, const std::string& filePath) {
    // open file
    // get each line
    // search each line for the word
    // if word is in line add the whole line into a vector
    // if word is not in line move on to the next one
    std::string lineString;
    std::fstream file(filePath);
    std::vector<SearchResults> lineVector;
    size_t lineCount = 0;
    if (!file.is_open()) {
        AU::LogMessage("ERROR: FAILED TO OPEN FILE", AU::MessageType::Error);
        exit(-1);
    }
    while (getline (file, lineString)) {
        lineCount+=1;
        if (lineString.find(word) != std::string::npos) {
            SearchResults SR;
            SR.line = lineString;
            SR.lineNumber = lineCount;
            lineVector.push_back(SR);
        }
    }
    return lineVector;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        std::cout << "Usage: \n";
        std::cout << "-w : specifies the word\n";
        std::cout << "-f : specifies the file\n";
        std::cout << "example:\n";
        std::cout << argv[0] << "-w <word> -f <file>\n";
        exit(-1);
    }

    AU::ArgParse AP(argc, argv, "w:{}f:{}");
    AP.Parse();
    std::map<char, AU::AshType> results = AP.GetResults();
    std::string word = std::get<std::string>(results.at('w'));
    std::string filePath = std::get<std::string>(results.at('f'));
    std::cout << word << " " << filePath << "\n";
    if (word.empty() || filePath.empty()) {
        AU::LogMessage("ERROR: BOTH OR EITHER -w or -f are empty", AU::MessageType::Error);
        exit(-1);
    }

    std::vector<SearchResults> foundLines = findWord(word, filePath);
    if (foundLines.empty()) {
        AU::LogMessage("DID NOT FIND TARGET WORD IN FILE", AU::MessageType::Normal);
    } else {
        for (SearchResults line : foundLines) {
            std::cout << "[" << line.lineNumber << "] " << line.line << "\n";
        }
        if (foundLines.size() == 1) {
            std::cout << "Found " << word << " " << "Once!\n";
        } else {
            std::cout << "Found " << word << " " << foundLines.size() << " Times!\n";
        }
    }

    return 0;
}