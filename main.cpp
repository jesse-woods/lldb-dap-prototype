#include "dap_processor/DapProcessor.h"
#include <iostream>
#include <QProcess>

#include <QCoreApplication>



void onProcessStarted();

int main(int argc, char **argv) {

    //Event Loop instantiation
    QCoreApplication q_core(argc, argv);
    DapProcessor processor;

    processor.launch();



    //start loop (Begin listening for signals)
    return q_core.exec();

}

