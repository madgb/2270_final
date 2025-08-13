#ifndef HASH_H
#define HASH_H

#include <cstdint>
#include <string>

uint64_t murmur3_64(const void* key, size_t len, uint64_t seed);

inline uint64_t murmur3_64_str(const std::string& s, uint64_t seed) {
    return murmur3_64(s.data(), s.size(), seed);
}

inline uint64_t index_by_double_hash(uint64_t h1, uint64_t h2, uint64_t i, uint64_t m) {
    uint64_t step = ( (h2 * 2ULL) | 1ULL ); // make it odd
    return (h1 + i * step) % m;
}

#endif
