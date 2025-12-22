#include "cache.h"

Cache::Cache(size_t ways, size_t setBits, size_t offsetBits) {
    hitCounter = 0;
    missCounter = 0;
    evictionCounter = 0;

    this->ways = ways;
    this->setBits = setBits;
    this->offsetBits = offsetBits;
}

// Getter methods
size_t Cache::getHitCounter() const { return hitCounter; }
size_t Cache::getMissCounter() const { return missCounter; }
size_t Cache::getEvictionCounter() const { return evictionCounter; }