#pragma once

#include "DebuggerState.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QByteArray>
#include <QString>
#include <optional>

class DapSession{
private:

    //retain JSON response or parse into own values?
    QJsonObject m_adapterCapabilities;
    QString m_sessionDescription;
    unsigned int m_requestsSent{1};
    unsigned int m_responsesReceived{1};
    unsigned int m_nextSeqNumber{2};
    DebuggerState m_state{DebuggerState::Initialized};
    //QHash m_pendingRequests

public:
    explicit DapSession(const QJsonObject&);
    QString sessionDescription() const { return m_sessionDescription; }
    unsigned int requestsSent() const { return m_requestsSent; }
    unsigned int responsesReceived() const { return m_responsesReceived; }
    unsigned int nextSeqNumber() const { return m_nextSeqNumber; }
    DebuggerState state() const { return m_state; }
};
