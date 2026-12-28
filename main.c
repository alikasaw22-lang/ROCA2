/* Roca do Igarape - fazendinha paraense para GBA (modo 3, 240x160) */
typedef unsigned short u16; typedef unsigned char u8;
#ifdef HOST
static u16 VRAM[240*160]; static u16 io_disp, io_vc, io_key=0x3FF; static u8 SRAM[1024];
#define DISP io_disp
#define VCOUNT io_vc
#define KEYS io_key
#else
#define VRAM ((volatile u16*)0x06000000)
#define SRAM ((volatile u8*)0x0E000000)
#define DISP (*(volatile u16*)0x04000000)
#define VCOUNT (*(volatile u16*)0x04000006)
#define KEYS (*(volatile u16*)0x04000130)
__attribute__((used)) const char save_id[]="SRAM_V114";
#endif
enum{KA=1,KB=2,SEL=4,START=8,RT=16,LF=32,UP=64,DN=128,R=256,L=512};
#define RGB(r,g,b) ((r)|((g)<<5)|((b)<<10))

static u16 cor(char c){switch(c){
 case 'k':return RGB(3,2,3); case 'w':return RGB(31,31,29); case 'g':return RGB(9,21,7);
 case 'G':return RGB(4,14,6); case 'l':return RGB(17,27,8); case 'm':return RGB(18,11,5);
 case 'M':return RGB(11,6,3); case 'y':return RGB(30,25,8); case 'r':return RGB(27,6,5);
 case 'b':return RGB(6,16,27); case 'c':return RGB(17,27,31); case 's':return RGB(30,21,15);
 case 'p':return RGB(12,4,14); case 'o':return RGB(30,15,3); default:return 0;}}

/* sprites 8x8, desenhados em dobro (16x16) */
/* Protagonistas em sprites 8x8 ampliados para 16x16 no GBA.
   Direcoes: 0 frente, 1 costas, 2 perfil. */
static const char *HOMEM[3][8]={
 {"..MMMM..",".MMMMMM.",".MssssM.","..skks..","..ssss..",".swwwws.","..bbbb..","..M..M.."},
 {"..MMMM..",".MMMMMM.",".MMMMMM.","..MMMM..","..ssss..",".sbbbb..","..bbbb..","..M..M.."},
 {"..MMMM..",".MMMMM..",".Msssk..","..sssk..","..ssss..","..bbbb..","..bbbb..",".M...M.."}
};
static const char *MULHER[3][8]={
 {"..MMMM..",".MMMMMM.",".MssssM.","..skks..","..ssss..",".swwwws.","..rrrr..","..M..M.."},
 {"..MMMM..",".MMMMMM.",".MMMMMM.","..MMMM..","..ssss..","..wwww..","..rrrr..","..M..M.."},
 {"..MMMM..",".MMMMM..",".Msssk..","..sssk..","..ssss..","..wwww..","..rrrr..",".M...M.."}
};
static const char *CASA[8]={"...rr...","..rrrr..",".rrrrrr.","rrrrrrrr",".ccmmcc.",".ccMMcc.",".mmMMmm.",".M....M."};
static const char *FEIRA[8]={"rwrwrwrw","rwrwrwrw",".M....M.",".M.ss.M.",".Mos$oM.","mmmmmmmm","myoyrgym",".M....M."};
static const char *PALMA[8]={".GG..GG.","GllGGllG","G.GllG.G","..pmmp..",".pp.mpp.","....m...","....m...","...MMM.."};
static const char *BROTO[8]={"........","........","........","..l..l..","...ll...","...gg...","........","........"};
static const char *ICO[5][8]={
 {"..g.g...","...g....","...M....","..mmm...",".mmwmm..",".mwwwm..","..mmm...","........"}, /* mandioca */
 {"..G..G..",".GGGGGG.","..pppp..",".pppppp.",".pkppkp.","..pppp..","...pp...","........"}, /* acai */
 {"....g...","...gg...","..mmmm..",".mmmmmm.",".mMmmMm.",".mmmmmm.","..mmmm..","........"}, /* cupuacu */
 {"..y..y..",".yoy.yo.","..y..y..","..gggg..",".glgglg.","ggggggg.","..g..g..","........"}, /* jambu */
 {".....g..","....g...","..yyy...",".yyyyy..",".yoyyy..","..yyo...","...y....","........"}};/* pimenta */

