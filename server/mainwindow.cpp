#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QDebug>

ClientWorker::ClientWorker(QObject *parent)
    : QObject(parent)
{}

void ClientWorker::setSocketDescriptor(qintptr fd)
{
    m_fd = fd;
}

void ClientWorker::startWork()
{
    m_socket = new QTcpSocket(this);
    if (!m_socket->setSocketDescriptor(m_fd))
    {
        qDebug() << "setSocketDescriptor failed";
        emit workerDisconnect();
        return;
    }
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientWorker::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientWorker::onDisconnected);
}

void ClientWorker::onBroadcast(const QByteArray &msg)
{
    if (m_socket && m_socket->isOpen())
    {
        m_socket->write(msg);
    }
}

void ClientWorker::onReadyRead()
{
    QByteArray data = m_socket->readAll();
    emit recvMsg(data);
}

void ClientWorker::onDisconnected()
{
    emit workerDisconnect();
    m_socket->deleteLater();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection, this, [](){});
    connect(ui->btnStart, &QPushButton::clicked, this, &MainWindow::onStartServer);
    connect(ui->btnSend, &QPushButton::clicked, this, &MainWindow::onSendBroadcast);
}

MainWindow::~MainWindow()
{
    m_server->close();
    for (auto w : m_workers)
    {
        QThread *th = w->thread();
        th->quit();
        th->wait();
        w->deleteLater();
    }
    delete ui;
}

void MainWindow::incomingConnection(qintptr socketDescriptor)
{
    QThread *th = new QThread;
    ClientWorker *worker = new ClientWorker;
    worker->setSocketDescriptor(socketDescriptor);
    worker->moveToThread(th);

    connect(th, &QThread::started, worker, &ClientWorker::startWork);
    connect(worker, &ClientWorker::recvMsg, this, &MainWindow::onRecvFromClient);
    connect(worker, &ClientWorker::workerDisconnect, this, &MainWindow::removeWorker);
    th->start();

    m_workers.append(worker);
    ui->textBrowser->append("新客户端接入，分配独立线程");
}

void MainWindow::onStartServer()
{
    if (m_server->isListening())
        return;
    if (m_server->listen(QHostAddress::Any, 8888))
    {
        ui->textBrowser->append("✅ 服务端启动，端口 8888");
    }
    else
    {
        ui->textBrowser->append("❌ 启动失败：" + m_server->errorString());
    }
}

void MainWindow::onSendBroadcast()
{
    QString text = ui->lineEdit->text();
    QByteArray data = text.toUtf8();
    for (auto w : m_workers)
    {
        QMetaObject::invokeMethod(w, "onBroadcast", Q_ARG(QByteArray, data));
    }
    ui->lineEdit->clear();
}

void MainWindow::onRecvFromClient(const QByteArray &msg)
{
    QString txt = QString::fromUtf8(msg);
    ui->textBrowser->append("收到消息：" + txt);
    // 收到客户端消息，转发给全部客户端
    for (auto w : m_workers)
    {
        QMetaObject::invokeMethod(w, "onBroadcast", Q_ARG(QByteArray, msg));
    }
}

void MainWindow::removeWorker()
{
    ClientWorker *w = qobject_cast<ClientWorker*>(sender());
    if (!w) return;
    m_workers.removeOne(w);
    QThread *th = w->thread();
    th->quit();
    th->wait();
    w->deleteLater();
    ui->textBrowser->append("一个客户端断开");
}
