#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "DatabaseManager.h"
#include "RegisterForm.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QDate>
#include <QApplication>
#include <QDateTime>
#include <QDebug>

MainWindow::MainWindow(int userId, QString userRole, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    currentUserId(userId),
    currentUserRole(userRole)
{
    ui->setupUi(this);

    QStringList guestHeaders;
    guestHeaders << "ID" << "Фамилия" << "Имя" << "Отчество" << "Паспорт" << "Телефон" << "Email" << "Адрес";
    setupTableWidget(ui->tableGuests, guestHeaders);

    QStringList roomHeaders;
    roomHeaders << "ID" << "Номер" << "Тип" << "Этаж" << "Вместимость" << "Цена" << "Статус" << "Описание";
    setupTableWidget(ui->tableRooms, roomHeaders);

    QStringList regHeaders;
    regHeaders << "ID" << "Гость" << "Номер" << "Дата заезда" << "Дата выезда" << "Стоимость" << "Статус";
    setupTableWidget(ui->tableRegistration, regHeaders);

    QStringList empHeaders;
    empHeaders << "ID" << "ФИО" << "Телефон" << "Email" << "Логин" << "Роль" << "Дата найма" << "Активен";
    setupTableWidget(ui->tableEmployees, empHeaders);

    ui->comboRoomFilter->addItems({"Все", "available", "occupied", "maintenance", "reserved"});

    loadGuests();
    loadRooms();
    loadRegistration();
    loadEmployees();
    setupAccessRights();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupTableWidget(QTableWidget *table, const QStringList &headers)
{
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
}

void MainWindow::setupAccessRights()
{
    if (currentUserRole != "admin") {
        ui->buttonAddEmployee->setVisible(false);
        ui->buttonEditEmployee->setVisible(false);
        ui->buttonDeleteEmployee->setVisible(false);
        ui->buttonRefreshEmployees->setVisible(false);
        ui->tabWidget->setTabVisible(3, false);

        ui->buttonAddGuest->setVisible(false);
        ui->buttonEditGuest->setVisible(false);
        ui->buttonDeleteGuest->setVisible(false);

        ui->buttonAddRoom->setVisible(false);
        ui->buttonEditRoom->setVisible(false);
        ui->buttonDeleteRoom->setVisible(false);

        ui->buttonCheckIn->setVisible(false);
        ui->buttonCheckOut->setVisible(false);
    }
}

void MainWindow::loadGuests(const QString &search)
{
    QString query = "SELECT GuestID, LastName, FirstName, MiddleName, PassportNumber, Phone, Email, Address FROM Guests";
    if (!search.isEmpty()) {
        query += " WHERE LastName ILIKE :search OR FirstName ILIKE :search OR PassportNumber ILIKE :search";
    }
    query += " ORDER BY LastName";

    QMap<QString, QVariant> params;
    if (!search.isEmpty()) {
        params["search"] = "%" + search + "%";
    }

    QSqlQuery sqlQuery = DatabaseManager::getInstance().executeQuery(query, params);

    ui->tableGuests->setRowCount(0);
    int row = 0;

    while (sqlQuery.next()) {
        ui->tableGuests->insertRow(row);
        ui->tableGuests->setItem(row, 0, new QTableWidgetItem(sqlQuery.value("GuestID").toString()));
        ui->tableGuests->setItem(row, 1, new QTableWidgetItem(sqlQuery.value("LastName").toString()));
        ui->tableGuests->setItem(row, 2, new QTableWidgetItem(sqlQuery.value("FirstName").toString()));
        ui->tableGuests->setItem(row, 3, new QTableWidgetItem(sqlQuery.value("MiddleName").toString()));
        ui->tableGuests->setItem(row, 4, new QTableWidgetItem(sqlQuery.value("PassportNumber").toString()));
        ui->tableGuests->setItem(row, 5, new QTableWidgetItem(sqlQuery.value("Phone").toString()));
        ui->tableGuests->setItem(row, 6, new QTableWidgetItem(sqlQuery.value("Email").toString()));
        ui->tableGuests->setItem(row, 7, new QTableWidgetItem(sqlQuery.value("Address").toString()));
        row++;
    }
}

void MainWindow::showGuestDialog(int guestId)
{
    QDialog dialog(this);
    dialog.setWindowTitle(guestId == -1 ? "Добавление гостя" : "Редактирование гостя");
    dialog.setModal(true);
    dialog.setMinimumWidth(400);

    QFormLayout *formLayout = new QFormLayout();

    QLineEdit *editLastName = new QLineEdit();
    QLineEdit *editFirstName = new QLineEdit();
    QLineEdit *editMiddleName = new QLineEdit();
    QLineEdit *editPassport = new QLineEdit();
    QLineEdit *editPhone = new QLineEdit();
    QLineEdit *editEmail = new QLineEdit();
    QLineEdit *editAddress = new QLineEdit();

    if (guestId != -1) {
        QMap<QString, QVariant> params;
        params["id"] = guestId;
        QSqlQuery query = DatabaseManager::getInstance().executeQuery(
            "SELECT LastName, FirstName, MiddleName, PassportNumber, Phone, Email, Address FROM Guests WHERE GuestID = :id",
            params);
        if (query.next()) {
            editLastName->setText(query.value("LastName").toString());
            editFirstName->setText(query.value("FirstName").toString());
            editMiddleName->setText(query.value("MiddleName").toString());
            editPassport->setText(query.value("PassportNumber").toString());
            editPhone->setText(query.value("Phone").toString());
            editEmail->setText(query.value("Email").toString());
            editAddress->setText(query.value("Address").toString());
        }
    }

    formLayout->addRow("Фамилия:", editLastName);
    formLayout->addRow("Имя:", editFirstName);
    formLayout->addRow("Отчество:", editMiddleName);
    formLayout->addRow("Паспорт:", editPassport);
    formLayout->addRow("Телефон:", editPhone);
    formLayout->addRow("Email:", editEmail);
    formLayout->addRow("Адрес:", editAddress);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnSave = new QPushButton("Сохранить");
    QPushButton *btnCancel = new QPushButton("Отмена");
    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnCancel);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
    dialog.setLayout(mainLayout);

    connect(btnSave, &QPushButton::clicked, [&]() {
        if (editLastName->text().trimmed().isEmpty() || editFirstName->text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, "Ошибка", "Фамилия и имя обязательны");
            return;
        }

        QMap<QString, QVariant> params;
        params["lastname"] = editLastName->text().trimmed();
        params["firstname"] = editFirstName->text().trimmed();
        params["middlename"] = editMiddleName->text().trimmed();
        params["passport"] = editPassport->text().trimmed();
        params["phone"] = editPhone->text().trimmed();
        params["email"] = editEmail->text().trimmed();
        params["address"] = editAddress->text().trimmed();

        bool success;
        if (guestId == -1) {
            success = DatabaseManager::getInstance().executeNonQuery(
                "INSERT INTO Guests (LastName, FirstName, MiddleName, PassportNumber, Phone, Email, Address) "
                "VALUES (:lastname, :firstname, :middlename, :passport, :phone, :email, :address)",
                params);
        } else {
            params["id"] = guestId;
            success = DatabaseManager::getInstance().executeNonQuery(
                "UPDATE Guests SET LastName=:lastname, FirstName=:firstname, MiddleName=:middlename, "
                "PassportNumber=:passport, Phone=:phone, Email=:email, Address=:address WHERE GuestID=:id",
                params);
        }

        if (success) {
            dialog.accept();
            loadGuests();
        } else {
            QMessageBox::critical(&dialog, "Ошибка", "Не удалось сохранить данные");
        }
    });

    connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    dialog.exec();
}

