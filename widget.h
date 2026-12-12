#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <qlistwidget.h>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

struct doItem
{
    QString content;
    bool finished;
};

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    QStringList loadRecent();
private slots:
    void on_pushButton_clicked();

    void on_deletebtn_clicked();

    void on_clearbtn_clicked();

    void on_savebtn_clicked();

    void on_Oppenfilebtn_clicked();

    void on_serchLineEdit_textChanged(const QString &arg1);

private:
    Ui::Widget *ui;
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    // 数据容器,管理所有待办
    QList<doItem> todoList;

   // void refreshListWidget();   // 根据 todoList 刷新列表界面
    void updateLabelCount();    // 更新底部数量标签
    //过滤关键词，默认空，全部显示
    void refreshListWidget(const QString &filter = "");


};
#endif // WIDGET_H
