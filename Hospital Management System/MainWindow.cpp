#include "MainWindow.h"
#include "Database.h"
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>
#include <QIcon>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Hospital Management System (C++20 & MySQL)");
    resize(1150, 720);
    setMinimumSize(950, 600);

    setupUI();
    applyStyles();

    // Attempt default database connection on launch
    Database::connect("localhost", 3306, "hospital_management", "root", "");
    updateConnectionStatus();

    // Initial load
    refreshDashboard();
}

void MainWindow::setupUI() {
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *rootLayout = new QHBoxLayout(centralWidget);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // Left Navigation Sidebar
    QWidget *sidebar = createSidebar();
    rootLayout->addWidget(sidebar);

    // Main Content Area (Stacked Widget)
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(createDashboardPage());     // Index 0
    m_stackedWidget->addWidget(createPatientsPage());      // Index 1
    m_stackedWidget->addWidget(createDoctorsPage());       // Index 2
    m_stackedWidget->addWidget(createAppointmentsPage());  // Index 3
    m_stackedWidget->addWidget(createSettingsPage());      // Index 4

    rootLayout->addWidget(m_stackedWidget, 1);
}

// =====================================================================
// Left Sidebar Builder
// =====================================================================
QWidget* MainWindow::createSidebar() {
    auto *sidebar = new QWidget(this);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(240);

    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(15, 25, 15, 20);
    layout->setSpacing(10);

    // Hospital Logo / Brand Header
    auto *lblBrand = new QLabel("🏥 MediCare HMS", sidebar);
    lblBrand->setObjectName("brandLabel");
    lblBrand->setAlignment(Qt::AlignCenter);
    layout->addWidget(lblBrand);

    auto *lblSubtitle = new QLabel("Hospital Management", sidebar);
    lblSubtitle->setObjectName("brandSub");
    lblSubtitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(lblSubtitle);

    layout->addSpacing(25);

    // Navigation Buttons
    m_btnNavDashboard = new QPushButton("📊  Dashboard", sidebar);
    m_btnNavPatients = new QPushButton("🧑‍⚕️  Patients", sidebar);
    m_btnNavDoctors = new QPushButton("🩺  Doctors", sidebar);
    m_btnNavAppointments = new QPushButton("📅  Appointments", sidebar);
    m_btnNavSettings = new QPushButton("⚙️  DB Settings", sidebar);

    const QList<QPushButton*> navButtons = {
        m_btnNavDashboard, m_btnNavPatients, m_btnNavDoctors,
        m_btnNavAppointments, m_btnNavSettings
    };

    for (auto *btn : navButtons) {
        btn->setObjectName("navButton");
        btn->setCheckable(true);
        btn->setAutoExclusive(true);
        btn->setCursor(Qt::PointingHandCursor);
        layout->addWidget(btn);
    }
    m_btnNavDashboard->setChecked(true);

    connect(m_btnNavDashboard, &QPushButton::clicked, this, &MainWindow::showDashboard);
    connect(m_btnNavPatients, &QPushButton::clicked, this, &MainWindow::showPatients);
    connect(m_btnNavDoctors, &QPushButton::clicked, this, &MainWindow::showDoctors);
    connect(m_btnNavAppointments, &QPushButton::clicked, this, &MainWindow::showAppointments);
    connect(m_btnNavSettings, &QPushButton::clicked, this, &MainWindow::showSettings);

    layout->addStretch();

    // Database Connection Status Indicator at bottom of sidebar
    m_lblConnStatus = new QLabel("● Checking...", sidebar);
    m_lblConnStatus->setObjectName("connStatusLabel");
    m_lblConnStatus->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_lblConnStatus);

    return sidebar;
}

// =====================================================================
// Page 1: Dashboard Builder
// =====================================================================
QWidget* MainWindow::createDashboardPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(35, 30, 35, 30);
    layout->setSpacing(25);

    // Title Banner
    auto *lblTitle = new QLabel("Hospital Overview & Dashboard", page);
    lblTitle->setObjectName("pageTitle");
    layout->addWidget(lblTitle);

    auto *lblDesc = new QLabel("Real-time summary of hospital operations from MySQL database.", page);
    lblDesc->setObjectName("pageSubtitle");
    layout->addWidget(lblDesc);

    // Cards Grid
    auto *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);

    auto createCard = [](const QString &title, const QString &icon, QLabel *&numLabel, const QString &cardClass) {
        auto *card = new QFrame();
        card->setObjectName("statCard");
        card->setProperty("class", cardClass);

        auto *cLayout = new QVBoxLayout(card);
        cLayout->setContentsMargins(20, 20, 20, 20);
        cLayout->setSpacing(10);

        auto *lblIcon = new QLabel(icon, card);
        lblIcon->setStyleSheet("font-size: 28px;");

        auto *lblHeading = new QLabel(title, card);
        lblHeading->setObjectName("cardHeading");

        numLabel = new QLabel("0", card);
        numLabel->setObjectName("cardNumber");

        cLayout->addWidget(lblIcon);
        cLayout->addWidget(lblHeading);
        cLayout->addWidget(numLabel);
        return card;
    };

    cardsLayout->addWidget(createCard("Total Patients", "🧑‍🤝‍🧑", m_lblTotalPatients, "patientsCard"));
    cardsLayout->addWidget(createCard("Total Doctors", "🩺", m_lblTotalDoctors, "doctorsCard"));
    cardsLayout->addWidget(createCard("Appointments", "📋", m_lblTotalAppointments, "apptsCard"));

    layout->addLayout(cardsLayout);

    // Quick Actions & Information Box
    auto *quickBox = new QGroupBox("Quick Navigation & Info", page);
    quickBox->setObjectName("contentBox");
    auto *qbLayout = new QVBoxLayout(quickBox);
    qbLayout->setSpacing(12);

    auto *lblTips = new QLabel(
        "• <b>Patients:</b> Add, view, update, delete, or search patients by ID.<br>"
        "• <b>Doctors:</b> Register new doctors and view active specialists.<br>"
        "• <b>Appointments:</b> Schedule patient-doctor consultations or cancel bookings.<br>"
        "• <b>Database:</b> Connected to MySQL (Qt SQL / QMYSQL). All changes persist directly to the database.",
        quickBox
    );
    lblTips->setTextFormat(Qt::RichText);
    lblTips->setStyleSheet("font-size: 13px; color: #475569; line-height: 150%;");
    qbLayout->addWidget(lblTips);

    auto *btnRefreshDash = new QPushButton("🔄 Refresh Statistics", quickBox);
    btnRefreshDash->setObjectName("btnSecondary");
    btnRefreshDash->setFixedWidth(180);
    connect(btnRefreshDash, &QPushButton::clicked, this, &MainWindow::refreshDashboard);
    qbLayout->addWidget(btnRefreshDash);

    layout->addWidget(quickBox);
    layout->addStretch();

    return page;
}

