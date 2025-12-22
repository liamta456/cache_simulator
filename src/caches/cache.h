#pragma once
#include <vector>
#include <cstddef>
#include <cstdint>

class Cache {
    protected:
        size_t hitCounter;
        size_t missCounter;
        size_t evictionCounter;

        size_t ways;
        size_t setBits;
        size_t offsetBits;

        Cache(size_t ways, size_t setBits, size_t offsetBits);
    
    public:
        virtual ~Cache() = default;

        size_t getHitCounter() const;
        size_t getMissCounter() const;
        size_t getEvictionCounter() const;
};