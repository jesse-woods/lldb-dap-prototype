
#include "DapProcessor.h"
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>
#include <QByteArray>

DapProcessor::DapProcessor(QObject *parent):QObject(parent), m_process(new QProcess(this)) {
    // Connect the started() signal to your custom slot
    connect(m_process, &QProcess::started, this, &DapProcessor::onProcessStarted);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &DapProcessor::onDataReceived);
}

void DapProcessor::launch()
{
    // Start your external program
    m_process->start("lldb-dap");
}

void DapProcessor::onProcessStarted() {
    qDebug() << "Process successfully started! PID:" << m_process->processId();
    m_process->write(prepareDapRequest(getSessionStart()));
}
void DapProcessor::onDataReceived(){
    handleResponse();
}

/*------------------------------------------------
 * Starts LLDB-DAP session
 * -----------------------------------------------*/
QJsonObject DapProcessor::getSessionStart(){
    return QJsonObject{
        {"seq", 1},
        {"type", "request"},
        {"command", "initialize"},
        {"arguments", QJsonObject{
            {"clientID", "kdevelop"},
            {"clientName", "KDevelop"},
            {"adapterID", "lldb-dap"},
            {"linesStartAt1", true},
            {"columnsStartAt1", true},
            {"pathFormat", "path"}
        }}
    };
}
/*--------------------------------------------------------f
 * Prepares JSON request for DAP protocol.
 * Prepends "Content-Length: <size-in-bytes> \r\n\r\n"
 * to JSON document and transforms to byte array.
 * ------------------------------------------------------*/
QByteArray DapProcessor::prepareDapRequest(const QJsonObject& request){
    QJsonDocument document(request);
    QByteArray payload = document.toJson(QJsonDocument::Compact);
    QByteArray header = "Content-Length: ";
    header.append(QByteArray::number(payload.size()));
    header.append("\r\n\r\n");
    return payload.prepend(header);
}
void DapProcessor::handleResponse(){
    qDebug() << "Response recieved!!";
    qDebug().noquote() << m_process->readAllStandardOutput();
}
