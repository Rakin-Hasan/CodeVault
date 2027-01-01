
#include "../../storage/hash.hpp"

#include <iostream>
#include <string>

int main()
{
    int passed = 0;
    int failed = 0;

    // Test 1: Empty string
    if(generateHash("") ==
       "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")
    {
        std::cout << "Empty string test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Empty string test: FAILED\n";
        failed++;
    }

    // Test 2: Standard SHA-256 test vector
    if(generateHash("abc") ==
       "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")
    {
        std::cout << "ABC test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "ABC test: FAILED\n";
        failed++;
    }

    // Test 3: CodeVault
    if(generateHash("CodeVault") ==
       "fe009ba8bfc244e7fa20cf989be7c1dccdce83ceff9b788954d4e0eb556aebea")
    {
        std::cout << "CodeVault test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "CodeVault test: FAILED\n";
        failed++;
    }

    // Test 4: Deterministic hashing
    if(generateHash("CodeVault") == generateHash("CodeVault"))
    {
        std::cout << "Determinism test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Determinism test: FAILED\n";
        failed++;
    }

    // Test 5: Different inputs produce different hashes
    if(generateHash("CodeVault") != generateHash("CodeVault!"))
    {
        std::cout << "Different input test: PASSED\n";
        passed++;
    }
    else
    {
        std::cout << "Different input test: FAILED\n";
        failed++;
    }

    std::cout << "\nPassed: " << passed
              << "\nFailed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
