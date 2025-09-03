#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QThread>
#include <QDebug>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QScrollArea>

// Define LOGGER_IMPL in exactly one source file
#define LOGGER_IMPL
#include "../logger.h"
#include "LogsDB.h"

class SampleClass {
public:
    SampleClass(Logger* logger) : m_logger(logger) {}
    
    void doSomething() {
        m_logger->info("SampleClass is doing something", __FILE__, __FUNCTION__, "SampleClass");
        m_logger->warning("This is a warning from SampleClass", __FILE__, __FUNCTION__, "SampleClass");
    }
    
    void doError() {
        m_logger->error("An error occurred in SampleClass", __FILE__, __FUNCTION__, "SampleClass");
    }

private:
    Logger* m_logger;
};

class MainWindow : public QWidget {

public:
    MainWindow(Logger* logger, QWidget* parent = nullptr) 
        : QWidget(parent), m_logger(logger) {
        setupUI();
        m_sampleClass = std::make_unique<SampleClass>(logger);
        m_logsDB = std::make_unique<LogsDB>("example_logs.db");
        m_logger->attachPlugin(m_logsDB.get());
    }

private slots:
    void onInfoClicked() {
        m_logger->info("Info button clicked", __FILE__, __FUNCTION__, "MainWindow");
        m_sampleClass->doSomething();
    }
    
