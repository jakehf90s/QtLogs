#include "LogsDB.h"

LogsDB::LogsDB(const QString& dbPath)
    : m_dbPath(dbPath.isEmpty() ? getDefaultDbPath() : dbPath)
    , m_initialized(false)
{
    initialize();
}

LogsDB::~LogsDB()
{
    close();
}

bool LogsDB::initialize()
{
    if (m_initialized) {
        return true;
    }

    // Create directory if it doesn't exist
    QDir dbDir = QFileInfo(m_dbPath).absoluteDir();
    if (!dbDir.exists()) {
        if (!dbDir.mkpath(".")) {
            qWarning() << "Failed to create database directory:" << dbDir.absolutePath();
            return false;
        }
    }

    // Set up database connection
    m_database = QSqlDatabase::addDatabase("QSQLITE", "LogsDB");
    m_database.setDatabaseName(m_dbPath);

    if (!m_database.open()) {
        qWarning() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }

    // Create tables
    if (!createTables()) {
        qWarning() << "Failed to create database tables";
        m_database.close();
        return false;
    }

    m_initialized = true;
    qDebug() << "LogsDB initialized successfully with database:" << m_dbPath;
    return true;
}

void LogsDB::close()
{
    if (m_initialized && m_database.isOpen()) {
        m_database.close();
        m_initialized = false;
        qDebug() << "LogsDB closed";
    }
}

