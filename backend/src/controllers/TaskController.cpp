#include "controllers/TaskController.h"

using namespace drogon;

namespace
{
Json::Value toJson(const Task& task)
{
    Json::Value json;
    json["id"] = task.id;
    json["title"] = task.title;
    json["completed"] = task.completed;
    return json;
}

HttpResponsePtr jsonResponse(const Json::Value& body, HttpStatusCode status)
{
    auto resp = HttpResponse::newHttpJsonResponse(body);
    resp->setStatusCode(status);
    return resp;
}

HttpResponsePtr errorResponse(HttpStatusCode status, const std::string& message)
{
    Json::Value body;
    body["error"] = message;
    return jsonResponse(body, status);
}
}  // namespace

void TaskController::health(const HttpRequestPtr&, Callback&& callback)
{
    Json::Value body;
    body["status"] = "ok";
    callback(jsonResponse(body, k200OK));
}

void TaskController::list(const HttpRequestPtr&, Callback&& callback)
{
    Json::Value body;
    body["tasks"] = Json::Value(Json::arrayValue);
    for (const auto& task : service_.list())
        body["tasks"].append(toJson(task));
    callback(jsonResponse(body, k200OK));
}

void TaskController::create(const HttpRequestPtr& req, Callback&& callback)
{
    auto json = req->getJsonObject();
    if (!json || !json->isObject())
        return callback(errorResponse(k400BadRequest, "Request body must be a JSON object."));

    const Json::Value& body = *json;
    if (!body["title"].isString())
        return callback(errorResponse(k400BadRequest, "Field 'title' must be a string."));

    try
    {
        Task task = service_.create(body["title"].asString());
        callback(jsonResponse(toJson(task), k201Created));
    }
    catch (const ValidationError& e)
    {
        callback(errorResponse(k400BadRequest, e.what()));
    }
}

void TaskController::update(const HttpRequestPtr& req, Callback&& callback, const std::string& id)
{
    if (!TaskService::isValidId(id))
        return callback(errorResponse(k400BadRequest, "Invalid task id."));

    auto json = req->getJsonObject();
    if (!json || !json->isObject())
        return callback(errorResponse(k400BadRequest, "Request body must be a JSON object."));

    const Json::Value& body = *json;
    if (!body["completed"].isBool())
        return callback(errorResponse(k400BadRequest, "Field 'completed' must be a boolean."));

    auto task = service_.setCompleted(id, body["completed"].asBool());
    if (!task)
        return callback(errorResponse(k404NotFound, "Task not found."));

    callback(jsonResponse(toJson(*task), k200OK));
}

void TaskController::remove(const HttpRequestPtr&, Callback&& callback, const std::string& id)
{
    if (!TaskService::isValidId(id))
        return callback(errorResponse(k400BadRequest, "Invalid task id."));

    if (!service_.remove(id))
        return callback(errorResponse(k404NotFound, "Task not found."));

    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k204NoContent);
    callback(resp);
}
