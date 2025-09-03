#ifndef LOGSDB_H
#define LOGSDB_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QString>
#include <QDir>
#include <QStandardPaths>
#include <QDebug>

#include "../logger.h"

class LogsDB : public IPlugin
{
public:
    explicit LogsDB(const QString& dbPath = QString());
    ~LogsDB();

    bool initialize();
    void close();
    bool isInitialized() const { return m_initialized; }
    
    // Plugin interface implementation
    void onLog(LogLevel level, const QString& fileSource, const QString& functionName, 
               int lineNumber, const QString& logMsg) override;

    // Database operations
    QList<QString> getLogs(LogLevel minLevel = LogLevel::LogLevelDebug, int limit = 100);
    QList<QString> getLogsByClass(const QString& className, int limit = 100);
    QList<QString> getLogsByFunction(const QString& functionName, int limit = 100);
    QList<QString> getLogsByFile(const QString& fileName, int limit = 100);
    void clearLogs();
    int getLogCount();
    
    // Statistics
    struct LogStats {
        int debugCount = 0;
        int infoCount = 0;
        int warningCount = 0;
        int errorCount = 0;
        int criticalCount = 0;
        int totalCount = 0;
    };
    LogStats getLogStats();

private:
    bool createTables();
    QString levelToString(LogLevel level) const;
    QString getDefaultDbPath() const;
    
    QSqlDatabase m_database;
    QString m_dbPath;
    bool m_initialized;
};

#endif // LOGSDB_H
