#include "Patient.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

Patient::Patient()
    : m_id(0), m_name(""), m_age(0), m_gender(""), m_phone(""), m_disease("") {}

Patient::Patient(int id, const QString& name, int age, const QString& gender,
                 const QString& phone, const QString& disease)
    : m_id(id), m_name(name), m_age(age), m_gender(gender), m_phone(phone), m_disease(disease) {}

Patient::Patient(const QString& name, int age, const QString& gender,
                 const QString& phone, const QString& disease)
    : m_id(0), m_name(name), m_age(age), m_gender(gender), m_phone(phone), m_disease(disease) {}

// Getters
int Patient::getId() const { return m_id; }
QString Patient::getName() const { return m_name; }
int Patient::getAge() const { return m_age; }
QString Patient::getGender() const { return m_gender; }
QString Patient::getPhone() const { return m_phone; }
QString Patient::getDisease() const { return m_disease; }

// Setters
void Patient::setId(int id) { m_id = id; }
void Patient::setName(const QString& name) { m_name = name; }
void Patient::setAge(int age) { m_age = age; }
void Patient::setGender(const QString& gender) { m_gender = gender; }
void Patient::setPhone(const QString& phone) { m_phone = phone; }
void Patient::setDisease(const QString& disease) { m_disease = disease; }

// =====================================================================
// Database CRUD Operations
// =====================================================================

bool Patient::add(const Patient& patient, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("INSERT INTO patients (name, age, gender, phone, disease) "
                  "VALUES (:name, :age, :gender, :phone, :disease)");
    query.bindValue(":name", patient.getName());
    query.bindValue(":age", patient.getAge());
    query.bindValue(":gender", patient.getGender());
    query.bindValue(":phone", patient.getPhone());
    query.bindValue(":disease", patient.getDisease());

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to insert patient:" << errorMsg;
        return false;
    }
    return true;
}

bool Patient::update(const Patient& patient, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("UPDATE patients SET name = :name, age = :age, gender = :gender, "
                  "phone = :phone, disease = :disease WHERE patient_id = :id");
    query.bindValue(":name", patient.getName());
    query.bindValue(":age", patient.getAge());
    query.bindValue(":gender", patient.getGender());
    query.bindValue(":phone", patient.getPhone());
    query.bindValue(":disease", patient.getDisease());
    query.bindValue(":id", patient.getId());

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to update patient:" << errorMsg;
        return false;
    }
    return true;
}

bool Patient::remove(int patientId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("DELETE FROM patients WHERE patient_id = :id");
    query.bindValue(":id", patientId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to delete patient:" << errorMsg;
        return false;
    }
    return true;
}

std::vector<Patient> Patient::getAll(QString& errorMsg) {
    std::vector<Patient> list;
    QSqlQuery query("SELECT patient_id, name, age, gender, phone, disease "
                    "FROM patients ORDER BY patient_id ASC");

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to fetch patients:" << errorMsg;
        return list;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        int age = query.value(2).toInt();
        QString gender = query.value(3).toString();
        QString phone = query.value(4).toString();
        QString disease = query.value(5).toString();

        list.emplace_back(id, name, age, gender, phone, disease);
    }
    return list;
}

std::optional<Patient> Patient::getById(int patientId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("SELECT patient_id, name, age, gender, phone, disease "
                  "FROM patients WHERE patient_id = :id");
    query.bindValue(":id", patientId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to query patient by ID:" << errorMsg;
        return std::nullopt;
    }

    if (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        int age = query.value(2).toInt();
        QString gender = query.value(3).toString();
        QString phone = query.value(4).toString();
        QString disease = query.value(5).toString();

        return Patient(id, name, age, gender, phone, disease);
    }

    return std::nullopt;
}
