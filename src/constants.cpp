// Includes

#include "constants.hpp"

#include <cstdlib>
#include <string>
#include <string_view>
using namespace std;


// Definitions

#define RELEASE_PATHS true

// Constants Namespace

namespace constants {

    #if RELEASE_PATHS

        string path_config = []() {
            char *xdg_config_home = getenv("XDG_CONFIG_HOME");
            char *home = getenv("HOME");
            if (xdg_config_home == nullptr) {
                if (home == nullptr)
                    return string("~/.config/pwrstat-gui.conf");
                else
                    return string(home) + "/.config/pwrstat-gui.conf";
            }
            return string(xdg_config_home) + "/pwrstat-gui.conf";
        };
        inline constexpr string_view PATH_CONFIG = string_view(path_config);
        inline constexpr string_view PATH_LOGO =
            "/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg";

    #else

        inline constexpr string_view PATH_CONFIG = "../src/defaults.conf";
        inline constexpr string_view PATH_LOGO = "../logo.svg";

    #endif

}
