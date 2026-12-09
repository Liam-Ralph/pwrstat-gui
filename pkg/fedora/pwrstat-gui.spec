Name: pwrstat-gui
Version: VERSION
Release: %{?dist}
Packager: Liam Ralph <liamralph@tutamail.com>
Summary: A GUI for CyperPower PowerPanel on Linux.

License: GPLv3+
URL: https://github.com/Liam-Ralph/pwrstat-gui
Requires: powerpanel, qt6-qtbase >= 6.7, qt6-qtcharts >= 6.7
Source0: %{name}-%{version}.tar.gz

%description
A GUI for CyperPower PowerPanel on Linux.

%global debug_package %{nil}

%prep
%autosetup

%install
install -Dm755 usr/bin/pwrstat-gui "$pkgdir/usr/bin/pwrstat-gui"
install -Dm644 usr/share/pwrstat-gui/defaults.conf "$pkgdir/usr/share/pwrstat-gui/defaults.conf"
install -Dm644 usr/share/applications/pwrstat-gui.desktop \
    "$pkgdir/usr/share/applications/pwrstat-gui.desktop"
install -Dm644 usr/share/doc/pwrstat-gui/copyright "$pkgdir/usr/share/doc/pwrstat-gui/copyright"
install -Dm644 usr/share/doc/pwrstat-gui/README.md "$pkgdir/usr/share/doc/pwrstat-gui/README.md"
install -Dm644 usr/share/doc/pwrstat-gui/CHANGELOG.md \
    "$pkgdir/usr/share/doc/pwrstat-gui/CHANGELOG.md"
install -Dm644 usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg \
    "$pkgdir/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg"

%clean
rm -rf $RPM_BUILD_ROOT

%postun
if [[ -n $XDG_CONFIG_HOME && ! -z $XDG_CONFIG_HOME ]]; then
    rm -f $XDG_CONFIG_HOME/pwrstat-gui.conf
else
    rm -f ~/.config/pwrstat-gui.conf
fi

%files
/usr/bin/pwrstat-gui
/usr/share/pwrstat-gui/defaults.conf
/usr/share/applications/pwrstat-gui.desktop
/usr/share/doc/pwrstat-gui/copyright
/usr/share/doc/pwrstat-gui/README.md
/usr/share/doc/pwrstat-gui/CHANGELOG.md
/usr/share/icons/hicolor/scalable/apps/pwrstat-gui.svg
/usr/share/licenses/pwrstat-gui/LICENSE

%changelog
%autochangelog
