#include "DapSession.h"

DapSession::DapSession(const QJsonObject& initResponse){
    this->m_adapterCapabilities = initResponse;
}
