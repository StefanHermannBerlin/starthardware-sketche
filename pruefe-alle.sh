#!/usr/bin/env bash
# Übersetzt jeden Sketch für die Boards in <ordner>/pruefen.txt.
#
#   ./pruefe-alle.sh                 alle Sketche
#   ./pruefe-alle.sh taster_led      nur einen
#
# INSTALLIEREN=1 installiert vorher die Board-Pakete aus kerne.txt und die
# Bibliotheken aus den pruefen.txt (so läuft es auf GitHub).
# ARDUINO_CLI_CONFIG=<datei> nimmt eine eigene arduino-cli-Konfiguration.
set -euo pipefail
cd "$(dirname "$0")"

ESP32_URL=https://espressif.github.io/arduino-esp32/package_esp32_index.json
cli=(arduino-cli --additional-urls "$ESP32_URL")
if [[ -n "${ARDUINO_CLI_CONFIG:-}" ]]; then cli+=(--config-file "$ARDUINO_CLI_CONFIG"); fi

if [[ "${INSTALLIEREN:-0}" == 1 ]]; then
  "${cli[@]}" core update-index
  grep -v '^#' kerne.txt | while read -r kern; do
    [[ -n "$kern" ]] && "${cli[@]}" core install "$kern"
  done
  "${cli[@]}" lib update-index
  grep -h '^bibliothek ' */pruefen.txt | sort -u | while read -r _ bibliothek; do
    "${cli[@]}" lib install "$bibliothek"
  done
fi

if [[ $# -gt 0 ]]; then ordner=("$@"); else ordner=(*/); fi
log=$(mktemp)
fehler=0
for o in "${ordner[@]}"; do
  o=${o%/}
  [[ -f "$o/pruefen.txt" ]] || continue
  while read -r art board; do
    [[ "$art" == board ]] || continue
    if "${cli[@]}" compile --warnings all -b "$board" "$o" >"$log" 2>&1; then
      echo "ok      $o  ($board)"
    else
      echo "FEHLER  $o  ($board)"
      cat "$log"
      fehler=1
    fi
  done < "$o/pruefen.txt"
done
rm -f "$log"
exit $fehler
