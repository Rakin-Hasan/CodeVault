#pragma once

#include <string>
#include <chrono>

class Commit
{
private:
    std::string id;
    std::string message;
    std::string author;
    std::chrono::system_clock::time_point timestamp;
    std::string parentId;

public:
    Commit
    (
        const std::string& message,
        const std::string& author,
        const std::string& parentId
    );

    std::string getId() const;
    std::string getMessage() const;
    std::string getAuthor() const;
    std::string getParentId() const;
    std::chrono::system_clock::time_point getTimestamp() const;
};