#!/bin/bash
# A 404 num Range enquanto o VIDEO esta aberto na mesma url e o CDN recusando a
# conexao a mais, nao arquivo ausente: o registro do Q80R tinha 404 perto de
# 2,3 GB, tres conexoes extra no ar e o player lendo o mesmo link. O codigo
# chamava isso de definitivo, o documento da legenda saia e nao aparecia mais
# legenda nenhuma na sessao. Ver tests/mkvass_404.c.
#   bash tests/mkvass_404.sh
set -euo pipefail
cd "$(dirname "$0")/.."
DIR=$(mktemp -d "${TMPDIR:-/tmp}/nuvio-mkvass404.XXXXXX")
SRV=""
trap 'if [ -n "$SRV" ]; then kill "$SRV" 2>/dev/null || true; fi; rm -rf "$DIR"' EXIT

cat > "$DIR/servidor.py" <<'PY'
import http.server, socketserver, sys
trava_estado = {"modo": "404", "contagem": 0}
class H(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self, *a): pass
    def texto(self, t):
        b = t.encode()
        self.send_response(200); self.send_header("Content-Length", str(len(b))); self.end_headers()
        self.wfile.write(b)
    def do_GET(self):
        p = self.path
        if p == "/contagem": self.texto(str(trava_estado["contagem"])); return
        if p == "/zerar": trava_estado["contagem"] = 0; self.texto("0"); return
        if p.startswith("/modo/"): trava_estado["modo"] = p[6:]; self.texto("0"); return
        if p.startswith("/stream/"):
            trava_estado["contagem"] += 1
            # O arquivo existe, o Range e que e recusado: e o que o CDN do
            # debrid faz quando nao quer conexao a mais.
            self.send_response(404); self.send_header("Content-Length", "0"); self.end_headers(); return
        self.send_response(404); self.send_header("Content-Length", "0"); self.end_headers()
class S(socketserver.ThreadingMixIn, http.server.HTTPServer):
    daemon_threads = True
s = S(("127.0.0.1", 0), H)
print("porta", s.server_address[1], flush=True)
s.serve_forever()
PY
python3 "$DIR/servidor.py" > "$DIR/porta.txt" &
SRV=$!
for _ in $(seq 1 50); do grep -q porta "$DIR/porta.txt" 2>/dev/null && break; sleep 0.1; done
PORTA=$(awk '/porta/{print $2}' "$DIR/porta.txt")
[ -n "$PORTA" ] || { echo "mkvass_404.sh: servidor nao subiu"; exit 1; }

. tests/mkvcore_flag.sh
# -lm: llround (tempoSrt/tempoAss) is implicit on macOS and not on glibc.
cc ${MKVCORE_CC[@]+"${MKVCORE_CC[@]}"} -Isrc -I/opt/homebrew/include -O1 -g -Wall -Wno-deprecated-declarations \
  -DMKVASS_RECUO_INI_MS=20L -DMKVASS_RECUO_MAX_MS=160L \
  tests/mkvass_404.c src/mkvass.c src/fontefamilias.c src/imgsub.c src/pgs.c src/assrender.c src/legenda.c src/asssinais.c tests/mkvass_i18n.c src/rede.c src/redeurl.c \
  src/dados.c src/mkv.c -o "$DIR/test" -lpthread -lm
mkdir "$DIR/dados"
set +e
NUVIO_DADOS="$DIR/dados" "$DIR/test" "http://127.0.0.1:$PORTA" > "$DIR/saida.txt" 2>&1
rc=$?
set -e
grep -vE '^\[(legenda|ass)' "$DIR/saida.txt" | sed -E 's#http://127\.0\.0\.1:[0-9]+#<local>#g'
[ "$rc" = 0 ] || { echo "mkvass_404.sh: FALHOU"; exit 1; }
echo "mkvass_404: ok"
