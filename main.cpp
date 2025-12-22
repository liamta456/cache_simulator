#include <iostream>
#include <string>
#include <cstddef>
#include <fstream>
#include "src/caches/lru_cache.h"
#include "src/caches/fifo_cache.h"

void runLRU(size_t ways, size_t setBits, size_t offsetBits, std::string traceFile);
void runFIFO(size_t ways, size_t setBits, size_t offsetBits, std::string traceFile);

int main(int argc, char* argv[]) {
    // Cache simulator parameters
    size_t ways = 4;
    size_t setBits = 0;
    size_t offsetBits = 4;
    std::string replacementPolicy = "lru"; // TODO: consider changing to enum
    std::string traceFile = "";

    // Parse CLI
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--ways" && i + 1 < argc) ways = std::stoi(argv[++i]);
        else if (arg == "--set-bits" && i + 1 < argc) setBits = std::stoi(argv[++i]);
        else if (arg == "--offset-bits" && i + 1 < argc) offsetBits = std::stoi(argv[++i]);
        else if (arg == "--replacement-policy" && i + 1 < argc) replacementPolicy = argv[++i];
        else if (arg == "--trace-file" && i + 1 < argc) traceFile = argv[++i];
        else if (arg == "--help") {
            std::cout << "Usage: " << argv[0] << " [--ways <ways>] [--set-bits <set-bits>] [--offset-bits <offset-bits>] [--replacement-policy <lru|fifo>] --trace-file <path/to/file.txt>\n";
            return 0;
        }
    }

    // Print cache info
    std::cout << "Cache type: ";
    if (setBits == 0) std::cout << "fully associative cache\n";
    else if (ways == 1) std::cout << "direct-mapped cache\n";
    else std::cout << "set associative cache\n";
    std::cout << "Ways: " << ways << "\n";
    std::cout << "Set bits: " << setBits << "\n";
    std::cout << "Offset bits: " << offsetBits << "\n";
    std::cout << "Replacement policy: " << replacementPolicy << "\n";
    std::cout << "Trace file: " << traceFile << "\n";

    std::cout << "\n";

    if (ways < 1 || setBits < 0 || offsetBits < 1 || offsetBits >= 64) {
        std::cout << "Cache simulator failed: invalid ways / set bits / offset bits arguments\n";
        return 0;
    }

    // Decide whether to run LRU or FIFO cache based on replacement policy selection
    if (replacementPolicy == "lru") runLRU(ways, setBits, offsetBits, traceFile);
    else if (replacementPolicy == "fifo") runFIFO(ways, setBits, offsetBits, traceFile);
    else std::cout << "Cache simulator failed: invalid replacement policy argument\n";

    return 0;
}

void runLRU(size_t ways, size_t setBits, size_t offsetBits, std::string traceFile) {
    LRUCache cache(ways, setBits, offsetBits);

    std::ifstream inputFile(traceFile);
    if (!inputFile) {
        std::cout << "Cache simulator failed: invalid trace file input\n";
        return;
    }
    
    // Declare program counter to to help keep track of recent use
    size_t programCounter = 0;
    // Parse trace file and simulate data access line by line
    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.find("0x") != 0) {
            std::cout << "Cache simulator failed: non-hexadecimal trace file lines\n";
            return;
        }
        cache.accessData(std::stoull(line, nullptr, 16), programCounter);
        programCounter++;
    }

    // Print results
    std::cout << "Cache simulator successful\n";
    std::cout << "Hits: " << cache.getHitCounter() << "\n";
    std::cout << "Misses: " << cache.getMissCounter() << "\n";
    std::cout << "Evictions: " << cache.getEvictionCounter() << "\n";
}

void runFIFO(size_t ways, size_t setBits, size_t offsetBits, std::string traceFile) {
    FIFOCache cache(ways, setBits, offsetBits);

    std::ifstream inputFile(traceFile);
    if (!inputFile) {
        std::cout << "Cache simulator failed: invalid trace file input\n";
        return;
    }

    // Parse trace file and simulate data access line by line
    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.find("0x") != 0) {
            std::cout << "Cache simulator failed: non-hexadecimal trace file lines\n";
            return;
        }
        cache.accessData(std::stoull(line, nullptr, 16));
    }

    // Print results
    std::cout << "Cache simulator successful\n";
    std::cout << "Hits: " << cache.getHitCounter() << "\n";
    std::cout << "Misses: " << cache.getMissCounter() << "\n";
    std::cout << "Evictions: " << cache.getEvictionCounter() << "\n";
}
