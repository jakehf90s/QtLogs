# QLogger

Header-only Qt logging library with plugin support.

## Features

- **Header-only**: No separate compilation needed
- **Multiple outputs**: Console and file logging
- **Log levels**: Debug, Info, Warning, Error, Critical
- **Filtering**: By class, function, message content, file name
- **Plugin system**: Extend functionality with custom plugins
- **SQLite plugin**: Sample Plugin for saving logs to sqlite database

## Quick Start

```cpp
#define LOGGER_IMPL
#include "logger.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    auto* logger = new Logger(LogLevel::LogLevelInfo, true, "app.log");
    logger->registerApp(&app);
    
    logger->info("Application started");
    LOG_INFO("Using macro");
    
    return app.exec();
}
```

## Usage

### Basic Setup

```cpp
// Method 1: Constructor
auto* logger = new Logger(LogLevel::LogLevelWarning, true, "logs.txt");
logger->registerApp(&app); // This installs message handler for qDebug, qWarning, etc.

// Method 2: Step by step
auto* logger = new Logger();
logger->setLogLevel(LogLevel::LogLevelInfo);
logger->enableLogFile("logs.txt");
logger->registerApp(&app); // Captures all Qt logging
```

### Logging

```cpp
// Direct calls
logger->debug("Debug message", __FILE__, __FUNCTION__, "MyClass");
logger->info("Info message");
logger->warning("Warning message");
logger->error("Error message");
logger->critical("Critical message");

// Macros (auto-capture file/function/line)
LOG_DEBUG("Debug message");
LOG_INFO("Info message");
LOG_WARNING("Warning message");
LOG_ERROR("Error message");
LOG_CRITICAL("Critical message");

// Qt logging (captured automatically after registerApp)
qDebug() << "This goes through our logger";
qWarning() << "This also goes through our logger";
qCritical() << "All Qt logging is captured";
```

### Filtering

```cpp
// Filter by class name
logger->setFilter(Filter::ClassName, FilterType::Equals, "MyClass");

// Filter by message content
logger->setFilter(Filter::Message, FilterType::Contains, "error");

// Regex filtering
logger->setFilter(Filter::Message, FilterType::Regex, ".*[Dd]ebug.*");

// Clear filters
logger->clearFilters();
```

### Plugin System

```cpp
// Create custom plugin
class MyPlugin : public IPlugin {
public:
    void onLog(LogLevel level, const QString& fileSource, 
               const QString& functionName, int lineNumber, 
               const QString& logMsg) override {
        // Custom processing
    }
};

// Attach plugin
auto* plugin = new MyPlugin();
logger->attachPlugin(plugin);
```

### SQLite Plugin

```cpp
#include "LogsDB.h"

// Create database plugin
auto* dbPlugin = new LogsDB("logs.db");
logger->attachPlugin(dbPlugin);

// Query logs
auto logs = dbPlugin->getLogs(LogLevel::LogLevelInfo, 100);
auto stats = dbPlugin->getLogStats();
```

## Building

```bash
# Example with CMake
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)
add_executable(myapp main.cpp LogsDB.cpp)
target_link_libraries(myapp Qt6::Core Qt6::Widgets Qt6::Sql)
```

## Requirements

- Qt6 (Core, Widgets, Sql)
- C++17
- CMake 3.16+

## Files

- `logger.h` - Main logger implementation
- `example/` - Complete example with GUI and database plugin
- `example/LogsDB.h/cpp` - SQLite database plugin
