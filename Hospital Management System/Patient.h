#ifndef PATIENT_H
#define PATIENT_H

#include <QString>
#include <vector>
#include <optional>

/**
 * @brief Represents a Patient entity and handles Patient-related MySQL operations.
 * 
 * Fields:
 * - Patient ID (auto-incremented)
 * - Name
 * - Age
 * - Gender
 * - Phone number
 * - Disease
 */
class Patient {
public:
    // Constructors
    Patient();
    Patient(int id, const QString& name, int age, const QString& gender,
            const QString& phone, const QString& disease);
    Patient(const QString& name, int age, const QString& gender,
            const QString& phone, const QString& disease);

    // Getters
    int getId() const;
    QString getName() const;
    int getAge() const;
    QString getGender() const;
    QString getPhone() const;
    QString getDisease() const;

    // Setters
    void setId(int id);
    void setName(const QString& name);
    void setAge(int age);
    void setGender(const QString& gender);
    void setPhone(const QString& phone);
    void setDisease(const QString& disease);

    // Database CRUD Operations using Qt SQL (QMYSQL)
    static bool add(const Patient& patient, QString& errorMsg);
    static bool update(const Patient& patient, QString& errorMsg);
    static bool remove(int patientId, QString& errorMsg);
    static std::vector<Patient> getAll(QString& errorMsg);
    static std::optional<Patient> getById(int patientId, QString& errorMsg);

private:
    int m_id;
    QString m_name;
    int m_age;
    QString m_gender;
    QString m_phone;
    QString m_disease;
};

#endif // PATIENT_H
