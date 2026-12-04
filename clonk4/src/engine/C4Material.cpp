/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Material definitions used by the landscape */

#include <C4Material.h>
#include <C4Group.h>

// Port: the per-entry checks of C4MaterialMap::Load (0x41e360) on a
// memory buffer. 4.07 has no C4MaterialCore::Load; the map reads each
// *.c4m with AccessNextEntry/Read and rejects the whole map if an entry is
// not 0x278 bytes or not version 0.5.
BOOL C4MaterialCore::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
	{
	if (!bpBuf || iSize!=sizeof(C4MaterialCore)) return FALSE;
	memcpy(this,bpBuf,sizeof(C4MaterialCore));
	return Valid();
	}

// Port: the version check of C4MaterialMap::Load (Ver1==0, Ver2==5).
BOOL C4MaterialCore::Valid()
	{
	return (Ver1==0) && (Ver2==5);
	}

// 4.07: 0x41e2e0
// The core part is not initialized (C4MaterialMap::Load reads it).
C4Material::C4Material()
	{
	BlastShiftTo=-1;
	InMatConvert=-1;
	InMatConvertTo=-1;
	BelowTempConvertTo=-1;
	AboveTempConvertTo=-1;
	}

// 4.07: 0x41e310
// The same code serves as C4TextureMap::Default (the linker folded them).
void C4MaterialMap::Default()
	{
	Num=0;
	Map=NULL;
	}

// 4.07: 0x41e330
void C4MaterialMap::Clear()
	{
	// Port: delete[] (4.07 calls the scalar operator delete; C4Material has
	// no destructor)
	if (Map) delete [] Map;
	Map=NULL;
	Num=0;
	}

// 4.07: 0x41e360
// 4.07 reads each *.c4m as a binary core (Planet compiles a text core) and
// rejects the whole map if one entry is not 0x278 bytes or not version 0.5.
int C4MaterialMap::Load(C4Group &hGroup)
	{
	int cnt,mat_num,iSize;

	// Determine number of materials in file
	mat_num=hGroup.EntryCount("*.c4m");

	// Delete any old map
	Clear();

	// Allocate new map
	if (!(Map=new C4Material[mat_num])) return 0;

	// Load material cores to map
	hGroup.ResetSearch();

	for (cnt=0; cnt<mat_num; cnt++)
		{
		if (!hGroup.AccessNextEntry("*.c4m",&iSize)) break; // 4.07: keeps the materials read so far
		if ( (iSize!=sizeof(C4MaterialCore))
			|| !hGroup.Read((C4MaterialCore*)&Map[cnt],sizeof(C4MaterialCore))
			|| !Map[cnt].Valid() )
			{ Clear(); return 0; }
		}

	// 4.07 bug: Num is the entry count even if AccessNextEntry stopped early
	Num=mat_num;

	// Cross map mats
	CrossMapMaterials();

	return mat_num;
	}

// 4.07: 0x41e4a0
int C4MaterialMap::Get(const char *szMaterial)
	{
	int cnt;
	for (cnt=0; cnt<Num; cnt++)
		if (SEqualNoCase(szMaterial,Map[cnt].Name))
			return cnt;
	return MNone;
	}

// 4.07: 0x41e500
void C4MaterialMap::CrossMapMaterials() // Called after load
	{
	for (int cnt=0; cnt<Num; cnt++)
		{
		if (Map[cnt].szBlastShiftTo[0])
			Map[cnt].BlastShiftTo=Get(Map[cnt].szBlastShiftTo);
		if (Map[cnt].szInMatConvert[0])
			Map[cnt].InMatConvert=Get(Map[cnt].szInMatConvert);
		if (Map[cnt].szInMatConvertTo[0])
			Map[cnt].InMatConvertTo=Get(Map[cnt].szInMatConvertTo);
		if (Map[cnt].szBelowTempConvertTo[0])
			Map[cnt].BelowTempConvertTo=Get(Map[cnt].szBelowTempConvertTo);
		if (Map[cnt].szAboveTempConvertTo[0])
			Map[cnt].AboveTempConvertTo=Get(Map[cnt].szAboveTempConvertTo);
		}
	}
