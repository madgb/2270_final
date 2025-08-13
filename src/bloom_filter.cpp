#include "bloom_filter.h"
#include "hash.h"

#include <algorithm>

static constexpr uint64_t SEED1 = 0x1234abcd55aaee77ULL;
static constexpr uint64_t SEED2 = 0x9e3779b97f4a7c15ULL;

BloomFilter::BloomFilter(size_t m, size_t k)
    : m_bits(std::max<size_t>(1, m), 0U), m_hashCount(std::max<size_t>(1, k)) {}

void BloomFilter::insert(const std::string& item) {
    const uint64_t h1 = murmur3_64_str(item, SEED1);
    const uint64_t h2 = murmur3_64_str(item, SEED2);
    const uint64_t M  = static_cast<uint64_t>(m_bits.size());

    for (size_t i = 0; i < m_hashCount; ++i) {
        const uint64_t idx = index_by_double_hash(h1, h2, i, M);
        setBit(static_cast<size_t>(idx));
    }
}

bool BloomFilter::possibly_contains(const std::string& item) const {
    const uint64_t h1 = murmur3_64_str(item, SEED1);
    const uint64_t h2 = murmur3_64_str(item, SEED2);
    const uint64_t M  = static_cast<uint64_t>(m_bits.size());

    for (size_t i = 0; i < m_hashCount; ++i) {
        const uint64_t idx = index_by_double_hash(h1, h2, i, M);
        if (!getBit(static_cast<size_t>(idx))) return false; // definitely not
    }
    return true; // maybe
}
