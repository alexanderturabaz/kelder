#!/bin/bash
# Installeert Kelder (VST3 + AU) voor de huidige gebruiker en haalt de macOS-blokkade eraf.
cd "$(dirname "$0")" || exit 1

VST3_DIR="$HOME/Library/Audio/Plug-Ins/VST3"
AU_DIR="$HOME/Library/Audio/Plug-Ins/Components"
mkdir -p "$VST3_DIR" "$AU_DIR"

install_bundle () {
    local source="$1" target_dir="$2"
    if [ ! -d "$source" ]; then echo "Niet gevonden: $source"; return 1; fi
    rm -rf "$target_dir/$source"
    cp -R "$source" "$target_dir/" || return 1
    xattr -cr "$target_dir/$source"                      # quarantaine van de download verwijderen
    codesign --force --deep -s - "$target_dir/$source" 2>/dev/null   # lokaal ondertekenen
    echo "Geinstalleerd: $target_dir/$source"
}

install_bundle "Kelder.vst3" "$VST3_DIR"
install_bundle "Kelder.component" "$AU_DIR"
killall -9 AudioComponentRegistrar 2>/dev/null    # laat macOS de AU opnieuw inlezen

echo
echo "Klaar. Open FL Studio: Options > Manage plugins > Find installed plugins."
read -n 1 -s -r -p "Druk op een toets om dit venster te sluiten."
