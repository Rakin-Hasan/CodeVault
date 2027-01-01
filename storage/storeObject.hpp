#pragma once

#include <string>

bool storeObject(const std::string& data);

bool retrieveObject(const std::string& objectId, std::string& data);
