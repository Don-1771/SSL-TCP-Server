#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>
#include <QSslSocket>
#include <QMetaEnum>

class Server : public QTcpServer
{
    Q_OBJECT
private:
    QString m_certPath;
    QString m_keyPath;
public:
    explicit Server(QObject *parent = nullptr);

    void setCertPath(const QString &newCertPath);
    void setKeyPath(const QString &newKeyPath);

signals:
private slots:
    void disconnected();
    void readyRead();
    void encrypted();
    void encryptedBytesWritten(qint64 written);
    void modeChanged(QSslSocket::SslMode mode);
    void sslErrors(const QList<QSslError> &errors);
    void peerVerifyError(const QSslError &error);
    void socketError(QAbstractSocket::SocketError err);

    // QTcpServer interface
protected:
    void incomingConnection(qintptr handle);
};


#endif // SERVER_H
