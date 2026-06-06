#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace cache_visualizer {

using Clock = std::chrono::steady_clock;

struct CacheStats {
    std::size_t hits = 0;
    std::size_t misses = 0;
    std::size_t puts = 0;
    std::size_t evictions = 0;
    std::size_t expired = 0;
};

struct CacheEntryView {
    std::string key;
    std::string value;
    std::size_t frequency = 0;
    std::optional<Clock::time_point> expires_at;
};

class ICache {
public:
    virtual ~ICache() = default;

    virtual std::string name() const = 0;
    virtual std::optional<std::string> get(const std::string& key) = 0;
    virtual void put(
        const std::string& key,
        const std::string& value,
        std::optional<std::chrono::milliseconds> ttl = std::nullopt
    ) = 0;
    virtual bool erase(const std::string& key) = 0;
    virtual void clear() = 0;

    virtual std::size_t size() const = 0;
    virtual std::size_t capacity() const = 0;
    virtual CacheStats stats() const = 0;
    virtual std::vector<CacheEntryView> snapshot() const = 0;
};

} // namespace cache_visualizer
