#ifndef LOGGER_H
#define LOGGER_H

#include <QApplication>
#include <QObject>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>
#include <QRegularExpression>
#include <memory>
#include <vector>
#include <functional>
#include <QList>

enum class LogLevel {
    LogLevelDebug = 0,
    LogLevelInfo = 1,
    LogLevelWarning = 2,
    LogLevelError = 3,
    LogLevelCritical = 4
};

enum class FilterType {
    Contains,
    Equals,
    StartsWith,
    EndsWith,
    Regex
};

enum class Filter {
    FileName,
    FunctionName,
    ClassName,
    Message,
    LogLevel
};

struct LogFilter {
    Filter filter;
    FilterType type;
    QString value;
    
    LogFilter(Filter f, FilterType t, const QString& v) 
        : filter(f), type(t), value(v) {}
};

// Plugin interface for extending logger functionality
class IPlugin
{
public:
    virtual ~IPlugin() = default;
    virtual void onLog(LogLevel level, const QString& fileSource, const QString& functionName, 
                      int lineNumber, const QString& logMsg) = 0;
};

class Logger
{

public:
    explicit Logger();
    explicit Logger(LogLevel level, bool consoleEnabled = true, const QString& logFile = QString());
    ~Logger();

    void setLogLevel(LogLevel level);
    LogLevel getLogLevel() const { return m_logLevel; }

    void enableConsoleOutput();
    void disableConsoleOutput();
    bool isConsoleEnabled() const { return m_consoleEnabled; }

    void enableLogFile(const QString& filename);
    void disableLogFile();
    bool isLogFileEnabled() const { return m_logFileEnabled; }
    QString getLogFileName() const { return m_logFileName; }

    void registerApp(QApplication* app);
    static void messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg);

    // Plugin system
    void attachPlugin(IPlugin* plugin);
    void detachPlugin(IPlugin* plugin);
    void clearPlugins();

    // Filter system
    void setFilter(Filter filter, FilterType type, const QString& value);
    void clearFilters();
    void removeFilter(Filter filter, FilterType type, const QString& value);

    // Logging methods
    void log(LogLevel level, const QString& message, const QString& fileName = QString(), 
             const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);

    // Convenience methods
    void debug(const QString& message, const QString& fileName = QString(), 
               const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);
    void info(const QString& message, const QString& fileName = QString(), 
              const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);
    void warning(const QString& message, const QString& fileName = QString(), 
                 const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);
    void error(const QString& message, const QString& fileName = QString(), 
               const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);
    void critical(const QString& message, const QString& fileName = QString(), 
                  const QString& functionName = QString(), const QString& className = QString(), int lineNumber = 0);

private:
    LogLevel m_logLevel;
    bool m_consoleEnabled;
    bool m_logFileEnabled;
    QString m_logFileName;
    std::unique_ptr<QFile> m_logFile;
    std::unique_ptr<QTextStream> m_logStream;
    std::vector<LogFilter> m_filters;
    QList<IPlugin*> m_plugins;
    QApplication* m_app;
    static Logger* s_instance;

    QString levelToString(LogLevel level) const;
    bool shouldLog(LogLevel level, const QString& message, const QString& fileName, 
                   const QString& functionName, const QString& className) const;
    bool passesFilters(const QString& message, const QString& fileName, 
                       const QString& functionName, const QString& className, LogLevel level) const;
    void writeLog(const QString& formattedMessage);
    void notifyPlugins(LogLevel level, const QString& fileSource, const QString& functionName, 
                      int lineNumber, const QString& logMsg);
    QString formatMessage(LogLevel level, const QString& message, const QString& fileName, 
                          const QString& functionName, const QString& className) const;
};

// Convenience macros for automatic file/function detection
// Note: These macros assume a variable named 'logger' exists in scope
// For class members, use the logger instance directly (e.g., m_logger->info(...))
#define LOG_DEBUG(msg) logger->debug(msg, __FILE__, __FUNCTION__, "", __LINE__)
#define LOG_INFO(msg) logger->info(msg, __FILE__, __FUNCTION__, "", __LINE__)
#define LOG_WARNING(msg) logger->warning(msg, __FILE__, __FUNCTION__, "", __LINE__)
#define LOG_ERROR(msg) logger->error(msg, __FILE__, __FUNCTION__, "", __LINE__)
#define LOG_CRITICAL(msg) logger->critical(msg, __FILE__, __FUNCTION__, "", __LINE__)

#ifdef LOGGER_IMPL

Logger* Logger::s_instance = nullptr;

Logger::Logger()
    : m_logLevel(LogLevel::LogLevelInfo)
    , m_consoleEnabled(true)
    , m_logFileEnabled(false)
    , m_app(nullptr)
{
}

