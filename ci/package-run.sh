#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Reuse the exact deployed AppDir, without requiring a FUSE runtime.
set -euo pipefail
appdir=${1:?AppDir required}
output=${2:?output.run required}
test -x "$appdir/AppRun"
payload=$(mktemp)
trap 'rm -f "$payload"' EXIT
tar -C "$appdir" -czf "$payload" .
digest=$(sha256sum "$payload" | cut -d' ' -f1)
cat > "$output" <<'HEADER'
#!/usr/bin/env bash
set -euo pipefail
umask 077
file="$(realpath -- "$0")"
first=$(LC_ALL=C awk '/^__FOOYIN_PAYLOAD__$/ { print NR+1; exit }' "$file")
payload() { tail -n +"$first" -- "$file"; }
if [[ $(payload | sha256sum | cut -d' ' -f1) != @SHA256@ ]]; then
    echo 'Damaged fooyin Extended bundle.' >&2
    exit 1
fi
if [[ ${1:-} == --check ]]; then
    echo 'Payload checksum OK'
    exit 0
fi
APPDIR=$(mktemp -d "${TMPDIR:-/tmp}/fooyin-extended.XXXXXXXX")
export APPDIR
trap 'rm -rf -- "$APPDIR"' EXIT
payload | tar --no-same-owner -xzf - -C "$APPDIR"
"$APPDIR/AppRun" "$@"
exit 0
__FOOYIN_PAYLOAD__
HEADER
sed -i "s/@SHA256@/$digest/" "$output"
cat "$payload" >> "$output"
chmod +x "$output"
"$output" --check
