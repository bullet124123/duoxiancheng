#ifndef CLIENTTHREAD_H
#define CLIENTTHREAD_H

#include <QThread>
#include <QTcpSocket>

class ClientThread : public QThread
{
    Q_OBJECT
public:
    explicit ClientThread(qintptr socketId, QObject *parent = nullptr);
    void run() override;
    void sendMessage(const QString &msg);

signals:
    void recvMessage(const QString &msg);
    void clientDisconnect();

private slots:
    void onRead();
    void onDisconnected();

private:
    qintptr m_socketId;
    QTcpSocket *m_socket = nullptr;
};

#endif // CLIENTTHREAD_H
