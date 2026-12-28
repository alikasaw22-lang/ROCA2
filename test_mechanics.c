#define HOST
#define main game_main_unused
#include "main.c"
#undef main
#include <assert.h>
int main(void){
  /* Start from a clean new-game state. */
  for(unsigned i=0;i<sizeof G;i++)((u8*)&G)[i]=0;
  G.dia=1;G.energia=60;G.agua=8;G.dinheiro=60;G.cowAge=21;G.cowAff=80;G.racaoVaca=5;G.racaoGalinha=5;
  G.semente[0]=4;G.dx=1;G.dy=0;
  /* Day rollover produces one unit of milk and one egg if feed is available. */
  dormir();
  assert(G.cowMilkReady==1); assert(G.eggReady==1);
  G.x=BX[2]-1;G.y=BY_[2];G.dx=1;G.dy=0;G.ferr=6;
  const char *m=usar(); assert(G.leiteP+G.leiteM+G.leiteG==1); assert(G.cowMilkReady==0);
  G.x=BX[3]-1;G.y=BY_[3];G.dx=1;G.dy=0;G.ferr=0;
  usar(); assert(G.ovos==1); assert(G.eggReady==0);
  /* Hoe -> seed -> water on the first farm tile. */
  G.x=3;G.y=10;G.dx=1;G.dy=0;G.ferr=1;usar();assert(G.solo[0][0]==1);
  G.ferr=3;G.sem=0;usar();assert(G.planta[0][0]==1);
  G.ferr=2;usar();assert(G.molhado[0][0]==1);assert(G.agua==7);
  /* Crop advances only after a watered day. */
  dormir(); assert(G.idade[0][0]>=1);
  return 0;
}
