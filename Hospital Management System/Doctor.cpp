#include "Doctor.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

Doctor::Doctor()
    : m_id(0), m_name(""), m_specialization(""), m_phone("") {}

Doctor::Doctor(int id, const QString& name, const QString& specialization, const QString& phone)
    : m_id(id), m_name(name), m_specialization(specialization), m_phone(phone) {}

Doctor::Doctor(const QString& name, const QString& specialization, const QString& phone)
    : m_id(0), m_name(name), m_specialization(specialization), m_phone(phone) {}

// Getters
int Doctor::getId() const { return m_id; }
QString Doctor::getName() const { return m_name; }
QString Doctor::getSpecialization() const { return m_specialization; }
QString Doctor::getPhone() const { return m_phone; }

// Setters
void Doctor::setId(int id) { m_id = id; }
void Doctor::setName(const QString& name) { m_name = name; }
void Doctor::setSpecialization(const QString& specialization) { m_specialization = specialization; }
void Doctor::setPhone(const QString& phone) { m_phone = phone; }

// =====================================================================
// Database CRUD Operations
// =====================================================================

bool Doctor::add(const Doctor& doctor, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("INSERT INTO doctors (name, specialization, phone) "
                  "VALUES (:name, :specialization, :phone)");
    query.bindValue(":name", doctor.getName());
    query.bindValue(":specialization", doctor.getSpecialization());
    query.bindValue(":phone", doctor.getPhone());

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to insert doctor:" << errorMsg;
        return false;
    }
    return true;
}

bool Doctor::remove(int doctorId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("DELETE FROM doctors WHERE doctor_id = :id");
    query.bindValue(":id", doctorId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to delete doctor:" << errorMsg;
        return false;
    }
    return true;
}

std::vector<Doctor> Doctor::getAll(QString& errorMsg) {
    std::vector<Doctor> list;
    QSqlQuery query("SELECT doctor_id, name, specialization, phone "
                    "FROM doctors ORDER BY doctor_id ASC");

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to fetch doctors:" << errorMsg;
        return list;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString specialization = query.value(2).toString();
        QString phone = query.value(3).toString();

        list.emplace_back(id, name, specialization, phone);
    }
    return list;
}

std::optional<Doctor> Doctor::getById(int doctorId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("SELECT doctor_id, name, specialization, phone "
                  "FROM doctors WHERE doctor_id = :id");
    query.bindValue(":id", doctorId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to query doctor by ID:" << errorMsg;
        return std::nullopt;
    }

    if (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString specialization = query.value(2).toString();
        QString phone = query.value(3).toString();

        return Doctor(id, name, specialization, phone);
    }

    return std::nullopt;
}
