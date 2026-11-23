// A 404 on a byte range while the video is open on the SAME url is the CDN
// refusing the extra connection, not a missing file. Measured on a Q80R: 404
// near 2.3 GB with three extra connections up and the player streaming that same
// link; the code called it permanent, the subtitle document was dropped and no
// subtitle appeared for the rest of the session.
//
//   tests/mkvass_404 <base-url>
//
// Fases, todas com mkvass_video_aberto(1) (o caso do registro):
//   1. o host responde 404 a cada Range: nao e recusa definitiva, a faixa
//      continua tentando (NOGO_REDE, passageiro) e NAO vira NOGO_HTTP;
//   2. com o video fechado, o mesmo 404 volta a ser definitivo (NOGO_HTTP):
//      nada prova que o link existe quando ninguem o esta lendo.
#include "../src/mkvass.h"
#include "../src/rede.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static int falhas;
static void ok(int cond, const char *o) {
  printf("  %-70s %s\n", o, cond ? "ok" : "FALHOU");
  if (!cond) falhas++;
}
static long agoraMs(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (long)ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}
static void dormirMs(long ms) { usleep((useconds_t)ms * 1000L); }

static char base[512];
static long controle(const char *cmd) {
  char url[600]; char *r; long v;
  snprintf(url, sizeof url, "%s/%s", base, cmd);
  r = rede_baixar(url, 5);
  v = r ? atol(r) : -1;
  free(r);
  return v;
}

static int escolher(const char *const *idiomas, int n) { (void)idiomas; return n > 0 ? 0 : -1; }

static void esperarQuieto(long prazoMs) {
  long t0 = agoraMs();
  while (agoraMs() - t0 < prazoMs) {
    mkvass_passo(0.0);
    if (!mkvass_ocupado() && mkvass_prebusca_fase() != 1) return;
    if (mkvass_estado() >= MKVASS_NOGO && !mkvass_ocupado()) return;
    dormirMs(20);
  }
}

int main(int argc, char **argv) {
  char url[700];
  int e1, e2, e3;
  if (argc < 2) { fprintf(stderr, "uso: %s <base-url>\n", argv[0]); return 2; }
  snprintf(base, sizeof base, "%s", argv[1]);
  snprintf(url, sizeof url, "%s/stream/v.mkv", base);
  setvbuf(stdout, NULL, _IOLBF, 0);

  printf("fase 1: 404 em cada Range, com o video aberto na mesma url\n");
  controle("modo/404");
  controle("zerar");
  mkvass_video_aberto(1);
  ok(mkvass_prebuscar(url, escolher, 0.0) == 1, "pre-busca comecou");
  esperarQuieto(60000);
  e1 = mkvass_estado();
  printf("[teste] fase 1: estado=%d, %ld pedido(s)\n", e1, controle("contagem"));
  ok(e1 != MKVASS_NOGO_HTTP, "404 com o video aberto NAO e recusa definitiva (HTTP)");
  ok(e1 == MKVASS_NOGO_REDE || e1 == MKVASS_OCIOSO,
     "o estado e passageiro (rede ou ocioso), para faixas.c tentar de novo");
  mkvass_parar();
  esperarQuieto(10000);

  printf("fase 2: o mesmo 404 sem o video aberto\n");
  controle("zerar");
  mkvass_video_aberto(0);
  // Uma FAIXA de verdade, nao a pre-busca: a pre-busca volta a ocioso quando nao
  // tem o que colher (o estado dela nao e no-go de ninguem), entao ela nao serve
  // para provar o veredito do 404.
  mkvass_iniciar_ordinal(url, 0);
  esperarQuieto(60000);
  e2 = mkvass_estado();
  printf("[teste] fase 2: estado=%d, %ld pedido(s)\n", e2, controle("contagem"));
  ok(e2 == MKVASS_NOGO_HTTP, "sem o video aberto o 404 continua definitivo (HTTP)");
  mkvass_parar();
  esperarQuieto(10000);

  // FASE 3, o arquivo REALMENTE nao existe: o 404 chega com o video aberto, mas
  // nao ha conexao a mais para soltar. Tem de terminar (NOGO_HTTP), nao entrar
  // no recuo sem fim que faixas.c aplica a NOGO_REDE — senao um link vencido
  // fica batendo no CDN a cada 60 s pelo resto da sessao.
  printf("fase 3: 404 com o video aberto e nenhuma conexao a mais (arquivo morto)\n");
  controle("zerar");
  mkvass_video_aberto(1);
  mkvass_teto_conexoes(1);          // uma conexao so: nao ha freio a aplicar
  mkvass_iniciar_ordinal(url, 0);
  esperarQuieto(60000);
  e3 = mkvass_estado();
  printf("[teste] fase 3: estado=%d, %ld pedido(s)\n", e3, controle("contagem"));
  ok(e3 == MKVASS_NOGO_HTTP, "arquivo morto com uma conexao: desiste (HTTP), nao recua sem fim");
  mkvass_parar();
  mkvass_teto_conexoes(-1);

  if (falhas) { printf("mkvass_404: %d falha(s)\n", falhas); return 1; }
  printf("mkvass_404: ok\n");
  return 0;
}