// =====================================================================
// Page 2: Patient Management Builder
// =====================================================================
QWidget* MainWindow::createPatientsPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(15);

    auto *lblTitle = new QLabel("Patient Management", page);
    lblTitle->setObjectName("pageTitle");
    layout->addWidget(lblTitle);

    auto *mainSplitter = new QHBoxLayout();
    mainSplitter->setSpacing(20);

    // Left: Patient Form
    auto *formBox = new QGroupBox("Patient Information Form", page);
    formBox->setObjectName("contentBox");
    formBox->setFixedWidth(330);
    auto *fLayout = new QFormLayout(formBox);
    fLayout->setSpacing(12);
    fLayout->setContentsMargins(15, 20, 15, 20);

    m_txtPatientIdDisplay = new QLineEdit(formBox);
    m_txtPatientIdDisplay->setPlaceholderText("Auto-generated (ID)");
    m_txtPatientIdDisplay->setReadOnly(true);
    m_txtPatientIdDisplay->setStyleSheet("background-color: #F1F5F9; color: #64748B;");

    m_txtPatientName = new QLineEdit(formBox);
    m_txtPatientName->setPlaceholderText("Full Name");

    m_spnPatientAge = new QSpinBox(formBox);
    m_spnPatientAge->setRange(1, 130);
    m_spnPatientAge->setValue(30);

    m_cmbPatientGender = new QComboBox(formBox);
    m_cmbPatientGender->addItems({"Male", "Female", "Other"});

    m_txtPatientPhone = new QLineEdit(formBox);
    m_txtPatientPhone->setPlaceholderText("+91 98765 43210");

    m_txtPatientDisease = new QLineEdit(formBox);
    m_txtPatientDisease->setPlaceholderText("e.g. Hypertension / Fever");

    fLayout->addRow("Patient ID:", m_txtPatientIdDisplay);
    fLayout->addRow("Name *:", m_txtPatientName);
    fLayout->addRow("Age *:", m_spnPatientAge);
    fLayout->addRow("Gender *:", m_cmbPatientGender);
    fLayout->addRow("Phone *:", m_txtPatientPhone);
    fLayout->addRow("Disease *:", m_txtPatientDisease);

    // Form Action Buttons
    auto *btnBox = new QVBoxLayout();
    btnBox->setSpacing(8);

    auto *btnAdd = new QPushButton("➕ Add Patient", formBox);
    btnAdd->setObjectName("btnPrimary");
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::handleAddPatient);

    auto *btnUpdate = new QPushButton("✏️ Update Selected Patient", formBox);
    btnUpdate->setObjectName("btnSecondary");
    connect(btnUpdate, &QPushButton::clicked, this, &MainWindow::handleUpdatePatient);

    auto *btnClear = new QPushButton("🧹 Clear Form", formBox);
    btnClear->setObjectName("btnOutline");
    connect(btnClear, &QPushButton::clicked, this, &MainWindow::clearPatientForm);

    btnBox->addWidget(btnAdd);
    btnBox->addWidget(btnUpdate);
    btnBox->addWidget(btnClear);
    fLayout->addRow(btnBox);

    mainSplitter->addWidget(formBox);

    // Right: Table & Search Controls
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(10);

    // Search and Table Actions Bar
    auto *searchBar = new QHBoxLayout();
    m_txtPatientSearchId = new QLineEdit(page);
    m_txtPatientSearchId->setPlaceholderText("Search by Patient ID...");
    m_txtPatientSearchId->setFixedWidth(180);

    auto *btnSearch = new QPushButton("🔍 Search", page);
    btnSearch->setObjectName("btnSecondary");
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::handleSearchPatient);

    auto *btnShowAll = new QPushButton("🔄 Show All", page);
    btnShowAll->setObjectName("btnOutline");
    connect(btnShowAll, &QPushButton::clicked, this, &MainWindow::loadPatients);

    auto *btnDelete = new QPushButton("🗑️ Delete Selected", page);
    btnDelete->setObjectName("btnDanger");
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::handleDeletePatient);

    searchBar->addWidget(m_txtPatientSearchId);
    searchBar->addWidget(btnSearch);
    searchBar->addWidget(btnShowAll);
    searchBar->addStretch();
    searchBar->addWidget(btnDelete);

    rightLayout->addLayout(searchBar);

    // Patients Table
    m_tblPatients = new QTableWidget(page);
    m_tblPatients->setColumnCount(6);
    m_tblPatients->setHorizontalHeaderLabels({"ID", "Name", "Age", "Gender", "Phone", "Disease"});
    m_tblPatients->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tblPatients->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tblPatients->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblPatients->setAlternatingRowColors(true);
    m_tblPatients->horizontalHeader()->setStretchLastSection(true);
    m_tblPatients->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tblPatients->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    connect(m_tblPatients, &QTableWidget::cellClicked, this, &MainWindow::handlePatientTableClicked);

    rightLayout->addWidget(m_tblPatients);
    mainSplitter->addLayout(rightLayout, 1);

    layout->addLayout(mainSplitter);
    return page;
}

