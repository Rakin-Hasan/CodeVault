#include "storeObject.hpp"
#include "hash.hpp"

#include <fstream>
#include <filesystem>

bool storeObject(const std::string& data)
{
    std::string objectId = generateHash(data);

    std::filesystem::create_directories(".codevault/objects");
    std::filesystem::path objectPath =
        ".codevault/objects/" + objectId;

    if (std::filesystem::exists(objectPath))
    {
        return true;
    }

    std::ofstream objectFile(objectPath);

    if (!objectFile)
    {
        return false;
    }

    objectFile << data;

    return objectFile.good();
}