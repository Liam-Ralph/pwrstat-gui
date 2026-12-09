// Includes

#include "mainwindow.hpp"
#include "constants.hpp"

#include <string>
using namespace std;


// MainWindow Functions

/**
 * Constructor
 */
MainWindow::MainWindow() : QMainWindow() {

    // Setup MainWindow

    setWindowTitle("PwrStat GUI");
    setWindowIcon(QIcon(QString::fromStdString(string(constants::PATH_LOGO))));
    setMinimumSize(800, 550);

    // Get Settings

    

}