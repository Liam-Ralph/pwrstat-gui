#pragma once
#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP


// Includes

#include <QMainWindow>

#include <filesystem>
#include <fstream>


// MainWindow Class

class MainWindow : public QMainWindow {

    Q_OBJECT

    public:

        // Constructor

        MainWindow();

    private:

        // Functions

        bool open_config_file_read(std::ifstream *file);

        // Variables

        std::filesystem::path path_config;
        double sampling_interval;
        std::filesystem::path log_path;

    // Signals

    // Slots

    public slots:

        void show_warning(std::string title, std::string text);

};


#endif
