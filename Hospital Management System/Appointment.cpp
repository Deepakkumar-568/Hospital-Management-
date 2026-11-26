#include "Appointment.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

Appointment::Appointment()
    : m_id(0), m_patientId(0), m_doctorId(0), m_date(""), m_status("Booked"),
      m_patientName(""), m_doctorName("") {}

Appointment::Appointment(int id, int patientId, int doctorId, const QString& date,
                         const QString& status, const QString& patientName, const QString& doctorName)
    : m_id(id), m_patientId(patientId), m_doctorId(doctorId), m_date(date),
      m_status(status), m_patientName(patientName), m_doctorName(doctorName) {}

Appointment::Appointment(int patientId, int doctorId, const QString& date, const QString& status)
    : m_id(0), m_patientId(patientId), m_doctorId(doctorId), m_date(date),
      m_status(status), m_patientName(""), m_doctorName("") {}

// Getters
int Appointment::getId() const { return m_id; }
int Appointment::getPatientId() const { return m_patientId; }
int Appointment::getDoctorId() const { return m_doctorId; }
QString Appointment::getDate() const { return m_date; }
QString Appointment::getStatus() const { return m_status; }
QString Appointment::getPatientName() const { return m_patientName; }
QString Appointment::getDoctorName() const { return m_doctorName; }

// Setters
void Appointment::setId(int id) { m_id = id; }
void Appointment::setPatientId(int patientId) { m_patientId = patientId; }
void Appointment::setDoctorId(int doctorId) { m_doctorId = doctorId; }
void Appointment::setDate(const QString& date) { m_date = date; }
void Appointment::setStatus(const QString& status) { m_status = status; }
void Appointment::setPatientName(const QString& name) { m_patientName = name; }
void Appointment::setDoctorName(const QString& name) { m_doctorName = name; }

// =====================================================================
// Database Operations
// =====================================================================

bool Appointment::book(const Appointment& appt, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("INSERT INTO appointments (patient_id, doctor_id, appointment_date, status) "
                  "VALUES (:patient_id, :doctor_id, :appointment_date, :status)");
    query.bindValue(":patient_id", appt.getPatientId());
    query.bindValue(":doctor_id", appt.getDoctorId());
    query.bindValue(":appointment_date", appt.getDate());
    query.bindValue(":status", appt.getStatus());

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to book appointment:" << errorMsg;
        return false;
    }
    return true;
}

bool Appointment::cancel(int appointmentId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("UPDATE appointments SET status = 'Cancelled' WHERE appointment_id = :id");
    query.bindValue(":id", appointmentId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to cancel appointment:" << errorMsg;
        return false;
    }
    return true;
}

bool Appointment::remove(int appointmentId, QString& errorMsg) {
    QSqlQuery query;
    query.prepare("DELETE FROM appointments WHERE appointment_id = :id");
    query.bindValue(":id", appointmentId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to delete appointment:" << errorMsg;
        return false;
    }
    return true;
}

std::vector<Appointment> Appointment::getAll(QString& errorMsg) {
    std::vector<Appointment> list;
    QSqlQuery query("SELECT a.appointment_id, a.patient_id, a.doctor_id, a.appointment_date, "
                    "a.status, COALESCE(p.name, 'Unknown') AS patient_name, "
                    "COALESCE(d.name, 'Unknown') AS doctor_name "
                    "FROM appointments a "
                    "LEFT JOIN patients p ON a.patient_id = p.patient_id "
                    "LEFT JOIN doctors d ON a.doctor_id = d.doctor_id "
                    "ORDER BY a.appointment_id ASC");

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to fetch appointments:" << errorMsg;
        return list;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        int patientId = query.value(1).toInt();
        int doctorId = query.value(2).toInt();
        QString date = query.value(3).toString();
        QString status = query.value(4).toString();
        QString patientName = query.value(5).toString();
        QString doctorName = query.value(6).toString();

        list.emplace_back(id, patientId, doctorId, date, status, patientName, doctorName);
    }
    return list;
}

std::vector<Appointment> Appointment::getByPatientId(int patientId, QString& errorMsg) {
    std::vector<Appointment> list;
    QSqlQuery query;
    query.prepare("SELECT a.appointment_id, a.patient_id, a.doctor_id, a.appointment_date, "
                  "a.status, COALESCE(p.name, 'Unknown') AS patient_name, "
                  "COALESCE(d.name, 'Unknown') AS doctor_name "
                  "FROM appointments a "
                  "LEFT JOIN patients p ON a.patient_id = p.patient_id "
                  "LEFT JOIN doctors d ON a.doctor_id = d.doctor_id "
                  "WHERE a.patient_id = :pid "
                  "ORDER BY a.appointment_id ASC");
    query.bindValue(":pid", patientId);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        qWarning() << "Failed to query appointments by patient ID:" << errorMsg;
        return list;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        int pId = query.value(1).toInt();
        int dId = query.value(2).toInt();
        QString date = query.value(3).toString();
        QString status = query.value(4).toString();
        QString patientName = query.value(5).toString();
        QString doctorName = query.value(6).toString();

        list.emplace_back(id, pId, dId, date, status, patientName, doctorName);
    }
    return list;
}
