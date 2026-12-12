// Student tests for RoomDictionary (separate chaining hash table).
// Build: g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>

#include "../RoomDictionary.h"


constexpr int kCheckWidth = 40;
constexpr int kExpectedWidth = 16;
constexpr int kActualWidth = 16;
constexpr int kResultWidth = 8;
constexpr int kTotalWidth = kCheckWidth + kExpectedWidth + kActualWidth + kResultWidth;

int totalChecks = 0;
int failedChecks = 0;

void printBanner(const std::string& title)
{
    std::cout << std::setfill('=') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ') << title << '\n'
              << std::setfill('=') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ');
}

void printTest(const std::string& title)
{
    std::cout << "\n" << title << "\n"
              << std::left
              << std::setw(kCheckWidth) << "Check"
              << std::setw(kExpectedWidth) << "Expected"
              << std::setw(kActualWidth) << "Actual"
              << std::setw(kResultWidth) << "Result" << '\n'
              << std::setfill('-') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ');
}

void printRow(const std::string& label, const std::string& expected,
              const std::string& actual)
{
    ++totalChecks;
    bool pass = (expected == actual);
    if (!pass)
    {
        ++failedChecks;
    }
    std::cout << std::left
              << std::setw(kCheckWidth) << label
              << std::setw(kExpectedWidth) << expected
              << std::setw(kActualWidth) << actual
              << std::setw(kResultWidth) << (pass ? "PASS" : "FAIL") << '\n';
}

std::string boolText(bool value)
{
    return value ? "true" : "false";
}

std::string showValue(const std::optional<std::string>& value)
{
    if (!value.has_value())
    {
        return "(no value)";
    }
    return value->empty() ? "(empty string)" : *value;
}

void checkBool(bool actual, bool expected, const std::string& label)
{
    printRow(label, boolText(expected), boolText(actual));
}

void checkSize(std::size_t actual, std::size_t expected, const std::string& label)
{
    printRow(label, std::to_string(expected), std::to_string(actual));
}

void checkFind(const RoomDictionary& dir, unsigned key,
               const std::optional<std::string>& expected, const std::string& label)
{
    printRow(label, showValue(expected), showValue(dir.find(key)));
}

// Test 1: the full classroom sequence from the assignment (7 buckets).
void testClassroomSequence()
{
    printTest("Test 1: classroom sequence (7 buckets)");
    RoomDictionary dir;
    checkSize(dir.bucketCount(), 7, "default bucketCount");
    checkSize(dir.size(), 0, "initial size");

    checkBool(dir.put(10, "Library"), true, "put(10, Library)");
    checkBool(dir.put(17, "Tutoring"), true, "put(17, Tutoring)");
    checkBool(dir.put(11, "Cafeteria"), true, "put(11, Cafeteria)");
    checkBool(dir.put(24, "Computer Lab"), true, "put(24, Computer Lab)");
    checkSize(dir.size(), 4, "size after four inserts");

    checkFind(dir, 17, "Tutoring", "find(17)");
    checkSize(dir.size(), 4, "size after find(17)");

    checkFind(dir, 31, std::nullopt, "find(31), bucket 3 occupied");
    checkSize(dir.size(), 4, "size after find(31)");

    checkBool(dir.put(17, "Math Center"), false, "put(17, Math Center) updates");
    checkFind(dir, 17, "Math Center", "find(17) after update");
    checkSize(dir.size(), 4, "size after update");

    checkBool(dir.erase(17), true, "erase(17)");
    checkFind(dir, 17, std::nullopt, "find(17) after erase");
    checkSize(dir.size(), 3, "size after erase");

    checkFind(dir, 10, "Library", "find(10) survives");
    checkFind(dir, 24, "Computer Lab", "find(24) survives");
    checkSize(dir.size(), 3, "size after finding 10 and 24");

    checkBool(dir.erase(17), false, "erase(17) again");
    checkSize(dir.size(), 3, "size after repeated erase");

    checkBool(dir.put(17, "Advising"), true, "put(17, Advising) reinsert");
    checkFind(dir, 17, "Advising", "find(17) after reinsert");
    checkSize(dir.size(), 4, "size after reinsert");
}

// Test 2: new empty directory, missing-key lookup, missing-key deletion.
void testEmptyDirectory()
{
    printTest("Test 2: empty directory, missing lookup/erase");
    RoomDictionary dir;
    checkSize(dir.size(), 0, "empty size");
    checkFind(dir, 5, std::nullopt, "find(5) on empty table");
    checkBool(dir.erase(5), false, "erase(5) on empty table");
    checkSize(dir.size(), 0, "size after missing erase");
}

