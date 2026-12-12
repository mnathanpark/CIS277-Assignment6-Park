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

Test 1: Classroom sequence (7 buckets)  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| default `bucketCount()` | 7 | 7 | PASS |
| initial `size()` | 0 | 0 | PASS |
| `put(10, "Library")` | true | true | PASS |
| `put(17, "Tutoring")` | true | true | PASS |
| `put(11, "Cafeteria")` | true | true | PASS |
| `put(24, "Computer Lab")` | true | true | PASS |
| size after four inserts | 4 | 4 | PASS |
| `find(17)` | Tutoring | Tutoring | PASS |
| size after `find(17)` | 4 | 4 | PASS |
| `find(31)` (bucket 3 occupied) | (no value) | (no value) | PASS |
| size after `find(31)` | 4 | 4 | PASS |
| `put(17, "Math Center")` updates | false | false | PASS |
| `find(17)` after update | Math Center | Math Center | PASS |
| size after update | 4 | 4 | PASS |
| `erase(17)` | true | true | PASS |
| `find(17)` after erase | (no value) | (no value) | PASS |
| size after erase | 3 | 3 | PASS |
| `find(10)` survives | Library | Library | PASS |
| `find(24)` survives | Computer Lab | Computer Lab | PASS |
| size after finding 10 and 24 | 3 | 3 | PASS |
| `erase(17)` again | false | false | PASS |
| size after repeated erase | 3 | 3 | PASS |
| `put(17, "Advising")` reinsert | true | true | PASS |
| `find(17)` after reinsert | Advising | Advising | PASS |
| size after reinsert | 4 | 4 | PASS |

Test 2: Empty directory, missing lookup, missing erase  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| new directory `size()` | 0 | 0 | PASS |
| `find(5)` on empty table | (no value) | (no value) | PASS |
| `erase(5)` on empty table | false | false | PASS |
| size after missing erase | 0 | 0 | PASS |

Test 3: 3 buckets, keys 2/5/8, delete the middle key  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| `RoomDictionary(3)` `bucketCount()` | 3 | 3 | PASS |
| `put(2, "Two")` | true | true | PASS |
| `put(5, "Five")` | true | true | PASS |
| `put(8, "Eight")` | true | true | PASS |
| size after three inserts | 3 | 3 | PASS |
| `erase(5)` (middle key) | true | true | PASS |
| `find(5)` | (no value) | (no value) | PASS |
| `find(2)` remains | Two | Two | PASS |
| `find(8)` remains | Eight | Eight | PASS |
| size after middle delete | 2 | 2 | PASS |
| `bucketCount()` still 3 | 3 | 3 | PASS |

Test 4: Key 0 and empty-string value  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| `put(0, "Front Desk")` | true | true | PASS |
| `find(0)` | Front Desk | Front Desk | PASS |
| `put(9, "")` | true | true | PASS |
| `find(9)` is empty string, present | (empty string) | (empty string) | PASS |
| `find(16)` absent, same bucket as 9 | (no value) | (no value) | PASS |
| size | 2 | 2 | PASS |
| `erase(0)` | true | true | PASS |
| `find(0)` after erase | (no value) | (no value) | PASS |
| size after erasing key 0 | 1 | 1 | PASS |

Test 5 (own changed input): 1 bucket, every key collides  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| `RoomDictionary(1)` `bucketCount()` | 1 | 1 | PASS |
| `put(1, "A")` | true | true | PASS |
| `put(2, "B")` | true | true | PASS |
| `put(3, "C")` | true | true | PASS |
| size after three colliding inserts | 3 | 3 | PASS |
| `erase(1)` (first in chain) | true | true | PASS |
| `find(1)` | (no value) | (no value) | PASS |
| `find(2)` remains | B | B | PASS |
| `find(3)` remains | C | C | PASS |
| size after erase | 2 | 2 | PASS |
| `put(3, "C2")` updates | false | false | PASS |
| `find(3)` after update | C2 | C2 | PASS |
| size unchanged by update | 2 | 2 | PASS |
| `put(1, "A2")` reinsert | true | true | PASS |
| `find(1)` after reinsert | A2 | A2 | PASS |
| size after reinsert | 3 | 3 | PASS |

