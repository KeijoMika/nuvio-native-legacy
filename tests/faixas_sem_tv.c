// Uma faixa que so existe na lista do ARQUIVO (`numero < 0`) nao pode ser
// devolvida a TV: o player nunca a listou, entao selectTrack nela nao escreve
// nada. Quando o mkvass desistia dessa faixa, o codigo desligava o overlay e
// mandava a faixa a TV — e a legenda sumia de vez, porque a TV nao tinha para
// onde ir e a unica copia do documento estava no overlay que acabou de sair.
//
//   tests/faixas_sem_tv
#include "../src/faixas.c"
#include <assert.h>
#include <stdio.h>

int xtream_url_limitada(const char *url) { (void)url; return 0; }
static VideoFaixa faixa;
static int nativaEscolhida = -2, ordinal, toasts, desligou;
const VideoFaixa *video_legenda(int i) { (void)i; return &faixa; }
void video_escolher_legenda(int i) { nativaEscolhida = i; }
const char *video_url_atual(void) { return "https://example.test/sem-tv.mkv"; }
void mkvass_iniciar_ordinal(const char *url, int ord) { (void)url; ordinal = ord; }

static VideoLegendaEstilo estilo;
VideoLegendaEstilo *player_leg_estilo(void) { return &estilo; }
void player_toast(const char *texto, unsigned ms) { (void)texto; (void)ms; toasts++; }
void player_toast_ex(const char *t, unsigned ms, const char *ic, int am) {
  (void)t; (void)ms; (void)ic; (void)am; toasts++;
}
unsigned legenda_geracao(void) { return 0; }
int legenda_ligada_em(unsigned geracao) { (void)geracao; return 1; }
// O no-go desta prova e o definitivo do registro: recusa de HTTP com o video
// aberto, que era o caminho que apagava a legenda.
static int estado, nogo, colhidos;
int mkvass_nogo(void) { return nogo; }
int mkvass_estado(void) { return estado; }
void mkvass_ultima_falha(int *http, int *curl) { if (http) *http = 404; if (curl) *curl = 0; }
long mkvass_recuo_ms(int st, int falhas, int recusas) { (void)st; (void)falhas; (void)recusas; return 0; }
void mkvass_estatisticas(long *pedidos, long *bytes, int *col, int *total) {
  if (pedidos) *pedidos = 0; if (bytes) *bytes = 0;
  if (col) *col = colhidos; if (total) *total = colhidos;
}
void mkvass_retomar(void) {}
void mkvass_retomar_segurando(void) {}
void legenda_desligar(void) { desligou = 1; }
Uint32 SDL_GetTicks(void) { return 1000; }
const char *i18n(const char *s) { return s; }
int player_aberto(void) { return 0; }
int player_com_video(void) { return 0; }
const char *player_id_canal(void) { return ""; }
int player_indice(void) { return 0; }
const CatItem *cat_item(int i) { (void)i; return NULL; }
int addons_n_legendas(void) { return 0; }
const Legenda *addons_legenda(int i) { (void)i; return NULL; }
int addons_legendas_prontas(void) { return 0; }
int addons_legendas_copiar(Legenda *dst, int max, unsigned *g, int *p) {
  (void)dst; (void)max; (void)g; (void)p; return 0;
}
int ajustes_legenda_forcada_auto(void) { return 0; }
void legenda_pre_descartar(const char *motivo) { (void)motivo; }
void legendasui_atualizar(float dt) { (void)dt; }
void legendasui_id_addon(const Legenda *l, char out[24]) { (void)l; out[0] = 0; }
const char *ling_legenda(void) { return ""; }
int ling_legenda_auto_tipo(const char *pref, const char *audio, int forcadaAuto,
                           const char *const *emb, const int *tipoEmb, int nEmb, int embFechado,
                           const char *const *add, int nAdd, int addFechado) {
  (void)pref; (void)audio; (void)forcadaAuto; (void)emb; (void)tipoEmb; (void)nEmb;
  (void)embFechado; (void)add; (void)nAdd; (void)addFechado; return LING_AUTO_NADA;
}
int ling_legenda_auto_fmt(const char *pref, const char *audio, int forcadaAuto,
                          const char *const *emb, const int *tipoEmb, const int *fmtEmb,
                          int nEmb, int embFechado, const char *const *add, int nAdd, int addFechado) {
  (void)fmtEmb;
  return ling_legenda_auto_tipo(pref, audio, forcadaAuto, emb, tipoEmb, nEmb, embFechado, add, nAdd, addFechado);
}
int ling_formato_legenda(const char *c) { (void)c; return 1; }
int legauto_escolher(const Legenda *v, int n, const char *pref, const char *midia,
                     const uint64_t *excl, int nExcl, uint64_t lembrada) {
  (void)v; (void)n; (void)pref; (void)midia; (void)excl; (void)nExcl; (void)lembrada; return -1;
}
void legauto_lembrar(const char *titulo, const char *idioma, uint64_t hash) { (void)titulo; (void)idioma; (void)hash; }
uint64_t legauto_lembrada(const char *titulo, const char *idioma) { (void)titulo; (void)idioma; return 0; }
const LegMem *legmem_do_titulo(const char *titulo) { (void)titulo; return NULL; }
void legmem_id_titulo(const char *id, char *dst, unsigned tam) { (void)id; (void)dst; (void)tam; }
const char *legmem_ultima(void) { return ""; }
const char *legmem_preferencia(const char *ajuste, const LegMem *doTitulo, const char *ultima, int *origem) {
  (void)doTitulo; (void)ultima; *origem = 0; return ajuste;
}
int legmem_exata(const LegMem *m, const int *numeros, const char *const *idiomas, const char *const *nomes, int nEmb,
                 const char *const *idsAdd, int nAdd) {
  (void)m; (void)numeros; (void)idiomas; (void)nomes; (void)nEmb; (void)idsAdd; (void)nAdd; return -1;
}
unsigned legsync_manual_seq(void) { return 0; }
uint64_t legsync_hash_url(const char *url) { (void)url; return 0; }
void legsync_primaria_externa(const char *url, const char *idioma, const char *origem) { (void)url; (void)idioma; (void)origem; }
void legsync_primaria_outra(int embutida) { (void)embutida; }
LegSyncVisao legsync_visao(int slot) { (void)slot; LegSyncVisao v; memset(&v, 0, sizeof v); return v; }
int legsync_pil_passo(LegSyncPil *p, const LegSyncVisao *v, unsigned agora, const char *provedor, char *texto, unsigned tam) {
  (void)p; (void)v; (void)agora; (void)provedor; (void)texto; (void)tam; return 0;
}
void mkvass_parar(void) {}
const VideoFaixa *video_audio(int i) { (void)i; return NULL; }
int video_audio_atual(void) { return 0; }
int video_legenda_atual(void) { return -1; }
int video_legenda_ordinal_mkv(int i) { (void)i; return i == 0 ? 3 : -1; }
int video_mkv_sondado(void) { return 1; }
int video_n_audio(void) { return 0; }
int video_n_legenda(void) { return 1; }
void video_sondar_mkv_agora(void) {}
int video_velocidade_bloqueada(void) { return 0; }
int video_velocidade_atual(void) { return VEL_NORMAL; }
int video_velocidade_suportada(void) { return 1; }
int video_tpk_queimar_voltou(void) { return 0; }
int ajustes_leg2_op(int campo) { (void)campo; return 0; }
int ajustes_op_indice(int op) { (void)op; return 0; }
int assperf_get(int id) { (void)id; return 0; }
int legenda2_offset_manual(void) { return 0; }

