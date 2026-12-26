#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "${1:?artifact directory required}"
version=${2:?version required}
[[ "$version" =~ ^[0-9]+\.[0-9]+$ ]]
for arch in x86_64 aarch64; do
    debarch=amd64
    if [[ $arch == aarch64 ]]; then debarch=arm64; fi
    for distro in bookworm trixie forky noble resolute stonking; do
        test -s "fooyin-extended_${version}-${distro}_${debarch}.deb"
    done
    for distro in fc43 fc44 fc45; do
        test -s "fooyin-extended-$version.$distro.$arch.rpm"
    done
    for suffix in flatpak AppImage AppImage.zsync run; do
        test -s "fooyin-extended-$version-$arch.$suffix"
    done
done
test -s "fooyin-extended-$version-1-x86_64.pkg.tar.zst"
sha256sum fooyin-extended* > SHA256SUMS
sha256sum --check SHA256SUMS
