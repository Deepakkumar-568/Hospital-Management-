#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QTableWidget>

/**
 * @brief Main Application Window for Hospital Management System.
 * 
 * Provides:
 * - Left sidebar navigation (Dashboard, Patients, Doctors, Appointments, DB Settings)
 * - Clean white and light-blue modern UI
 * - Full CRUD for Patients
 * - Full Management for Doctors
 * - Booking, Cancelling, and Search for Appointments
 * - Real-time statistics on Dashboard
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    // Navigation
    void showDashboard();
    void showPatients();
    void showDoctors();
    void showAppointments();
    void showSettings();

    // Dashboard
    void refreshDashboard();

    // Patient slots
    void handleAddPatient();
    void handleUpdatePatient();
    void handleDeletePatient();
    void handleSearchPatient();
    void handlePatientTableClicked(int row, int column);
    void clearPatientForm();
    void loadPatients();

    // Doctor slots
    void handleAddDoctor();
    void handleDeleteDoctor();
    void handleSearchDoctor();
    void clearDoctorForm();
    void loadDoctors();

    // Appointment slots
    void handleBookAppointment();
    void handleCancelAppointment();
    void handleDeleteAppointment();
    void handleSearchAppointment();
    void clearAppointmentForm();
    void loadAppointments();
    void refreshAppointmentDropdowns();

    // Database connection slot
    void handleConnectDatabase();

private:
    void setupUI();
    void applyStyles();
    void updateConnectionStatus();

    // Helper UI builders
    QWidget* createSidebar();
    QWidget* createDashboardPage();
    QWidget* createPatientsPage();
    QWidget* createDoctorsPage();
    QWidget* createAppointmentsPage();
    QWidget* createSettingsPage();

    // Main layout widgets
    QStackedWidget* m_stackedWidget;
    QLabel* m_lblConnStatus;

    // Sidebar navigation buttons
    QPushButton* m_btnNavDashboard;
    QPushButton* m_btnNavPatients;
    QPushButton* m_btnNavDoctors;
    QPushButton* m_btnNavAppointments;
    QPushButton* m_btnNavSettings;

    // Dashboard widgets
    QLabel* m_lblTotalPatients;
    QLabel* m_lblTotalDoctors;
    QLabel* m_lblTotalAppointments;

    // Patient widgets
    QLineEdit* m_txtPatientIdDisplay;
    QLineEdit* m_txtPatientName;
    QSpinBox*  m_spnPatientAge;
    QComboBox* m_cmbPatientGender;
    QLineEdit* m_txtPatientPhone;
    QLineEdit* m_txtPatientDisease;
    QLineEdit* m_txtPatientSearchId;
    QTableWidget* m_tblPatients;

    // Doctor widgets
    QLineEdit* m_txtDoctorName;
    QComboBox* m_cmbDoctorSpec;
    QLineEdit* m_txtDoctorPhone;
    QLineEdit* m_txtDoctorSearchId;
    QTableWidget* m_tblDoctors;

    // Appointment widgets
    QComboBox* m_cmbApptPatient;
    QComboBox* m_cmbApptDoctor;
    QDateEdit* m_dtApptDate;
    QComboBox* m_cmbApptStatus;
    QLineEdit* m_txtApptSearchPatientId;
    QTableWidget* m_tblAppointments;

    // Database Settings widgets
    QLineEdit* m_txtDbHost;
    QSpinBox*  m_spnDbPort;
    QLineEdit* m_txtDbName;
    QLineEdit* m_txtDbUser;
    QLineEdit* m_txtDbPassword;
    QLabel*    m_lblDbResult;
};

#endif // MAINWINDOW_H
