# CIS277-Assignment6-Park

## Student
Nathan Park

## Design
Choosing a bucket. The home bucket is key % bucketCount(). The key is unsigned and bucketCount() is std::size_t, so the result is always in 0 to bucketCount() - 1. I will put this in one private helper, bucketIndex(key), so put, find, and erase all use the same calculation. Key 0 maps to bucket 0 and is a valid key.

Collision vs. repeated key. A collision is two different keys with the same bucket index (10 and 17 both give bucket 3). A repeated key is the same key arriving again. I tell them apart only by comparing the stored key (pair.first == key) while scanning the chain. Sharing a bucket never means a key is a duplicate.

Finding a key within a bucket. Compute the home bucket, then scan only that bucket's vector from front to back, comparing keys. Other buckets are never searched. If a match is found, it is the entry. If the scan ends, the key is absent.

Updating a value. put scans the home bucket first. If the key is found, it overwrites that pair's value, returns false, and leaves the size alone. If not, it appends {key, value} to the end of that bucket's vector, increments the size, and returns true. This keeps each key unique.

Erasing without removing neighbors. erase scans the home bucket for the exact key. If found, it removes only that one element with vector::erase on that position, decrements the size, and returns true immediately (I won't keep using the invalidated iterator). Other entries in the same chain stay in the vector, and I never clear the whole bucket. If the key is absent, it returns false and changes nothing.

When the entry count changes.

| Operation | Size change |
|---|---|
| `put` with new key | +1 |
| `put` with existing key (update) | none |
| `erase` of present key | −1 |
| `erase` of absent key | none |
| `find`, `size`, `bucketCount` | none |

size() returns the stored counter, not a count of occupied buckets, so it is O(1).

Other notes. find returns std::optional<std::string> so an empty string ("", a valid value) is different from std::nullopt (absent). find is const and does not modify the table. The bucket count is fixed at construction, and each object owns its own vector of buckets.

Predictions (7 buckets)

Hash calculations: 10 % 7 = 3, 17 % 7 = 3, 11 % 7 = 4, 24 % 7 = 3. Within a bucket, entries are in insertion order.

After inserting (10, Library), (17, Tutoring), (11, Cafeteria), (24, Computer Lab) (size = 4):

Bucket 0: (empty)
Bucket 1: (empty)
Bucket 2: (empty)
Bucket 3: [10 Library] -> [17 Tutoring] -> [24 Computer Lab]
Bucket 4: [11 Cafeteria]
Bucket 5: (empty)
Bucket 6: (empty)

After updating 17 to Math Center (put returns false, size = 4):

Bucket 3: [10 Library] -> [17 Math Center] -> [24 Computer Lab]
Bucket 4: [11 Cafeteria]
(all other buckets empty)

After erasing 17 (erase returns true, size = 3):

Bucket 3: [10 Library] -> [24 Computer Lab]
Bucket 4: [11 Cafeteria]
(all other buckets empty)

Looking up 31 (31 % 7 = 3) would scan bucket 3, find no matching key, and return nullopt, even though the bucket is occupied.


## How to Compile
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory

## How to Run
./room_directory

## Tests and Results

## Analysis Questions
Which of the four classroom keys collide with 7 buckets? Show their hash calculations. Explain why that differs from inserting key 17 twice.  


Explain how deleting 17 preserves 10 and 24 in your chaining implementation. Point to the relevant code.  


For a separate table with 7 slots and linear probing, insert keys 10, 17, 11, and 24 in that order. Draw slots 0–6. Delete 17 using a tombstone. Trace the slot numbers checked while looking up 24 and explain why lookup continues through the tombstone. This question is a written trace, not a second implementation.  


Compute the load factor after the four original insertions using alpha = entries / buckets. State the expected cost of put/find/erase with a well-distributed hash and controlled load factor, and the worst case when keys all collide. Explain how that applies to this fixed-capacity table as more entries are added. Include time bounds for size and bucketCount and O(n + m) table space, with n entries and m buckets.  


## AI Use