void LogsDB::onLog(LogLevel level, const QString& fileSource, const QString& functionName, 
                   int lineNumber, const QString& logMsg)
{
    if (!m_initialized || !m_database.isOpen()) {
        return;
    }

    QSqlQuery query(m_database);
    query.prepare("INSERT INTO logs (timestamp, level, file_source, function_name, line_number, message) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    
    query.addBindValue(QDateTime::currentDateTime());
    query.addBindValue(static_cast<int>(level));
    query.addBindValue(fileSource);
    query.addBindValue(functionName);
    query.addBindValue(lineNumber);
    query.addBindValue(logMsg);

    if (!query.exec()) {
        qWarning() << "Failed to insert log into database:" << query.lastError().text();
    }
}

QList<QString> LogsDB::getLogs(LogLevel minLevel, int limit)
{
    QList<QString> logs;
    if (!m_initialized || !m_database.isOpen()) {
        return logs;
    }

    QSqlQuery query(m_database);
    query.prepare("SELECT timestamp, level, file_source, function_name, line_number, message "
                  "FROM logs WHERE level >= ? ORDER BY timestamp DESC LIMIT ?");
    query.addBindValue(static_cast<int>(minLevel));
    query.addBindValue(limit);

    if (!query.exec()) {
        qWarning() << "Failed to query logs:" << query.lastError().text();
        return logs;
    }

    while (query.next()) {
        QDateTime timestamp = query.value(0).toDateTime();
        LogLevel level = static_cast<LogLevel>(query.value(1).toInt());
        QString fileSource = query.value(2).toString();
        QString functionName = query.value(3).toString();
        int lineNumber = query.value(4).toInt();
        QString message = query.value(5).toString();

        QString logEntry = QString("[%1] [%2] [%3:%4] [%5] %6")
                          .arg(timestamp.toString("yyyy-MM-dd hh:mm:ss.zzz"))
                          .arg(levelToString(level))
                          .arg(fileSource)
                          .arg(lineNumber)
                          .arg(functionName)
                          .arg(message);
        
        logs.append(logEntry);
    }

    return logs;
}

QList<QString> LogsDB::getLogsByClass(const QString& className, int limit)
{
    QList<QString> logs;
    if (!m_initialized || !m_database.isOpen()) {
        return logs;
    }

    QSqlQuery query(m_database);
    query.prepare("SELECT timestamp, level, file_source, function_name, line_number, message "
                  "FROM logs WHERE file_source LIKE ? ORDER BY timestamp DESC LIMIT ?");
    query.addBindValue("%" + className + "%");
    query.addBindValue(limit);

    if (!query.exec()) {
        qWarning() << "Failed to query logs by class:" << query.lastError().text();
        return logs;
    }

    while (query.next()) {
        QDateTime timestamp = query.value(0).toDateTime();
        LogLevel level = static_cast<LogLevel>(query.value(1).toInt());
        QString fileSource = query.value(2).toString();
        QString functionName = query.value(3).toString();
        int lineNumber = query.value(4).toInt();
        QString message = query.value(5).toString();

        QString logEntry = QString("[%1] [%2] [%3:%4] [%5] %6")
                          .arg(timestamp.toString("yyyy-MM-dd hh:mm:ss.zzz"))
                          .arg(levelToString(level))
                          .arg(fileSource)
                          .arg(lineNumber)
                          .arg(functionName)
                          .arg(message);
        
        logs.append(logEntry);
    }

    return logs;
}

QList<QString> LogsDB::getLogsByFunction(const QString& functionName, int limit)
{
    QList<QString> logs;
    if (!m_initialized || !m_database.isOpen()) {
        return logs;
    }

    QSqlQuery query(m_database);
    query.prepare("SELECT timestamp, level, file_source, function_name, line_number, message "
                  "FROM logs WHERE function_name = ? ORDER BY timestamp DESC LIMIT ?");
    query.addBindValue(functionName);
    query.addBindValue(limit);

    if (!query.exec()) {
        qWarning() << "Failed to query logs by function:" << query.lastError().text();
        return logs;
    }

    while (query.next()) {
        QDateTime timestamp = query.value(0).toDateTime();
        LogLevel level = static_cast<LogLevel>(query.value(1).toInt());
        QString fileSource = query.value(2).toString();
        QString funcName = query.value(3).toString();
        int lineNumber = query.value(4).toInt();
        QString message = query.value(5).toString();

        QString logEntry = QString("[%1] [%2] [%3:%4] [%5] %6")
                          .arg(timestamp.toString("yyyy-MM-dd hh:mm:ss.zzz"))
                          .arg(levelToString(level))
                          .arg(fileSource)
                          .arg(lineNumber)
                          .arg(funcName)
                          .arg(message);
        
        logs.append(logEntry);
    }

    return logs;
}

QList<QString> LogsDB::getLogsByFile(const QString& fileName, int limit)
{
    QList<QString> logs;
    if (!m_initialized || !m_database.isOpen()) {
        return logs;
    }

    QSqlQuery query(m_database);
    query.prepare("SELECT timestamp, level, file_source, function_name, line_number, message "
                  "FROM logs WHERE file_source LIKE ? ORDER BY timestamp DESC LIMIT ?");
    query.addBindValue("%" + fileName + "%");
    query.addBindValue(limit);

    if (!query.exec()) {
        qWarning() << "Failed to query logs by file:" << query.lastError().text();
        return logs;
    }

    while (query.next()) {
        QDateTime timestamp = query.value(0).toDateTime();
        LogLevel level = static_cast<LogLevel>(query.value(1).toInt());
        QString fileSource = query.value(2).toString();
        QString functionName = query.value(3).toString();
        int lineNumber = query.value(4).toInt();
        QString message = query.value(5).toString();

        QString logEntry = QString("[%1] [%2] [%3:%4] [%5] %6")
                          .arg(timestamp.toString("yyyy-MM-dd hh:mm:ss.zzz"))
                          .arg(levelToString(level))
                          .arg(fileSource)
                          .arg(lineNumber)
                          .arg(functionName)
                          .arg(message);
        
        logs.append(logEntry);
    }

    return logs;
}

void LogsDB::clearLogs()
{
    if (!m_initialized || !m_database.isOpen()) {
        return;
    }

    QSqlQuery query(m_database);
    if (!query.exec("DELETE FROM logs")) {
        qWarning() << "Failed to clear logs:" << query.lastError().text();
    } else {
        qDebug() << "Logs cleared from database";
    }
}

int LogsDB::getLogCount()
{
    if (!m_initialized || !m_database.isOpen()) {
        return 0;
    }

    QSqlQuery query(m_database);
    if (!query.exec("SELECT COUNT(*) FROM logs")) {
        qWarning() << "Failed to get log count:" << query.lastError().text();
        return 0;
    }

    if (query.next()) {
        return query.value(0).toInt();
    }

    return 0;
}

LogsDB::LogStats LogsDB::getLogStats()
{
    LogStats stats;
    if (!m_initialized || !m_database.isOpen()) {
        return stats;
    }

    QSqlQuery query(m_database);
    if (!query.exec("SELECT level, COUNT(*) FROM logs GROUP BY level")) {
        qWarning() << "Failed to get log stats:" << query.lastError().text();
        return stats;
    }

    while (query.next()) {
        LogLevel level = static_cast<LogLevel>(query.value(0).toInt());
        int count = query.value(1).toInt();
        
        switch (level) {
            case LogLevel::LogLevelDebug:
                stats.debugCount = count;
                break;
            case LogLevel::LogLevelInfo:
                stats.infoCount = count;
                break;
            case LogLevel::LogLevelWarning:
                stats.warningCount = count;
                break;
            case LogLevel::LogLevelError:
                stats.errorCount = count;
                break;
            case LogLevel::LogLevelCritical:
                stats.criticalCount = count;
                break;
        }
        stats.totalCount += count;
    }

    return stats;
}

bool LogsDB::createTables()
{
    QSqlQuery query(m_database);
    
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            timestamp DATETIME NOT NULL,
            level INTEGER NOT NULL,
            file_source TEXT,
            function_name TEXT,
            line_number INTEGER,
            message TEXT NOT NULL
        )
    )";

    if (!query.exec(createTableSQL)) {
        qWarning() << "Failed to create logs table:" << query.lastError().text();
        return false;
    }

    // Create index for better performance
    QString createIndexSQL = "CREATE INDEX IF NOT EXISTS idx_logs_timestamp ON logs(timestamp)";
    if (!query.exec(createIndexSQL)) {
        qWarning() << "Failed to create timestamp index:" << query.lastError().text();
        return false;
    }

    QString createLevelIndexSQL = "CREATE INDEX IF NOT EXISTS idx_logs_level ON logs(level)";
    if (!query.exec(createLevelIndexSQL)) {
        qWarning() << "Failed to create level index:" << query.lastError().text();
        return false;
    }

    return true;
}

QString LogsDB::levelToString(LogLevel level) const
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

QString LogsDB::getDefaultDbPath() const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath);
    return dataPath + "/logs.db";
}


