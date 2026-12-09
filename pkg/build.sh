#!/bin/bash

# Get Program Version

while read p; do
    if [[ $p == "### Version "* ]]; then
        version=${p:12}
        break
    fi
done < ../README.md

cd ../

# Compile Binaries

if [[ -e "build" ]]; then
    rm -rf build
fi
mkdir build
cd build
cmake ..
cmake --build . --parallel $(nproc) --config Release
strip pwrstat-gui
cd ..

# Build usr Directory

if [[ -e "pkg/usr" ]]; then
    rm -rf pkg/usr
fi
mkdir pkg/usr
install -Dm755 build/pwrstat-gui pkg/usr/bin/pwrstat-gui
install -Dm644 pkg/resources/pwrstat-gui.desktop pkg/usr/share/applications/pwrstat-gui.desktop
sed -i -e "s/VERSION/$version/g" pkg/usr/share/applications/pwrstat-gui.desktop
install -Dm644 pkg/resources/copyright pkg/usr/share/doc/pwrstat-gui/copyright
install -Dm644 src/defaults.conf pkg/usr/share/pwrstat-gui/defaults.conf
install -Dm644 README.md pkg/usr/share/doc/pwrstat-gui/README.md
install -Dm644 CHANGELOG.md pkg/usr/share/doc/pwrstat-gui/CHANGELOG.md
install -Dm644 logo.svg pkg/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg
install -Dm644 LICENSE pkg/usr/share/licenses/pwrstat-gui/LICENSE
install -Dm644 pkg/resources/com.liam-ralph.pwrstat-gui.policy \
    "pkg/usr/share/polkit-1/actions/pwrstat-gui/com.liam-ralph.pwrstat-gui.policy"
