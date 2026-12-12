#include "widget.h"
#include "ui_widget.h"

#include <QFile>
#include <QMessageBox>
#include <QStringLiteral>
#include <QTextStream>
#include <QDebug>
#include <QFileDialog>
#include <QSettings>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setLayout(ui->verticalLayout);
    this->setWindowTitle (QString::fromLocal8Bit("代办事件记录表"));
    connect(ui->lineEdit,SIGNAL(returnPressed()),this,SLOT(on_pushButton_clicked()));//enter输入
    ui->listWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    //双击已完成
    connect(ui->listWidget, &QListWidget::itemDoubleClicked,
            this, &Widget::on_listWidget_itemDoubleClicked);
    //删除选中项
    connect(ui->deletebtn,&QPushButton::clicked,[=](){

        // 收集所有选中行号
        QListWidgetItem *item;
        QList<int> rowsToDel;
        for (auto item : ui->listWidget->selectedItems())
        {
            int r = ui->listWidget->row(item);
            rowsToDel.append(r);//末尾追加行号
        }

        // 从大到小排序
        sort(rowsToDel.begin(), rowsToDel.end(), std::greater<int>());//greater返回大者至开头

        for (int r : rowsToDel)
        {
            if (r >= 0 && r < todoList.size())
            {
                todoList.removeAt(r);
            }
        }

        refreshListWidget();  // 统一刷新界面

        /*此写法因为QList要求各个元素紧密排列，删除第一个之后，后面的行号依次进一，导致越界，不存在该下标
         auto selItems = ui->listWidget->selectedItems();
        for(auto *item : selItems){
            int r = ui->listWidget->row(item);//获取选中项下标
            todoList.removeAt(r);
             refreshListWidget();
            //delete item;
            //updateLabelCount();
        }*/
    });
    updateLabelCount();
}

Widget::~Widget()
{
    delete ui;
}

//添加内容
void Widget::on_pushButton_clicked()
{   //捕获文本
    QString txt =ui->lineEdit->text();
    //判断非空
    if(!txt.isEmpty()){

        doItem newTodo;
        newTodo.content = txt;
        newTodo.finished = false;
        todoList.append(newTodo);
        ui->lineEdit->clear();
        refreshListWidget();

    }
}

//清空全部
void Widget::on_clearbtn_clicked()
{

    QMessageBox::StandardButton ret = QMessageBox::question(
                this,
                QString::fromLocal8Bit("确认"),
                QString::fromLocal8Bit("确定要清空全部待办事项吗？"),
                QMessageBox::Yes | QMessageBox::No);
    if(ret==QMessageBox::Yes){
        todoList.clear();
        refreshListWidget();
    }
}


//更新状态
void Widget::refreshListWidget(const QString &filter)
{
    ui->listWidget->clear();
        QString key = filter.trimmed();

        for (const auto &todo : todoList)
        {
            // 关键词不为空
            if (!key.isEmpty() && !todo.content.contains(key, Qt::CaseInsensitive))
            {
                continue;
            }

            QString showText;
            if (todo.finished)
            {
                showText = QString::fromLocal8Bit("已完成 %1").arg(todo.content);
            }
            else
            {
                showText = todo.content;
            }
            ui->listWidget->addItem(showText);
        }
        updateLabelCount();
}
//删除选中项
void Widget::on_deletebtn_clicked()
{


}

void Widget::updateLabelCount()
{

    int total = ui->listWidget->count();
    ui->updateLabel->setText(
                QString::fromLocal8Bit("当前共有 %1 条待办").arg(total));
}
void Widget::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    // 获取行号
    int row = ui->listWidget->row(item);
    if (row < 0 || row >= todoList.size())
        return;
    // 修改内存数据
    todoList[row].finished = !todoList[row].finished;
    //刷新界面
    refreshListWidget();
}
//保存文件
void Widget::on_savebtn_clicked()
{
    //打开文件
    QFile file;
    file.setFileName("D:/Qt/work.txt");

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        qDebug() << "file open error";
        return;
    }

    QTextStream out(&file);
    //输出写入
    for (const auto &task : todoList)
    {

    out << task.content << "|" << (task.finished ? "1" : "0") << "\n";
    }
    file.close();
}

//打开之前保存的代办事件  保存格式为GBK

void Widget::on_Oppenfilebtn_clicked()
{
    QSettings setting("TodoApp", "Todo");
    QString lastPath = setting.value("lastOpenPath", ".").toString();

    QString filePath = QFileDialog::getOpenFileName(
                this,
                tr("选择待办文件"),
                lastPath,
                tr("文本文件 (*.txt);;所有文件 (*)")
                );

    if (filePath.isEmpty())
        return;

    setting.setValue("lastOpenPath", filePath);

    todoList.clear();
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "错误", "打开失败");
        return;
    }
    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split("|");
        if (parts.size() < 2) continue;

        doItem t;
        t.content = parts[0].trimmed();
        t.finished = (parts[1].trimmed() == "1");
        todoList.append(t);
    }
    refreshListWidget();
    file.close();

    //刷新界面
    refreshListWidget();
    updateLabelCount();
}

void Widget::on_serchLineEdit_textChanged(const QString &arg1)
{
    refreshListWidget(arg1);
}