void MainWindow::showRoomDialog(int roomId)
{
    QDialog dialog(this);
    dialog.setWindowTitle(roomId == -1 ? "Добавление номера" : "Редактирование номера");
    dialog.setModal(true);
    dialog.setMinimumWidth(400);

    QFormLayout *formLayout = new QFormLayout();

    QLineEdit *editRoomNumber = new QLineEdit();
    QComboBox *comboRoomType = new QComboBox();
    comboRoomType->addItems({"single", "double", "twin", "suite", "presidential"});
    QLineEdit *editFloor = new QLineEdit();
    QLineEdit *editCapacity = new QLineEdit();
    QLineEdit *editPrice = new QLineEdit();
    QComboBox *comboStatus = new QComboBox();
    comboStatus->addItems({"available", "occupied", "maintenance", "reserved"});
    QLineEdit *editDescription = new QLineEdit();

    if (roomId != -1) {
        QMap<QString, QVariant> params;
        params["id"] = roomId;
        QSqlQuery query = DatabaseManager::getInstance().executeQuery(
            "SELECT RoomNumber, RoomType, Floor, Capacity, PricePerNight, Status, Description FROM Rooms WHERE RoomID = :id",
            params);
        if (query.next()) {
            editRoomNumber->setText(query.value("RoomNumber").toString());
            comboRoomType->setCurrentText(query.value("RoomType").toString());
            editFloor->setText(query.value("Floor").toString());
            editCapacity->setText(query.value("Capacity").toString());
            editPrice->setText(query.value("PricePerNight").toString());
            comboStatus->setCurrentText(query.value("Status").toString());
            editDescription->setText(query.value("Description").toString());
        }
    }

    formLayout->addRow("Номер:", editRoomNumber);
    formLayout->addRow("Тип:", comboRoomType);
    formLayout->addRow("Этаж:", editFloor);
    formLayout->addRow("Вместимость:", editCapacity);
    formLayout->addRow("Цена за ночь:", editPrice);
    formLayout->addRow("Статус:", comboStatus);
    formLayout->addRow("Описание:", editDescription);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnSave = new QPushButton("Сохранить");
    QPushButton *btnCancel = new QPushButton("Отмена");
    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnCancel);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
    dialog.setLayout(mainLayout);

    connect(btnSave, &QPushButton::clicked, [&]() {
        if (editRoomNumber->text().trimmed().isEmpty() || editPrice->text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, "Ошибка", "Номер и цена обязательны");
            return;
        }

        QMap<QString, QVariant> params;
        params["roomnumber"] = editRoomNumber->text().trimmed();
        params["roomtype"] = comboRoomType->currentText();
        params["floor"] = editFloor->text().trimmed().toInt();
        params["capacity"] = editCapacity->text().trimmed().toInt();
        params["price"] = editPrice->text().trimmed().toDouble();
        params["status"] = comboStatus->currentText();
        params["description"] = editDescription->text().trimmed();

        bool success;
        if (roomId == -1) {
            success = DatabaseManager::getInstance().executeNonQuery(
                "INSERT INTO Rooms (RoomNumber, RoomType, Floor, Capacity, PricePerNight, Status, Description) "
                "VALUES (:roomnumber, :roomtype, :floor, :capacity, :price, :status, :description)",
                params);
        } else {
            params["id"] = roomId;
            success = DatabaseManager::getInstance().executeNonQuery(
                "UPDATE Rooms SET RoomNumber=:roomnumber, RoomType=:roomtype, Floor=:floor, "
                "Capacity=:capacity, PricePerNight=:price, Status=:status, Description=:description WHERE RoomID=:id",
                params);
        }

        if (success) {
            dialog.accept();
            loadRooms();
        } else {
            QMessageBox::critical(&dialog, "Ошибка", "Не удалось сохранить данные");
        }
    });

    connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    dialog.exec();
}

