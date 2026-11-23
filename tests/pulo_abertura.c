// The automatic intro skip must not fire before the player can seek.
//
// Defect (log 23/11): "[player] tocando em 1646 ms" and 3 ms later the auto skip, "Failed to set play position : InvalidState", the player died, and the reconnect repeated the SAME seek three times. Two sources ended in "escolha manual nao abriu em 25001 ms: erro de fonte", and the app blamed the sources ("8 ja recusada(s) pelo automatico") when the problem was the seek.
//
// The decision has two halves and both matter: a position that moved, which is the only proof of a decoded frame this TV gives (#251), and a refused seek holding the next attempt instead of resending on top of the failure.
//
// The third thing it pins is the TIMING: the skip is only useful if it lands inside the intro, so the wait is checked against the shortest intro measured in the log.
//
//   bash tests/pulo_abertura.sh
#include "../src/pulo.h"
#include <stdio.h>

static int falhas;
static void ok(int cond, const char *o) {
  printf("  %-66s %s\n", o, cond ? "ok" : "false");
  if (!cond) falhas++;
}

// The rule is the production one (src/pulo.h), called and not copied. A copy would pass with the code broken, which happened twice in this session.
#define podePular(pos, emVoo, recusaHaMs) nv_pulo_pode((pos), (emVoo), (recusaHaMs))

int main(void) {
  printf("intro skip: both conditions\n");

  // The case from the log: playing, but the position has not moved yet.
  ok(podePular(0.0, 0, -1) == 0, "position 0.00 s does not skip (nothing proves the demuxer runs)");
  ok(podePular(0.10, 0, -1) == 0, "below 0.25 s still does not skip");
  ok(podePular(0.30, 0, -1) == 1, "position passed 0.25 s: may skip");

  // A seek in flight: do not send another.
  ok(podePular(5.0, 1, -1) == 0, "a seek in flight does not trigger another skip");

  // A recent refusal: wait, and do not repeat three times like the log.
  ok(podePular(5.0, 0, 0) == 0, "refused now: does not skip");
  ok(podePular(5.0, 0, 1000) == 0, "refused 1 s ago: still waits for the next frame");
  ok(podePular(5.0, 0, 2100) == 1, "refused 2.1 s ago: tries again");

  // What matters most: the skip must land INSIDE the intro. Measured in the log,
  // intros run 49-54 s (one 264 s). If the wait plus the time to the first frame
  // exceeded that, the skip would become "nothing" and the fix would be useless.
  {
    const double shortestIntro = 49.0;
    double worst = 1.646 + PULO_RECUSA_MS / 1000.0 + PULO_QUADRO_S;
    printf("  worst case before it may skip: %.2f s (shortest intro: %.0f s)\n", worst, shortestIntro);
    ok(worst < shortestIntro / 2.0,
       "the skip still lands in the first half of the shortest intro");
  }

  // And the case that must keep working: a resume in the middle, where the position is already past and no seek is in flight.
  ok(podePular(1200.0, 0, -1) == 1, "a mid-episode resume skips normally");

  if (falhas) { printf("pulo_abertura: %d false\n", falhas); return 1; }
  printf("pulo_abertura: ok\n");
  return 0;
}
