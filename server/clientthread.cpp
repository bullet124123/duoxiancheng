#include "clientthread.h"
#include <QDebug>

ClientThread::ClientThread(qintptr socketId, QObject *parent)
    : QThread(parent), m_socketId(socketId)
{
}

void ClientThread::run()
{
    m_socket = new QTcpSocket;
    if (!m_socket->setSocketDescriptor(m_socketId))
    {
        m_socket->deleteLater();
        return;
    }
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientThread::onRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientThread::onDisconnected);
    exec();
}

void ClientThread::onRead()
{
    QByteArray data = m_socket->readAll();
    QString text = QString::fromUtf8(data);
    emit recvMessage(text);
}

void ClientThread::onDisconnected()
{
    emit clientDisconnect();
    m_socket->deleteLater();
    exit();
}

void ClientThread::sendMessage(const QString &msg)
{
    if (m_socket)
    {
        m_socket->write(msg.toUtf8());
    }
}
