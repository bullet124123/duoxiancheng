#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_sock = new QTcpSocket(this);
    connect(m_sock, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(m_sock, &QTcpSocket::errorOccurred, this, &MainWindow::onSocketError);
    connect(ui->btnConnect, &QPushButton::clicked, this, &MainWindow::onConnectBtnClicked);
    connect(ui->btnSend, &QPushButton::clicked, this, &MainWindow::onSendBtnClicked);
}

MainWindow::~MainWindow()
{
    m_sock->disconnectFromHost();
    delete ui;
}

void MainWindow::onConnectBtnClicked()
{
    m_sock->connectToHost("127.0.0.1", 8888);
    ui->textBrowser->append("正在连接服务器...");
}

void MainWindow::onSendBtnClicked()
{
    QString text = ui->lineEdit->text();
    m_sock->write(text.toUtf8());
    ui->lineEdit->clear();
}

void MainWindow::onReadyRead()
{
    QByteArray data = m_sock->readAll();
    ui->textBrowser->append("收到：" + QString::fromUtf8(data));
}

void MainWindow::onSocketError(QAbstractSocket::SocketError err)
{
    Q_UNUSED(err);
    ui->textBrowser->append("连接出错：" + m_sock->errorString());
}
