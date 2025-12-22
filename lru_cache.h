#include <vector>
#include <unordered_map>
#include <cstdint>
#include <cstddef>

class LRUCache {
    private:
        struct CacheLine {
            bool valid;
            size_t tag;
            size_t recentUse; // Tracks most-recent usage
        };

        std::vector<std::vector<CacheLine>> sets;

        size_t hitCounter;
        size_t missCounter;
        size_t evictionCounter;

        size_t ways;
        size_t setBits;
        size_t offsetBits;
    
    public:
        LRUCache(size_t ways, size_t setBits, size_t offsetBits);

        void accessData(uint64_t addr, size_t programCounter);

        size_t getHitCounter() const;
        size_t getMissCounter() const;
        size_t getEvictionCounter() const;
};