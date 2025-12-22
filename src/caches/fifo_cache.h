#pragma once
#include <vector>
#include <deque>
#include "cache.h"

class FIFOCache : public Cache {
    private:
        struct CacheLine {
            size_t tag;
        };

        std::vector<std::deque<CacheLine>> sets;
    
    public:
        FIFOCache(size_t ways, size_t setBits, size_t offsetBits);

        void accessData(uint64_t addr);
};