static int falhas;
static void ok(int cond, const char *o) {
  printf("  %-64s %s\n", o, cond ? "ok" : "FALHOU");
  if (!cond) falhas++;
}

int main(void) {
  strcpy(faixa.codec, "S_TEXT/UTF8");
  strcpy(faixa.rotulo, "English (arquivo)");

  // A faixa do registro: existe no arquivo, o player nunca a listou.
  faixa.numero = -1;
  overlayAssumir(0, 3);
  ok(legOverlay == 0, "o app assumiu a faixa do arquivo");

  // O no-go definitivo. Antes: overlay desligado, faixa mandada a TV, nada
  // desenhado. Agora: o documento fica e a tentativa e reagendada.
  estado = MKVASS_NOGO_HTTP; nogo = 1; colhidos = 40;
  nativaEscolhida = -2; desligou = 0;
  SDL_GetTicks();  // a prova usa o relogio real do modulo
  legOverlayRetomar = 0;
  faixas_atualizar(0.0f, (Uint32)SDL_GetTicks());
  ok(legOverlay == 0, "faixa do arquivo: o overlay continua com a faixa depois do no-go");
  ok(nativaEscolhida == -2, "nao mandou a faixa a TV (selectTrack nao escreveria nada)");
  ok(desligou == 0, "o documento nao foi desligado");
  ok(legOverlayRetomar != 0, "reagendou uma nova tentativa");
  ok(toasts >= 1, "avisou na tela que o servidor recusou");

  // A faixa COM numero do player segue o caminho de sempre: devolver a TV e
  // correto ali, e a TV sabe desenhar.
  legOverlay = -1; legOverlayRetomar = 0; legOverlayTV = 0; legOverlayFalhas = 0;
  legOverlayRecusas = 0;
  faixa.numero = 7;
  overlayAssumir(0, 3);
  nativaEscolhida = -2; desligou = 0;
  faixas_atualizar(0.0f, (Uint32)SDL_GetTicks());
  ok(legOverlay == -1, "faixa da TV: o overlay sai");
  ok(legOverlayNoGo == 0, "faixa da TV: fica marcada como no-go");
  // Faixa de TEXTO ja foi escrita no player pelo overlayAssumir (a TV segura a
  // nativa enquanto os cues chegam), entao o caminho do no-go nao reescreve:
  // regravar seria um selectTrack redundante a cada no-go.
  ok(nativaEscolhida == -2, "faixa da TV: nao reescreve a faixa que a TV ja tem");
  ok(legOverlayTV == 0, "faixa da TV: a TV desenha de novo (o app sai do caminho)");
  ok(legOverlayRetomar == 0, "faixa da TV: nao reagenda tentativa (quem desenha e a TV)");

  if (falhas) { printf("faixas_sem_tv: %d falha(s)\n", falhas); return 1; }
  printf("faixas_sem_tv: ok\n");
  return 0;
}
