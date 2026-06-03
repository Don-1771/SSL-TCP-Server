#include "server.h"
//---------------------------------------------------------------------------------------
Server::Server(QObject *parent)
    : QTcpServer{parent}
{}
//---------------------------------------------------------------------------------------
void Server::setCertPath(const QString &newCertPath)
{
    m_certPath = newCertPath;
}
//---------------------------------------------------------------------------------------
void Server::setKeyPath(const QString &newKeyPath)
{
    m_keyPath = newKeyPath;
}
//---------------------------------------------------------------------------------------
void Server::disconnected()
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "Disconnected" << socket;
    deleteLater();
}
//---------------------------------------------------------------------------------------
void Server::readyRead()
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "readyRead" << socket;

    qInfo() << socket->readAll();
    socket->waitForReadyRead();

    QByteArray data("Hello world!\r\n");
    QByteArray response;
    response.append("HTTP/1.1 200 OK\r\n");
    response.append("Content-Type: text/plain\r\n");
    response.append("Content-Length: " + QString::number(data.length()).toUtf8() + "\r\n");
    response.append("Connection: close\r\n");
    response.append("\r\n");
    response.append(data);
    socket->write(response);
    socket->waitForBytesWritten();

    socket->close();
    deleteLater();
}
//---------------------------------------------------------------------------------------
void Server::encrypted()
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "Encrypted" << socket;
}
//---------------------------------------------------------------------------------------
void Server::encryptedBytesWritten(qint64 written)
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "EncryptedBytesWritten" << socket;
}
//---------------------------------------------------------------------------------------
void Server::modeChanged(QSslSocket::SslMode mode)
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qDebug() << "modeChanged" << socket;
}
//---------------------------------------------------------------------------------------
void Server::sslErrors(const QList<QSslError> &errors)
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "SslErrors" << socket;
    socket->ignoreSslErrors();
}
//---------------------------------------------------------------------------------------
void Server::peerVerifyError(const QSslError &error)
{
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "PeerVerifyError" << socket;
}
//---------------------------------------------------------------------------------------
void Server::socketError(QAbstractSocket::SocketError err)
{
    QMetaEnum metaEnum = QMetaEnum::fromType<QAbstractSocket::SocketError>();
    QSslSocket* socket = qobject_cast<QSslSocket*>(sender());
    qInfo() << "socketError: " << socket << metaEnum.valueToKey(err);
}
//---------------------------------------------------------------------------------------
void Server::incomingConnection(qintptr handle)
{
    QSslSocket* socket = new QSslSocket(this);
    connect(socket, &QSslSocket::disconnected, this, &Server::disconnected);
    connect(socket, &QSslSocket::readyRead, this, &Server::readyRead);
    connect(socket, &QSslSocket::encrypted, this, &Server::encrypted);
    connect(socket, &QSslSocket::encryptedBytesWritten, this, &Server::encryptedBytesWritten);
    connect(socket, &QSslSocket::modeChanged, this, &Server::modeChanged);
    connect(socket, &QSslSocket::sslErrors, this, &Server::sslErrors);
    connect(socket, &QSslSocket::peerVerifyError, this, &Server::peerVerifyError);
    connect(socket, &QSslSocket::errorOccurred, this, &Server::socketError);

    qInfo() << "Connect" << socket;
    socket->setSocketDescriptor(handle);
    socket->setLocalCertificate(m_certPath, QSsl::Pem); //Устанавливает локальный сокет к первому найденному в файле m_certPath, который анализируется в соответствии с указанным format.
    socket->setPrivateKey(m_keyPath, QSsl::Rsa, QSsl::Pem);
    socket->setPeerVerifyMode(QSslSocket::VerifyNone);//Сертификат не будет запрашиваться у однорангового узла.
    //Вы можете включить этот режим, если вам не нужна идентификация другой стороны соединения.
    //Соединение по-прежнему будет зашифровано, и ваш сокет по-прежнему будет отправлять свой локальный сертификат одноранговому узлу по запросу.

    QList<QSslCertificate> localChain;
    QSslCertificate cert;
    cert.fromPath(m_certPath);
    localChain.append(cert);

    socket->setLocalCertificateChain(localChain); //Устанавливает цепочку сертификатов, которая будет представлена ​​партнеру во время SSL-рукопожатия
    socket->setProtocol(QSsl::TlsV1_2); //Устанавливает протокол SSL сокета наprotocol.
    //Это повлияет на следующее инициированное рукопожатие;
    //вызов этой функции для уже зашифрованного сокета не повлияет на протокол сокета.

    socket->startServerEncryption(); //инициирует SSL-рукопожатие

}
//---------------------------------------------------------------------------------------





























