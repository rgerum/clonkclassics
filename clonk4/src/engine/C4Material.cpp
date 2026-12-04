/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Material definitions used by the landscape */

#include <C4Material.h>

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
