# Qt SSL TCP Server (Учебный проект)

## Описание

Этот проект демонстрирует работу с:

- `QTcpServer` / `QTcpSocket`
- `QSslSocket` (SSL/TLS соединения)
- обработкой сетевых событий через сигналы/слоты Qt
- базовым HTTPS-подобным ответом
- простым HTTP-клиентом через `QNetworkAccessManager`

Проект учебный и предназначен для изучения SSL-соединений и сетевого взаимодействия в Qt.

---

## Что реализовано

### SSL TCP Server
Класс `Server`:
- наследуется от `QTcpServer`
- принимает входящие соединения
- переводит соединение в SSL режим
- обрабатывает события сокета

### HTTP ответ
После получения данных сервер:
- читает входящий запрос
- формирует HTTP/1.1 ответ
- отправляет текст `"Hello world!"`
- закрывает соединение

---

## SSL функциональность

Сервер использует:

- сертификат (`.crt`)
- приватный ключ (`.key`)
- TLS 1.2

### Настройки SSL:

```cpp
socket->setLocalCertificate(...)
socket->setPrivateKey(...)
socket->setProtocol(QSsl::TlsV1_2);
socket->setPeerVerifyMode(QSslSocket::VerifyNone);
socket->startServerEncryption();
```

### Обработка событий сокета

Этот проект демонстрирует работу с:

- `readyRead()` — получение данных
- `disconnected()` — отключение клиента
- `encrypted()` — SSL установлен
- `sslErrors()` — ошибки SSL (игнорируются)
- `socketError()` — ошибки сокета
- `modeChanged()` — изменение режима