Test 6: Independent objects  

| Input / Check | Expected | Actual | Result |
|---|---|---|---|
| `first.put(10, "Library")` | true | true | PASS |
| `second.find(10)` | (no value) | (no value) | PASS |
| `second.size()` | 0 | 0 | PASS |
| `second.put(10, "Gym")` | true | true | PASS |
| `first.find(10)` unchanged | Library | Library | PASS |

## Analysis Questions
Which of the four classroom keys collide with 7 buckets? Show their hash calculations. Explain why that differs from inserting key 17 twice.  
Keys 10, 17, and 24 collide in bucket 3, while 11 is alone in bucket 4 (10 % 7 = 3, 17 % 7 = 3, 24 % 7 = 3, 11 % 7 = 4). A collision means different keys share a bucket. Both entries are kept, so they coexist in the chain. Inserting 17 twice is a repeated key: put finds the existing 17 in the chain, replaces its value, returns false, and leaves the size unchanged.

Explain how deleting 17 preserves 10 and 24 in your chaining implementation. Point to the relevant code.  
Bucket 3 holds [10, 17, 24]. In erase, the loop scans that chain until chain[i].first == key matches 17 at index 1. Then chain.erase(chain.begin() + i) removes only that one pair, and the later pair (24) shifts left to close the gap. The chain becomes [10, 24], and --entryCount_ runs once. The function returns immediately, so nothing else is touched.

For a separate table with 7 slots and linear probing, insert keys 10, 17, 11, and 24 in that order. Draw slots 0–6. Delete 17 using a tombstone. Trace the slot numbers checked while looking up 24 and explain why lookup continues through the tombstone. This question is a written trace, not a second implementation.  
Insertions: 10 goes to slot 3. 17 finds slot 3 full and goes to slot 4. 11 (home 4) finds slot 4 full and goes to slot 5. 24 (home 3) probes 3, 4, 5, all full, and lands in slot 6.


| State | Slot 0 | Slot 1 | Slot 2 | Slot 3 | Slot 4 | Slot 5 | Slot 6 |
|---|---|---|---|---|---|---|---|
| After inserting 10, 17, 11, 24 | empty | empty | empty | 10 | 17 | 11 | 24 |
| After deleting 17 (tombstone) | empty | empty | empty | 10 | tombstone | 11 | 24 |


Looking up 24 checks slots 3, 4, 5, 6: slot 3 holds 10 (no match), slot 4 is a tombstone (keep going), slot 5 holds 11 (no match), and slot 6 holds 24 (found). Lookup continues through the tombstone because 24 was placed past slot 4 while it was occupied. If slot 4 were marked truly empty, the search would stop there and wrongly report 24 as missing.

Compute the load factor after the four original insertions using alpha = entries / buckets. State the expected cost of put/find/erase with a well-distributed hash and controlled load factor, and the worst case when keys all collide. Explain how that applies to this fixed-capacity table as more entries are added. Include time bounds for size and bucketCount and O(n + m) table space, with n entries and m buckets.  
The load factor is alpha = 4 / 7 = 0.57.
With a well-distributed hash and a controlled load factor, put, find, and erase take expected O(1 + alpha), which is O(1).
If all keys collide, they sit in one chain, so the worst case is O(n).
This table has a fixed capacity (no resizing). As entries are added, m stays constant and alpha = n/m keeps growing. The average chain length grows with it, so the expected cost rises to O(n/m), which is O(n) for a fixed m. The O(1) claim only holds while n stays small relative to m.
size() and bucketCount() are both O(1), since they just return a stored counter and the vector's size.
Space is O(n + m): m buckets plus n stored entries.

## AI Use
I used Claude for help. I used Claude to help with formatting with iomanip to make the results look nice. I also used Claude to help make the test cases as it is tedious. I checked all the work Claude outputted myself, and made sure everything compiled with the correct flags. I also had Claude explain in more detail the process of linear probing, and I found the tombstone pointers to be very interesting to learn about. 