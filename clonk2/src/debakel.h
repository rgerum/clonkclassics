/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

//------------------------------- Constants ----------------------------------

const BYTE FGC=15,BGC=0;
const int MaxTile=11,MaxLoad=4;
const BYTE GFXPage=2,MAPPage=3;
const int MaxRank=6,MaxPRank=10;
const BYTE MaxFace=8,MaxHair=3;
const int MaxClonk=30;
const int MaxCloud=50;

//--------------------------- Type Definitions -------------------------------

typedef struct { int x,y; } HEXLOC;

typedef struct { char name[21];
		 BYTE status,rank;
		 int tax;
		 BYTE pmood;
		 DWRD money,income,lincome;
		 long popb,popd,popj,popm;
		 BYTE prel[4];
	       } PLAYERTYPE;

typedef struct { BYTE owner;
		 int cx,cy;
		 int acp,exp;
		 char name[16];
		 BYTE rank,cstr,clonks;
		 int load[6];
		 int since,won,retr;
		 BYTE gfxs,face,hair;
		 void *prev,*next;
	       } ARMYTYPE;

typedef struct { char name[16];
		 int cx,cy;
		 int owner;
		 BYTE type;
		 WORD pop;
		 BYTE fields,wmills;
		 int ocby,ocdur;
		 void *prev,*next;
	       } CITYTYPE;

typedef struct { char *name;
		 int price;
		 BYTE frank;
		 BYTE genus;
	       } LOADTYPE;

typedef struct { char *pn1,*pn2,*cn1,*cn2,*ctn1,*ctn2;
		 BYTE plrn1,plrn2,crank1,crank2;
		 int cstr1,cstr2,clonks1,clonks2;
		 int sh1,sh2,rain,lightn,trees;
		 int rckig,gldig,flnig,cryig;
		 BYTE treloc,night,monster;
		 BYTE cat1,cat2,car1,car2,cst1,cst2; int fc1,fc2;
		 BYTE retr1,retr2; int clonksr1,clonksr2;
		 BYTE speed;
		 BYTE monsf;
	       } BSSTATUS;

typedef struct { int wdir,wstr;
		 BYTE clstat[MaxCloud];
		 HEXLOC clloc[MaxCloud];
	       } WEATHERTYPE;

typedef struct { char id[7];
		 BYTE glev;
		 int msiz,rnd;
		 BYTE cplr;
		 PLAYERTYPE player[4];
		 int anum,cnum;
		 WEATHERTYPE weather;
		 char upcur[11]; BYTE upinf,uppol,upwet,upspd;
	       } SAVEGAMEHEADER;