void MainWindow::showEmployeeDialog(int employeeId)
{
    QDialog dialog(this);
    dialog.setWindowTitle(employeeId == -1 ? "Добавление сотрудника" : "Редактирование сотрудника");
    dialog.setModal(true);
    dialog.setMinimumWidth(400);

    QFormLayout *formLayout = new QFormLayout();

    QLineEdit *editFullName = new QLineEdit();
    QLineEdit *editPhone = new QLineEdit();
    QLineEdit *editEmail = new QLineEdit();
    QLineEdit *editUsername = new QLineEdit();
    QLineEdit *editPassword = new QLineEdit();
    editPassword->setEchoMode(QLineEdit::Password);
    QComboBox *comboRole = new QComboBox();
    comboRole->addItems({"user", "admin"});

    if (employeeId != -1) {
        QMap<QString, QVariant> params;
        params["id"] = employeeId;
        QSqlQuery query = DatabaseManager::getInstance().executeQuery(
            "SELECT FullName, Phone, Email, Username, Role FROM Employees WHERE EmployeeID = :id",
            params);
        if (query.next()) {
            editFullName->setText(query.value("FullName").toString());
            editPhone->setText(query.value("Phone").toString());
            editEmail->setText(query.value("Email").toString());
            editUsername->setText(query.value("Username").toString());
            comboRole->setCurrentText(query.value("Role").toString());
        }
        editPassword->setPlaceholderText("Оставьте пустым, чтобы не менять");
    }

    formLayout->addRow("ФИО:", editFullName);
    formLayout->addRow("Телефон:", editPhone);
    formLayout->addRow("Email:", editEmail);
    formLayout->addRow("Логин:", editUsername);
    formLayout->addRow("Пароль:", editPassword);
    formLayout->addRow("Роль:", comboRole);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnSave = new QPushButton("Сохранить");
    QPushButton *btnCancel = new QPushButton("Отмена");
    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnCancel);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
    dialog.setLayout(mainLayout);

    connect(btnSave, &QPushButton::clicked, [&]() {
        if (editFullName->text().trimmed().isEmpty() || editUsername->text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, "Ошибка", "ФИО и логин обязательны");
            return;
        }

        QMap<QString, QVariant> params;
        params["fullname"] = editFullName->text().trimmed();
        params["phone"] = editPhone->text().trimmed();
        params["email"] = editEmail->text().trimmed();
        params["username"] = editUsername->text().trimmed();
        params["role"] = comboRole->currentText();

        bool success;
        if (employeeId == -1) {
            if (editPassword->text().isEmpty()) {
                QMessageBox::warning(&dialog, "Ошибка", "Введите пароль");
                return;
            }
            params["password"] = editPassword->text();
            params["hiredate"] = QDate::currentDate().toString("yyyy-MM-dd");
            success = DatabaseManager::getInstance().executeNonQuery(
                "INSERT INTO Employees (FullName, Phone, Email, Username, Password, Role, HireDate, IsActive) "
                "VALUES (:fullname, :phone, :email, :username, :password, :role, :hiredate, TRUE)",
                params);
        } else {
            if (!editPassword->text().isEmpty()) {
                params["password"] = editPassword->text();
                params["id"] = employeeId;
                success = DatabaseManager::getInstance().executeNonQuery(
                    "UPDATE Employees SET FullName=:fullname, Phone=:phone, Email=:email, "
                    "Username=:username, Password=:password, Role=:role WHERE EmployeeID=:id",
                    params);
            } else {
                params["id"] = employeeId;
                success = DatabaseManager::getInstance().executeNonQuery(
                    "UPDATE Employees SET FullName=:fullname, Phone=:phone, Email=:email, "
                    "Username=:username, Role=:role WHERE EmployeeID=:id",
                    params);
            }
        }

        if (success) {
            dialog.accept();
            loadEmployees();
        } else {
            QMessageBox::critical(&dialog, "Ошибка", "Не удалось сохранить данные");
        }
    });

    connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    dialog.exec();
}

