// Tabu search for variable-length insertion/deletion codes Dq(n,d).
// Usage: search q n d seconds seed out.json
// Starts from an empty code and reads no input files. q is 2 or 3, n at most 12 (q=2) or 9 (q=3).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static int q,n,d,N; static uint8_t *A,*L; static uint32_t (*M)[3]; static char (*W)[16];
static uint16_t *T,*K; static uint32_t *tabu; static uint8_t *in;
static uint64_t s=88172645463325252ULL; static inline uint64_t rn(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
static inline int lcs(int a,int b){uint32_t V=~0u;for(int i=0;i<L[b];i++){uint32_t m=M[a][W[b][i]-'0'],u=V&m;V=(V+u)|(V-u);}return __builtin_popcount(~V&((1u<<L[a])-1));}
static void upd(int v,int sg){uint8_t*r=A+(size_t)v*N;if(sg>0)for(int i=0;i<N;i++)T[i]+=r[i];else for(int i=0;i<N;i++)T[i]-=r[i];}
int main(int c,char**g){if(c!=7){fprintf(stderr,"usage: search q n d seconds seed out.json\n");return 1;}q=atoi(g[1]);n=atoi(g[2]);d=atoi(g[3]);double lim=atof(g[4]);s^=strtoull(g[5],0,10)*0x9E3779B97F4A7C15ULL;
 for(int l=0,p=1;l<=n;l++,p*=q)N+=p; A=malloc((size_t)N*N);L=malloc(N);M=calloc(N,sizeof*M);W=calloc(N,16);T=calloc(N,2);K=calloc(N,2);tabu=calloc(N,4);in=calloc(N,1);
 int k=0;for(int l=0,p=1;l<=n;l++,p*=q)for(int x=0;x<p;x++,k++){L[k]=l;for(int i=l-1,y=x;i>=0;i--,y/=q){W[k][i]='0'+y%q;M[k][y%q]|=1u<<i;}}
 for(int i=0;i<N;i++){A[(size_t)i*N+i]=0;for(int j=0;j<i;j++){int z=L[i]-L[j]<d&&L[i]+L[j]-2*lcs(i,j)<d;A[(size_t)i*N+j]=A[(size_t)j*N+i]=z;}}
 int *S=malloc(N*4),sz=0,best=0,*B=malloc(N*4);uint32_t it=0,last=0;struct timespec t0,t;clock_gettime(CLOCK_MONOTONIC,&t0);double tb=0,el=0;
 while(1){it++;if(!(it&255)){clock_gettime(CLOCK_MONOTONIC,&t);el=t.tv_sec-t0.tv_sec+(t.tv_nsec-t0.tv_nsec)*1e-9;if(el>lim)break;}
  int pk=-1;
  if(it-last>30000){last=it;int r=2+rn()%4;while(r--){int v=rn()%N;if(in[v])continue;upd(v,1);for(int i=0;i<sz;)if(A[(size_t)v*N+S[i]]){int u=S[i];in[u]=0;upd(u,-1);S[i]=S[--sz];}else i++;in[v]=1;S[sz++]=v;}continue;}
  for(int i=0;i<N;i++)K[i]=T[i]+((in[i]|(tabu[i]>it&&T[i]))?20000:0);
  uint16_t m=65535;for(int i=0;i<N;i++)m=K[i]<m?K[i]:m; if(m>=20000)continue;
  int cnt=0;for(int i=0;i<N;i++)cnt+=K[i]==m; int w=rn()%cnt;for(int i=0;i<N;i++)if(K[i]==m&&w--==0){pk=i;break;}
  for(int i=0;i<sz&&m;)if(A[(size_t)pk*N+S[i]]){int u=S[i];in[u]=0;upd(u,-1);tabu[u]=it+5+rn()%(5+(cnt<40?cnt:40));S[i]=S[--sz];}else i++;
  in[pk]=1;S[sz++]=pk;upd(pk,1);
  if(sz>best){best=sz;last=it;tb=el;memcpy(B,S,sz*4);}
 }
 FILE*f=fopen(g[6],"w");fputc('[',f);for(int i=0;i<best;i++)fprintf(f,"%s\"%s\"",i?", ":"",W[B[i]]);fputs("]\n",f);fclose(f);
 printf("D%d(%d,%d) found %d at %.0fs iters %u\n",q,n,d,best,tb,it);}
