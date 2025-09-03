# QLogger Example

This example demonstrates how to use the QLogger header-only logging library in a Qt application.

## Features Demonstrated

- **Basic Logging**: Different log levels (Debug, Info, Warning, Error, Critical)
- **Console and File Output**: Logs to both console and file
- **Filter System**: Advanced filtering by class name, function name, message content, etc.
- **Convenience Macros**: Easy-to-use macros for automatic file/function detection
- **Log Level Control**: Dynamic log level changes
- **QApplication Integration**: Automatic cleanup on app exit

## Building the Example

### Prerequisites
- Qt6 (Core and Widgets modules)
- CMake 3.16 or later
- C++17 compatible compiler

### Build Instructions

1. Navigate to the example directory:
   ```bash
   cd example
   ```

2. Create build directory:
   ```bash
   mkdir build
   cd build
   ```

3. Configure with CMake:
   ```bash
   cmake ..
   ```

4. Build the project:
   ```bash
   cmake --build .
   ```

5. Run the example:
   ```bash
   ./QLoggerExample
   ```

## Usage Examples

### Basic Logger Setup

```cpp
// Method 1: Step by step
QApplication app(argc, argv);
auto* logger = new Logger();
logger->setLogLevel(LogLevel::LogLevelWarning);
logger->disableConsoleOutput(); // enabled by default
logger->enableLogFile("logs.txt");
logger->registerApp(&app);

// Method 2: Constructor with parameters
QApplication app(argc, argv);
auto* logger = new Logger(LogLevel::LogLevelWarning, true, "logs.txt");
logger->registerApp(&app);
```

### Logging Messages

```cpp
// Direct method calls
logger->info("Application started", __FILE__, __FUNCTION__);
logger->warning("This is a warning message");
logger->error("An error occurred");

// Using convenience macros (automatically captures __FILE__ and __FUNCTION__)
LOG_DEBUG("Debug message");
LOG_INFO("Info message");
LOG_WARNING("Warning message");
LOG_ERROR("Error message");
LOG_CRITICAL("Critical message");
```

### Filter System

```cpp
// Filter by class name
logger->setFilter(Filter::ClassName, FilterType::Equals, "MyClass");

// Filter by message content
logger->setFilter(Filter::Message, FilterType::Contains, "error");

// Filter using regex
logger->setFilter(Filter::Message, FilterType::Regex, ".*[Dd]ebug.*");

// Clear all filters
logger->clearFilters();

// Remove specific filter
logger->removeFilter(Filter::ClassName, FilterType::Equals, "MyClass");
```

### Available Filter Types

- **Filter::FileName**: Filter by source file name
- **Filter::FunctionName**: Filter by function name
- **Filter::ClassName**: Filter by class name
- **Filter::Message**: Filter by message content
- **Filter::LogLevel**: Filter by log level

### Available Filter Operations

- **FilterType::Contains**: String contains substring
- **FilterType::Equals**: String equals exactly
- **FilterType::StartsWith**: String starts with substring
- **FilterType::EndsWith**: String ends with substring
- **FilterType::Regex**: Regular expression matching

## Example Application Features

The example application includes:

1. **Basic Logging Buttons**: Test different log levels
2. **Filter Demo**: Demonstrates various filtering capabilities
3. **Macro Demo**: Shows convenience macro usage
4. **Log Level Demo**: Demonstrates dynamic log level changes

## Output

- **Console Output**: All log messages are displayed in the console
- **File Output**: Log messages are also written to `example.log` file
- **Formatted Messages**: Each log entry includes timestamp, log level, class name, function name, file name, and message

## Log Message Format

```
[2024-01-15 14:30:25.123] [INFO] [MainWindow] [onInfoClicked] [main.cpp] Application started
```

Format: `[timestamp] [level] [class] [function] [file] message`

## Integration Notes

- Define `LOGGER_IMPL` in exactly one source file to compile the implementation
- The logger automatically handles QApplication cleanup
- Thread-safe design using Qt's signal/slot system
- Header-only design - no separate library compilation needed

