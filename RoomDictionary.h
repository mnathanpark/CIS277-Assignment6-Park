#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class RoomDictionary
{
public:
    // Precondition: bucketCount is positive. Capacity stays fixed.
    explicit RoomDictionary(std::size_t bucketCount = 7);
    bool put(unsigned key, const std::string& value);
    std::optional<std::string> find(unsigned key) const;
    bool erase(unsigned key);
    std::size_t size() const;
    std::size_t bucketCount() const;

private:
    using Entry = std::pair<unsigned, std::string>;
    std::size_t indexFor(unsigned key) const;
    std::vector<std::vector<Entry>> buckets_;
    std::size_t entryCount_ = 0;
};