Logger::Logger(LogLevel level, bool consoleEnabled, const QString& logFile)
    : m_logLevel(level)
    , m_consoleEnabled(consoleEnabled)
    , m_logFileEnabled(!logFile.isEmpty())
    , m_logFileName(logFile)
    , m_app(nullptr)
{
    if (m_logFileEnabled) {
        enableLogFile(logFile);
    }
}

Logger::~Logger()
{
    if (m_logStream) {
        m_logStream->flush();
    }
}

void Logger::setLogLevel(LogLevel level)
{
    m_logLevel = level;
}

void Logger::enableConsoleOutput()
{
    m_consoleEnabled = true;
}

void Logger::disableConsoleOutput()
{
    m_consoleEnabled = false;
}

void Logger::enableLogFile(const QString& filename)
{
    m_logFileName = filename;
    m_logFileEnabled = true;
    
    m_logFile = std::make_unique<QFile>(filename);
    if (m_logFile->open(QIODevice::WriteOnly | QIODevice::Append)) {
        m_logStream = std::make_unique<QTextStream>(m_logFile.get());
        qDebug() << "Successfully opened log file:" << filename;
    } else {
        m_logFileEnabled = false;
        qWarning() << "Failed to open log file:" << filename;
    }
}

void Logger::disableLogFile()
{
    m_logFileEnabled = false;
    if (m_logStream) {
        m_logStream->flush();
        m_logStream.reset();
    }
    if (m_logFile) {
        m_logFile->close();
        m_logFile.reset();
    }
    m_logFileName.clear();
}

void Logger::registerApp(QApplication* app)
{
    m_app = app;
    s_instance = this;
    qInstallMessageHandler(messageHandler);
}

void Logger::messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    if (!s_instance) {
        return;
    }

    LogLevel level;
    switch (type) {
        case QtDebugMsg:
            level = LogLevel::LogLevelDebug;
            break;
        case QtInfoMsg:
            level = LogLevel::LogLevelInfo;
            break;
        case QtWarningMsg:
            level = LogLevel::LogLevelWarning;
            break;
        case QtCriticalMsg:
            level = LogLevel::LogLevelError;
            break;
        case QtFatalMsg:
            level = LogLevel::LogLevelCritical;
            break;
        default:
            level = LogLevel::LogLevelInfo;
            break;
    }

    // Extract class name from file path if possible
    QString className;
    if (context.file) {
        QString fileName = QString::fromUtf8(context.file);
        int lastSlash = fileName.lastIndexOf('/');
        if (lastSlash != -1) {
            fileName = fileName.mid(lastSlash + 1);
        }
        int dotIndex = fileName.lastIndexOf('.');
        if (dotIndex != -1) {
            className = fileName.left(dotIndex);
        }
    }

    s_instance->log(level, msg, 
                   context.file ? QString::fromUtf8(context.file) : QString(),
                   context.function ? QString::fromUtf8(context.function) : QString(),
                   className,
                   context.line);
}

void Logger::attachPlugin(IPlugin* plugin)
{
    if (plugin && !m_plugins.contains(plugin)) {
        m_plugins.append(plugin);
    }
}

void Logger::detachPlugin(IPlugin* plugin)
{
    m_plugins.removeAll(plugin);
}

void Logger::clearPlugins()
{
    m_plugins.clear();
}

void Logger::setFilter(Filter filter, FilterType type, const QString& value)
{
    // Remove existing filter with same criteria
    removeFilter(filter, type, value);
    // Add new filter
    m_filters.emplace_back(filter, type, value);
}

void Logger::clearFilters()
{
    m_filters.clear();
}

void Logger::removeFilter(Filter filter, FilterType type, const QString& value)
{
    m_filters.erase(
        std::remove_if(m_filters.begin(), m_filters.end(),
            [filter, type, value](const LogFilter& f) {
                return f.filter == filter && f.type == type && f.value == value;
            }),
        m_filters.end());
}

void Logger::log(LogLevel level, const QString& message, const QString& fileName, 
                 const QString& functionName, const QString& className, int lineNumber)
{
    if (!shouldLog(level, message, fileName, functionName, className)) {
        return;
    }

    QString formattedMessage = formatMessage(level, message, fileName, functionName, className);
    writeLog(formattedMessage);
    
    // Notify plugins
    notifyPlugins(level, fileName, functionName, lineNumber, message);
}

void Logger::debug(const QString& message, const QString& fileName, 
                   const QString& functionName, const QString& className, int lineNumber)
{
    log(LogLevel::LogLevelDebug, message, fileName, functionName, className, lineNumber);
}

