#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QList>
#include <QJsonObject>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ClientWorker : public QObject
{
    Q_OBJECT
public:
    explicit ClientWorker(QObject *parent = nullptr);
    void setSocket(QTcpSocket *s);
    QString userName;
signals:
    void recvData(const QByteArray &);
    void workerDisconnect();
public slots:
    Q_INVOKABLE void sendAll(const QByteArray &msg);
    void onReadyRead();
    void onDisconnected();
private:
    QTcpSocket *m_socket = nullptr;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void onStartServer();
    void onNewConn();
    void onServerSend();
    void onRecvFromClient(const QByteArray &data);
    void removeWorker();
    void broadcastUserList();
    void broadcastByteArray(const QByteArray &ba);

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server;
    QList<ClientWorker*> m_workers;
};
#endif
