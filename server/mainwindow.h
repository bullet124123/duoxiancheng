#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QList>
#include "clientthread.h"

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
    void onNewConnection();
    void onRecvMsg(const QString &msg);
    void onClientLeave();
    void onStartBtnClicked();
    void onSendBtnClicked();

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server;
    QList<ClientThread*> m_threadList;
};

#endif // MAINWINDOW_H
