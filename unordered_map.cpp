#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename K, typename V>
class UnorderedMap
{
public:
  using Entry = std::pair<K, V>;

  std::size_t size;

  explicit UnorderedMap(std::size_t initial_capacity = 16)
      : size(0),
        capacity(initial_capacity == 0 ? 1 : initial_capacity),
        buckets(capacity)
  {
  }

  void add(const K &key, const V &val)
  {
    auto &bucket = buckets[bucket_index(key)];
    for (auto &entry : bucket) {
      if (entry.first == key) {
        entry.second = val;
        return;
      }
    }

    if (load_factor_after_insert() > max_load_factor) {
      resize(capacity * 2);
    }

    auto &updated_bucket = buckets[bucket_index(key)];
    updated_bucket.emplace_back(key, val);
    ++size;
  }

  bool contains(const K &key) const
  {
    const auto &bucket = buckets[bucket_index(key)];
    for (const auto &entry : bucket) {
      if (entry.first == key) {
        return true;
      }
    }

    return false;
  }

  V &get(const K &key)
  {
    auto &bucket = buckets[bucket_index(key)];
    for (auto &entry : bucket) {
      if (entry.first == key) {
        return entry.second;
      }
    }

    throw std::out_of_range("key not found");
  }

  const V &get(const K &key) const
  {
    const auto &bucket = buckets[bucket_index(key)];
    for (const auto &entry : bucket) {
      if (entry.first == key) {
        return entry.second;
      }
    }

    throw std::out_of_range("key not found");
  }

  bool remove(const K &key)
  {
    auto &bucket = buckets[bucket_index(key)];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
      if (it->first == key) {
        bucket.erase(it);
        --size;
        return true;
      }
    }

    return false;
  }

  void clear()
  {
    for (auto &bucket : buckets) {
      bucket.clear();
    }
    size = 0;
  }

  std::size_t bucket_count() const
  {
    return capacity;
  }

  double load_factor() const
  {
    return static_cast<double>(size) / static_cast<double>(capacity);
  }

private:
  static constexpr double max_load_factor = 0.75;

  std::size_t capacity;
  std::vector<std::vector<Entry>> buckets;
  std::hash<K> hasher;

  std::size_t bucket_index(const K &key) const
  {
    return hasher(key) % capacity;
  }

  double load_factor_after_insert() const
  {
    return static_cast<double>(size + 1) / static_cast<double>(capacity);
  }

  void resize(std::size_t new_capacity)
  {
    std::vector<std::vector<Entry>> old_buckets = std::move(buckets);

    capacity = new_capacity;
    buckets.clear();
    buckets.resize(capacity);
    size = 0;

    for (const auto &bucket : old_buckets) {
      for (const auto &entry : bucket) {
        add(entry.first, entry.second);
      }
    }
  }
};
