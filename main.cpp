#include <QApplication>
#include <QMessageBox>
#include "LoginForm.h"
#include "DatabaseManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (!DatabaseManager::getInstance().connect()) {
        QMessageBox::critical(nullptr, "Ошибка", "Не удалось подключиться к базе данных");
        return -1;
    }

    LoginForm login;
    login.show();

    return app.exec();
}
