#include "lru_cache.h"

LRUCache::LRUCache(size_t ways, size_t setBits, size_t offsetBits) {
    hitCounter = 0;
    missCounter = 0;
    evictionCounter = 0;

    this->ways = ways;
    this->setBits = setBits;
    this->offsetBits = offsetBits;

    sets.resize(1 << setBits);

    for (std::vector<CacheLine>& set : sets) {
        set.resize(ways);
        for (CacheLine& line : set) {
            line.valid = false;
            line.recentUse = 0;
        }
    }
}

void LRUCache::accessData(uint64_t addr, size_t programCounter) {
    // Retrieve tag and set number from address
    size_t tag = addr >> (setBits + offsetBits);
    size_t setHash = ((1 << setBits) - 1) & (addr >> offsetBits);

    // Find correct working set
    std::vector<CacheLine>& currSet = sets[setHash];

    // Increment hitCounter if there is a valid tag match in the current set
    for (CacheLine& line : currSet) {
        if (line.valid && line.tag == tag) {
            hitCounter++;
            return;
        }
    }

    // Otherwise, record a miss
    missCounter++;

    // Check for invalid line / least-recently-used line to store new tag
    int lruIndex = 0;
    for (int i = 0; i < currSet.size(); i++) {
        if (!currSet[i].valid) {
            currSet[i].valid = true;
            currSet[i].tag = tag;
            currSet[i].recentUse = programCounter;
            return;
        } else if (currSet[i].recentUse < currSet[lruIndex].recentUse) {
            lruIndex = i;
        }
    }
    
    // Replace least-recently-used line and record an eviction
    currSet[lruIndex].tag = tag;
    currSet[lruIndex].recentUse = programCounter;
    evictionCounter++;
}

// Getter methods
size_t LRUCache::getHitCounter() const { return hitCounter; }
size_t LRUCache::getMissCounter() const { return missCounter; }
size_t LRUCache::getEvictionCounter() const { return evictionCounter; }
