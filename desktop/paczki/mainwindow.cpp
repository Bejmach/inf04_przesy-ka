#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    price_label = ui->price;
    post_code = ui->mail_code;
}

MainWindow::~MainWindow()
{
    delete ui;
}

//1 - valid
//2 - wrong size
//3 - not all numbers
char validate_code(std::string code){
    if(code.length() != 5){
        return 2;
    }
    const char* chars = code.c_str();
    for (int i=0; i<code.length(); i++){
        if(chars[i] < '0' || chars[i] > '9'){
            return 3;
        }
    }
    return 1;
}

void MainWindow::on_radioButton_clicked()
{
    price = "1 zł";
}


void MainWindow::on_radioButton_2_clicked()
{
    price = "1,5 zł";
}


void MainWindow::on_radioButton_3_clicked()
{
    price = "10 zł";
}


void MainWindow::on_check_clicked()
{
    price_label->setText("Cena: " + price);
}


void MainWindow::on_confirm_clicked()
{
    char info_code = validate_code(post_code->text().toStdString());
    Dialog* dialog = new Dialog(this, info_code);
    dialog->show();
}

