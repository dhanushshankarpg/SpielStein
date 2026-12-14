#include "services/TaskService.h"

#include <algorithm>
#include <cctype>

namespace
{
std::string trim(const std::string& s)
{
    auto isSpace = [](unsigned char c) { return std::isspace(c) != 0; };
    auto begin = std::find_if_not(s.begin(), s.end(), isSpace);
    auto end = std::find_if_not(s.rbegin(), s.rend(), isSpace).base();
    return begin < end ? std::string(begin, end) : std::string();
}
}  // namespace

std::vector<Task> TaskService::list() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return tasks_;
}

Task TaskService::create(const std::string& title)
{
    std::string cleaned = trim(title);
    if (cleaned.empty())
        throw ValidationError("Title must not be empty.");
    if (cleaned.size() > kMaxTitleLength)
        throw ValidationError("Title must be at most " + std::to_string(kMaxTitleLength) +
                              " characters.");

    std::lock_guard<std::mutex> lock(mutex_);
    Task task{std::to_string(nextId_++), std::move(cleaned), false};
    tasks_.push_back(task);
    return task;
}

std::optional<Task> TaskService::setCompleted(const std::string& id, bool completed)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(),
                           [&](const Task& t) { return t.id == id; });
    if (it == tasks_.end())
        return std::nullopt;
    it->completed = completed;
    return *it;
}

bool TaskService::remove(const std::string& id)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(),
                           [&](const Task& t) { return t.id == id; });
    if (it == tasks_.end())
        return false;
    tasks_.erase(it);
    return true;
}

bool TaskService::isValidId(const std::string& id)
{
    return !id.empty() && id.size() <= 20 &&
           std::all_of(id.begin(), id.end(),
                       [](unsigned char c) { return std::isdigit(c) != 0; });
}