static const char *NOME[5]={"MANDIOCA","ACAI","CUPUACU","JAMBU","PIMENTA"};
static const int CUSTO[5]={10,40,30,15,20},VENDA[5]={28,30,75,36,48},DIAS[5]={4,6,5,3,4};
static const char *FERR[7]={"MAO","ENXADA","REGADOR","SEMENTE","VARA","ESCOVA","ORDENHA"};

#include "mapa.h"
static struct{int magic,dinheiro,dia,energia,agua,ferr,sem,chuva,tacaca,meta,x,y,dx,dy;
 int colheita[5],semente[5],peixe; u8 solo[9][15],planta[9][15],idade[9][15],molhado[9][15]; int personagem;
 /* Dados novos ficam no final para migrar saves antigos sem perder progresso. */
 int ovos,leiteP,leiteM,leiteG,racaoVaca,racaoGalinha,cowAge,cowAff;
 int cowMilkReady,cowMilkGrade,eggReady,cowBrushDay,cowTalkDay;}G;
static unsigned rnd=12345; static int keys,antes,hit,andando,quadro_;
static const char **heroi_atual(void){
 static char linhas[8][9]; static const char *out[8];
 const char **base; int dir=G.dy<0?1:(G.dx?2:0);
 base=G.personagem?MULHER[dir]:HOMEM[dir];
 for(int j=0;j<8;j++){for(int i=0;i<8;i++)linhas[j][i]=base[j][i];linhas[j][8]=0;out[j]=linhas[j];}
 /* Dois quadros simples de passada, sem alterar o tamanho do sprite. */
 if(andando&&(quadro_&1)){
  for(int i=0;i<8;i++)linhas[7][i]='.';
  linhas[7][1]='M'; linhas[7][4]='M';
 }
 return out;
}

static u16 BUF[38400]
#ifndef HOST
__attribute__((section(".sbss")))
#endif
;
static void copia(volatile u16 *d,const u16 *o,int n){
#ifdef HOST
 while(n--)*d++=*o++;
#else
 *(volatile unsigned*)0x040000D4=(unsigned)o;*(volatile unsigned*)0x040000D8=(unsigned)d;*(volatile unsigned*)0x040000DC=0x80000000u|n;
#endif
}
static void espera(void){
#ifndef HOST
 while(VCOUNT>=160); while(VCOUNT<160);
#endif
 copia(VRAM,BUF,38400);
 antes=keys; keys=~KEYS&0x3FF; hit=keys&~antes; rnd=rnd*1103515245+12345+keys;}
static int sorte(int n){rnd=rnd*1103515245+12345; return (rnd>>16)%n;}

#undef VRAM_TELA
static void ret(int x,int y,int w,int h,u16 c){if(x<0){w+=x;x=0;}if(y<0){h+=y;y=0;}if(x+w>240)w=240-x;if(y+h>160)h=160-y;
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)BUF[j*240+i]=c;}
static void spr(const char **s,int x,int y){for(int j=0;j<8;j++)for(int i=0;i<8;i++){char c=s[j][i];
 if(c!='.')ret(x+i*2,y+j*2,2,2,c=='$'?cor('r'):cor(c));}}
static void spr_flip(const char **s,int x,int y,int flip){
 for(int j=0;j<8;j++)for(int i=0;i<8;i++){char c=s[j][flip?7-i:i];
  if(c!='.')ret(x+i*2,y+j*2,2,2,c=='$'?cor('r'):cor(c));}
}

static const u16 AZ[26]={025755,065656,034443,065556,074647,074644,034553,055755,072227,011152,055655,044447,057755,
 065555,025552,065644,025563,065655,034216,072222,055557,055552,055775,055255,055222,071247};
static const u16 NUM[10]={075557,026227,061247,061216,055711,074616,034757,071222,075757,075716};
static int texto(int x,int y,const char *s,u16 c){for(;*s;s++,x+=4){int g=0;
 if(*s>='A'&&*s<='Z')g=AZ[*s-'A']; else if(*s>='0'&&*s<='9')g=NUM[*s-'0'];
 else if(*s==':')g=002020; else if(*s=='!')g=022202; else if(*s=='$')g=036236; else if(*s=='/')g=011244;
 for(int b=0;b<15;b++)if(g&(1<<(14-b)))BUF[(y+b/3)*240+x+b%3]=c;} return x;}
static int num(int x,int y,int n,u16 c){char t[8];int i=7;t[7]=0;do{t[--i]='0'+n%10;n/=10;}while(n&&i);return texto(x,y,t+i,c);}

