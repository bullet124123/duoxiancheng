#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>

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
    void onConnectBtnClicked();
    void onSendBtnClicked();
    void onReadyRead();
    void onSocketError(QAbstractSocket::SocketError err);

private:
    Ui::MainWindow *ui;
    QTcpSocket *m_sock;
};

#endif // MAINWINDOW_H
