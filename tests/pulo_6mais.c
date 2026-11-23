// The intro-skip gate is Tizen 4/5 only (src/pulo.h). On every other build the
// rule must answer "yes" no matter what, so the skip behaves exactly as it did
// before the fix: a Tizen 6+ set must not inherit a wait that was measured on a
// Tizen 5.0 pipeline.
//
//   bash tests/pulo_abertura.sh   (builds this without NV_TPK40)
#include "../src/pulo.h"
#include <stdio.h>

int main(void) {
  struct { double pos; int emVoo; long recusa; const char *o; } casos[] = {
    { 0.0, 1, 0,     "pos 0, seek in flight, just refused" },
    { 0.0, 0, -1,    "pos 0, idle, never refused" },
    { 0.0, 0, 500,   "pos 0, refused 0.5 s ago" },
  };
  int i, falhas = 0;
  int n = (int)(sizeof casos / sizeof casos[0]);
  for (i = 0; i < n; i++) {
    int r = nv_pulo_pode(casos[i].pos, casos[i].emVoo, casos[i].recusa);
    printf("  %-42s -> %d %s\n", casos[i].o, r, r == 1 ? "ok" : "FALSE");
    if (r != 1) falhas++;
  }
  if (falhas) { printf("pulo_6mais: %d false (the 4/5 gate leaked)\n", falhas); return 1; }
  printf("pulo_6mais: ok (not 4/5: the skip behaves as before)\n");
  return 0;
}
