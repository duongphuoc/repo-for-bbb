#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnToggleLed_clicked(); // Slot cho nút bấm

private:
    Ui::MainWindow *ui;
    bool isLedOn; // Biến lưu trạng thái LED
};
#endif // MAINWINDOW_H