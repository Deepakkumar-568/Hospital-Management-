#include "Database.h"
#include <QDebug>
#include <QStringList>

// Static member variable definitions
QString Database::s_host = "localhost";
int Database::s_port = 3306;
QString Database::s_dbName = "hospital_management";
QString Database::s_user = "root";
QString Database::s_password = "";
QString Database::s_lastError = "";

bool Database::connect(const QString& host, int port, const QString& dbName, 
                       const QString& user, const QString& password) {
    s_host = host;
    s_port = port;
    s_dbName = dbName;
    s_user = user;
    s_password = password;
    s_lastError.clear();

    // Check if QMYSQL driver is supported by the current Qt installation
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        QStringList available = QSqlDatabase::drivers();
        s_lastError = QString("QMYSQL driver is not available.\nAvailable drivers: %1\n\n"
                              "Please ensure MySQL client libraries and Qt QMYSQL plugin are installed.")
                              .arg(available.join(", "));
        qWarning() << s_lastError;
        return false;
    }

    QSqlDatabase db;
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        if (db.isOpen()) {
            db.close();
        }
    } else {
        db = QSqlDatabase::addDatabase("QMYSQL");
    }

    db.setHostName(s_host);
    db.setPort(s_port);
    db.setDatabaseName(s_dbName);
    db.setUserName(s_user);
    db.setPassword(s_password);

    if (!db.open()) {
        s_lastError = db.lastError().text();
        qWarning() << "Database Connection Failed:" << s_lastError;
        return false;
    }

    qInfo() << "Successfully connected to MySQL database:" << s_dbName;
    return true;
}

void Database::disconnect() {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        if (db.isOpen()) {
            db.close();
        }
    }
}

bool Database::isConnected() {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        return QSqlDatabase::database(QSqlDatabase::defaultConnection).isOpen();
    }
    return false;
}

QSqlDatabase Database::getDatabase() {
    return QSqlDatabase::database(QSqlDatabase::defaultConnection);
}

QString Database::getLastError() {
    return s_lastError;
}

QString Database::getHost() { return s_host; }
int Database::getPort() { return s_port; }
QString Database::getDatabaseName() { return s_dbName; }
QString Database::getUsername() { return s_user; }

int Database::getTotalPatients() {
    if (!isConnected()) return 0;
    QSqlQuery query("SELECT COUNT(*) FROM patients");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int Database::getTotalDoctors() {
    if (!isConnected()) return 0;
    QSqlQuery query("SELECT COUNT(*) FROM doctors");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int Database::getTotalAppointments() {
    if (!isConnected()) return 0;
    QSqlQuery query("SELECT COUNT(*) FROM appointments");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}
