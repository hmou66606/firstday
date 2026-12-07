#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    QWidget *central = new QWidget(this);
        QVBoxLayout *layout = new QVBoxLayout(central);
        layout->setSpacing(8);
        layout->setContentsMargins(10,10,10,10);
        QLineEdit *editInput = new QLineEdit;
           editInput->setPlaceholderText("请输入要添加的记录");


}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_pushButton_clicked()
{
       QString txt =ui->lineEdit->text();
       if(!txt.isEmpty()){
           ui->listWidget->addItem(txt);
           ui->lineEdit->clear();
       }
}
