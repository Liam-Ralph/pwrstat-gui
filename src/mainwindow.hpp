#pragma once
#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP


// Includes

#include <QMainWindow>

#include <QtCharts/QChartView>

#include <filesystem>
#include <fstream>


// MainWindow Class

class MainWindow : public QMainWindow {

    Q_OBJECT

    public:

        // Constructor

        MainWindow();

        // Variables

        bool init_successful;

    private:

        // Functions

        bool open_config_file_read(std::ifstream *file);
        void show_info();
        bool is_dark_mode();

        // Variables

        std::filesystem::path path_config;

        double sampling_interval;
        std::filesystem::path log_path;

        double logging;

        QChartView *chart_view;

    // Signals

    // Slots

    public slots:

        void show_warning(std::string title, std::string text);

};


#endif