void Logger::info(const QString& message, const QString& fileName, 
                  const QString& functionName, const QString& className, int lineNumber)
{
    log(LogLevel::LogLevelInfo, message, fileName, functionName, className, lineNumber);
}

void Logger::warning(const QString& message, const QString& fileName, 
                     const QString& functionName, const QString& className, int lineNumber)
{
    log(LogLevel::LogLevelWarning, message, fileName, functionName, className, lineNumber);
}

void Logger::error(const QString& message, const QString& fileName, 
                   const QString& functionName, const QString& className, int lineNumber)
{
    log(LogLevel::LogLevelError, message, fileName, functionName, className, lineNumber);
}

void Logger::critical(const QString& message, const QString& fileName, 
                      const QString& functionName, const QString& className, int lineNumber)
{
    log(LogLevel::LogLevelCritical, message, fileName, functionName, className, lineNumber);
}

QString Logger::levelToString(LogLevel level) const
{
    switch (level) {
        case LogLevel::LogLevelDebug: return "DEBUG";
        case LogLevel::LogLevelInfo: return "INFO";
        case LogLevel::LogLevelWarning: return "WARNING";
        case LogLevel::LogLevelError: return "ERROR";
        case LogLevel::LogLevelCritical: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

bool Logger::shouldLog(LogLevel level, const QString& message, const QString& fileName, 
                       const QString& functionName, const QString& className) const
{
    // Check log level
    if (level < m_logLevel) {
        return false;
    }

    // Check filters
    return passesFilters(message, fileName, functionName, className, level);
}

bool Logger::passesFilters(const QString& message, const QString& fileName, 
                           const QString& functionName, const QString& className, LogLevel level) const
{
    if (m_filters.empty()) {
        return true;
    }

    for (const auto& filter : m_filters) {
        QString targetValue;
        switch (filter.filter) {
            case Filter::FileName:
                targetValue = fileName;
                break;
            case Filter::FunctionName:
                targetValue = functionName;
                break;
            case Filter::ClassName:
                targetValue = className;
                break;
            case Filter::Message:
                targetValue = message;
                break;
            case Filter::LogLevel:
                targetValue = levelToString(level);
                break;
        }

        bool matches = false;
        switch (filter.type) {
            case FilterType::Contains:
                matches = targetValue.contains(filter.value, Qt::CaseInsensitive);
                break;
            case FilterType::Equals:
                matches = targetValue.compare(filter.value, Qt::CaseInsensitive) == 0;
                break;
            case FilterType::StartsWith:
                matches = targetValue.startsWith(filter.value, Qt::CaseInsensitive);
                break;
            case FilterType::EndsWith:
                matches = targetValue.endsWith(filter.value, Qt::CaseInsensitive);
                break;
            case FilterType::Regex:
                {
                    QRegularExpression regex(filter.value, QRegularExpression::CaseInsensitiveOption);
                    matches = regex.match(targetValue).hasMatch();
                }
                break;
        }

        if (!matches) {
            return false; // If any filter doesn't match, exclude the log
        }
    }

    return true;
}

void Logger::writeLog(const QString& formattedMessage)
{
    if (m_consoleEnabled) {
        qDebug() << formattedMessage;
    }

    if (m_logFileEnabled && m_logStream) {
        *m_logStream << formattedMessage << Qt::endl;
        m_logStream->flush();
    }
}

void Logger::notifyPlugins(LogLevel level, const QString& fileSource, const QString& functionName, 
                          int lineNumber, const QString& logMsg)
{
    for (IPlugin* plugin : m_plugins) {
        if (plugin) {
            plugin->onLog(level, fileSource, functionName, lineNumber, logMsg);
        }
    }
}

QString Logger::formatMessage(LogLevel level, const QString& message, const QString& fileName, 
                              const QString& functionName, const QString& className) const
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString levelStr = levelToString(level);
    
    QString result = QString("[%1] [%2]").arg(timestamp, levelStr);
    
    if (!className.isEmpty()) {
        result += QString(" [%1]").arg(className);
    }
    
    if (!functionName.isEmpty()) {
        result += QString(" [%1]").arg(functionName);
    }
    
    if (!fileName.isEmpty()) {
        QString shortFileName = fileName;
        int lastSlash = fileName.lastIndexOf('/');
        if (lastSlash != -1) {
            shortFileName = fileName.mid(lastSlash + 1);
        }
        result += QString(" [%1]").arg(shortFileName);
    }
    
    result += QString(" %1").arg(message);
    
    return result;
}

#endif // LOGGER_IMPL

#endif // LOGGER_H
