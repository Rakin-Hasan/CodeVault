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

    if(std::filesystem::exists(objectPath))
    {
        std::ifstream existingFile(objectPath);

    if(!existingFile)
    {
        return false;
    }

    std::string existingData
    (
        (std::istreambuf_iterator<char>(existingFile)),
        std::istreambuf_iterator<char>()
    );

        return existingData == data;
    }

    std::ofstream objectFile(objectPath);

    if(!objectFile)
    {
        return false;
    }

    objectFile << data;

    return objectFile.good();
}