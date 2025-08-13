#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

#include <vector>
#include <string>
#include <cstddef>
#include <cstdint>

class BloomFilter {
public:
    BloomFilter(size_t m, size_t k);

    // Insert a new item into the filter
    void insert(const std::string& item);

    // Check if an item is possibly in the set
    bool possibly_contains(const std::string& item) const;

    // Parameters
    size_t size() const { return m_bits.size(); }
    size_t hashCount() const { return m_hashCount; }

private:
    std::vector<uint8_t> m_bits;
    size_t m_hashCount;

    // bit helpers
    inline void setBit(size_t idx)       { m_bits[idx] = 1U; }
    inline bool getBit(size_t idx) const { return m_bits[idx] != 0U; }
};

#endif
