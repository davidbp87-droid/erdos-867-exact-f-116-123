#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
typedef unsigned __int128 u128;
int N,K; volatile int found; int witness[160];
typedef struct {int v; int nsel; int sel[80]; u128 forb;} Task;
Task tasks[200000]; int ntasks;
static inline int popcnt128(u128 x){ return __builtin_popcountll((unsigned long long)x)+__builtin_popcountll((unsigned long long)(x>>64)); }
void gen(int v,int nsel,int*sel,u128 forb,int depth){
 if(ntasks>=199000) return;
 if(depth==0 || v>40){ Task*t=&tasks[ntasks++]; t->v=v;t->nsel=nsel;memcpy(t->sel,sel,sizeof(int)*nsel);t->forb=forb; return;}
 u128 remMask = (((u128)1<<(N+1))-1) ^ (((u128)1<<v)-1);
 if(nsel+popcnt128(remMask & ~forb) < K) return;
 if((forb>>v)&1){ gen(v+1,nsel,sel,forb,depth-1); return;}
 u128 nf=forb; int s=v; for(int i=nsel-1;i>=0;i--){s+=sel[i]; if(s>N)break; nf|=(u128)1<<s;}
 sel[nsel]=v; gen(v+1,nsel+1,sel,nf,depth-1);
 gen(v+1,nsel,sel,forb,depth-1);
}
unsigned long long dfs(int v,int nsel,int*sel,u128 forb){
 if(found) return 0;
 if(nsel>=K){ 
   #pragma omp critical
   { if(!found){found=1; memcpy(witness,sel,sizeof(int)*nsel);} }
   return 1; }
 if(v>N) return 1;
 u128 remMask = (((u128)1<<(N+1))-1) ^ (((u128)1<<v)-1);
 if(nsel+popcnt128(remMask & ~forb) < K) return 1;
 if((forb>>v)&1) return 1+dfs(v+1,nsel,sel,forb);
 u128 nf=forb; int s=v; for(int i=nsel-1;i>=0;i--){s+=sel[i]; if(s>N)break; nf|=(u128)1<<s;}
 sel[nsel]=v; unsigned long long a=dfs(v+1,nsel+1,sel,nf);
 if(found) return a;
 return a+dfs(v+1,nsel,sel,forb);
}
int main(int argc,char**argv){ N=atoi(argv[1]); K=atoi(argv[2]); int depth=argc>3?atoi(argv[3]):24;
 int sel[80]; ntasks=0; found=0; gen(1,0,sel,0,depth);
 fprintf(stderr,"tasks=%d\n",ntasks);
 unsigned long long nodes=0; double t0=omp_get_wtime();
 #pragma omp parallel for schedule(dynamic,1) reduction(+:nodes)
 for(int i=0;i<ntasks;i++){ if(found) continue; int s2[80]; memcpy(s2,tasks[i].sel,sizeof(int)*tasks[i].nsel); nodes+=dfs(tasks[i].v,tasks[i].nsel,s2,tasks[i].forb); }
 printf("DECIDE N=%d K=%d found=%d nodes=%llu time=%.2f witness=",N,K,found,nodes,omp_get_wtime()-t0);
 if(found) for(int i=0;i<K;i++) printf("%s%d",i?",":"",witness[i]);
 printf("\n"); return found?0:1; }
