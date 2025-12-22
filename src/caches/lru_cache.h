#pragma once
#include <vector>
#include "cache.h"

class LRUCache : public Cache {
    private:
        struct CacheLine {
            bool valid;
            size_t tag;
            size_t recentUse; // Tracks most-recent usage
        };

        std::vector<std::vector<CacheLine>> sets;
    
    public:
        LRUCache(size_t ways, size_t setBits, size_t offsetBits);

        void accessData(uint64_t addr, size_t programCounter);
};