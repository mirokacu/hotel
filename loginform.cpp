#include "LoginForm.h"
#include "ui_LoginForm.h"
#include "RegisterForm.h"
#include "MainWindow.h"
#include "DatabaseManager.h"
#include <QMessageBox>
#include <QApplication>

LoginForm::LoginForm(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginForm),
    currentUserId(-1)
{
    ui->setupUi(this);
}

LoginForm::~LoginForm()
{
    delete ui;
}

void LoginForm::on_buttonLogin_clicked()
{
    QString username = ui->lineEditUsername->text().trimmed();
    QString password = ui->lineEditPassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        ui->labelError->setText("Заполните все поля");
        return;
    }

    QMap<QString, QVariant> params;
    params["username"] = username;
    params["password"] = password;

    QSqlQuery query = DatabaseManager::getInstance().executeQuery(
        "SELECT EmployeeID, Role FROM Employees WHERE Username = :username AND Password = :password AND IsActive = TRUE",
        params
        );

    if (query.next()) {
        currentUserId = query.value("EmployeeID").toInt();
        currentUserRole = query.value("Role").toString();

        MainWindow *mainWindow = new MainWindow(currentUserId, currentUserRole);
        mainWindow->show();
        this->close();
    } else {
        ui->labelError->setText("Неверный логин или пароль");
    }
}

void LoginForm::on_buttonRegister_clicked()
{
    RegisterForm registerForm;
    registerForm.exec();
}

void LoginForm::on_buttonExit_clicked()
{
    QApplication::quit();
}