#include "bichos.h"
static const char *BNOME[7]={"NO CACHORRO","NO PORCO","NA VACA","NA GALINHA","NO BEM TE VI","NO GATO","NO PEIXE"};
static int BX[7]={24,38,31,37,32,21,6},BY_[7]={8,16,9,17,6,9,21},VIRA[7];
static int quem(int x,int y){for(int i=0;i<7;i++)if(BX[i]==x&&BY_[i]==y)return i;return -1;}
static void bicho(int n,int px,int py){const u16 *q=BICHO[n][quadro_&3];
 /* Mesma grade 8x8 do protagonista: pixel duplicado em 2x2. */
 for(int j=0;j<8;j++)for(int i=0;i<8;i++){u16 c=q[j*8+(VIRA[n]?7-i:i)];if(!(c&0x8000)){int x=px+i*2,y=py+j*2;if(x>=0&&x+1<240&&y>=0&&y+1<160){BUF[y*240+x]=c;BUF[y*240+x+1]=c;BUF[(y+1)*240+x]=c;BUF[(y+1)*240+x+1]=c;}}}}
static const char *aviso="A:USAR B:FERRAMENTA R:SEMENTE";
static char tipo(int x,int y){return (x<0||y<0||x>49||y>27)?'#':MAPA[y][x];}
static void cena(void){
 int cx=G.x*16-112,cy=G.y*16-80;
 if(cx<0)cx=0; if(cx>560)cx=560; if(cy<-16)cy=-16; if(cy>290)cy=290;
 for(int l=16;l<160;l++){int wy=cy+l; if(wy<0)wy=0; copia(BUF+l*240,FUNDO+wy*800+cx,240);}
 for(int y=0;y<9;y++)for(int x=0;x<15;x++){int px=(x+4)*16-cx,py=(y+10)*16-cy;
  if(G.solo[y][x]){ret(px+1,py+1,14,14,cor(G.molhado[y][x]?'M':'m'));for(int k=3;k<14;k+=4)ret(px+2,py+k,12,1,cor(G.molhado[y][x]?'k':'M'));}
  int p=G.planta[y][x];if(p)spr(G.idade[y][x]>=DIAS[p-1]?ICO[p-1]:BROTO,px,py);}
 for(int n=0;n<7;n++)bicho(n,BX[n]*16-cx,BY_[n]*16-cy);
 /* Ovo aparece junto da galinha quando a postura do dia esta pronta. */
 if(G.eggReady){int ex=BX[3]*16-cx+10,ey=BY_[3]*16-cy+9;
  ret(ex+1,ey,3,5,cor('w'));ret(ex,ey+2,5,3,cor('s'));ret(ex+2,ey+1,2,3,cor('w'));}
 spr_flip(heroi_atual(),G.x*16-cx,G.y*16-cy,G.dx<0);
}
static void hud(const char *msg){
 ret(0,0,240,16,cor('k'));
 int x=texto(2,2,"DIA ",cor('w'));num(x,2,G.dia,cor('w'));
 x=texto(44,2,"R$ ",cor('y'));num(x,2,G.dinheiro,cor('y'));
 x=texto(92,2,"FORCA ",cor('l'));num(x,2,G.energia,cor('l'));
 x=texto(140,2,FERR[G.ferr],cor('c'));
 if(G.ferr==2){x=texto(x+4,2,"",0);num(x,2,G.agua,cor('c'));}
 if(G.ferr==3){x=texto(x+4,2,NOME[G.sem],cor('c'));num(x+4,2,G.semente[G.sem],cor('c'));}
 texto(2,9,msg,cor('w'));
}
static void tudo(const char *m){aviso=m;cena();hud(m);}
static void salvar(void){u8 *p=(u8*)&G;G.magic=0xACA3;for(unsigned i=0;i<sizeof G;i++)SRAM[i]=p[i];}
static int novo(void){u8 *p=(u8*)&G;for(unsigned i=0;i<sizeof G;i++)p[i]=SRAM[i];
 if(G.magic==0xACA2 || G.magic==0xACA3){
  if(G.personagem<0||G.personagem>1)G.personagem=0;
  if(G.magic==0xACA2){G.ovos=G.leiteP=G.leiteM=G.leiteG=0;G.racaoVaca=5;G.racaoGalinha=5;
   G.cowAge=21;G.cowAff=80;G.cowMilkReady=0;G.cowMilkGrade=0;G.eggReady=0;G.cowBrushDay=G.cowTalkDay=0;G.magic=0xACA3;salvar();}
  return 0;
 }
 for(unsigned i=0;i<sizeof G;i++)p[i]=0;
 G.dinheiro=60;G.dia=1;G.energia=60;G.agua=8;G.x=25;G.y=8;G.dy=1;G.semente[0]=4;G.semente[3]=3;
 G.personagem=0;G.racaoVaca=5;G.racaoGalinha=5;G.cowAge=21;G.cowAff=80;
 return 1;
}
static void escolher_protagonista(void){
 int escolha=0;
 for(;;){
  ret(0,0,240,160,cor('G'));
  ret(12,12,216,136,cor('m')); ret(15,15,210,130,cor('s'));
  texto(54,25,"ESCOLHA SEU PERSONAGEM",cor('M'));
  ret(28,48,82,78,cor(escolha==0?'y':'w'));
  ret(130,48,82,78,cor(escolha==1?'y':'w'));
  ret(31,51,76,72,cor('l')); ret(133,51,76,72,cor('l'));
  spr(HOMEM[0],59,68); spr(MULHER[0],161,68);
  texto(49,113,"RAPAZ",cor('w')); texto(151,113,"MOCA",cor('w'));
  if(escolha==0)texto(59,132,"< A SELECIONAR",cor('y'));
  else texto(59,132,"A SELECIONAR >",cor('y'));
  texto(39,145,"ESQUERDA/DIREITA  A:CONFIRMAR",cor('M'));
  espera();
  if(hit&(LF|RT|UP|DN))escolha^=1;
  if(hit&KA){G.personagem=escolha;G.dx=0;G.dy=1;salvar();return;}
 }
}

