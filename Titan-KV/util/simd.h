#pragma once

#include <immintrin.h>
#include <cstdint>

namespace titan {
namespace util {

// SIMD Accelerated Key Comparison
// Utilizing AVX2 instructions to compare multiple keys in parallel within the SkipList
inline int AVX2_KeyCompare(const char* k1, const char* k2, size_t len) {
    size_t i = 0;
    // Process 32 bytes at a time
    for (; i + 32 <= len; i += 32) {
        __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(k1 + i));
        __m256i v2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(k2 + i));
        
        __m256i cmp = _mm256_cmpeq_epi8(v1, v2);
        int mask = _mm256_movemask_epi8(cmp);
        
        if (mask != 0xFFFFFFFF) {
            // Found difference
            return memcmp(k1 + i, k2 + i, 32);
        }
    }
    // Fallback for remaining bytes
    return memcmp(k1 + i, k2 + i, len - i);
}

} // namespace util
} // namespace titan
