# Hospital Management System (C++20 + MySQL + Qt 6)

A beginner-friendly desktop Hospital Management System built for 2nd-year B.Tech CSE mini-projects using **C++20**, **Qt 6 Widgets**, and **MySQL** (via Qt SQL / `QMYSQL`).

---

## 📸 Overview & Features

- **White & Light-Blue UI:** Clean, modern medical theme with an intuitive left sidebar.
- **Minimal Dashboard:** Displays real-time statistics (Total Patients, Total Doctors, Scheduled Appointments) calculated using SQL `COUNT(*)`.
- **Patient Management (Full CRUD):**
  - Add new patient records with validation.
  - Display all patients in a table with alternating rows.
  - Search patient by numeric ID (`WHERE patient_id = :id`).
  - Update patient details by selecting from the table.
  - Delete patient records with confirmation alerts (`ON DELETE CASCADE` handles linked appointments).
- **Doctor Management:**
  - Register new doctors with specialization and contact info.
  - Display all doctors.
  - Search doctor by ID.
  - Delete doctor records with confirmation.
- **Appointment Management:**
  - Schedule appointments with dynamic dropdowns of registered patients and doctors.
  - Date picker popup and status selection (`Booked` / `Cancelled`).
  - Search appointments by Patient ID.
  - Cancel appointments (`UPDATE appointments SET status = 'Cancelled'`).
  - Delete appointments.
- **MySQL Integration:**
  - Uses prepared statements (`QSqlQuery::prepare()` + parameter bindings) to prevent SQL injection.
  - Dedicated Database Connection Settings tab to easily change host, port, username, or password.

---

## 📁 Project Structure

```
Hospital Management System/
├── CMakeLists.txt              # CMake build configuration
├── main.cpp                    # Qt application entry point
├── Database.h / Database.cpp   # MySQL connection manager & statistics
├── Patient.h / Patient.cpp     # Patient entity & database CRUD operations
├── Doctor.h / Doctor.cpp       # Doctor entity & database operations
├── Appointment.h / .cpp        # Appointment entity & booking/cancellation logic
├── MainWindow.h / .cpp         # Qt Widgets GUI & event handlers
├── database.sql                # MySQL schema creation and seed data
├── README.md                   # Complete documentation & setup instructions
└── .vscode/                    # VS Code build and debug configurations
    ├── settings.json
    ├── tasks.json
    └── c_cpp_properties.json
```

---

## 🛠️ Prerequisites & Installation on macOS

### 1. Install Homebrew (if not already installed)
Open Terminal and run:
```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

### 2. Install CMake, Qt 6, and MySQL
```bash
brew install cmake qt mysql
```

Verify your installations:
```bash
cmake --version
mysql --version
```

### 3. Start MySQL Service
```bash
brew services start mysql
```

---

## 🗄️ Setting Up the MySQL Database

1. Open your terminal and log into the MySQL console:
   ```bash
   mysql -u root
   ```
   *(If your root user has a password, run `mysql -u root -p` instead).*

2. Run the `database.sql` script to create the `hospital_management` database, tables, and sample seed data:
   ```sql
   source /path/to/Hospital Management System/database.sql;
   ```
   Or directly from the terminal:
   ```bash
   mysql -u root < database.sql
   ```

3. Verify tables were created:
   ```bash
   mysql -u root -e "USE hospital_management; SHOW TABLES;"
   ```
   You should see:
   - `appointments`
   - `doctors`
   - `patients`

---

## 🚀 Building & Running the Application

### Option A: Using the Terminal (CMake)

1. Open Terminal in the project directory:
   ```bash
   cd "/Users/deepakkumar/Hospital Management System"
   ```

2. Generate build files:
   ```bash
   cmake -B build -S . -DCMAKE_PREFIX_PATH="/opt/homebrew/opt/qt"
   ```
   *(On Intel Macs, use `-DCMAKE_PREFIX_PATH="/usr/local/opt/qt"`).*

3. Compile the application:
   ```bash
   cmake --build build -j4
   ```

4. Launch the application:
   ```bash
   # On macOS, CMake creates an .app bundle
   ./build/HospitalManagement.app/Contents/MacOS/HospitalManagement
   # Or:
   open build/HospitalManagement.app
   ```

---

### Option B: Using VS Code

1. Open the project folder in VS Code:
   ```bash
   code "/Users/deepakkumar/Hospital Management System"
   ```
2. Install the recommended extensions:
   - **C/C++** (by Microsoft)
   - **CMake Tools** (by Microsoft)
3. Press `Cmd + Shift + P` and run **CMake: Select a Kit** (choose Apple Clang).
4. Press `F7` or click **Build** on the status bar.
5. Press `Shift + F5` or run the task **Run Application** from `Terminal -> Run Task`.

---

## 🔌 MySQL Driver Troubleshooting (`QMYSQL`)

If the application displays:
```
QMYSQL driver is not available.
Available drivers: QSQLITE, ...
```

This occurs when the Qt installation does not include the precompiled MySQL driver plugin (`libqsqlmysql.dylib`). You can easily ensure the MySQL client library is linked:

```bash
brew install qt-mysql
```
Or symlink your MySQL client library so Qt can locate it:
```bash
sudo ln -s /opt/homebrew/opt/mysql/lib/libmysqlclient.dylib /usr/local/lib/libmysqlclient.dylib
```

You can also test the connection or adjust port/credentials anytime from the built-in **DB Settings** tab inside the application!

---

## 🎓 Academic / Viva Guide: Key Concepts Used

| Concept | Implementation in Project |
| :--- | :--- |
| **Encapsulation & OOP** | `Patient`, `Doctor`, and `Appointment` classes encapsulate member data with private attributes and public getters/setters. |
| **Separation of Concerns** | `Database` handles connectivity and counts; model classes handle their own SQL queries; `MainWindow` manages GUI interactions. |
| **Prepared Statements** | Uses `QSqlQuery::prepare()` with `:placeholders` to prevent SQL injection attacks. |
| **Relational Integrity** | `appointments` table uses `FOREIGN KEY` references to `patients` and `doctors` with `ON DELETE CASCADE`. |
| **Qt Signal & Slots** | GUI events (button clicks, table cell selection, combo box changes) communicate cleanly via Qt 6 signals and slots. |
