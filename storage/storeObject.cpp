#include "storeObject.hpp"
#include "hash.hpp"

#include <fstream>
#include <filesystem>
#include <iterator>

bool storeObject(const std::string& data)
{
    std::string objectId = generateHash(data);

    std::error_code error;

    std::filesystem::create_directories
    (
        ".codevault/objects",
        error
    );

    if(error)
    {
        return false;
    }

    std::filesystem::path objectPath =
        ".codevault/objects/" + objectId;

    std::error_code existsError;

    bool objectExists = std::filesystem::exists(objectPath, existsError);

    if(existsError)
    {
        return false;
    }

    if(objectExists)
    {
        std::ifstream existingFile(objectPath, std::ios::binary);

    if(!existingFile)
    {
        return false;
    }

    std::string existingData
    (
        (std::istreambuf_iterator<char>(existingFile)),
        std::istreambuf_iterator<char>()
    );

    if(existingFile.bad())
    {
        return false;
    }

    return existingData == data;
    }

    std::ofstream objectFile(objectPath, std::ios::binary);

    if(!objectFile)
    {
        return false;
    }

    objectFile << data;
    objectFile.flush();

    if(!objectFile.good())
    {
        return false;
    }

    objectFile.close();

    return !objectFile.fail();
}

bool retrieveObject(const std::string& objectId, std::string& data)
{
    if(objectId.length() != 64)
    {
        return false;
    }

    for(char character : objectId)
    {
        if(!((character >= '0' && character <= '9') || (character >= 'a' && character <= 'f')))
        {
            return false;
        }
    }

    std::filesystem::path objectPath = ".codevault/objects/" + objectId;

    std::ifstream objectFile(objectPath, std::ios::binary);

    if(!objectFile)
    {
        return false;
    }

    std::string retrievedData
    (
        (std::istreambuf_iterator<char>(objectFile)),
        std::istreambuf_iterator<char>()
    );

    if(objectFile.bad())
    {
        return false;
    }

    if(generateHash(retrievedData) != objectId)
    {
        return false;
    }

    data = retrievedData;

    return true;
}
