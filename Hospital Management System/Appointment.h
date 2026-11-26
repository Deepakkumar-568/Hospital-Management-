#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <QString>
#include <vector>
#include <optional>

/**
 * @brief Represents an Appointment entity and handles Appointment-related MySQL operations.
 * 
 * Fields:
 * - Appointment ID (auto-incremented)
 * - Patient ID (Foreign key)
 * - Doctor ID (Foreign key)
 * - Appointment Date (YYYY-MM-DD)
 * - Status ("Booked" or "Cancelled")
 * - Helper fields: Patient Name and Doctor Name (populated via JOIN queries)
 */
class Appointment {
public:
    // Constructors
    Appointment();
    Appointment(int id, int patientId, int doctorId, const QString& date,
                const QString& status, const QString& patientName = "", const QString& doctorName = "");
    Appointment(int patientId, int doctorId, const QString& date, const QString& status = "Booked");

    // Getters
    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    QString getDate() const;
    QString getStatus() const;
    QString getPatientName() const;
    QString getDoctorName() const;

    // Setters
    void setId(int id);
    void setPatientId(int patientId);
    void setDoctorId(int doctorId);
    void setDate(const QString& date);
    void setStatus(const QString& status);
    void setPatientName(const QString& name);
    void setDoctorName(const QString& name);

    // Database Operations using Qt SQL (QMYSQL)
    static bool book(const Appointment& appt, QString& errorMsg);
    static bool cancel(int appointmentId, QString& errorMsg);
    static bool remove(int appointmentId, QString& errorMsg);
    static std::vector<Appointment> getAll(QString& errorMsg);
    static std::vector<Appointment> getByPatientId(int patientId, QString& errorMsg);

private:
    int m_id;
    int m_patientId;
    int m_doctorId;
    QString m_date;
    QString m_status;
    QString m_patientName;
    QString m_doctorName;
};

#endif // APPOINTMENT_H
