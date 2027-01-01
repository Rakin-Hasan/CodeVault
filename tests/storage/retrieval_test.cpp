
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

#include "../../storage/storeObject.hpp"
#include "../../storage/hash.hpp"

int main()
{
    int passed = 0;
    int failed = 0;

    std::string originalData = "CodeVault retrieval test";
    std::string objectId = generateHash(originalData);

    std::filesystem::create_directories(".codevault/objects");

    // Clean up the previous test object.
    std::filesystem::remove(".codevault/objects/" + objectId);

    // Test 1: Store object.
    bool stored = storeObject(originalData);

    if(stored)
    {
        std::cout << "Storage test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Storage test: FAILED\n";
        failed++;
    }

    // Test 2: Retrieve object.
    std::string retrievedData;
    bool retrieved = retrieveObject(objectId, retrievedData);

    if(retrieved)
    {
        std::cout << "Retrieval test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Retrieval test: FAILED\n";
        failed++;
    }

    // Test 3: Verify retrieved data.
    if(retrieved && retrievedData == originalData)
    {
        std::cout << "Data matching test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Data matching test: FAILED\n";
        failed++;
    }

    // Test 4: Simulate object corruption.
    std::ofstream corruptFile(
        ".codevault/objects/" + objectId,
        std::ios::binary | std::ios::trunc
    );

    bool corruptionWritten = false;

    if(corruptFile)
    {
        corruptFile << "Modified object content";
        corruptFile.close();
        corruptionWritten = !corruptFile.fail();
    }

    if(!corruptionWritten)
    {
        std::cerr << "Could not complete corruption test.\n";
        return 1;
    }

    std::string corruptedData;
    bool corruptedRetrieval = retrieveObject(objectId, corruptedData);

    if(!corruptedRetrieval)
    {
        std::cout << "Corruption detection test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Corruption detection test: FAILED\n";
        failed++;
    }

    // Test 5: Invalid object ID.
    std::string invalidData;
    bool invalidIdResult = retrieveObject("../invalid", invalidData);

    if(!invalidIdResult)
    {
        std::cout << "Invalid ID test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Invalid ID test: FAILED\n";
        failed++;
    }

    // Test 6: Missing object.
    std::string missingData;
    std::string missingObjectId(64, 'a');

    std::filesystem::remove(
        ".codevault/objects/" + missingObjectId
    );

    bool missingObjectResult =
        retrieveObject(missingObjectId, missingData);

    if(!missingObjectResult)
    {
        std::cout << "Missing object test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Missing object test: FAILED\n";
        failed++;
    }

    // Clean up the test object.
    std::filesystem::remove(".codevault/objects/" + objectId);

    std::cout << "\nPassed: " << passed
              << "\nFailed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
