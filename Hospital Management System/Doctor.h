#ifndef DOCTOR_H
#define DOCTOR_H

#include <QString>
#include <vector>
#include <optional>

/**
 * @brief Represents a Doctor entity and handles Doctor-related MySQL operations.
 * 
 * Fields:
 * - Doctor ID (auto-incremented)
 * - Name
 * - Specialization
 * - Phone number
 */
class Doctor {
public:
    // Constructors
    Doctor();
    Doctor(int id, const QString& name, const QString& specialization, const QString& phone);
    Doctor(const QString& name, const QString& specialization, const QString& phone);

    // Getters
    int getId() const;
    QString getName() const;
    QString getSpecialization() const;
    QString getPhone() const;

    // Setters
    void setId(int id);
    void setName(const QString& name);
    void setSpecialization(const QString& specialization);
    void setPhone(const QString& phone);

    // Database CRUD Operations using Qt SQL (QMYSQL)
    static bool add(const Doctor& doctor, QString& errorMsg);
    static bool remove(int doctorId, QString& errorMsg);
    static std::vector<Doctor> getAll(QString& errorMsg);
    static std::optional<Doctor> getById(int doctorId, QString& errorMsg);

private:
    int m_id;
    QString m_name;
    QString m_specialization;
    QString m_phone;
};

#endif // DOCTOR_H
