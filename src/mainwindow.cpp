// Includes

#include "mainwindow.hpp"

#include <QVBoxLayout>
#include <QWidget>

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
            if (line.starts_with("sampling_interval=")) {
                try {
                    sampling_interval = stod(line.substr(18));
                } catch (const exception &e) {
                    show_warning("Invalid Sampling Interval From Config File", e.what());
                }
            } else if (line.starts_with("log_path=")) {
                log_path = line.substr(9);
            }
        }
    } else {
        close(); // Default config can't be read, just quit
    }
    if (sampling_interval <= 0 || log_path.empty()) {
        show_warning(
            "Invalid or Missing Settings",
            "Setting read from " + path_config.string() + "."
        );
        close();
    }

    // Create Window

    QWidget *window = new QWidget();
    setCentralWidget(window);
    QVBoxLayout *layout_back = new QVBoxLayout(window);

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