// =====================================================================
// Page 3: Doctor Management Builder
// =====================================================================
QWidget* MainWindow::createDoctorsPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(15);

    auto *lblTitle = new QLabel("Doctor Management", page);
    lblTitle->setObjectName("pageTitle");
    layout->addWidget(lblTitle);

    auto *mainSplitter = new QHBoxLayout();
    mainSplitter->setSpacing(20);

    // Form
    auto *formBox = new QGroupBox("Add New Doctor", page);
    formBox->setObjectName("contentBox");
    formBox->setFixedWidth(330);
    auto *fLayout = new QFormLayout(formBox);
    fLayout->setSpacing(12);
    fLayout->setContentsMargins(15, 20, 15, 20);

    m_txtDoctorName = new QLineEdit(formBox);
    m_txtDoctorName->setPlaceholderText("Dr. John Doe");

    m_cmbDoctorSpec = new QComboBox(formBox);
    m_cmbDoctorSpec->setEditable(true);
    m_cmbDoctorSpec->addItems({
        "Cardiology", "Neurology", "Orthopedics", "Pediatrics", 
        "General Medicine", "Dermatology", "Gynecology", "Oncology"
    });

    m_txtDoctorPhone = new QLineEdit(formBox);
    m_txtDoctorPhone->setPlaceholderText("+91 98765 43210");

    fLayout->addRow("Doctor Name *:", m_txtDoctorName);
    fLayout->addRow("Specialization *:", m_cmbDoctorSpec);
    fLayout->addRow("Phone Number *:", m_txtDoctorPhone);

    auto *btnBox = new QVBoxLayout();
    auto *btnAdd = new QPushButton("➕ Add Doctor", formBox);
    btnAdd->setObjectName("btnPrimary");
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::handleAddDoctor);

    auto *btnClear = new QPushButton("🧹 Clear Form", formBox);
    btnClear->setObjectName("btnOutline");
    connect(btnClear, &QPushButton::clicked, this, &MainWindow::clearDoctorForm);

    btnBox->addWidget(btnAdd);
    btnBox->addWidget(btnClear);
    fLayout->addRow(btnBox);

    mainSplitter->addWidget(formBox);

    // Table & Controls
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(10);

    auto *searchBar = new QHBoxLayout();
    m_txtDoctorSearchId = new QLineEdit(page);
    m_txtDoctorSearchId->setPlaceholderText("Search Doctor ID...");
    m_txtDoctorSearchId->setFixedWidth(180);

    auto *btnSearch = new QPushButton("🔍 Search", page);
    btnSearch->setObjectName("btnSecondary");
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::handleSearchDoctor);

    auto *btnShowAll = new QPushButton("🔄 Show All", page);
    btnShowAll->setObjectName("btnOutline");
    connect(btnShowAll, &QPushButton::clicked, this, &MainWindow::loadDoctors);

    auto *btnDelete = new QPushButton("🗑️ Delete Selected", page);
    btnDelete->setObjectName("btnDanger");
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::handleDeleteDoctor);

    searchBar->addWidget(m_txtDoctorSearchId);
    searchBar->addWidget(btnSearch);
    searchBar->addWidget(btnShowAll);
    searchBar->addStretch();
    searchBar->addWidget(btnDelete);

    rightLayout->addLayout(searchBar);

    m_tblDoctors = new QTableWidget(page);
    m_tblDoctors->setColumnCount(4);
    m_tblDoctors->setHorizontalHeaderLabels({"Doctor ID", "Doctor Name", "Specialization", "Phone"});
    m_tblDoctors->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tblDoctors->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tblDoctors->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblDoctors->setAlternatingRowColors(true);
    m_tblDoctors->horizontalHeader()->setStretchLastSection(true);
    m_tblDoctors->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tblDoctors->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    rightLayout->addWidget(m_tblDoctors);
    mainSplitter->addLayout(rightLayout, 1);

    layout->addLayout(mainSplitter);
    return page;
}

