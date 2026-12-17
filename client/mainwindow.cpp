#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonArray>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_sock = new QTcpSocket(this);
    connect(ui->btnConnect, &QPushButton::clicked, this, &MainWindow::onConnectServer);
    connect(ui->btnSend, &QPushButton::clicked, this, &MainWindow::onSendMsg);

    connect(m_sock, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(m_sock, &QTcpSocket::connected, this, &MainWindow::onConnected);
    connect(m_sock, &QTcpSocket::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(m_sock, &QTcpSocket::disconnected, this, &MainWindow::onDisconnected);
}

MainWindow::~MainWindow()
{
    m_sock->abort();
    delete ui;
}

void MainWindow::onConnectServer()
{
    m_nickName = ui->leName->text().trimmed();
    if(m_nickName.isEmpty())
    {
        ui->textBrowser->append("请输入昵称！");
        return;
    }
    if(m_sock->state() == QTcpSocket::ConnectedState) return;
    m_sock->abort();
    m_sock->connectToHost("127.0.0.1", 8888);
    ui->textBrowser->append("正在连接服务器...");
}

void MainWindow::onSendMsg()
{
    QString t = ui->lineEdit->text().trimmed();
    if(t.isEmpty()) return;
    QJsonObject obj;
    obj["type"] = "message";
    obj["sender"] = m_nickName;
    obj["text"] = t;
    QByteArray ba = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    m_sock->write(ba);
    ui->lineEdit->clear();
}

void MainWindow::onReadyRead()
{
    QByteArray d = m_sock->readAll();
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(d, &err);
    if(err.error != QJsonParseError::NoError) return;
    handleJson(doc.object());
}

void MainWindow::handleJson(const QJsonObject &obj)
{
    QString type = obj["type"].toString();
    if(type == "newuser")
    {
        QString name = obj["username"].toString();
        ui->textBrowser->append(QString("[系统]新用户 %1 上线").arg(name));
    }
    else if(type == "message")
    {
        QString sender = obj["sender"].toString();
        QString text = obj["text"].toString();
        ui->textBrowser->append(QString("%1：%2").arg(sender,text));
    }
    else if(type == "userlist")
    {
        ui->listWidget->clear();
        QJsonArray arr = obj["userlist"].toArray();
        for(auto v : arr)
        {
            ui->listWidget->addItem(v.toString());
        }
    }
}

void MainWindow::onConnected()
{
    ui->textBrowser->append("✅ 连接成功");
    QJsonObject loginObj;
    loginObj["type"] = "login";
    loginObj["username"] = m_nickName;
    QByteArray ba = QJsonDocument(loginObj).toJson(QJsonDocument::Compact);
    m_sock->write(ba);
}

void MainWindow::onErrorOccurred(QAbstractSocket::SocketError)
{
    ui->textBrowser->append("❌ " + m_sock->errorString());
}

void MainWindow::onDisconnected()
{
    ui->textBrowser->append("与服务器断开");
    ui->listWidget->clear();
}
