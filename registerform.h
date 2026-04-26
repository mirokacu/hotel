#ifndef REGISTERFORM_H
#define REGISTERFORM_H

#include <QDialog>

namespace Ui {
class RegisterForm;
}

class RegisterForm : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterForm(QWidget *parent = nullptr);
    ~RegisterForm();

private slots:
    void on_buttonRegister_clicked();
    void on_buttonCancel_clicked();

private:
    Ui::RegisterForm *ui;
    bool validateInputs();
    bool isUsernameExists(const QString& username);
    bool isEmailExists(const QString& email);
};

#endif
