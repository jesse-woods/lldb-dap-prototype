#pragma once
#include <QObject>
#include <QProcess>
#include <QByteArray>
#include "dap_session/DapSession.h"

class DapProcessor : public QObject {
    Q_OBJECT // Required for Qt's meta-object system to recognize slots

public:
    explicit DapProcessor(QObject *parent = nullptr);
    void launch();
    void shutdown();

private slots:
    void onProcessStarted();
    void onDataReceived();
    void onQuit();

private:
    QProcess *m_process;
    QByteArray m_receiveBuffer;
    std::optional<DapSession> m_session;
    void handleResponse(QByteArray&);
    QJsonObject getSessionStart();
    QJsonObject getSessionDisconnect();
    QByteArray prepareDapRequest(const QJsonObject&);
    QJsonObject deserialize(QByteArray&);
};
