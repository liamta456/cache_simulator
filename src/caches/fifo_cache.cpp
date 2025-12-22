#include "fifo_cache.h"

FIFOCache::FIFOCache(size_t ways, size_t setBits, size_t offsetBits) : Cache(ways, setBits, offsetBits) {
    sets.resize(1 << setBits);
}

void FIFOCache::accessData(uint64_t addr) {
    // Retrieve tag and set number from address
    size_t tag = addr >> (setBits + offsetBits);
    size_t setHash = ((1 << setBits) - 1) & (addr >> offsetBits);

    // Find correct working set
    std::deque<CacheLine>& currSet = sets[setHash];

    // Increment hitCounter if there is a valid tag match in the current set
    for (CacheLine& line : currSet) {
        if (line.tag == tag) {
            hitCounter++;
            return;
        }
    }

    // Otherwise, record a miss
    missCounter++;

    // Initialize new line to be stored
    CacheLine newLine = {.tag = tag };

    // Check for unused line space to store new tag
    if (currSet.size() < ways) {
        currSet.push_back(newLine);
        return;
    }

    // dequeue first-in line from front of queue, enqueue new line, and record an eviction
    currSet.pop_front();
    currSet.push_back(newLine);
    evictionCounter++;
}