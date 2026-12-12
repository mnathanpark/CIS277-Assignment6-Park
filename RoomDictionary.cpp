#include "RoomDictionary.h"

// Constructs an empty table with a fixed number of buckets.
// Precondition (from the header): bucketCount is positive.
RoomDictionary::RoomDictionary(std::size_t bucketCount)
    : buckets_(bucketCount), entryCount_(0)
{
}

// Private helper: the home bucket for a key is key % bucketCount().
std::size_t RoomDictionary::indexFor(unsigned key) const
{
    return static_cast<std::size_t>(key) % bucketCount();
}

/* 
    Inserts a new key (returns true, size + 1) or replaces the value of an
    existing key (returns false, size unchanged). Only the home bucket is searched.
*/
bool RoomDictionary::put(unsigned key, const std::string& value)
{
    std::vector<Entry>& chain = buckets_[indexFor(key)];

    // not const bc entry may need to change
    for (Entry& entry : chain)
    {
        if (entry.first == key)
        {
            entry.second = value; // repeated key: update, not a new entry
            return false;
        }
    }

    // Key not in chain: either an empty bucket or a collision with other keys.
    chain.emplace_back(key, value);
    ++entryCount_;
    return true;
}

// Returns a copy of the value, or std::nullopt if the key is absent.
// An empty string is a valid value and is returned as "present".
std::optional<std::string> RoomDictionary::find(unsigned key) const
{
    const std::vector<Entry>& chain = buckets_[indexFor(key)];

    // const bc entry must not change
    for (const Entry& entry : chain)
    {
        if (entry.first == key)
        {
            return entry.second;
        }
    }
    return std::nullopt;
}

// Removes only the matching entry from its chain; neighbors in the same
// bucket are untouched. Returns false (no changes) if the key is absent.
bool RoomDictionary::erase(unsigned key)
{
    std::vector<Entry>& chain = buckets_[indexFor(key)];

    for (std::size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].first == key)
        {
            chain.erase(chain.begin() + i);
            --entryCount_;
            return true;
        }
    }
    return false;
}

// O(1): returns the maintained counter, not the number of occupied buckets.
std::size_t RoomDictionary::size() const
{
    return entryCount_;
}

// O(1): the number of buckets is fixed for the object's lifetime.
std::size_t RoomDictionary::bucketCount() const
{
    return buckets_.size();
}