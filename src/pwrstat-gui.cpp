/*
Copyright (C) 2025-2026 Liam Ralph
https://github.com/liam-ralph

This program, including this file, is licensed under the
GNU General Public License v3.0 (GNU GPLv3).
See LICENSE or this project's source for more information.
Project source: https://github.com/liam-ralph/pwrstat-gui

PwrStat GUI, a GUI for CyberPower's pwrstat terminal command.

Not affiliated with CyberPower.
*/


// Includes

#include "mainwindow.hpp"

#include <QApplication>


// Main Function

int main(int argc, char *argv[]) {

    QApplication app(argc, argv);

    MainWindow window;
    if (!window.init_successful)
        return 1;
    window.show();

    return app.exec();

}
