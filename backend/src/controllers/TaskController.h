#pragma once

#include "services/TaskService.h"

#include <drogon/HttpController.h>

#include <functional>
#include <string>

// HTTP layer: parses requests, calls TaskService, maps results to JSON + status codes.
class TaskController : public drogon::HttpController<TaskController>
{
  public:
    using Callback = std::function<void(const drogon::HttpResponsePtr&)>;

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(TaskController::health, "/api/v1/health", drogon::Get);
    ADD_METHOD_TO(TaskController::list, "/api/v1/tasks", drogon::Get);
    ADD_METHOD_TO(TaskController::create, "/api/v1/tasks", drogon::Post);
    ADD_METHOD_TO(TaskController::update, "/api/v1/tasks/{1}", drogon::Patch);
    ADD_METHOD_TO(TaskController::remove, "/api/v1/tasks/{1}", drogon::Delete);
    METHOD_LIST_END

    void health(const drogon::HttpRequestPtr& req, Callback&& callback);
    void list(const drogon::HttpRequestPtr& req, Callback&& callback);
    void create(const drogon::HttpRequestPtr& req, Callback&& callback);
    void update(const drogon::HttpRequestPtr& req, Callback&& callback, const std::string& id);
    void remove(const drogon::HttpRequestPtr& req, Callback&& callback, const std::string& id);

  private:
    TaskService service_;
};