void MainWindow::loadRooms(const QString &filter)
{
    QString query = "SELECT RoomID, RoomNumber, RoomType, Floor, Capacity, PricePerNight, Status, Description FROM Rooms";
    if (!filter.isEmpty() && filter != "Все") {
        query += " WHERE Status = :filter";
    }
    query += " ORDER BY RoomNumber";

    QMap<QString, QVariant> params;
    if (!filter.isEmpty() && filter != "Все") {
        params["filter"] = filter;
    }

    QSqlQuery sqlQuery = DatabaseManager::getInstance().executeQuery(query, params);

    ui->tableRooms->setRowCount(0);
    int row = 0;

    while (sqlQuery.next()) {
        ui->tableRooms->insertRow(row);
        ui->tableRooms->setItem(row, 0, new QTableWidgetItem(sqlQuery.value("RoomID").toString()));
        ui->tableRooms->setItem(row, 1, new QTableWidgetItem(sqlQuery.value("RoomNumber").toString()));
        ui->tableRooms->setItem(row, 2, new QTableWidgetItem(sqlQuery.value("RoomType").toString()));
        ui->tableRooms->setItem(row, 3, new QTableWidgetItem(sqlQuery.value("Floor").toString()));
        ui->tableRooms->setItem(row, 4, new QTableWidgetItem(sqlQuery.value("Capacity").toString()));
        ui->tableRooms->setItem(row, 5, new QTableWidgetItem(sqlQuery.value("PricePerNight").toString()));
        ui->tableRooms->setItem(row, 6, new QTableWidgetItem(sqlQuery.value("Status").toString()));
        ui->tableRooms->setItem(row, 7, new QTableWidgetItem(sqlQuery.value("Description").toString()));
        row++;
    }
}