// =====================================================================
// Page 4: Appointment Management Builder
// =====================================================================
QWidget* MainWindow::createAppointmentsPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(15);

    auto *lblTitle = new QLabel("Appointment Management", page);
    lblTitle->setObjectName("pageTitle");
    layout->addWidget(lblTitle);

    auto *mainSplitter = new QHBoxLayout();
    mainSplitter->setSpacing(20);

    // Form
    auto *formBox = new QGroupBox("Book New Appointment", page);
    formBox->setObjectName("contentBox");
    formBox->setFixedWidth(330);
    auto *fLayout = new QFormLayout(formBox);
    fLayout->setSpacing(12);
    fLayout->setContentsMargins(15, 20, 15, 20);

    m_cmbApptPatient = new QComboBox(formBox);
    m_cmbApptDoctor = new QComboBox(formBox);

    m_dtApptDate = new QDateEdit(formBox);
    m_dtApptDate->setCalendarPopup(true);
    m_dtApptDate->setDate(QDate::currentDate());

    m_cmbApptStatus = new QComboBox(formBox);
    m_cmbApptStatus->addItems({"Booked", "Cancelled"});

    fLayout->addRow("Patient *:", m_cmbApptPatient);
    fLayout->addRow("Doctor *:", m_cmbApptDoctor);
    fLayout->addRow("Date *:", m_dtApptDate);
    fLayout->addRow("Status:", m_cmbApptStatus);

    auto *btnBox = new QVBoxLayout();
    auto *btnBook = new QPushButton("📅 Book Appointment", formBox);
    btnBook->setObjectName("btnPrimary");
    connect(btnBook, &QPushButton::clicked, this, &MainWindow::handleBookAppointment);

    auto *btnRefreshLists = new QPushButton("🔄 Refresh Patient/Doctor List", formBox);
    btnRefreshLists->setObjectName("btnOutline");
    connect(btnRefreshLists, &QPushButton::clicked, this, &MainWindow::refreshAppointmentDropdowns);

    btnBox->addWidget(btnBook);
    btnBox->addWidget(btnRefreshLists);
    fLayout->addRow(btnBox);

    mainSplitter->addWidget(formBox);

    // Table & Search Controls
    auto *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(10);

    auto *searchBar = new QHBoxLayout();
    m_txtApptSearchPatientId = new QLineEdit(page);
    m_txtApptSearchPatientId->setPlaceholderText("Search by Patient ID...");
    m_txtApptSearchPatientId->setFixedWidth(180);

    auto *btnSearch = new QPushButton("🔍 Search", page);
    btnSearch->setObjectName("btnSecondary");
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::handleSearchAppointment);

    auto *btnShowAll = new QPushButton("🔄 Show All", page);
    btnShowAll->setObjectName("btnOutline");
    connect(btnShowAll, &QPushButton::clicked, this, &MainWindow::loadAppointments);

    auto *btnCancel = new QPushButton("🚫 Cancel Booking", page);
    btnCancel->setObjectName("btnDanger");
    connect(btnCancel, &QPushButton::clicked, this, &MainWindow::handleCancelAppointment);

    auto *btnDelete = new QPushButton("🗑️ Delete", page);
    btnDelete->setObjectName("btnDanger");
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::handleDeleteAppointment);

    searchBar->addWidget(m_txtApptSearchPatientId);
    searchBar->addWidget(btnSearch);
    searchBar->addWidget(btnShowAll);
    searchBar->addStretch();
    searchBar->addWidget(btnCancel);
    searchBar->addWidget(btnDelete);

    rightLayout->addLayout(searchBar);

    m_tblAppointments = new QTableWidget(page);
    m_tblAppointments->setColumnCount(7);
    m_tblAppointments->setHorizontalHeaderLabels({
        "Appt ID", "Patient ID", "Patient Name", "Doctor ID", "Doctor Name", "Date", "Status"
    });
    m_tblAppointments->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tblAppointments->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tblAppointments->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblAppointments->setAlternatingRowColors(true);
    m_tblAppointments->horizontalHeader()->setStretchLastSection(true);
    m_tblAppointments->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tblAppointments->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_tblAppointments->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);

    rightLayout->addWidget(m_tblAppointments);
    mainSplitter->addLayout(rightLayout, 1);

    layout->addLayout(mainSplitter);
    return page;
}

// =====================================================================
// Page 5: Database Connection Settings Builder
// =====================================================================
QWidget* MainWindow::createSettingsPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(40, 30, 40, 30);
    layout->setSpacing(20);

    auto *lblTitle = new QLabel("MySQL Database Connection Settings", page);
    lblTitle->setObjectName("pageTitle");
    layout->addWidget(lblTitle);

    auto *lblDesc = new QLabel(
        "Configure credentials to connect the application to your local or remote MySQL server.", page);
    lblDesc->setObjectName("pageSubtitle");
    layout->addWidget(lblDesc);

    auto *box = new QGroupBox("Connection Parameters", page);
    box->setObjectName("contentBox");
    box->setMaximumWidth(500);

    auto *fLayout = new QFormLayout(box);
    fLayout->setSpacing(14);
    fLayout->setContentsMargins(20, 25, 20, 25);

    m_txtDbHost = new QLineEdit("localhost", box);
    m_spnDbPort = new QSpinBox(box);
    m_spnDbPort->setRange(1, 65535);
    m_spnDbPort->setValue(3306);

    m_txtDbName = new QLineEdit("hospital_management", box);
    m_txtDbUser = new QLineEdit("root", box);
    m_txtDbPassword = new QLineEdit(box);
    m_txtDbPassword->setEchoMode(QLineEdit::Password);
    m_txtDbPassword->setPlaceholderText("Default: blank or root");

    fLayout->addRow("Host:", m_txtDbHost);
    fLayout->addRow("Port:", m_spnDbPort);
    fLayout->addRow("Database:", m_txtDbName);
    fLayout->addRow("Username:", m_txtDbUser);
    fLayout->addRow("Password:", m_txtDbPassword);

    auto *btnConnect = new QPushButton("🔗 Connect to MySQL", box);
    btnConnect->setObjectName("btnPrimary");
    connect(btnConnect, &QPushButton::clicked, this, &MainWindow::handleConnectDatabase);
    fLayout->addRow(btnConnect);

    m_lblDbResult = new QLabel(box);
    m_lblDbResult->setWordWrap(true);
    fLayout->addRow(m_lblDbResult);

    layout->addWidget(box);
    layout->addStretch();
    return page;
}

