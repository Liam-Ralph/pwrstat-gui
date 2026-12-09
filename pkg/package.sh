#!/bin/bash

# Parsing Flag

build=false
while getopts ":b" flag; do
    case $flag in
        b)
            echo "Ensuring new build."
            build=true ;;
    esac
done
shift $((OPTIND - 1))

# Get Program Version

while read p; do
    if [[ $p == "### Version "* ]]; then
        version=${p:12}
        break
    fi
done < ../README.md

# Check Argument Number

if (( $# < 1 )); then
    echo -e "Missing required argument."
    exit 1
fi

# Run build.sh

if [[ $build = true || ! -d "usr" ]]; then
    ./build.sh
fi

# Build Package

if [[ $1 == "debian" ]]; then

    # Setup Build Path

    if (( $# >= 2 )) && [[ $2 == "lts" ]]; then
        build_path="pwrstat-gui-lts_${version}_x86_64"
        control_path=control-lts
    else
        build_path="pwrstat-gui_${version}_x86_64"
        control_path=control
    fi
    rm -rf $build_path
    mkdir -p $build_path/DEBIAN

    # Copy usr Directory and Debian Files

    cp -a usr $build_path/usr

    cp -T debian/$control_path $build_path/DEBIAN/control
    cp debian/postrm $build_path/postrm
    sed -i -e "s/VERSION/$version/g" $build_path/DEBIAN/control
    sed -i -e "s/INSTALLED_SIZE/$(du -s $build_path/usr | awk '{print $1}')/g" \
        $build_path/DEBIAN/control

    # Package

    if [[ -f "${build_path}.deb" ]]; then
        rm -f $build_path.deb
    fi
    dpkg -b $build_path
    rm -rf $build_path

elif [[ $1 == "fedora" ]]; then

    # Setup Build Path

    build_path="rpmbuild"
    rm -rf $build_path
    source_dir=pwrstat-gui-$version
    mkdir -p $build_path/{BUILD,RPMS,SOURCES/${source_dir},SPECS,SRPMS}

    # Copy usr Directory and Spec File

    cp -a usr $build_path/SOURCES/$source_dir/usr
    cd $build_path/SOURCES/
    tar -czf $source_dir.tar.gz $source_dir
    cd ../../

    cp fedora/pwrstat-gui.spec $build_path/SPECS/pwrstat-gui.spec
    sed -i -e "s/VERSION/$version/g" $build_path/SPECS/pwrstat-gui.spec

    # Build and Copy Package

    if [[ -e "~/rpmbuild" ]]; then
        mv ~/rpmbuild ~/rpmbuild-backup
    fi

    mv $build_path ~/rpmbuild/
    cd ~/rpmbuild/
    rpmbuild -bb SPECS/pwrstat-gui.spec
    cd -
    mv ~/rpmbuild/ $build_path
    mv $build_path/RPMS/x86_64/pwrstat-gui-*.rpm ./pwrstat-gui_${version}_x86_64.rpm
    rm -rf $build_path

elif [[ $1 == "arch" ]]; then

    # Setup Build Path

    build_path="package-build"
    rm -rf $build_path
    mkdir -p $build_path/pwrstat-gui-$version

    # Copy usr Directory and PKGBUILD

    cp -a usr $build_path/pwrstat-gui-$version/usr
    cd $build_path
    tar -czf pwrstat-gui-$version.tar.gz pwrstat-gui-$version
    rm -rf pwrstat-gui-$version
    cd ..

    cp arch/PKGBUILD $build_path/PKGBUILD
    sed -i -e "s/VERSION/$version/g" $build_path/PKGBUILD
    sha256sum=$(sha256sum $build_path/pwrstat-gui-$version.tar.gz | awk '{print $1}')
    sed -i -e "s/SHA256SUM/$sha256sum/g" $build_path/PKGBUILD

    # Package

    cd $build_path
    makepkg
    cd ..
    mv $build_path/pwrstat-gui-${version}*.pkg.tar.zst \
        ./pwrstat-gui_${version}_x86_64.pkg.tar.zst
    rm -rf $build_path

else

    # Unknown Distro

    echo -e "Unknown argument, must be \"debian\", \"fedora\", or \"arch\"."
    exit 1

fi
