#include "RoomDictionary.h"
#include <iostream>
#include <string>

int failures = 0;
int checks = 0;
void check(bool condition, const char* label)
{
    ++checks;
    if (!condition)
    {
        ++failures;
        std::cerr << "FAIL: " << label << '\n';
    }
}

int main()
{
    RoomDictionary rooms;
    check(rooms.size() == 0 && rooms.bucketCount() == 7, "empty default directory");
    check(!rooms.find(31).has_value(), "empty lookup");
    check(!rooms.erase(31) && rooms.size() == 0, "empty erase");
    check(rooms.put(10, "Library"), "insert 10");
    check(rooms.put(17, "Tutoring"), "insert colliding 17");
    check(rooms.put(11, "Cafeteria"), "insert 11");
    check(rooms.put(24, "Computer Lab"), "insert colliding 24");
    check(rooms.size() == 4, "count entries, not occupied buckets");
    check(rooms.find(17) == std::optional<std::string>{"Tutoring"}, "find collision");
    const RoomDictionary& view = rooms;
    check(view.find(10) == std::optional<std::string>{"Library"}, "const lookup");
    check(!rooms.find(31).has_value() && rooms.size() == 4, "missing lookup in occupied bucket");
    check(!rooms.put(17, "Math Center"), "update returns false");
    check(rooms.size() == 4 && rooms.find(17) == std::optional<std::string>{"Math Center"}, "update replaces value without growing");
    check(rooms.erase(17), "erase middle collision");
    check(rooms.size() == 3 && !rooms.find(17).has_value(), "erased key absent");
    check(rooms.find(10) == std::optional<std::string>{"Library"} &&
          rooms.find(24) == std::optional<std::string>{"Computer Lab"}, "collision neighbors survive");
    check(!rooms.erase(17) && rooms.size() == 3, "repeated erase");
    check(rooms.put(17, "Advising") && rooms.size() == 4, "reinsert erased key");
    check(rooms.find(17) == std::optional<std::string>{"Advising"}, "reinserted value");

    RoomDictionary changed(3);
    check(changed.bucketCount() == 3, "requested capacity");
    check(changed.put(2, "Two") && changed.put(5, "Five") && changed.put(8, "Eight"), "three colliding keys at custom capacity");
    check(changed.erase(5) && changed.size() == 2, "custom middle erase");
    check(changed.find(2) == std::optional<std::string>{"Two"} &&
          changed.find(8) == std::optional<std::string>{"Eight"}, "custom collision neighbors survive");
    check(changed.erase(2) && changed.find(8) == std::optional<std::string>{"Eight"}, "head erase");
    check(changed.erase(8) && changed.size() == 0, "tail erase");
    check(changed.bucketCount() == 3, "capacity stays fixed after erasing all");

    RoomDictionary one(1);
    check(one.put(0, "") && one.size() == 1, "key zero and empty value");
    check(one.find(0).has_value() && one.find(0)->empty(), "empty value is present");
    check(!one.find(1).has_value(), "missing differs from empty value");
    for (unsigned key = 1; key <= 30; ++key)
        check(one.put(key, std::to_string(key)), "insert in one-bucket table");
    check(one.size() == 31 && one.bucketCount() == 1, "all collisions fit without resizing");
    for (unsigned key = 1; key <= 30; ++key)
        check(one.find(key) == std::optional<std::string>{std::to_string(key)}, "retrieve all colliding keys");
    check(one.erase(15) && one.size() == 30 && !one.find(15).has_value(), "erase among many collisions");
    check(one.find(14).has_value() && one.find(16).has_value(), "nearby keys remain");

    RoomDictionary separate(11);
    check(separate.size() == 0 && !separate.find(10).has_value(), "objects are independent");
    check(rooms.size() == 4 && rooms.find(10).has_value(), "other object unchanged");
    std::cout << (checks - failures) << '/' << checks << " public checks passed\n";
    return failures == 0 ? 0 : 1;
}
