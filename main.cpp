#include <iostream>
#include <string>
#include <cstddef>
#include <fstream>
#include "fully_associative_cache.h"

void runFullyAssociative(std::string cacheType, size_t ways, size_t offsetBits, std::string traceFile);

int main(int argc, char* argv[]) {
    // Cache simulator parameters
    std::string cacheType = "fully";
    size_t ways = 4;
    size_t offsetBits = 4;
    std::string traceFile = "";

    // TODO: add better invalid argument handling for CLI parsing
    // Parses CLI
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--cache-type" && i + 1 < argc) cacheType = argv[++i];
        else if (arg == "--ways" && i + 1 < argc) ways = std::stoi(argv[++i]);
        else if (arg == "--offset-bits" && i + 1 < argc) offsetBits = std::stoi(argv[++i]);
        else if (arg == "--trace-file" && i + 1 < argc) traceFile = argv[++i];
        else if (arg == "--help") {
            std::cout << "Usage: " << argv[0] << " [--cache-type fully|set|direct] [--ways N] [--offset-bits N] [--trace-file file]\n";
            return 0;
        }
    }

    std::cout << "Cache type: " << cacheType << "\n";
    std::cout << "ways: " << ways << "\n";
    std::cout << "Offset bits: " << offsetBits << "\n";
    std::cout << "Trace file: " << traceFile << "\n";

    if ( ways <= 0 || offsetBits <= 0 || offsetBits >= 64) {
        std::cout << "Cache simulator failed: invalid ways/offset bits arguments";
        return 0;
    }

    if (cacheType == "fully") runFullyAssociative(cacheType, ways, offsetBits, traceFile);

    return 0;
}

void runFullyAssociative(std::string cacheType, size_t ways, size_t offsetBits, std::string traceFile) {
    FullyAssociativeCache cache(ways, offsetBits);

    std::ifstream inputFile(traceFile);
    if (!inputFile) {
        std::cout << "Cache simulator failed: invalid trace file input\n";
        return;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.find("0x") != 0) {
            std::cout << "Cache simulator failed: non-hexadecimal trace file lines\n";
            return;
        }
        cache.accessData(std::stoull(line, nullptr, 16));
    }

    std::cout << "Cache simulator successful\n";
    std::cout << "Hits: " << cache.getHitCounter() << "\n";
    std::cout << "Misses: " << cache.getMissCounter() << "\n";
    std::cout << "Evictions: " << cache.getEvictionCounter() << "\n";
}