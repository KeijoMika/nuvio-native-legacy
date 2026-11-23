#!/bin/bash
# Uma faixa que so existe na lista do ARQUIVO (`numero < 0`) nao pode ser
# devolvida a TV: o player nunca a listou, entao selectTrack nela nao escreve
# nada e a TV nao tem o que desenhar. No registro do Q80R isso apagou a legenda
# pelo resto da sessao: 404 passageira, no-go definitivo, overlay desligado, e
# nenhuma faixa do lado da TV para por no lugar. Ver tests/faixas_sem_tv.c.
#   bash tests/faixas_sem_tv.sh
set -eu
cd "$(dirname "$0")/.."
DIR=$(mktemp -d "${TMPDIR:-/tmp}/nuvio-faixas-sem-tv.XXXXXX")
trap 'rm -rf "$DIR"' EXIT
# -lm: lroundf vem do caminho de estilo (estLer) e so e implicito no macOS.
cc -D NV_TPK tests/faixas_sem_tv.c src/faixasmkv.c -Isrc -O1 \
  -I/usr/include/SDL2 -I/opt/homebrew/include -I/opt/homebrew/include/SDL2 \
  -ffunction-sections -fdata-sections -Wl,--gc-sections -Wno-macro-redefined \
  -o "$DIR/test" -lm
mkdir "$DIR/dados"
NUVIO_DADOS="$DIR/dados" "$DIR/test"
