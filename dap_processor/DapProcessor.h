#pragma once

#include <QObject>
#include <QProcess>

class DapProcessor : public QObject {
    Q_OBJECT // Required for Qt's meta-object system to recognize slots

public:
    explicit DapProcessor(QObject *parent = nullptr);


    void launch();

private slots:
    void onProcessStarted();
    void onDataReceived();

private:
    QProcess *m_process;
    void handleResponse();
    QJsonObject getSessionStart();
    QByteArray prepareDapRequest(const QJsonObject&);
};
