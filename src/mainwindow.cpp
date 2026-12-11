// Includes

#include "mainwindow.hpp"

#include <QHBoxLayout>
#include <QLabel>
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
    #define PATH_DOC "/usr/share/doc/pwrstat-gui"
    #define PATH_LOGO "/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg"
#else
    #define PATH_DOC ".."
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

    // Get Project Info

    string released = "Unknown";
    string version = "Unknown";
    string updated = "Unknown";
    const filesystem::path path_readme = string(PATH_DOC) + "/README.md";
    ifstream file_readme(path_readme);
    if (!file_readme.is_open()) {
        show_warning(
            "Error Opening README.md",
            "Error opening file " + path_readme.string() + "."
        );
    } else {
        string line;
        getline(file_readme, line);
        getline(file_readme, released);
        released = released.substr(13);
        getline(file_readme, version);
        version = version.substr(12);
        getline(file_readme, updated);
        updated = updated.substr(12);
        file_readme.close();
    }
    
    // Get Settings

    ifstream file_config;
    sampling_interval = -1;
    log_path = filesystem::path {};
    if (open_config_file_read(&file_config)) {
        string line;
        while (getline(file_config, line)) {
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

    // Middle

    QHBoxLayout *layout_middle = new QHBoxLayout();

    // Left Sidebar

    QHBoxLayout *layout_left = new QHBoxLayout();

    // Left Sidebar Description Labels

    QVBoxLayout *layout_left_left = new QVBoxLayout();
    const QString style_sheet = "QLabel { font-size: 16px; }";

    QLabel *state_label = new QLabel("State");
    state_label->setStyleSheet(style_sheet);
    layout_left_left->addWidget(state_label, 0, Qt::AlignRight);

    QLabel *utility_voltage_label = new QLabel("Utility Voltage");
    utility_voltage_label->setStyleSheet(style_sheet);
    layout_left_left->addWidget(utility_voltage_label, 0, Qt::AlignRight);

    QLabel *output_voltage_label = new QLabel("Output Voltage");
    output_voltage_label->setStyleSheet(style_sheet);
    output_voltage_label->setAlignment(Qt::AlignRight);
    layout_left_left->addWidget(output_voltage_label, 0, Qt::AlignRight);

    QLabel *battery_capacity_label = new QLabel("Battery Capacity");
    battery_capacity_label->setStyleSheet(style_sheet);
    battery_capacity_label->setAlignment(Qt::AlignRight);
    layout_left_left->addWidget(battery_capacity_label, 0, Qt::AlignRight);

    QLabel *remaining_runtime_label = new QLabel("Remaining Runtime");
    remaining_runtime_label->setStyleSheet(style_sheet);
    remaining_runtime_label->setAlignment(Qt::AlignRight);
    layout_left_left->addWidget(remaining_runtime_label, 0, Qt::AlignRight);

    QLabel *load_watts_label = new QLabel("Load (Watts)");
    load_watts_label->setStyleSheet(style_sheet);
    load_watts_label->setAlignment(Qt::AlignRight);
    layout_left_left->addWidget(load_watts_label, 0, Qt::AlignRight);

    QLabel *load_pct_label = new QLabel("Load (%)");
    load_pct_label->setStyleSheet(style_sheet);
    load_pct_label->setAlignment(Qt::AlignRight);
    layout_left_left->addWidget(load_pct_label, 0, Qt::AlignRight);

    layout_left_left->setAlignment(Qt::AlignTop); // Qt::AlignTop | Qt::AlignRight doesn't work
    layout_left->addLayout(layout_left_left);

    // Left Sidebar Value Labels

    QVBoxLayout *layout_left_right = new QVBoxLayout();

    state_value_label = new QLabel("Unknown");
    state_value_label->setStyleSheet(style_sheet);
    state_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(state_value_label);

    utility_voltage_value_label = new QLabel("N/A");
    utility_voltage_value_label->setStyleSheet(style_sheet);
    utility_voltage_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(utility_voltage_value_label);

    output_voltage_value_label = new QLabel("N/A");
    output_voltage_value_label->setStyleSheet(style_sheet);
    output_voltage_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(output_voltage_value_label);

    battery_capacity_value_label = new QLabel("N/A");
    battery_capacity_value_label->setStyleSheet(style_sheet);
    battery_capacity_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(battery_capacity_value_label);

    remaining_runtime_value_label = new QLabel("N/A");
    remaining_runtime_value_label->setStyleSheet(style_sheet);
    remaining_runtime_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(remaining_runtime_value_label);

    load_watts_value_label = new QLabel("N/A");
    load_watts_value_label->setStyleSheet(style_sheet);
    load_watts_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(load_watts_value_label);

    load_pct_value_label = new QLabel("N/A");
    load_pct_value_label->setStyleSheet(style_sheet);
    load_pct_value_label->setAlignment(Qt::AlignHCenter);
    layout_left_right->addWidget(load_pct_value_label);

    layout_left_right->setAlignment(Qt::AlignTop);
    layout_left->addLayout(layout_left_right);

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

    // Bottom

    QHBoxLayout *layout_bottom = new QHBoxLayout();

    // Info Button

    QPushButton *info_button = new QPushButton("Info");
    connect(info_button, &QPushButton::clicked, this, &MainWindow::show_info);
    layout_bottom->addWidget(info_button, 0, Qt::AlignLeft);

    // Version

    layout_bottom->addWidget(
        new QLabel(QString::fromStdString("v" + version)),
        0, Qt::AlignRight | Qt::AlignBottom
    );

    layout_back->addLayout(layout_bottom);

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
