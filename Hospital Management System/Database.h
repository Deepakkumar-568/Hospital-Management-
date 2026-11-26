#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

/**
 * @brief The Database class manages the MySQL connection using Qt SQL (QMYSQL).
 * 
 * Provides static methods for establishing connections, executing COUNT queries,
 * and querying connection status. Designed to be simple and beginner-friendly.
 */
class Database {
public:
    // Initialize or reconnect to MySQL database with the specified parameters
    static bool connect(const QString& host = "localhost",
                        int port = 3306,
                        const QString& dbName = "hospital_management",
                        const QString& user = "root",
                        const QString& password = "");

    // Close the current database connection
    static void disconnect();

    // Check if MySQL connection is currently open
    static bool isConnected();

    // Retrieve the active QSqlDatabase instance
    static QSqlDatabase getDatabase();

    // Get the last error message from the database driver
    static QString getLastError();

    // Current connection details (for UI display / settings)
    static QString getHost();
    static int getPort();
    static QString getDatabaseName();
    static QString getUsername();

    // Dashboard Statistics (COUNT queries)
    static int getTotalPatients();
    static int getTotalDoctors();
    static int getTotalAppointments();

private:
    static QString s_host;
    static int s_port;
    static QString s_dbName;
    static QString s_user;
    static QString s_password;
    static QString s_lastError;
};

#endif // DATABASE_H