// =====================================================================
// Styling (White & Light-Blue Palette)
// =====================================================================
void MainWindow::applyStyles() {
    setStyleSheet(R"(
        QWidget {
            font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
            font-size: 13px;
            color: #1E293B;
            background-color: #F8FAFC;
        }

        /* Sidebar Styling */
        #sidebar {
            background-color: #FFFFFF;
            border-right: 1px solid #E2E8F0;
        }
        #brandLabel {
            font-size: 18px;
            font-weight: bold;
            color: #0284C7;
            padding: 4px;
        }
        #brandSub {
            font-size: 11px;
            color: #64748B;
            font-weight: 500;
        }
        #navButton {
            background-color: transparent;
            color: #475569;
            border: none;
            border-radius: 8px;
            padding: 10px 14px;
            text-align: left;
            font-size: 14px;
            font-weight: 500;
        }
        #navButton:hover {
            background-color: #E0F2FE;
            color: #0284C7;
        }
        #navButton:checked {
            background-color: #0284C7;
            color: #FFFFFF;
            font-weight: 600;
        }
        #connStatusLabel {
            font-size: 11px;
            font-weight: 600;
            padding: 6px;
            border-radius: 4px;
        }

        /* Titles */
        #pageTitle {
            font-size: 22px;
            font-weight: bold;
            color: #0F172A;
        }
        #pageSubtitle {
            font-size: 13px;
            color: #64748B;
        }

        /* Cards */
        #statCard {
            background-color: #FFFFFF;
            border: 1px solid #E0F2FE;
            border-radius: 12px;
        }
        #cardHeading {
            font-size: 13px;
            font-weight: 600;
            color: #64748B;
        }
        #cardNumber {
            font-size: 32px;
            font-weight: bold;
            color: #0284C7;
        }

        /* Boxes & Forms */
        #contentBox {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            font-size: 13px;
            font-weight: 600;
            color: #334155;
            padding-top: 15px;
        }
        QLineEdit, QSpinBox, QComboBox, QDateEdit {
            background-color: #FFFFFF;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 6px 10px;
            color: #1E293B;
            min-height: 18px;
        }
        QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QDateEdit:focus {
            border: 1px solid #0284C7;
            background-color: #F0F9FF;
        }

        /* Buttons */
        #btnPrimary {
            background-color: #0284C7;
            color: #FFFFFF;
            font-weight: 600;
            border: none;
            border-radius: 6px;
            padding: 8px 14px;
        }
        #btnPrimary:hover {
            background-color: #0369A1;
        }

        #btnSecondary {
            background-color: #E0F2FE;
            color: #0284C7;
            font-weight: 600;
            border: 1px solid #BAE6FD;
            border-radius: 6px;
            padding: 7px 12px;
        }
        #btnSecondary:hover {
            background-color: #BAE6FD;
        }

        #btnOutline {
            background-color: #FFFFFF;
            color: #475569;
            font-weight: 500;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 6px 12px;
        }
        #btnOutline:hover {
            background-color: #F1F5F9;
        }

        #btnDanger {
            background-color: #FEE2E2;
            color: #DC2626;
            font-weight: 600;
            border: 1px solid #FECACA;
            border-radius: 6px;
            padding: 7px 12px;
        }
        #btnDanger:hover {
            background-color: #FECACA;
        }

        /* Table Styling */
        QTableWidget {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 8px;
            gridline-color: #F1F5F9;
            selection-background-color: #0284C7;
            selection-color: #FFFFFF;
        }
        QHeaderView::section {
            background-color: #F0F9FF;
            color: #0369A1;
            font-weight: 600;
            padding: 8px 6px;
            border: none;
            border-bottom: 2px solid #BAE6FD;
        }
    )");
}

// =====================================================================
// Navigation Handling
// =====================================================================
void MainWindow::showDashboard() {
    m_stackedWidget->setCurrentIndex(0);
    refreshDashboard();
}

void MainWindow::showPatients() {
    m_stackedWidget->setCurrentIndex(1);
    loadPatients();
}

void MainWindow::showDoctors() {
    m_stackedWidget->setCurrentIndex(2);
    loadDoctors();
}

void MainWindow::showAppointments() {
    m_stackedWidget->setCurrentIndex(3);
    refreshAppointmentDropdowns();
    loadAppointments();
}

void MainWindow::showSettings() {
    m_stackedWidget->setCurrentIndex(4);
}

// =====================================================================
// Dashboard Logic
// =====================================================================
void MainWindow::refreshDashboard() {
    updateConnectionStatus();

    int totalP = Database::getTotalPatients();
    int totalD = Database::getTotalDoctors();
    int totalA = Database::getTotalAppointments();

    m_lblTotalPatients->setText(QString::number(totalP));
    m_lblTotalDoctors->setText(QString::number(totalD));
    m_lblTotalAppointments->setText(QString::number(totalA));
}

void MainWindow::updateConnectionStatus() {
    if (Database::isConnected()) {
        m_lblConnStatus->setText("● Connected to MySQL");
        m_lblConnStatus->setStyleSheet("color: #16A34A; background-color: #DCFCE7;");
    } else {
        m_lblConnStatus->setText("● Disconnected");
        m_lblConnStatus->setStyleSheet("color: #DC2626; background-color: #FEE2E2;");
    }
}

// =====================================================================
// Patient Module Implementation
// =====================================================================
void MainWindow::handleAddPatient() {
    QString name = m_txtPatientName->text().trimmed();
    int age = m_spnPatientAge->value();
    QString gender = m_cmbPatientGender->currentText();
    QString phone = m_txtPatientPhone->text().trimmed();
    QString disease = m_txtPatientDisease->text().trimmed();

    // Validation
    if (name.isEmpty() || phone.isEmpty() || disease.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please fill in all required patient fields.");
        return;
    }

    Patient p(name, age, gender, phone, disease);
    QString errorMsg;
    if (Patient::add(p, errorMsg)) {
        QMessageBox::information(this, "Success", "Patient added successfully!");
        clearPatientForm();
        loadPatients();
        refreshDashboard();
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to add patient:\n" + errorMsg);
    }
}

