#include <vector>
#include <cstdint>
#include <cstddef>

class FullyAssociativeCache {
    private:
        struct CacheLine {
            uint64_t tag;
            bool valid;
        };

        size_t hitCounter = 0;
        size_t missCounter = 0;
        size_t evictionCounter = 0;

        size_t ways;
        size_t offsetBits;
    
    public:
        // TODO: possibly change cacheSet to queue
        //       to avoid tracking firstInIndex
        std::vector<CacheLine> cacheSet;
        unsigned char firstInIndex = 0;

        FullyAssociativeCache(size_t ways, size_t offsetBits);

        void accessData(uint64_t addr);

        size_t getHitCounter() const;
        size_t getMissCounter() const;
        size_t getEvictionCounter() const;
};