static int menu(const char *titulo,const char **it,int n){
 int c=0; for(;;){
  ret(30,24,180,128,cor('M'));ret(33,27,174,122,cor('k'));texto(40,32,titulo,cor('y'));
  for(int i=0;i<n;i++){texto(48,44+i*10,it[i],cor(i==c?'y':'w'));if(i==c)texto(40,44+i*10,"!",cor('r'));}
  do espera(); while(!hit);
  if(hit&UP)c=(c+n-1)%n; if(hit&DN)c=(c+1)%n; if(hit&KA)return c; if(hit&KB)return -1;}}

static const char *dormir(void){
 G.dia++; int inverno=((G.dia-1)/10)%2==0;
 G.chuva=sorte(100)<(inverno?60:15);
 for(int y=0;y<9;y++)for(int x=0;x<15;x++){
  if(G.planta[y][x]&&G.molhado[y][x]&&G.idade[y][x]<20)G.idade[y][x]++;
  G.molhado[y][x]=G.chuva&&G.solo[y][x];}
 /* Rotina diaria dos animais: a racao e consumida ao dormir. */
 if(G.cowAge<99)G.cowAge++;
 if(G.racaoVaca>0){G.racaoVaca--;if(G.cowAge>=21&&!G.cowMilkReady){G.cowMilkReady=1;
   G.cowMilkGrade=G.cowAff>=192?3:(G.cowAff>=96?2:1);}}
 if(G.racaoGalinha>0){G.racaoGalinha--;if(!G.eggReady)G.eggReady=1;}
 G.energia=60; salvar();
 if(G.dia%15==0){G.dinheiro+=100;return "CIRIO DE NAZARE! GANHOU R$100";}
 if(!G.racaoVaca||!G.racaoGalinha)return "FALTA RACAO: COMPRE NA FEIRA";
 if(G.chuva)return "TOROO! A CHUVA REGOU A ROCA";
 return inverno?"INVERNO AMAZONICO":"VERAO: REGUE AS PLANTAS";}

static const char *casa(void){
 const char *it[]={"DORMIR E SALVAR","FAZER TACACA: JAMBU MANDIOCA PIMENTA","TOMAR TACACA","TOMAR ACAI"};
 int c=menu("CASA DE PALAFITA",it,4);
 if(c==0)return dormir();
 if(c==1){if(G.colheita[0]&&G.colheita[3]&&G.colheita[4]){G.colheita[0]--;G.colheita[3]--;G.colheita[4]--;G.tacaca++;return "TACACA NA CUIA! VALE R$180";}return "FALTAM INGREDIENTES";}
 if(c==2){if(G.tacaca){G.tacaca--;G.energia=60;return "EGUA, QUE TACACA BOM!";}return "SEM TACACA";}
 if(c==3){if(G.colheita[1]){G.colheita[1]--;G.energia=G.energia>35?60:G.energia+25;return "ACAI COM FARINHA: PAI DEGUA";}return "SEM ACAI";}
 return "";}