void MainWindow::loadRegistration()
{
    QString query = "SELECT rj.RegistrationID, g.LastName || ' ' || g.FirstName AS GuestName, rm.RoomNumber, "
                    "rj.CheckInDate, rj.CheckOutDate, rj.TotalCost, rj.Status "
                    "FROM RegistrationJournal rj "
                    "JOIN Guests g ON rj.GuestID = g.GuestID "
                    "JOIN Rooms rm ON rj.RoomID = rm.RoomID "
                    "ORDER BY rj.CheckInDate DESC";

    QSqlQuery sqlQuery = DatabaseManager::getInstance().executeQuery(query);

    ui->tableRegistration->setRowCount(0);
    int row = 0;

    while (sqlQuery.next()) {
        ui->tableRegistration->insertRow(row);
        ui->tableRegistration->setItem(row, 0, new QTableWidgetItem(sqlQuery.value("RegistrationID").toString()));
        ui->tableRegistration->setItem(row, 1, new QTableWidgetItem(sqlQuery.value("GuestName").toString()));
        ui->tableRegistration->setItem(row, 2, new QTableWidgetItem(sqlQuery.value("RoomNumber").toString()));
        ui->tableRegistration->setItem(row, 3, new QTableWidgetItem(sqlQuery.value("CheckInDate").toDateTime().toString("dd.MM.yyyy HH:mm")));
        ui->tableRegistration->setItem(row, 4, new QTableWidgetItem(sqlQuery.value("CheckOutDate").toDateTime().toString("dd.MM.yyyy HH:mm")));
        ui->tableRegistration->setItem(row, 5, new QTableWidgetItem(sqlQuery.value("TotalCost").toString()));
        ui->tableRegistration->setItem(row, 6, new QTableWidgetItem(sqlQuery.value("Status").toString()));
        row++;
    }
}

void MainWindow::loadEmployees()
{
    QString query = "SELECT EmployeeID, FullName, Phone, Email, Username, Role, HireDate, IsActive FROM Employees ORDER BY FullName";

    QSqlQuery sqlQuery = DatabaseManager::getInstance().executeQuery(query);

    ui->tableEmployees->setRowCount(0);
    int row = 0;

    while (sqlQuery.next()) {
        ui->tableEmployees->insertRow(row);
        ui->tableEmployees->setItem(row, 0, new QTableWidgetItem(sqlQuery.value("EmployeeID").toString()));
        ui->tableEmployees->setItem(row, 1, new QTableWidgetItem(sqlQuery.value("FullName").toString()));
        ui->tableEmployees->setItem(row, 2, new QTableWidgetItem(sqlQuery.value("Phone").toString()));
        ui->tableEmployees->setItem(row, 3, new QTableWidgetItem(sqlQuery.value("Email").toString()));
        ui->tableEmployees->setItem(row, 4, new QTableWidgetItem(sqlQuery.value("Username").toString()));
        ui->tableEmployees->setItem(row, 5, new QTableWidgetItem(sqlQuery.value("Role").toString()));
        ui->tableEmployees->setItem(row, 6, new QTableWidgetItem(sqlQuery.value("HireDate").toDate().toString("dd.MM.yyyy")));
        ui->tableEmployees->setItem(row, 7, new QTableWidgetItem(sqlQuery.value("IsActive").toBool() ? "Да" : "Нет"));
        row++;
    }
}

void MainWindow::showMessage(const QString &title, const QString &message, bool isError)
{
    if (isError) {
        QMessageBox::critical(this, title, message);
    } else {
        QMessageBox::information(this, title, message);
    }
}

void MainWindow::on_buttonRefreshGuests_clicked()
{
    loadGuests();
}

void MainWindow::on_lineEditSearchGuest_textChanged(const QString &text)
{
    loadGuests(text);
}

void MainWindow::on_buttonRefreshRooms_clicked()
{
    loadRooms(ui->comboRoomFilter->currentText());
}

