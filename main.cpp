#include <iomanip>
#include <iostream>
#include <optional>
#include <string>

#include "RoomDictionary.h"


constexpr int kOpWidth = 30;
constexpr int kResultWidth = 16;
constexpr int kBucketWidth = 8;
constexpr int kSizeWidth = 6;
constexpr int kTotalWidth = kOpWidth + kResultWidth + kBucketWidth + kSizeWidth;

void printBanner(const std::string& title)
{
    std::cout << std::setfill('=') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ') << title << '\n'
              << std::setfill('=') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ');
}

void printStep(const std::string& title)
{
    std::cout << "\n" << title << "\n"
              << std::left
              << std::setw(kOpWidth) << "Operation"
              << std::setw(kResultWidth) << "Result"
              << std::setw(kBucketWidth) << "Bucket"
              << std::setw(kSizeWidth) << "Size" << '\n'
              << std::setfill('-') << std::setw(kTotalWidth) << "" << '\n'
              << std::setfill(' ');
}

void printRow(const std::string& operation, const std::string& result,
              const RoomDictionary& dir, unsigned key)
{
    std::cout << std::left
              << std::setw(kOpWidth) << operation
              << std::setw(kResultWidth) << result
              << std::setw(kBucketWidth) << (key % dir.bucketCount())
              << std::setw(kSizeWidth) << dir.size() << '\n';
}

const char* boolText(bool value)
{
    return value ? "true" : "false";
}

void doPut(RoomDictionary& dir, unsigned key, const std::string& value)
{
    bool inserted = dir.put(key, value);
    printRow("put(" + std::to_string(key) + ", \"" + value + "\")",
             boolText(inserted), dir, key);
}

void doFind(const RoomDictionary& dir, unsigned key)
{
    std::optional<std::string> result = dir.find(key);
    printRow("find(" + std::to_string(key) + ")",
             result.has_value() ? *result : "(no value)", dir, key);
}

void doErase(RoomDictionary& dir, unsigned key)
{
    bool removed = dir.erase(key);
    printRow("erase(" + std::to_string(key) + ")", boolText(removed), dir, key);
}


int main()
{
    RoomDictionary directory; // default: 7 buckets

    printBanner("Campus Room Directory Demo");
    std::cout << "Initial size:  " << directory.size() << '\n'
              << "Bucket count:  " << directory.bucketCount() << '\n';

    printStep("Step 1: insert the four classroom rooms");
    doPut(directory, 10, "Library");
    doPut(directory, 17, "Tutoring");
    doPut(directory, 11, "Cafeteria");
    doPut(directory, 24, "Computer Lab");

    printStep("Step 2: find 17");
    doFind(directory, 17);

    printStep("Step 3: find 31 (bucket 3 is occupied, but 31 is absent)");
    doFind(directory, 31);

    printStep("Step 4: update 17 to Math Center");
    doPut(directory, 17, "Math Center");
    doFind(directory, 17);

    printStep("Step 5: erase 17");
    doErase(directory, 17);
    doFind(directory, 17);

    printStep("Step 6: find 10 and 24 (survive the colliding deletion)");
    doFind(directory, 10);
    doFind(directory, 24);

    printStep("Step 7: erase 17 again (already gone)");
    doErase(directory, 17);

    printStep("Step 8: reinsert 17 with Advising");
    doPut(directory, 17, "Advising");
    doFind(directory, 17);

    std::cout << "\nFinal size: " << directory.size() << '\n';
    return 0;
}