static const char *feira(void){
 const char *it[]={"VENDER TUDO","MANDIOCA R$10","ACAI R$40","CUPUACU R$30","JAMBU R$15","PIMENTA R$20"};
 int c=menu("FEIRA DO VER O PESO",it,6);
 if(c==0){int t=G.tacaca*180+G.peixe;for(int i=0;i<5;i++){t+=G.colheita[i]*VENDA[i];G.colheita[i]=0;}
  G.tacaca=G.peixe=0;G.dinheiro+=t;
  if(!G.meta&&G.dinheiro>=1000){G.meta=1;return "R$1000! VOCE E O REI DA FEIRA!";}
  return t?"VENDIDO, MANO!":"NADA PARA VENDER";}
 if(c>0){if(G.dinheiro<CUSTO[c-1])return "DINHEIRO CURTO";G.dinheiro-=CUSTO[c-1];G.semente[c-1]++;return "SEMENTE COMPRADA";}
 return "";}

static const char *pescar(void){
 hud("PESCANDO... ESPERE O !");
 for(int i=40+sorte(120);i;i--){espera();if(hit&KA)return "PUXOU CEDO!";}
 hud("! ! ! APERTE A");
 for(int i=35;i;i--){espera();if(hit&KA){int r=sorte(10);
  if(r==0){G.peixe+=150;return "PIRARUCU! R$150";}
  if(r<4){G.peixe+=45;return "TUCUNARE! R$45";}
  G.peixe+=20;return "TAMUATA! R$20";}}
 return "O PEIXE FUGIU";}

static int campo(int x,int y,int *fx,int *fy){
 if(x<4||x>=19||y<10||y>=19||tipo(x,y)!=':')return 0;
 *fx=x-4;*fy=y-10;return *fx<15&&*fy<9;
}
static const char *usar(void){
 int x=G.x+G.dx,y=G.y+G.dy;
 int n=quem(x,y);
 if(n==2){ /* Vaca */
  if(G.ferr==6){if(!G.cowMilkReady)return G.cowAge<21?"BEZERRA AINDA CRESCENDO":"A VACA AINDA NAO TEM LEITE";
   if(G.cowMilkGrade==3)G.leiteG++;else if(G.cowMilkGrade==2)G.leiteM++;else G.leiteP++;
   G.cowMilkReady=0;return G.cowMilkGrade==3?"ORDENHA: LEITE GRANDE!":(G.cowMilkGrade==2?"ORDENHA: LEITE MEDIO!":"ORDENHA: LEITE PEQUENO!");}
  if(G.ferr==5){if(G.cowBrushDay==G.dia)return "A VACA JA FOI ESCOVADA";G.cowBrushDay=G.dia;G.cowAff=G.cowAff<250?G.cowAff+5:255;return "VACA ESCOVADA! CARINHO +5";}
  if(G.ferr==0){if(G.cowTalkDay!=G.dia){G.cowTalkDay=G.dia;if(G.cowAff<255)G.cowAff++;return "VOCE CONVERSOU COM A VACA";}return "A VACA ESTA TRANQUILA";}
  return "USE A ESCOVA OU ORDENHADEIRA";
 }
 if(n==3){ /* Galinha */
  if(G.ferr==0){if(G.eggReady){G.eggReady=0;G.ovos++;return "PEGOU UM OVO FRESQUINHO!";}return "A GALINHA ESTA CISCANDO";}
  return "A GALINHA ESTA BEM";
 }
 if(n>=0){static char m[32];const char*a="CARINHO ",*b=BNOME[n];int k=0;while(*a)m[k++]=*a++;while(*b)m[k++]=*b++;m[k]=0;return m;}
 char t=tipo(x,y); if(t=='H')return casa(); if(t=='F')return feira();
 int fx=0,fy=0,naLavoura=campo(x,y,&fx,&fy);int p=naLavoura?G.planta[fy][fx]:0;
 if(G.ferr==0){if(naLavoura&&p&&G.idade[fy][fx]>=DIAS[p-1]){G.colheita[p-1]++;
   if(p==2)G.idade[fy][fx]=3;else G.planta[fy][fx]=0;return "COLHEU!";}
  return naLavoura&&p?"AINDA NAO ESTA MADURO":"";}
 if(G.energia<=0)return "SEM FORCA: COMA OU DURMA";
 if(G.ferr==4){if(t!='~')return "PESQUE NO IGARAPE";G.energia-=2;return pescar();}
 if(G.ferr==1){if(!naLavoura)return "USE A ENXADA NA TERRA DA ROCA";
  if(G.solo[fy][fx]||G.planta[fy][fx])return "ESSE CANTEIRO JA ESTA PREPARADO";
  G.solo[fy][fx]=1;G.molhado[fy][fx]=G.chuva;G.energia-=2;return "TERRA ARADA!";}
 if(G.ferr==2){if(t=='~'){G.agua=8;return "REGADOR CHEIO";}
  if(!naLavoura||!G.solo[fy][fx])return "REGUE UM CANTEIRO ARADO";
  if(!G.agua)return "ENCHA NO IGARAPE";G.agua--;G.energia--;G.molhado[fy][fx]=1;return "PLANTACAO REGADA!";}
 if(G.ferr==3){if(!naLavoura||!G.solo[fy][fx]||p)return "PREPARE A TERRA COM A ENXADA";
  if(!G.semente[G.sem])return "COMPRE SEMENTES NA FEIRA";
  G.semente[G.sem]--;G.planta[fy][fx]=G.sem+1;G.idade[fy][fx]=0;G.energia--;return "SEMENTE PLANTADA!";}
 if(G.ferr==5)return "ESCOVA: FIQUE PERTO DA VACA";
 if(G.ferr==6)return "ORDENHADEIRA: FIQUE PERTO DA VACA";
 return "";}