void MainWindow::on_comboRoomFilter_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    loadRooms(ui->comboRoomFilter->currentText());
}

void MainWindow::on_buttonRefreshRegistration_clicked()
{
    loadRegistration();
}

void MainWindow::on_buttonRefreshEmployees_clicked()
{
    loadEmployees();
}

void MainWindow::on_buttonAddGuest_clicked()
{
    showGuestDialog();
}

void MainWindow::on_buttonEditGuest_clicked()
{
    int row = ui->tableGuests->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите гостя для редактирования", true);
        return;
    }
    int guestId = ui->tableGuests->item(row, 0)->text().toInt();
    showGuestDialog(guestId);
}

void MainWindow::on_buttonDeleteGuest_clicked()
{
    int row = ui->tableGuests->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите гостя для удаления", true);
        return;
    }

    int guestId = ui->tableGuests->item(row, 0)->text().toInt();
    QString guestName = ui->tableGuests->item(row, 1)->text() + " " + ui->tableGuests->item(row, 2)->text();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
                                                              QString("Удалить гостя %1?").arg(guestName),
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QMap<QString, QVariant> params;
        params["id"] = guestId;

        bool success = DatabaseManager::getInstance().executeNonQuery(
            "DELETE FROM Guests WHERE GuestID = :id",
            params);

        if (success) {
            showMessage("Успех", "Гость удален");
            loadGuests();
        } else {
            showMessage("Ошибка", "Не удалось удалить гостя", true);
        }
    }
}

void MainWindow::on_buttonAddRoom_clicked()
{
    showRoomDialog();
}

void MainWindow::on_buttonEditRoom_clicked()
{
    int row = ui->tableRooms->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите номер для редактирования", true);
        return;
    }
    int roomId = ui->tableRooms->item(row, 0)->text().toInt();
    showRoomDialog(roomId);
}

void MainWindow::on_buttonDeleteRoom_clicked()
{
    int row = ui->tableRooms->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите номер для удаления", true);
        return;
    }

    int roomId = ui->tableRooms->item(row, 0)->text().toInt();
    QString roomNumber = ui->tableRooms->item(row, 1)->text();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
                                                              QString("Удалить номер %1?").arg(roomNumber),
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QMap<QString, QVariant> params;
        params["id"] = roomId;

        bool success = DatabaseManager::getInstance().executeNonQuery(
            "DELETE FROM Rooms WHERE RoomID = :id",
            params);

        if (success) {
            showMessage("Успех", "Номер удален");
            loadRooms();
        } else {
            showMessage("Ошибка", "Не удалось удалить номер", true);
        }
    }
}

void MainWindow::on_buttonCheckIn_clicked()
{
    int guestRow = ui->tableGuests->currentRow();
    if (guestRow < 0) {
        showMessage("Внимание", "Выберите гостя из списка", true);
        return;
    }

    int roomRow = ui->tableRooms->currentRow();
    if (roomRow < 0) {
        showMessage("Внимание", "Выберите номер из списка", true);
        return;
    }

    int guestId = ui->tableGuests->item(guestRow, 0)->text().toInt();
    int roomId = ui->tableRooms->item(roomRow, 0)->text().toInt();
    QString roomStatus = ui->tableRooms->item(roomRow, 6)->text();

    if (roomStatus != "available") {
        showMessage("Ошибка", "Номер недоступен для заселения", true);
        return;
    }

    QMap<QString, QVariant> params;
    params["guestid"] = guestId;
    params["roomid"] = roomId;
    params["employeeid"] = currentUserId;
    params["checkindate"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    bool success = DatabaseManager::getInstance().executeNonQuery(
        "INSERT INTO RegistrationJournal (GuestID, RoomID, EmployeeID, CheckInDate, Status) "
        "VALUES (:guestid, :roomid, :employeeid, :checkindate, 'active')",
        params);

    if (success) {
        QMap<QString, QVariant> updateParams;
        updateParams["id"] = roomId;
        DatabaseManager::getInstance().executeNonQuery("UPDATE Rooms SET Status = 'occupied' WHERE RoomID = :id", updateParams);

        showMessage("Успех", "Гость заселен");
        loadRooms();
        loadRegistration();
    } else {
        showMessage("Ошибка", "Не удалось заселить гостя", true);
    }
}

void MainWindow::on_buttonCheckOut_clicked()
{
    int row = ui->tableRegistration->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите запись о заселении", true);
        return;
    }

    int regId = ui->tableRegistration->item(row, 0)->text().toInt();
    QString status = ui->tableRegistration->item(row, 6)->text();

    if (status != "active") {
        showMessage("Ошибка", "Эта запись уже завершена", true);
        return;
    }

    QMap<QString, QVariant> params;
    params["id"] = regId;
    params["checkoutdate"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    params["status"] = "completed";

    bool success = DatabaseManager::getInstance().executeNonQuery(
        "UPDATE RegistrationJournal SET CheckOutDate = :checkoutdate, Status = :status WHERE RegistrationID = :id",
        params);

    if (success) {
        showMessage("Успех", "Гость выселен");
        loadRooms();
        loadRegistration();
    } else {
        showMessage("Ошибка", "Не удалось выселить гостя", true);
    }
}

void MainWindow::on_buttonAddEmployee_clicked()
{
    showEmployeeDialog();
}

void MainWindow::on_buttonEditEmployee_clicked()
{
    int row = ui->tableEmployees->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите сотрудника для редактирования", true);
        return;
    }
    int empId = ui->tableEmployees->item(row, 0)->text().toInt();
    showEmployeeDialog(empId);
}