void MainWindow::handleUpdatePatient() {
    QString idStr = m_txtPatientIdDisplay->text().trimmed();
    if (idStr.isEmpty()) {
        QMessageBox::warning(this, "Selection Required", "Please click on a patient from the table to update.");
        return;
    }

    int id = idStr.toInt();
    QString name = m_txtPatientName->text().trimmed();
    int age = m_spnPatientAge->value();
    QString gender = m_cmbPatientGender->currentText();
    QString phone = m_txtPatientPhone->text().trimmed();
    QString disease = m_txtPatientDisease->text().trimmed();

    if (name.isEmpty() || phone.isEmpty() || disease.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Patient fields cannot be left empty.");
        return;
    }

    Patient p(id, name, age, gender, phone, disease);
    QString errorMsg;
    if (Patient::update(p, errorMsg)) {
        QMessageBox::information(this, "Success", "Patient record updated successfully!");
        clearPatientForm();
        loadPatients();
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to update patient:\n" + errorMsg);
    }
}

void MainWindow::handleDeletePatient() {
    int row = m_tblPatients->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Please select a patient from the table to delete.");
        return;
    }

    int id = m_tblPatients->item(row, 0)->text().toInt();
    QString name = m_tblPatients->item(row, 1)->text();

    auto reply = QMessageBox::question(this, "Confirm Deletion",
        QString("Are you sure you want to delete patient #%1 (%2)?\n\nAll linked appointments will also be deleted.").arg(id).arg(name),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString errorMsg;
        if (Patient::remove(id, errorMsg)) {
            QMessageBox::information(this, "Success", "Patient deleted successfully!");
            clearPatientForm();
            loadPatients();
            refreshDashboard();
        } else {
            QMessageBox::critical(this, "Database Error", "Failed to delete patient:\n" + errorMsg);
        }
    }
}

void MainWindow::handleSearchPatient() {
    QString idStr = m_txtPatientSearchId->text().trimmed();
    if (idStr.isEmpty()) {
        loadPatients();
        return;
    }

    bool ok = false;
    int searchId = idStr.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Invalid ID", "Please enter a valid numeric Patient ID.");
        return;
    }

    QString errorMsg;
    auto patientOpt = Patient::getById(searchId, errorMsg);
    m_tblPatients->setRowCount(0);

    if (patientOpt.has_value()) {
        const auto &p = patientOpt.value();
        m_tblPatients->insertRow(0);
        m_tblPatients->setItem(0, 0, new QTableWidgetItem(QString::number(p.getId())));
        m_tblPatients->setItem(0, 1, new QTableWidgetItem(p.getName()));
        m_tblPatients->setItem(0, 2, new QTableWidgetItem(QString::number(p.getAge())));
        m_tblPatients->setItem(0, 3, new QTableWidgetItem(p.getGender()));
        m_tblPatients->setItem(0, 4, new QTableWidgetItem(p.getPhone()));
        m_tblPatients->setItem(0, 5, new QTableWidgetItem(p.getDisease()));
    } else {
        QMessageBox::information(this, "Not Found", QString("No patient found with ID: %1").arg(searchId));
    }
}

void MainWindow::handlePatientTableClicked(int row, int /*column*/) {
    if (row < 0) return;

    m_txtPatientIdDisplay->setText(m_tblPatients->item(row, 0)->text());
    m_txtPatientName->setText(m_tblPatients->item(row, 1)->text());
    m_spnPatientAge->setValue(m_tblPatients->item(row, 2)->text().toInt());
    m_cmbPatientGender->setCurrentText(m_tblPatients->item(row, 3)->text());
    m_txtPatientPhone->setText(m_tblPatients->item(row, 4)->text());
    m_txtPatientDisease->setText(m_tblPatients->item(row, 5)->text());
}

void MainWindow::clearPatientForm() {
    m_txtPatientIdDisplay->clear();
    m_txtPatientName->clear();
    m_spnPatientAge->setValue(30);
    m_cmbPatientGender->setCurrentIndex(0);
    m_txtPatientPhone->clear();
    m_txtPatientDisease->clear();
    m_tblPatients->clearSelection();
}

void MainWindow::loadPatients() {
    QString errorMsg;
    auto list = Patient::getAll(errorMsg);

    m_tblPatients->setRowCount(0);
    for (size_t i = 0; i < list.size(); ++i) {
        const auto &p = list[i];
        m_tblPatients->insertRow(static_cast<int>(i));
        m_tblPatients->setItem(static_cast<int>(i), 0, new QTableWidgetItem(QString::number(p.getId())));
        m_tblPatients->setItem(static_cast<int>(i), 1, new QTableWidgetItem(p.getName()));
        m_tblPatients->setItem(static_cast<int>(i), 2, new QTableWidgetItem(QString::number(p.getAge())));
        m_tblPatients->setItem(static_cast<int>(i), 3, new QTableWidgetItem(p.getGender()));
        m_tblPatients->setItem(static_cast<int>(i), 4, new QTableWidgetItem(p.getPhone()));
        m_tblPatients->setItem(static_cast<int>(i), 5, new QTableWidgetItem(p.getDisease()));
    }
}

