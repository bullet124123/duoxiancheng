#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTcpSocket>
#include <QJsonObject>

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
    void onConnectServer();
    void onSendMsg();
    void onReadyRead();
    void onConnected();
    void onErrorOccurred(QAbstractSocket::SocketError err);
    void onDisconnected();

private:
    void handleJson(const QJsonObject& obj);
    Ui::MainWindow *ui;
    QTcpSocket *m_sock;
    QString m_nickName;
};
#endif
