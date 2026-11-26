A desktop-based Hospital Management System built with C++20, Qt 6 Widgets, and MySQL to manage patients, doctors, and appointments with CRUD operations and a user-friendly interface.
### Getting Started

1. Install Dependencies
```bash
brew install cmake qt mysql
```

2. Start MySQL
```bash
brew services start mysql
```

3. Import Database**
```bash
mysql -u root < database.sql
```

4. Build the Project**
```bash
cmake -B build -S . -DCMAKE_PREFIX_PATH="/opt/homebrew/opt/qt"
cmake --build build -j4
```

5. Run the Application**
```bash
open build/HospitalManagement.app
```

Note: Ensure the Qt MySQL (`QMYSQL`) driver is installed and configured correctly before running the application.