    void onWarningClicked() {
        m_logger->warning("Warning button clicked", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onErrorClicked() {
        m_logger->error("Error button clicked", __FILE__, __FUNCTION__, "MainWindow");
        m_sampleClass->doError();
    }
    
    void onFilterDemoClicked() {
        m_logger->info("=== Filter Demo Started ===", __FILE__, __FUNCTION__, "MainWindow");
        
        // Clear existing filters
        m_logger->clearFilters();
        
        // Log some messages
        m_logger->info("This message should appear", __FILE__, __FUNCTION__, "MainWindow");
        m_logger->info("This message should also appear", __FILE__, __FUNCTION__, "SampleClass");
        
        // Add filter to only show MainWindow messages
        m_logger->setFilter(Filter::ClassName, FilterType::Equals, "MainWindow");
        m_logger->info("Only MainWindow messages now", __FILE__, __FUNCTION__, "MainWindow");
        m_logger->info("This SampleClass message should be filtered out", __FILE__, __FUNCTION__, "SampleClass");
        
        // Change filter to show messages containing "button"
        m_logger->clearFilters();
        m_logger->setFilter(Filter::Message, FilterType::Contains, "button");
        m_logger->info("This message contains 'button'", __FILE__, __FUNCTION__, "MainWindow");
        m_logger->info("This message does not contain button", __FILE__, __FUNCTION__, "MainWindow");
        
        // Regex filter example
        m_logger->clearFilters();
        m_logger->setFilter(Filter::Message, FilterType::Regex, ".*[Dd]emo.*");
        m_logger->info("This is a demo message", __FILE__, __FUNCTION__, "MainWindow");
        m_logger->info("This is not a demo", __FILE__, __FUNCTION__, "MainWindow");
        
        m_logger->info("=== Filter Demo Ended ===", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onMacroDemoClicked() {
        // Force a warning message first to test if the handler is being called
        m_logger->warning("=== Macro Demo Button Clicked ===", __FILE__, __FUNCTION__, "MainWindow");
        
        // Note: Macros work best in main() or global scope where 'logger' variable exists
        // In class methods, use the logger instance directly
        m_logger->debug("This is a debug message (using instance directly)");
        m_logger->info("This is an info message (using instance directly)");
        m_logger->warning("This is a warning message (using instance directly)");
        m_logger->error("This is an error message (using instance directly)");
        m_logger->critical("This is a critical message (using instance directly)");
        
        // Test with explicit parameters to see if that helps
        m_logger->error("Explicit error test", __FILE__, __FUNCTION__, "MainWindow");
        m_logger->critical("Explicit critical test", __FILE__, __FUNCTION__, "MainWindow");
        
        m_logger->warning("=== Macro Demo Ended ===", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onLogLevelDemoClicked() {
        m_logger->info("=== Log Level Demo Started ===", __FILE__, __FUNCTION__, "MainWindow");
        
        // Show current log level
        m_logger->info(QString("Current log level: %1").arg(static_cast<int>(m_logger->getLogLevel())), 
                      __FILE__, __FUNCTION__, "MainWindow");
        
        // Try all log levels
        m_logger->debug("Debug message (might not show depending on log level)");
        m_logger->info("Info message");
        m_logger->warning("Warning message");
        m_logger->error("Error message");
        m_logger->critical("Critical message");
        
        // Change to debug level
        m_logger->setLogLevel(LogLevel::LogLevelDebug);
        m_logger->info("Changed log level to DEBUG - now debug messages will show");
        m_logger->debug("This debug message should now appear");
        
        // Change back to warning level
        m_logger->setLogLevel(LogLevel::LogLevelWarning);
        m_logger->warning("Changed log level back to WARNING");
        m_logger->debug("This debug message should not appear");
        
        m_logger->info("=== Log Level Demo Ended ===", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onDatabaseDemoClicked() {
        m_logger->info("=== Database Demo Started ===", __FILE__, __FUNCTION__, "MainWindow");
        
        // Generate some test logs
        m_logger->debug("Database demo debug message", __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        m_logger->info("Database demo info message", __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        m_logger->warning("Database demo warning message", __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        m_logger->error("Database demo error message", __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        m_logger->critical("Database demo critical message", __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        
        // Show database statistics
        auto stats = m_logsDB->getLogStats();
        m_logger->info(QString("Database stats - Total: %1, Debug: %2, Info: %3, Warning: %4, Error: %5, Critical: %6")
                      .arg(stats.totalCount)
                      .arg(stats.debugCount)
                      .arg(stats.infoCount)
                      .arg(stats.warningCount)
                      .arg(stats.errorCount)
                      .arg(stats.criticalCount), __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        
        // Show recent logs from database
        auto recentLogs = m_logsDB->getLogs(LogLevel::LogLevelInfo, 5);
        m_logger->info(QString("Recent logs from database (%1 entries):").arg(recentLogs.size()), __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        for (const auto& log : recentLogs) {
            m_logger->info("DB: " + log, __FILE__, __FUNCTION__, "MainWindow", __LINE__);
        }
        
        m_logger->info("=== Database Demo Ended ===", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onClearDatabaseClicked() {
        m_logsDB->clearLogs();
        m_logger->info("Database cleared", __FILE__, __FUNCTION__, "MainWindow");
    }
    
    void onQtLoggingDemoClicked() {
        m_logger->info("=== Qt Logging Demo Started ===", __FILE__, __FUNCTION__, "MainWindow");
        
        // These Qt logging calls will be captured by our message handler
        qDebug() << "This is a qDebug message from MainWindow";
        qInfo() << "This is a qInfo message from MainWindow";
        qWarning() << "This is a qWarning message from MainWindow";
        qCritical() << "This is a qCritical message from MainWindow";
        
        m_logger->info("=== Qt Logging Demo Ended ===", __FILE__, __FUNCTION__, "MainWindow");
    }

private:
    void setupUI() {
        setWindowTitle("QLogger Example with Plugin System");
        setFixedSize(400, 650);
        
        QVBoxLayout* layout = new QVBoxLayout(this);
        
        QLabel* title = new QLabel("QLogger Example Application");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("font-size: 16px; font-weight: bold; margin: 10px;");
        layout->addWidget(title);
        
        QPushButton* infoBtn = new QPushButton("Log Info Message");
        QPushButton* warningBtn = new QPushButton("Log Warning Message");
        QPushButton* errorBtn = new QPushButton("Log Error Message");
        QPushButton* filterBtn = new QPushButton("Filter Demo");
        QPushButton* macroBtn = new QPushButton("Macro Demo");
        QPushButton* levelBtn = new QPushButton("Log Level Demo");
        QPushButton* dbBtn = new QPushButton("Database Demo");
        QPushButton* clearDbBtn = new QPushButton("Clear Database");
        QPushButton* qtLogBtn = new QPushButton("Qt Logging Demo");
        
        connect(infoBtn, &QPushButton::clicked, this, &MainWindow::onInfoClicked);
        connect(warningBtn, &QPushButton::clicked, this, &MainWindow::onWarningClicked);
        connect(errorBtn, &QPushButton::clicked, this, &MainWindow::onErrorClicked);
        connect(filterBtn, &QPushButton::clicked, this, &MainWindow::onFilterDemoClicked);
        connect(macroBtn, &QPushButton::clicked, this, &MainWindow::onMacroDemoClicked);
        connect(levelBtn, &QPushButton::clicked, this, &MainWindow::onLogLevelDemoClicked);
        connect(dbBtn, &QPushButton::clicked, this, &MainWindow::onDatabaseDemoClicked);
        connect(clearDbBtn, &QPushButton::clicked, this, &MainWindow::onClearDatabaseClicked);
        connect(qtLogBtn, &QPushButton::clicked, this, &MainWindow::onQtLoggingDemoClicked);
        
        layout->addWidget(infoBtn);
        layout->addWidget(warningBtn);
        layout->addWidget(errorBtn);
        layout->addWidget(filterBtn);
        layout->addWidget(macroBtn);
        layout->addWidget(levelBtn);
        layout->addWidget(dbBtn);
        layout->addWidget(clearDbBtn);
        layout->addWidget(qtLogBtn);
        
        QLabel* info = new QLabel("Check the console output, 'example.log' file, and 'example_logs.db' database for log messages.");
        info->setWordWrap(true);
        info->setStyleSheet("color: gray; font-size: 12px; margin: 10px;");
        layout->addWidget(info);
    }

private:
    Logger* m_logger;
    std::unique_ptr<SampleClass> m_sampleClass;
    std::unique_ptr<LogsDB> m_logsDB;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Create logger with different configurations
    // Method 1: Step by step configuration
    auto* logger = new Logger();
    logger->setLogLevel(LogLevel::LogLevelInfo);
    logger->enableConsoleOutput(); // enabled by default
    logger->enableLogFile("example.log");
    logger->registerApp(&app);
    
    // Method 2: Constructor with parameters (commented out for demo)
    // auto* logger = new Logger(LogLevel::LogLevelWarning, true, "example.log");
    // logger->registerApp(&app);
    
    logger->info("Application started", __FILE__, __FUNCTION__);
    
    // Demonstrate convenience macros in main() scope
    LOG_INFO("This is using the LOG_INFO macro");
    LOG_WARNING("This is using the LOG_WARNING macro");
    
    // Now all Qt logging (qDebug, qWarning, etc.) will go through our logger
    qDebug() << "This qDebug message will be captured by our logger";
    qInfo() << "This qInfo message will be captured by our logger";
    qWarning() << "This qWarning message will be captured by our logger";
    
    MainWindow window(logger);
    window.show();
    
    logger->info("Main window shown", __FILE__, __FUNCTION__);
    
    int result = app.exec();
    
    logger->info("Application exiting", __FILE__, __FUNCTION__);
    delete logger;
    
    return result;
}



