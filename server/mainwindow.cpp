#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection, this, &MainWindow::onNewConnection);
    connect(ui->btnStart, &QPushButton::clicked, this, &MainWindow::onStartBtnClicked);
    connect(ui->btnSend, &QPushButton::clicked, this, &MainWindow::onSendBtnClicked);
}

MainWindow::~MainWindow()
{
    m_server->close();
    for(auto t : m_threadList)
    {
        t->quit();
        t->wait();
    }
    delete ui;
}

void MainWindow::onStartBtnClicked()
{
    if (!m_server->isListening())
    {
        m_server->listen(QHostAddress::Any, 8888);
        ui->textBrowser->append("服务端启动，端口 8888");
    }
}

void MainWindow::onNewConnection()
{
    qintptr sockId = m_server->nextPendingConnection()->socketDescriptor();
    ClientThread *th = new ClientThread(sockId, this);
    connect(th, &ClientThread::recvMessage, this, &MainWindow::onRecvMsg);
    connect(th, &ClientThread::clientDisconnect, this, &MainWindow::onClientLeave);
    m_threadList.append(th);
    th->start();
    ui->textBrowser->append("新客户端接入");
}

void MainWindow::onRecvMsg(const QString &msg)
{
    ui->textBrowser->append("收到：" + msg);
}

void MainWindow::onClientLeave()
{
    ClientThread *th = qobject_cast<ClientThread*>(sender());
    m_threadList.removeOne(th);
    th->quit();
    th->wait();
    th->deleteLater();
    ui->textBrowser->append("客户端断开");
}

void MainWindow::onSendBtnClicked()
{
    QString sendText = ui->lineEdit->text();
    for(auto t : m_threadList)
    {
        t->sendMessage(sendText);
    }
    ui->textBrowser->append("广播：" + sendText);
    ui->lineEdit->clear();
}
