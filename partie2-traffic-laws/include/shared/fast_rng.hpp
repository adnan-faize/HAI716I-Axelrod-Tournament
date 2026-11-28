#pragma once

#include <cstdint>
#include <utility>
#include <vector>

static const uint64_t WEYL_VALUE = 0x9E3779B97F4A7C15ULL;
static const uint64_t A_MAGIC = 0xBF58476D1CE4E5B9ULL;
static const uint64_t B_MAGIC = 0x94D049BB133111EBULL;

/**
 * @brief SplitMix64 : fast, deterministic, cross-platform 64-bit PRNG.
 */
class FastRng {
    private:
        uint64_t state;

    public:
        explicit FastRng(uint64_t seed) {
            set_seed(seed);
        }

        void set_seed(uint64_t seed) {
            state = (seed == 0 ? WEYL_VALUE : seed);
        }

        uint64_t next_u64() {
            state += WEYL_VALUE;
            uint64_t z = state;
            z = (z ^ (z >> 30)) * A_MAGIC;
            z = (z ^ (z >> 27)) * B_MAGIC;
            return z ^ (z >> 31);
        }

        double next_f64() {
            uint64_t v = next_u64() >> 11;
            return static_cast<double>(v) * (1.0 / static_cast<double>(1ULL << 53));
        }

        bool gen_bool(double p) {
            if (p <= 0.0) { return false; }
            if (p >= 1.0) { return true; }
            return next_f64() < p;
        }

        uint32_t next_bounded_u32(uint32_t max) {
            if (max <= 1) { return 0; }
            return static_cast<uint32_t>(next_u64() % max);
        }

        template <typename T>
        void shuffle(std::vector<T>& items) {
            for (size_t i = items.size(); i > 1; --i) {
                uint32_t j = next_bounded_u32(static_cast<uint32_t>(i));
                std::swap(items[i - 1], items[j]);
            }
        }
};
