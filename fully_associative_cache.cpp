#include "fully_associative_cache.h"

FullyAssociativeCache::FullyAssociativeCache(size_t ways, size_t offsetBits) {
    this->ways = ways;
    this->offsetBits = offsetBits;

    cacheSet.resize(ways);
    for (CacheLine& line : cacheSet) {
        line.valid = false;
    }
}

void FullyAssociativeCache::accessData(uint64_t addr) {
    uint64_t tag = addr >> (offsetBits);

    // Check for hit
    for (CacheLine& line : cacheSet) {
        if (line.valid && tag == line.tag) {
            hitCounter++;
            return;
        }
    }

    // If there is no hit, record a miss
    missCounter++;

    // Check for invalid (empty) cache line
    for (CacheLine& line : cacheSet) {
        if (!line.valid) {
            line.valid = true;
            line.tag = tag;
            return;
        }
    }

    // If all lines are taken, evict first-in
    cacheSet[firstInIndex].tag = tag;
    firstInIndex = (firstInIndex + 1) % ways;
    evictionCounter++;
}

// Getter methods
size_t FullyAssociativeCache::getHitCounter() const { return hitCounter; }
size_t FullyAssociativeCache::getMissCounter() const { return missCounter; }
size_t FullyAssociativeCache::getEvictionCounter() const { return evictionCounter; }
