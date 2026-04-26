#ifndef LOGINFORM_H
#define LOGINFORM_H

#include <QDialog>

namespace Ui {
class LoginForm;
}

class LoginForm : public QDialog
{
    Q_OBJECT

public:
    explicit LoginForm(QWidget *parent = nullptr);
    ~LoginForm();

private slots:
    void on_buttonLogin_clicked();
    void on_buttonRegister_clicked();
    void on_buttonExit_clicked();

private:
    Ui::LoginForm *ui;
    int currentUserId;
    QString currentUserRole;
};

#endif
