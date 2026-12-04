/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Rank list for players or crew members */

#include <C4Include.h>

#include <math.h>

// 4.07: 0x429060
void C4RankSystem::Default()
	{
	Register[0]=0;
	RankName[0]=0;
	RankBase=1000;
	}

// 4.07: 0x429080
int C4RankSystem::Init(const char *szRegister,
											 const char *szDefRanks,
											 int iRankBase)
  {
	int crank=0;

	// Init
	SCopyL(szRegister,Register,256);
	RankBase=iRankBase;

	// Check registry for present rank names and set defaults
	char rankname[C4MaxName+2],keyname[32]; // 4.07: 32 bytes each
	BOOL Checking=TRUE;
	while (Checking)
		{
		sprintf(keyname,"Rank%03d",crank+1);
		if (GetRegistryString(Register,keyname,rankname,C4MaxName+1))
			{
			// Rank present
			crank++;
			}
		else
			{
			// Rank not defined, check for default
			if (SCopySegment(szDefRanks,crank,rankname,'|',C4MaxName)
			 && SetRegistryString(Register,keyname,rankname))
				crank++;
			else
				Checking=FALSE;
			}
		}

  return crank;
  }

// 4.07: 0x429130
const char *C4RankSystem::Name(int iRank)
  {
  if (iRank<0) return NULL;
	char keyname[32];
	sprintf(keyname,"Rank%03d",iRank+1);
	if (GetRegistryString(Register,keyname,RankName,C4MaxName+1))
		return RankName;
  return NULL;
	}

// 4.07: 0x429190
int C4RankSystem::Experience(int iRank)
  {
  if (iRank<0) return 0;
  return (int) ( pow ((double)iRank, 1.5) * RankBase );
  }

/* 4.07 only: the registration code. Not in Planet; the next function in the
   1998 image after the rank system. The ten digits are the name written
   backwards (repeated to ten characters), each XORed with i*33 plus the
   byte sum of the name and with the key, then turned into a digit by
   abs()%10. A leading '0' becomes '5'.
   Freeware.txt: "Freeware Player" / "Monsterangriff" gives 3212739588. */

// 4.07: 0x4291c0
const char *CalcRegistrationCode(const char *szName, const char *szKey)
	{
	char cSum=0;
	int iNameLen,iKeyLen,cnt;
	if (!szName || !szKey) return NULL;
	iNameLen=SLen(szName); iKeyLen=SLen(szKey);
	if (!iNameLen || !iKeyLen) return NULL;
	// Byte sum of the name (only the low byte is used)
	for (cnt=0; cnt<iNameLen; cnt++) cSum+=szName[cnt];
	// Name backwards
	for (cnt=0; cnt<10; cnt++) RegistrationCodeBuffer[9-cnt]=szName[cnt%iNameLen];
	// Scramble with the sum
	for (cnt=0; cnt<10; cnt++) RegistrationCodeBuffer[cnt]^=(char)(cnt*33)+cSum;
	// Scramble with the key
	for (cnt=0; cnt<10; cnt++) RegistrationCodeBuffer[cnt]^=szKey[cnt%iKeyLen];
	// Digits
	for (cnt=0; cnt<10; cnt++)
		{
		int iVal=(signed char)RegistrationCodeBuffer[cnt];
		if (iVal<0) iVal=-iVal;
		RegistrationCodeBuffer[cnt]=(char)(iVal%10)+'0';
		}
	// No leading zero
	if (RegistrationCodeBuffer[0]=='0') RegistrationCodeBuffer[0]='5';
	// RegistrationCodeBuffer[10] stays 0 (static)
	return RegistrationCodeBuffer;
	}
