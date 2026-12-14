#include <drogon/drogon.h>

#include <string>

// Startup only. Routes are registered by TaskController (Drogon HttpController).
// Usage: spielstein [path/to/config.json]   (default: backend/config.json)
// Run from the repository root so "document_root": "./frontend" resolves.
int main(int argc, char* argv[])
{
    const std::string configPath = argc > 1 ? argv[1] : "backend/config.json";

    drogon::app().loadConfigFile(configPath);
    LOG_INFO << "Starting server with config " << configPath;
    drogon::app().run();
    return 0;
}
