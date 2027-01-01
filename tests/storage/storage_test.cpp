
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <iterator>

#include "../../storage/storeObject.hpp"
#include "../../storage/hash.hpp"

int main()
{
    int passed = 0;
    int failed = 0;

    std::string data = "Collision simulation for CodeVault";
    std::string existingContent = "Different existing content";

    std::string objectId = generateHash(data);

    std::filesystem::create_directories(".codevault/objects");

    std::string objectPath =
        ".codevault/objects/" + objectId;

    // Clean up any previous test object.
    std::filesystem::remove(objectPath);

    // Create an existing object with different content.
    std::ofstream fakeObject(objectPath, std::ios::binary);

    if(!fakeObject)
    {
        std::cerr << "Could not create test object.\n";
        return 1;
    }

    fakeObject << existingContent;
    fakeObject.close();

    if(fakeObject.fail())
    {
        std::cerr << "Could not finish creating test object.\n";
        std::filesystem::remove(objectPath);
        return 1;
    }

    // Test 1: Storage must refuse to overwrite the object.
    bool result = storeObject(data);

    if(!result)
    {
        std::cout << "Overwrite prevention test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Overwrite prevention test: FAILED\n";
        failed++;
    }

    // Test 2: Existing content must remain unchanged.
    std::ifstream checkFile(objectPath, std::ios::binary);

    if(!checkFile)
    {
        std::cerr << "Could not read existing test object.\n";
        std::filesystem::remove(objectPath);
        return 1;
    }

    std::string storedContent(
        (std::istreambuf_iterator<char>(checkFile)),
        std::istreambuf_iterator<char>()
    );

    if(checkFile.bad())
    {
        std::cerr << "Could not finish reading test object.\n";
        checkFile.close();
        std::filesystem::remove(objectPath);
        return 1;
    }

    if(storedContent == existingContent)
    {
        std::cout << "Existing content preservation test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Existing content preservation test: FAILED\n";
        failed++;
    }

    // Clean up the test object.
    checkFile.close();
    std::filesystem::remove(objectPath);

    std::cout << "\nPassed: " << passed
              << "\nFailed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
