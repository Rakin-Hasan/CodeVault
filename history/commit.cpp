#include "commit.hpp"
#include "../storage/hash.hpp"

Commit::Commit
(
    const std::string& message,
    const std::string& author,
    const std::string& parentId
)
    : message(message),
      author(author),
      timestamp(std::chrono::system_clock::now()),
      parentId(parentId)
{
    auto timestampValue = 
        std::chrono::duration_cast<std::chrono::nanoseconds>
        (
            timestamp.time_since_epoch()
        ).count();

        std::string commitData =
        message + "\n" +
        author + "\n" +
        std::to_string(timestampValue) + "\n" +
        parentId;

        id = generateHash(commitData);
}

std::string Commit::getId() const
{
    return id;
}

std::string Commit::getMessage() const
{
    return message;
}

std::string Commit::getAuthor() const
{
    return author;
}

std::string Commit::getParentId() const
{
    return parentId;
}

std::chrono::system_clock::time_point Commit::getTimestamp() const
{
    return timestamp;
}