#include "capa.h"
static void capa(void){
#ifndef HOST
 for(int t=0;;t++){ const u16 *q=CAPA[(t/8)%NCAPA];
  espera(); for(int i=0;i<38400;i++)BUF[i]=q[i];
  if(hit&(START|KA))break;}
#endif
}
int main(void){
 DISP=0x0403; capa();
#ifndef HOST
 if(novo())escolher_protagonista();
#else
 novo();
#endif
 int pausa=0,relogio=0,tempo=0;
 for(;;){
  if(pausa)pausa--;
  if(++relogio%8==0){quadro_++;
   for(int n=1;n<7;n++) if(n!=4&&sorte(12)==0){int d=sorte(4),nx=BX[n]+(d==0)-(d==1),ny=BY_[n]+(d==2)-(d==3);
     if(tipo(nx,ny)==(n==6?'~':'.')&&quem(nx,ny)<0&&!(nx==G.x&&ny==G.y)){if(nx!=BX[n])VIRA[n]=nx<BX[n];BX[n]=nx;BY_[n]=ny;}}}
  int dx=(keys&RT?1:0)-(keys&LF?1:0),dy=dx?0:(keys&DN?1:0)-(keys&UP?1:0);
  andando=(dx||dy);
  if((dx||dy)&&!pausa){int nx=G.x+dx,ny=G.y+dy;G.dx=dx;G.dy=dy;pausa=4;
   char t=tipo(nx,ny);
   if((t=='.'||t==':')&&quem(nx,ny)<0){if(G.x!=BX[0])VIRA[0]=G.x<BX[0];BX[0]=G.x;BY_[0]=G.y;G.x=nx;G.y=ny;}}
  if(hit&KB){G.ferr=(G.ferr+1)%7;}
  if(hit&R){G.sem=(G.sem+1)%5;G.ferr=3;}
  if(hit&KA){aviso=usar();tempo=60;}
  if(hit&START){salvar();aviso="JOGO SALVO";tempo=60;}
  if(tempo&&!--tempo)aviso="";
  cena();hud(aviso);
#ifdef HOST
  break;
#endif
  espera();
 }
#ifdef HOST
 extern int printf(const char*,...); extern int putchar(int);
 printf("P6 240 320 255\n");
 for(int t=0;t<2;t++){if(t){G.x=12;G.y=16;G.solo[1][4]=G.solo[1][5]=1;G.planta[1][4]=1;G.idade[1][4]=9;BX[0]=13;BY_[0]=16;}cena();hud(aviso);
  for(int i=0;i<38400;i++){u16 c=BUF[i];putchar((c&31)*8);putchar((c>>5&31)*8);putchar((c>>10&31)*8);}}
#endif
 return 0;
}
