// Includes

#include "mainwindow.hpp"

#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <QGuiApplication>
#include <QPalette>
#include <QStyleHints>

#include <QtCharts/QChartView>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;


// Definitions

#define RELEASE_PATHS false
#if RELEASE_PATHS
    #define PATH_LOGO "/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg"
#else
    #define PATH_LOGO "../logo.svg"
#endif


// MainWindow Functions

/**
 * Constructor
 */
MainWindow::MainWindow() : QMainWindow() {

    // Setup MainWindow

    init_successful = true;
    setWindowTitle("PwrStat GUI");
    setWindowIcon(QIcon(PATH_LOGO));
    setMinimumSize(800, 550);

    // Calculate Config Path

    if (!RELEASE_PATHS) {
        path_config = "../src/defaults.conf";
    } else {
        char *xdg_config_home = getenv("XDG_CONFIG_HOME");
        if (xdg_config_home == nullptr) {
            char *home = getenv("HOME");
            path_config = (home == nullptr) ?
                "~/.config/pwrstat-gui.conf" :
                string(home) + "/.config/pwrstat-gui.conf";
        } else {
            path_config = string(xdg_config_home) + "/pwrstat-gui.conf";
        }
    }
    
    // Get Settings

    ifstream file;
    sampling_interval = -1;
    log_path = filesystem::path {};
    if (open_config_file_read(&file)) {
        string line;
        while (getline(file, line)) {
            if (line.starts_with("sampling-interval=")) {
                try {
                    sampling_interval = stod(line.substr(18));
                } catch (const exception &e) {
                    show_warning("Invalid Sampling Interval From Config File", e.what());
                }
            } else if (line.starts_with("log-path=")) {
                log_path = line.substr(9);
            }
        }
    } else {
        init_successful = false;
        return;
    }
    const bool invalid_sampling_interval = sampling_interval <= 0;
    const bool invalid_log_path = log_path.empty();
    if (invalid_sampling_interval || invalid_log_path) {
        show_warning(
            "Invalid or Missing Settings",
            "Settings read from " + path_config.string() + ".\n" +
            (invalid_sampling_interval ? "Invalid sampling interval: " + to_string(sampling_interval) + ".\n" : "") +
            (invalid_log_path ? "Invalid log path: " + log_path.string() + "." : "")
        );
        init_successful = false;
        return;
    }
    logging = false;

    // Create Window

    QWidget *window = new QWidget();
    setCentralWidget(window);
    QVBoxLayout *layout_back = new QVBoxLayout(window);

    // Top

    // Info Button

    QPushButton *info_button = new QPushButton("Info");
    connect(info_button, &QPushButton::clicked, this, &MainWindow::show_info);
    layout_back->addWidget(info_button, 0, Qt::AlignRight);

    // Middle

    QHBoxLayout *layout_middle = new QHBoxLayout();

    // Left Sidebar

    QVBoxLayout *layout_left = new QVBoxLayout();

    layout_middle->addLayout(layout_left);

    // Chart

    chart_view = new QChartView(window);
    chart_view->setMinimumSize(500, 500);
    if (is_dark_mode()) {
        chart_view->setBackgroundBrush(Qt::black);
        chart_view->setForegroundBrush(Qt::black);
    }
    layout_middle->addWidget(chart_view);

    layout_back->addLayout(layout_middle);

}

// Functions

/**
 * Returns whether the current color scheme is dark.
 */
bool MainWindow::is_dark_mode() {
    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
        return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
    #else
        const QPalette defaultPalette;
        return defaultPalette.color(QPalette::WindowText).lightness() >
            defaultPalette.color(QPalette::Window).lightness();
    #endif
}

bool MainWindow::open_config_file_read(ifstream *file_ptr) {
    file_ptr->open(path_config);
    if (!file_ptr->is_open() && RELEASE_PATHS) {
        filesystem::copy_file("/usr/share/git-loc-history/defaults.conf", path_config);
        file_ptr->close();
        file_ptr->open(path_config);
    }
    if (!file_ptr->is_open()) {
        file_ptr->close();
        show_warning(
            "Error Opening Config File", "Error opening file " + path_config.string() + " (read)."
        );
        return false;
    }
    return true;
}

void MainWindow::show_info() {

}

// Slots

/**
 * Display a warning in the GUI and terminal.
 * 
 * Displays the warning using QMessageBox::warning and cerr.
 * 
 * @param title should describe the category or type of error.
 * @param text the error text itself.
 */
void MainWindow::show_warning(string title, string text) {
    cerr << title << ": " << text << endl;
    QMessageBox::warning(this, QString::fromStdString(title), QString::fromStdString(text));
    return;
}
