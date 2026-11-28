#!/bin/bash
# O auto-skip da abertura nao pode disparar antes de o player conseguir buscar.
# Sem a regra, o pulo cai em 3 ms depois de "tocando", o seek volta
# "InvalidState", o player morre e a reconexao repete 3/3; duas fontes caem em
# "erro de fonte" e a folha as acusa como se fossem ruins.
# O teste chama a regra de producao (src/pulo.h), nao uma copia dela.
#   bash tests/pulo_abertura.sh
set -eu
cd "$(dirname "$0")/.."
DIR=$(mktemp -d "${TMPDIR:-/tmp}/nuvio-pulo.XXXXXX")
trap 'rm -rf "$DIR"' EXIT
# The rule only exists in the Tizen 4/5 build (src/pulo.h), so the test sets the
# same define the package does. A second binary without it proves the gate does
# not leak into 6+ builds.
cc -Isrc -DNV_TPK40 -O1 -Wall -Wextra -o "$DIR/test" tests/pulo_abertura.c
"$DIR/test"
cc -Isrc -O1 -Wall -Wextra -o "$DIR/sem40" tests/pulo_6mais.c
"$DIR/sem40"

# THE COUNTER IS PROCESS-WIDE, THE HOLD IS NOT. video_busca_falhas() only grows, so
# player_abrir must SNAPSHOT it rather than zero the seen value: zeroing made the
# first frame of every later episode look like a brand new refusal and held the skip
# for 2 s with nothing refused in that playback. The rule above cannot see this,
# because the bug is in how the caller computes recusaHaMs.
if grep -qE 'puloRecusasVistas = 0;' src/player.c; then
  echo "pulo_abertura: FAILED - player_abrir zeroes the seen counter instead of snapshotting it"; exit 1
fi
grep -q 'puloRecusasVistas = video_busca_falhas();' src/player.c || {
  echo "pulo_abertura: FAILED - player_abrir does not snapshot video_busca_falhas()"; exit 1; }
grep -q 'if (puloRecusaVista) recusaHaMs' src/player.c || {
  echo "pulo_abertura: FAILED - the hold is not gated on a refusal from this playback"; exit 1; }
echo "pulo_abertura call site: ok"
