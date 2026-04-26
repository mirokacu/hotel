#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(int userId, QString userRole, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_buttonAddGuest_clicked();
    void on_buttonEditGuest_clicked();
    void on_buttonDeleteGuest_clicked();
    void on_buttonRefreshGuests_clicked();
    void on_lineEditSearchGuest_textChanged(const QString &text);

    void on_buttonAddRoom_clicked();
    void on_buttonEditRoom_clicked();
    void on_buttonDeleteRoom_clicked();
    void on_buttonRefreshRooms_clicked();
    void on_comboRoomFilter_currentIndexChanged(int index);

    void on_buttonCheckIn_clicked();
    void on_buttonCheckOut_clicked();
    void on_buttonRefreshRegistration_clicked();

    void on_buttonAddEmployee_clicked();
    void on_buttonEditEmployee_clicked();
    void on_buttonDeleteEmployee_clicked();
    void on_buttonRefreshEmployees_clicked();

    void on_actionAbout_triggered();
    void on_actionHelp_triggered();
    void on_actionExit_triggered();

private:
    Ui::MainWindow *ui;
    int currentUserId;
    QString currentUserRole;

    void loadGuests(const QString &search = "");
    void loadRooms(const QString &filter = "");
    void loadRegistration();
    void loadEmployees();
    void setupAccessRights();
    void showMessage(const QString &title, const QString &message, bool isError = false);
    void setupTableWidget(QTableWidget *table, const QStringList &headers);

    void showGuestDialog(int guestId = -1);
    void showRoomDialog(int roomId = -1);
    void showEmployeeDialog(int employeeId = -1);
};

#endif
