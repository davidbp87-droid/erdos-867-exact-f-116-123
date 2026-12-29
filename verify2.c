// Second implementation: single-threaded, chooses the next selected
// element directly (no include/exclude branching, no task splitting).
// State: selected prefix (ascending), forbidden mask = sums of >=2
// consecutive selected elements (such a value can never be selected later).
// Bound: selected + unforbidden values in [v,N] must reach K.
// Usage: ./verify2 N K   exit 0 = witness of size K exists, 1 = none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
int N, K, sel[160], nsel, found, witness[160];
unsigned long long nodes;
static inline int popcnt128(u128 x){
  return __builtin_popcountll((unsigned long long)x)
       + __builtin_popcountll((unsigned long long)(x >> 64));
}
void dfs(int v, u128 forb){
  if (found) return;
  nodes++;
  if (nsel >= K){ found = 1; memcpy(witness, sel, sizeof(int)*nsel); return; }
  if (v > N) return;
  u128 rem = (((u128)1 << (N+1)) - 1) ^ (((u128)1 << v) - 1);
  if (nsel + popcnt128(rem & ~forb) < K) return;
  for (int x = v; x <= N; x++){
    if ((forb >> x) & 1) continue;
    // even taking every unforbidden value from x on must reach K
    u128 remx = (((u128)1 << (N+1)) - 1) ^ (((u128)1 << x) - 1);
    if (nsel + popcnt128(remx & ~forb) < K) break;
    u128 nf = forb; int s = x;
    for (int i = nsel - 1; i >= 0; i--){
      s += sel[i]; if (s > N) break; nf |= (u128)1 << s;
    }
    sel[nsel++] = x;
    dfs(x + 1, nf);
    nsel--;
    if (found) return;
    // x excluded from now on: mark forbidden to tighten the bound
    forb |= (u128)1 << x;
  }
}
int main(int argc, char **argv){
  N = atoi(argv[1]); K = atoi(argv[2]);
  dfs(1, 0);
  printf("VERIFY2 N=%d K=%d found=%d nodes=%llu witness=", N, K, found, nodes);
  if (found) for (int i = 0; i < K; i++) printf("%s%d", i?",":"", witness[i]);
  printf("\n");
  return found ? 0 : 1;
}
