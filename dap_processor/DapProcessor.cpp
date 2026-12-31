#include "DapProcessor.h"
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>
#include <QByteArray>
#include <QTimer>
#include <QCoreApplication>



DapProcessor::DapProcessor(QObject *parent):QObject(parent), m_process(new QProcess(this)) {
    // Connect the started() signal to your custom slot
    connect(m_process, &QProcess::started, this, &DapProcessor::onProcessStarted);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &DapProcessor::onDataReceived);
    connect(m_process, &QProcess::finished, this, &DapProcessor::onQuit);
}

void DapProcessor::launch() {
    // Start your external program
    m_process->start("lldb-dap");
}
void DapProcessor::shutdown(){
    m_process->write(prepareDapRequest(getSessionDisconnect()));
}
void DapProcessor::onProcessStarted() {
    qDebug() << "Process successfully started! PID:" << m_process->processId();
    m_process->write(prepareDapRequest(getSessionStart()));
}
void DapProcessor::onDataReceived(){
    m_receiveBuffer.append(m_process->readAllStandardOutput());
    handleResponse(m_receiveBuffer);
}
/*--------------------------------------------------------
 * Starts LLDB-DAP session
 * ------------------------------------------------------*/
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
QJsonObject DapProcessor::getSessionDisconnect(){
    return QJsonObject{
        {"seq", 2},
        {"type", "request"},
        {"command", "disconnect"},
        {"arguments", QJsonObject{
            {"restart", false},
            {"terminateDebuggee", true},
            {"suspendDebuggee", false}
        }}
    };
}
/*---------------------------------------------------------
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
void DapProcessor::handleResponse(QByteArray& input){
    qDebug() << "Response recieved!!";
    qDebug().noquote() << input;
    QJsonObject response;
    while (!(response = deserialize(input)).isEmpty()) {
        if (response.value("type").toString() != "response" || !response.value("success").toBool()) {
            continue;
        }
        if(response.value("command").toString() == "initialize"){
            m_session.emplace(response);
            qDebug() << "Session successfully initialized";
            QTimer::singleShot(5000, this, &DapProcessor::shutdown);
            continue;
        }
        if(response.value("command").toString() == "disconnect"){
            qDebug()<< "Received disconnect";
            m_process->closeWriteChannel();
        }
    }
}
QJsonObject DapProcessor::deserialize(QByteArray& input){
    qsizetype headerEnd = input.indexOf("\r\n\r\n");
    if (headerEnd == -1) { return{}; }
    QByteArray header = input.sliced(0,headerEnd);
    if(!header.startsWith("Content-Length: ")){ return{}; }
    qsizetype byteCountLocation = header.indexOf(" ");
    if(byteCountLocation == -1){ return{}; }
    bool okay;
    int byteCount = header.sliced(byteCountLocation + 1).toInt(&okay);
    if(!okay || byteCount <= 0){ return{}; }
    if (input.size() - (headerEnd + 4) < byteCount) { return {}; }
    QByteArray payload = input.mid(headerEnd + 4, byteCount);
    input.remove(0, headerEnd + 4 + byteCount);
    QJsonParseError error{};
    QJsonDocument temp = QJsonDocument::fromJson(payload, &error);
    if(error.error != QJsonParseError::NoError || temp.isNull() || !temp.isObject()){
        qDebug() << "JSON parsing failed:" << error.errorString();
        return {};
    }
    return temp.object();
}
void DapProcessor::onQuit(){
    m_session.reset();
    QCoreApplication::quit();
}
