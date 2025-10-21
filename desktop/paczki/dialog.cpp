#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent, char info_code)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    label = ui->label;
    if(info_code == 1){
        label->setText("Dane przesłki zostały wprowadzone");
    }
    else if(info_code == 2){
        label->setText("Nieprawidłowa liczba cyfr w kodzie pocztowym");
    }
    else if(info_code == 3){
        label->setText("Kod pocztowy powinien się składać z samych cyfr");
    }
    else{
        label->setText("Undefined exception");
    }
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::on_pushButton_clicked()
{
    delete this;
}

