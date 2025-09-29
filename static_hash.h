#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <string>
#include <vector>
#include <xxhash.h>

uint64_t hash_str(std::string_view s, uint64_t seed) {
  return XXH3_64bits_withSeed(s.data(), s.size(), seed);
}

class BitVector {
public:
  BitVector() = default;
  BitVector(const std::vector<bool>& v) {
    bit_v.assign((v.size() + 63) / 64, 0);
    for (size_t i = 0; i < v.size(); ++i) if (v[i]) {
      bit_v[i >> 6] |= 1ull << (i & 63);
    }

    rank_prefix.resize(bit_v.size() + 1);
    for (size_t i = 0; i < bit_v.size(); ++i) {
        rank_prefix[i + 1] = rank_prefix[i] + std::popcount(bit_v[i]);
      }
  }

  [[nodiscard]] inline bool get(size_t i) const noexcept {
    return (bit_v[i >> 6] >> (i & 63)) & 1;
  }

  // number of 1s is [0..i)
  [[nodiscard]] inline size_t rank(size_t i) const noexcept {
    size_t block = i >> 6;
    uint64_t mask = (1ull << (i & 63)) - 1;
    return rank_prefix[block] + std::popcount(bit_v[block] & mask);
  }

private:
  std::vector<size_t> rank_prefix;
  std::vector<uint64_t> bit_v;
};

class StaticHash {
public:
  StaticHash(const std::vector<std::pair<std::string, std::string>>& kvs) {
    values_.reserve(kvs.size());

    std::vector<std::pair<std::string_view, size_t>> keys;
    keys.reserve(kvs.size());
    for (size_t i = 0; i < kvs.size(); ++i) {
      keys.emplace_back(kvs[i].first, i);
    }

    std::vector<bool> all;
    for (size_t level = 0; !keys.empty(); ++level) {
      size_t cap = keys.size();
      level_capacity_.push_back(cap);

      size_t ones = 0;
      std::vector<size_t> used(cap, 0), h(cap, 0), h_inv(cap, 0);
      for (size_t i = 0; i < cap; ++i) {
        h[i] = hash_str(keys[i].first, level) % cap;
        h_inv[h[i]] = i;
        ++used[h[i]];

        ones += used[h[i]] == 1;
        ones -= used[h[i]] == 2;
      }

      all.reserve(all.size() + ones);
      for (size_t i = 0; i < cap; ++i) {
        if (used[i] == 1) {
          all.push_back(true);
          values_.emplace_back(kvs[keys[h_inv[i]].second].second);
        } else {
          all.push_back(false);
        }
      }

      std::vector<std::pair<std::string_view, size_t>> nxt;
      nxt.reserve(cap - ones);
      for (size_t i = 0; i < cap; ++i) if (used[h[i]] != 1) {
        nxt.push_back(keys[i]);
      }
      keys.swap(nxt);
    }

    bit_v = BitVector(all);
  }

  std::string_view get(std::string_view key) {
    size_t pos = 0;
    for (size_t level = 0; level < level_capacity_.size(); ++level) {
      auto h = hash_str(key, level) % level_capacity_[level];

      if (bit_v.get(pos + h)) {
        size_t rank = bit_v.rank(pos + h);
        return values_[rank];
      }
      pos += level_capacity_[level];
    }
    return {};
  }

private:
  std::vector<size_t> level_capacity_;
  std::vector<std::string> values_;
  BitVector bit_v;
};