// =====================================================================
// Doctor Module Implementation
// =====================================================================
void MainWindow::handleAddDoctor() {
    QString name = m_txtDoctorName->text().trimmed();
    QString spec = m_cmbDoctorSpec->currentText().trimmed();
    QString phone = m_txtDoctorPhone->text().trimmed();

    if (name.isEmpty() || spec.isEmpty() || phone.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please fill in all doctor details.");
        return;
    }

    Doctor d(name, spec, phone);
    QString errorMsg;
    if (Doctor::add(d, errorMsg)) {
        QMessageBox::information(this, "Success", "Doctor registered successfully!");
        clearDoctorForm();
        loadDoctors();
        refreshDashboard();
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to add doctor:\n" + errorMsg);
    }
}

void MainWindow::handleDeleteDoctor() {
    int row = m_tblDoctors->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Please select a doctor to delete.");
        return;
    }

    int id = m_tblDoctors->item(row, 0)->text().toInt();
    QString name = m_tblDoctors->item(row, 1)->text();

    auto reply = QMessageBox::question(this, "Confirm Deletion",
        QString("Are you sure you want to delete doctor #%1 (%2)?").arg(id).arg(name),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString errorMsg;
        if (Doctor::remove(id, errorMsg)) {
            QMessageBox::information(this, "Success", "Doctor record removed!");
            loadDoctors();
            refreshDashboard();
        } else {
            QMessageBox::critical(this, "Database Error", "Failed to delete doctor:\n" + errorMsg);
        }
    }
}

void MainWindow::handleSearchDoctor() {
    QString idStr = m_txtDoctorSearchId->text().trimmed();
    if (idStr.isEmpty()) {
        loadDoctors();
        return;
    }

    bool ok = false;
    int searchId = idStr.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Invalid ID", "Please enter a valid numeric Doctor ID.");
        return;
    }

    QString errorMsg;
    auto docOpt = Doctor::getById(searchId, errorMsg);
    m_tblDoctors->setRowCount(0);

    if (docOpt.has_value()) {
        const auto &d = docOpt.value();
        m_tblDoctors->insertRow(0);
        m_tblDoctors->setItem(0, 0, new QTableWidgetItem(QString::number(d.getId())));
        m_tblDoctors->setItem(0, 1, new QTableWidgetItem(d.getName()));
        m_tblDoctors->setItem(0, 2, new QTableWidgetItem(d.getSpecialization()));
        m_tblDoctors->setItem(0, 3, new QTableWidgetItem(d.getPhone()));
    } else {
        QMessageBox::information(this, "Not Found", QString("No doctor found with ID: %1").arg(searchId));
    }
}

void MainWindow::clearDoctorForm() {
    m_txtDoctorName->clear();
    m_cmbDoctorSpec->setCurrentIndex(0);
    m_txtDoctorPhone->clear();
}

void MainWindow::loadDoctors() {
    QString errorMsg;
    auto list = Doctor::getAll(errorMsg);

    m_tblDoctors->setRowCount(0);
    for (size_t i = 0; i < list.size(); ++i) {
        const auto &d = list[i];
        m_tblDoctors->insertRow(static_cast<int>(i));
        m_tblDoctors->setItem(static_cast<int>(i), 0, new QTableWidgetItem(QString::number(d.getId())));
        m_tblDoctors->setItem(static_cast<int>(i), 1, new QTableWidgetItem(d.getName()));
        m_tblDoctors->setItem(static_cast<int>(i), 2, new QTableWidgetItem(d.getSpecialization()));
        m_tblDoctors->setItem(static_cast<int>(i), 3, new QTableWidgetItem(d.getPhone()));
    }
}

// =====================================================================
// Appointment Module Implementation
// =====================================================================
void MainWindow::refreshAppointmentDropdowns() {
    m_cmbApptPatient->clear();
    m_cmbApptDoctor->clear();

    QString errorMsg;
    auto patients = Patient::getAll(errorMsg);
    for (const auto &p : patients) {
        m_cmbApptPatient->addItem(QString("#%1 - %2").arg(p.getId()).arg(p.getName()), p.getId());
    }

    auto doctors = Doctor::getAll(errorMsg);
    for (const auto &d : doctors) {
        m_cmbApptDoctor->addItem(QString("#%1 - %2 (%3)").arg(d.getId()).arg(d.getName()).arg(d.getSpecialization()), d.getId());
    }
}

void MainWindow::handleBookAppointment() {
    if (m_cmbApptPatient->count() == 0 || m_cmbApptDoctor->count() == 0) {
        QMessageBox::warning(this, "Missing Data", "Please ensure at least one patient and one doctor exist in the database.");
        return;
    }

    int patientId = m_cmbApptPatient->currentData().toInt();
    int doctorId = m_cmbApptDoctor->currentData().toInt();
    QString date = m_dtApptDate->date().toString("yyyy-MM-dd");
    QString status = m_cmbApptStatus->currentText();

    Appointment appt(patientId, doctorId, date, status);
    QString errorMsg;
    if (Appointment::book(appt, errorMsg)) {
        QMessageBox::information(this, "Success", "Appointment booked successfully!");
        loadAppointments();
        refreshDashboard();
    } else {
        QMessageBox::critical(this, "Database Error", "Failed to book appointment:\n" + errorMsg);
    }
}

void MainWindow::handleCancelAppointment() {
    int row = m_tblAppointments->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Please select an appointment from the table to cancel.");
        return;
    }

    int id = m_tblAppointments->item(row, 0)->text().toInt();
    QString status = m_tblAppointments->item(row, 6)->text();

    if (status == "Cancelled") {
        QMessageBox::information(this, "Notice", "This appointment is already cancelled.");
        return;
    }

    auto reply = QMessageBox::question(this, "Confirm Cancellation",
        QString("Are you sure you want to cancel Appointment #%1?").arg(id),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString errorMsg;
        if (Appointment::cancel(id, errorMsg)) {
            QMessageBox::information(this, "Success", "Appointment marked as Cancelled!");
            loadAppointments();
        } else {
            QMessageBox::critical(this, "Database Error", "Failed to cancel appointment:\n" + errorMsg);
        }
    }
}