// Test 3: 3 buckets, keys 2, 5, 8 all collide; delete the middle key.
void testThreeBucketsMiddleDelete()
{
    printTest("Test 3: 3 buckets, keys 2/5/8, delete middle");
    RoomDictionary dir(3);
    checkSize(dir.bucketCount(), 3, "bucketCount is 3");

    checkBool(dir.put(2, "Two"), true, "put(2, Two)");
    checkBool(dir.put(5, "Five"), true, "put(5, Five)");
    checkBool(dir.put(8, "Eight"), true, "put(8, Eight)");
    checkSize(dir.size(), 3, "size after three inserts");

    checkBool(dir.erase(5), true, "erase(5) middle key");
    checkFind(dir, 5, std::nullopt, "find(5) gone");
    checkFind(dir, 2, "Two", "find(2) remains");
    checkFind(dir, 8, "Eight", "find(8) remains");
    checkSize(dir.size(), 2, "size after middle delete");
    checkSize(dir.bucketCount(), 3, "bucketCount still 3");
}

// Test 4: key 0 is valid, and an empty string is a valid stored value.
void testKeyZeroAndEmptyValue()
{
    printTest("Test 4: key 0 and empty-string value");
    RoomDictionary dir;

    checkBool(dir.put(0, "Front Desk"), true, "put(0, Front Desk)");
    checkFind(dir, 0, "Front Desk", "find(0)");

    checkBool(dir.put(9, ""), true, "put(9, empty string)");
    checkFind(dir, 9, std::string(""), "find(9) is empty string, present");
    checkFind(dir, 16, std::nullopt, "find(16) absent, same bucket as 9");
    checkSize(dir.size(), 2, "size is 2");

    checkBool(dir.erase(0), true, "erase(0)");
    checkFind(dir, 0, std::nullopt, "find(0) after erase");
    checkSize(dir.size(), 1, "size after erasing key 0");
}

// Test 5 (own changed input): ONE bucket, so every key collides.
// Prediction: inserting 1, 2, 3 returns true each (size 3). Erasing the first
// key (1) leaves 2 and 3 findable (size 2). Updating 3 returns false, size 2.
// Reinserting 1 returns true (size 3).
void testSingleBucketAllCollide()
{
    printTest("Test 5 (own case): 1 bucket, all keys collide");
    RoomDictionary dir(1);
    checkSize(dir.bucketCount(), 1, "bucketCount is 1");

    checkBool(dir.put(1, "A"), true, "put(1, A)");
    checkBool(dir.put(2, "B"), true, "put(2, B)");
    checkBool(dir.put(3, "C"), true, "put(3, C)");
    checkSize(dir.size(), 3, "size after three colliding inserts");

    checkBool(dir.erase(1), true, "erase(1) first in chain");
    checkFind(dir, 1, std::nullopt, "find(1) gone");
    checkFind(dir, 2, "B", "find(2) remains");
    checkFind(dir, 3, "C", "find(3) remains");
    checkSize(dir.size(), 2, "size after erase");

    checkBool(dir.put(3, "C2"), false, "put(3, C2) updates");
    checkFind(dir, 3, "C2", "find(3) after update");
    checkSize(dir.size(), 2, "size unchanged by update");

    checkBool(dir.put(1, "A2"), true, "reinsert 1");
    checkFind(dir, 1, "A2", "find(1) after reinsert");
    checkSize(dir.size(), 3, "size after reinsert");
}

// Test 6: two directories do not share entries.
void testIndependentObjects()
{
    printTest("Test 6: independent objects");
    RoomDictionary first;
    RoomDictionary second;

    checkBool(first.put(10, "Library"), true, "first.put(10, Library)");
    checkFind(second, 10, std::nullopt, "second.find(10) is absent");
    checkSize(second.size(), 0, "second size still 0");
    checkBool(second.put(10, "Gym"), true, "second.put(10, Gym)");
    checkFind(first, 10, "Library", "first.find(10) unchanged");
}


int main()
{
    printBanner("RoomDictionary Student Tests");

    testClassroomSequence();
    testEmptyDirectory();
    testThreeBucketsMiddleDelete();
    testKeyZeroAndEmptyValue();
    testSingleBucketAllCollide();
    testIndependentObjects();

    std::cout << "\n" << std::setfill('=') << std::setw(kTotalWidth) << ""
              << std::setfill(' ') << '\n'
              << "Summary: " << (totalChecks - failedChecks) << " of "
              << totalChecks << " checks passed.\n";
    return failedChecks == 0 ? 0 : 1;
}