#include "RegisterForm.h"
#include "ui_RegisterForm.h"
#include "DatabaseManager.h"
#include <QMessageBox>
#include <QDate>

RegisterForm::RegisterForm(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RegisterForm)
{
    ui->setupUi(this);
}

RegisterForm::~RegisterForm()
{
    delete ui;
}

bool RegisterForm::validateInputs()
{
    if (ui->lineEditFullName->text().trimmed().isEmpty() ||
        ui->lineEditPhone->text().trimmed().isEmpty() ||
        ui->lineEditEmail->text().trimmed().isEmpty() ||
        ui->lineEditUsername->text().trimmed().isEmpty() ||
        ui->lineEditPassword->text().isEmpty()) {
        ui->labelError->setText("Заполните все поля");
        return false;
    }

    if (ui->lineEditPassword->text() != ui->lineEditConfirmPassword->text()) {
        ui->labelError->setText("Пароли не совпадают");
        return false;
    }

    if (ui->lineEditPassword->text().length() < 6) {
        ui->labelError->setText("Пароль должен быть не менее 6 символов");
        return false;
    }

    if (!ui->lineEditEmail->text().contains("@")) {
        ui->labelError->setText("Введите корректный email");
        return false;
    }

    if (isUsernameExists(ui->lineEditUsername->text().trimmed())) {
        ui->labelError->setText("Логин уже существует");
        return false;
    }

    if (isEmailExists(ui->lineEditEmail->text().trimmed())) {
        ui->labelError->setText("Email уже существует");
        return false;
    }

    return true;
}

bool RegisterForm::isUsernameExists(const QString& username)
{
    QMap<QString, QVariant> params;
    params["username"] = username;

    QSqlQuery query = DatabaseManager::getInstance().executeQuery(
        "SELECT COUNT(*) FROM Employees WHERE Username = :username",
        params
        );

    if (query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

bool RegisterForm::isEmailExists(const QString& email)
{
    QMap<QString, QVariant> params;
    params["email"] = email;

    QSqlQuery query = DatabaseManager::getInstance().executeQuery(
        "SELECT COUNT(*) FROM Employees WHERE Email = :email",
        params
        );

    if (query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

void RegisterForm::on_buttonRegister_clicked()
{
    if (!validateInputs()) {
        return;
    }

    QMap<QString, QVariant> params;
    params["fullname"] = ui->lineEditFullName->text().trimmed();
    params["phone"] = ui->lineEditPhone->text().trimmed();
    params["email"] = ui->lineEditEmail->text().trimmed();
    params["username"] = ui->lineEditUsername->text().trimmed();
    params["password"] = ui->lineEditPassword->text();
    params["hiredate"] = QDate::currentDate().toString("yyyy-MM-dd");

    bool success = DatabaseManager::getInstance().executeNonQuery(
        "INSERT INTO Employees (FullName, Phone, Email, Username, Password, Role, HireDate, IsActive) "
        "VALUES (:fullname, :phone, :email, :username, :password, 'user', :hiredate, TRUE)",
        params
        );

    if (success) {
        QMessageBox::information(this, "Успех", "Регистрация прошла успешно! Теперь вы можете войти.");
        accept();
    } else {
        ui->labelError->setText("Ошибка при регистрации");
    }
}

void RegisterForm::on_buttonCancel_clicked()
{
    reject();
}