void MainWindow::on_buttonDeleteEmployee_clicked()
{
    int row = ui->tableEmployees->currentRow();
    if (row < 0) {
        showMessage("Внимание", "Выберите сотрудника для удаления", true);
        return;
    }

    int empId = ui->tableEmployees->item(row, 0)->text().toInt();
    QString empName = ui->tableEmployees->item(row, 1)->text();

    if (empId == currentUserId) {
        showMessage("Ошибка", "Нельзя удалить самого себя", true);
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
                                                              QString("Удалить сотрудника %1?").arg(empName),
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QMap<QString, QVariant> params;
        params["id"] = empId;

        bool success = DatabaseManager::getInstance().executeNonQuery(
            "DELETE FROM Employees WHERE EmployeeID = :id",
            params);

        if (success) {
            showMessage("Успех", "Сотрудник удален");
            loadEmployees();
        } else {
            showMessage("Ошибка", "Не удалось удалить сотрудника", true);
        }
    }
}

void MainWindow::on_actionAbout_triggered()
{
    showMessage("О программе",
                "Гостиница - Система управления\n\n"
                "Версия: 1.0\n"
                "Разработчик: Жигалов Назар Русланович\n\n"
                "Программа для управления гостиницей:\n"
                "- Учет проживающих\n"
                "- Управление номерами\n"
                "- Журнал регистрации\n"
                "- Управление сотрудниками\n\n"
                "Роли пользователей:\n"
                "- Администратор: полный доступ\n"
                "- Пользователь: ограниченный доступ");
}

void MainWindow::on_actionHelp_triggered()
{
    showMessage("Справка",
                "ФУНКЦИИ ПРОГРАММЫ:\n\n"
                "1. ПРОЖИВАЮЩИЕ:\n"
                "   - Добавление: кнопка 'Добавить' - открывается форма со всеми полями\n"
                "   - Редактирование: выберите гостя, нажмите 'Редактировать'\n"
                "   - Удаление: выберите гостя, нажмите 'Удалить'\n"
                "   - Поиск: введите текст в поле поиска\n\n"
                "2. НОМЕРА:\n"
                "   - Добавление: кнопка 'Добавить' - заполните все поля\n"
                "   - Редактирование: выберите номер, нажмите 'Редактировать'\n"
                "   - Удаление: выберите номер, нажмите 'Удалить'\n"
                "   - Фильтр: выберите статус в выпадающем списке\n\n"
                "3. ЖУРНАЛ РЕГИСТРАЦИИ:\n"
                "   - Заселение: выберите гостя и свободный номер, нажмите 'Заселить'\n"
                "   - Выселение: выберите активную запись, нажмите 'Выселить'\n\n"
                "4. СОТРУДНИКИ (только для администратора):\n"
                "   - Добавление/Редактирование/Удаление сотрудников\n\n");
}

void MainWindow::on_actionExit_triggered()
{
    QApplication::quit();
}
