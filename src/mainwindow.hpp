#pragma once
#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP


// Includes

#include <QMainWindow>

#include <filesystem>


// MainWindow Class

class MainWindow : public QMainWindow {

    Q_OBJECT

    public:

        // Constructor

        MainWindow();

    private:

        // Functions

        // Variables

        double sampling_interval;
        std::filesystem::path log_path;

    // Signals

    // Slots

};


#endif
