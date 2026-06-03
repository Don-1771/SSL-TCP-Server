#include <QCoreApplication>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include "server.h"

void test_server(){

    Server server;
    server.setCertPath("C:/C++/Qt/SSL/server.crt");
    server.setKeyPath("C:/C++/Qt/SSL/server.key");

    if(!server.listen(QHostAddress::Any, 2020))
    {
        qInfo() << server.errorString();
    }
    else
    {
        qInfo() << "Listening on " << server.serverAddress() << ":" << server.serverPort();
    }
}



int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QNetworkAccessManager manager;
    QNetworkRequest request(QUrl("https://postman-echo.com/get"));
    QNetworkReply* reply = manager.get(request); //Отправляет запрос GET на https://postman-echo.com/get
    //Без QEventLoop: get -> код побежал дальше -> ответа ещё нет
    QEventLoop loop;
    //get -> ждем сигнал finished -> ответ готов -> идём дальше
    a.connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);//программа ждёт, пока не придёт сигнал
    loop.exec();//останавка выполнение кода

    if(reply) qInfo() << reply->readAll();
    reply->deleteLater();

    /*
    //ассинхронный код (более рпавильный, так как программана блокируется QEventLoop)

    QNetworkAccessManager* manager = new QNetworkAccessManager(this);

    QNetworkRequest request(QUrl("https://postman-echo.com/get"));
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [reply]() {

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
        } else {
            qInfo() << "Response:" << reply->readAll();
        }

        reply->deleteLater();
    });

*/



    return a.exec();
}
