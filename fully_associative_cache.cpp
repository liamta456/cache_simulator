#include <vector>

class FullyAssociativeCache {
    public:
        typedef unsigned long long int mem_addr_t;

        struct CacheLine {
            mem_addr_t tag;
            bool valid;
        };

        unsigned int hitCounter = 0;
        unsigned int missCounter = 0;
        unsigned int evictionCounter = 0;

        unsigned char ways;
        unsigned char offsetBits;

        // TODO: possibly change cacheSet to queue
        //       to avoid tracking firstInIndex
        std::vector<CacheLine> cacheSet;
        unsigned char firstInIndex = 0;

        FullyAssociativeCache(unsigned char ways, unsigned char offsetBits) {
            this->ways = ways;
            this->offsetBits = offsetBits;

            cacheSet.resize(ways);
            for (CacheLine& line : cacheSet) {
                line.valid = false;
            }
        }

        void accessData(mem_addr_t addr) {
            mem_addr_t tag = addr >> (offsetBits);

            for (CacheLine& line : cacheSet) {
                if (line.valid && tag == line.tag) {
                    hitCounter++;
                    return;
                }
            }

            missCounter++;

            for (CacheLine& line : cacheSet) {
                if (!line.valid) {
                    line.valid = true;
                    line.tag = tag;
                    return;
                }
            }

            cacheSet[firstInIndex].tag = tag;
            firstInIndex = (firstInIndex + 1) % ways;
            evictionCounter++;
        }
};