void MainWindow::handleDeleteAppointment() {
    int row = m_tblAppointments->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Please select an appointment from the table to delete.");
        return;
    }

    int id = m_tblAppointments->item(row, 0)->text().toInt();

    auto reply = QMessageBox::question(this, "Confirm Deletion",
        QString("Are you sure you want to permanently delete Appointment #%1?").arg(id),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString errorMsg;
        if (Appointment::remove(id, errorMsg)) {
            QMessageBox::information(this, "Success", "Appointment deleted!");
            loadAppointments();
            refreshDashboard();
        } else {
            QMessageBox::critical(this, "Database Error", "Failed to delete appointment:\n" + errorMsg);
        }
    }
}

void MainWindow::handleSearchAppointment() {
    QString idStr = m_txtApptSearchPatientId->text().trimmed();
    if (idStr.isEmpty()) {
        loadAppointments();
        return;
    }

    bool ok = false;
    int patientId = idStr.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Invalid ID", "Please enter a valid numeric Patient ID.");
        return;
    }

    QString errorMsg;
    auto list = Appointment::getByPatientId(patientId, errorMsg);
    m_tblAppointments->setRowCount(0);

    for (size_t i = 0; i < list.size(); ++i) {
        const auto &a = list[i];
        m_tblAppointments->insertRow(static_cast<int>(i));
        m_tblAppointments->setItem(static_cast<int>(i), 0, new QTableWidgetItem(QString::number(a.getId())));
        m_tblAppointments->setItem(static_cast<int>(i), 1, new QTableWidgetItem(QString::number(a.getPatientId())));
        m_tblAppointments->setItem(static_cast<int>(i), 2, new QTableWidgetItem(a.getPatientName()));
        m_tblAppointments->setItem(static_cast<int>(i), 3, new QTableWidgetItem(QString::number(a.getDoctorId())));
        m_tblAppointments->setItem(static_cast<int>(i), 4, new QTableWidgetItem(a.getDoctorName()));
        m_tblAppointments->setItem(static_cast<int>(i), 5, new QTableWidgetItem(a.getDate()));

        auto *statusItem = new QTableWidgetItem(a.getStatus());
        if (a.getStatus() == "Cancelled") {
            statusItem->setForeground(QBrush(QColor("#DC2626")));
        } else {
            statusItem->setForeground(QBrush(QColor("#16A34A")));
        }
        m_tblAppointments->setItem(static_cast<int>(i), 6, statusItem);
    }

    if (list.empty()) {
        QMessageBox::information(this, "Not Found", QString("No appointments found for Patient ID: %1").arg(patientId));
    }
}

void MainWindow::clearAppointmentForm() {
    if (m_cmbApptPatient->count() > 0) m_cmbApptPatient->setCurrentIndex(0);
    if (m_cmbApptDoctor->count() > 0) m_cmbApptDoctor->setCurrentIndex(0);
    m_dtApptDate->setDate(QDate::currentDate());
    m_cmbApptStatus->setCurrentIndex(0);
}

void MainWindow::loadAppointments() {
    QString errorMsg;
    auto list = Appointment::getAll(errorMsg);

    m_tblAppointments->setRowCount(0);
    for (size_t i = 0; i < list.size(); ++i) {
        const auto &a = list[i];
        m_tblAppointments->insertRow(static_cast<int>(i));
        m_tblAppointments->setItem(static_cast<int>(i), 0, new QTableWidgetItem(QString::number(a.getId())));
        m_tblAppointments->setItem(static_cast<int>(i), 1, new QTableWidgetItem(QString::number(a.getPatientId())));
        m_tblAppointments->setItem(static_cast<int>(i), 2, new QTableWidgetItem(a.getPatientName()));
        m_tblAppointments->setItem(static_cast<int>(i), 3, new QTableWidgetItem(QString::number(a.getDoctorId())));
        m_tblAppointments->setItem(static_cast<int>(i), 4, new QTableWidgetItem(a.getDoctorName()));
        m_tblAppointments->setItem(static_cast<int>(i), 5, new QTableWidgetItem(a.getDate()));

        auto *statusItem = new QTableWidgetItem(a.getStatus());
        if (a.getStatus() == "Cancelled") {
            statusItem->setForeground(QBrush(QColor("#DC2626")));
        } else {
            statusItem->setForeground(QBrush(QColor("#16A34A")));
        }
        m_tblAppointments->setItem(static_cast<int>(i), 6, statusItem);
    }
}

// =====================================================================
// Database Settings Implementation
// =====================================================================
void MainWindow::handleConnectDatabase() {
    QString host = m_txtDbHost->text().trimmed();
    int port = m_spnDbPort->value();
    QString dbName = m_txtDbName->text().trimmed();
    QString user = m_txtDbUser->text().trimmed();
    QString pass = m_txtDbPassword->text();

    bool ok = Database::connect(host, port, dbName, user, pass);
    updateConnectionStatus();

    if (ok) {
        m_lblDbResult->setText("✅ Successfully connected to MySQL database!");
        m_lblDbResult->setStyleSheet("color: #16A34A; font-weight: bold;");
        QMessageBox::information(this, "Connected", "Successfully connected to MySQL database: " + dbName);
        refreshDashboard();
    } else {
        QString err = Database::getLastError();
        m_lblDbResult->setText("❌ Connection Failed:\n" + err);
        m_lblDbResult->setStyleSheet("color: #DC2626; font-weight: bold;");
        QMessageBox::critical(this, "Connection Error", "Could not connect to MySQL:\n" + err);
    }
}
