#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

// Thêm các thư viện C chuẩn
#include <iostream>
#include <using name space std>
#include <fcntl.h>
#include <unistd.h>
#include <cstring> // Dùng cstring thay vì string.h trong C++
#include <sys/types.h>
#include <sys/stat.h>
#include <cerrno>

#define LED_SYSFS_PATH "/sys/class/simple_led/simple_led/simple_led"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , isLedOn(false) // Khởi tạo mặc định LED tắt
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// void MainWindow::on_btnToggleLed_clicked()
// {
//     const bool nextState = !isLedOn;
//     const char *command = nextState ? "led on" : "led off";
//     const size_t length = std::strlen(command);

//     int fd = ::open(LED_SYSFS_PATH, O_WRONLY);
//     if (fd < 0) {
//         qDebug() << "Không mở được" << LED_SYSFS_PATH
//                  << ":" << std::strerror(errno);
//         return;
//     }

//     ssize_t written = ::write(fd, command, length);
//     ::close(fd);

//     if (written != static_cast<ssize_t>(length)) {
//         qDebug() << "Ghi lệnh LED thất bại:"
//                  << (written < 0 ? std::strerror(errno) : "ghi thiếu byte");
//         return;
//     }

//     isLedOn = nextState;
//     ui->btnToggleLed->setText(isLedOn ? "Tắt LED" : "Bật LED");
//     qDebug() << (isLedOn ? "Đã bật LED" : "Đã tắt LED");
// }

void MainWindow::on_btnToggleLed_clicked(){
static int led_state = 1;
const char* msg = NULL;
int file = open(LED_SYSFS_PATH, O_RDWR);
if(file < 0){
    std::cout <<"failed to open file\n" << std::endl;
}
else{
    if(led_state == 1){
        msg = "led on";
        write(file , msg, strlen(msg));
    }
    else{
        msg = "led off";
        write(file , msg, strlen(msg));
    }
}
led_state = !led_state;
::close(file);
}