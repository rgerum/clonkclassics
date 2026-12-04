/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* 32-bit value to identify object definitions */

#include <C4Id.h>

// 4.07: 0x41c0c0
// 4.07 has no numerical ids.
C4ID C4Id(const char *szId)
  {
  if (!szId) return C4ID_None;
	// Literal id
	return (((DWORD)szId[3])<<24) + (((DWORD)szId[2])<<16) + (((DWORD)szId[1])<<8) + ((DWORD)szId[0]);
  }

static char C4IdTextBuffer[5];

// Port: 4.07 has no C4IdText (the engine calls GetC4IdText with its own
// buffers). Taken from Planet for the tools.
const char *C4IdText(C4ID id)
	{
	GetC4IdText(id,C4IdTextBuffer);
	return C4IdTextBuffer;
	}

// 4.07: 0x41c0f0
void GetC4IdText(C4ID id, char *sBuf)
  {
	// Invalid parameters
  if (!sBuf) return;
	// No id
	if (id==C4ID_None) { SCopy("NONE",sBuf); return; }
	// Literal id
	sBuf[0]= (char) ((id & 0x000000FF) >>  0);
	sBuf[1]= (char) ((id & 0x0000FF00) >>  8);
	sBuf[2]= (char) ((id & 0x00FF0000) >> 16);
	sBuf[3]= (char) ((id & 0xFF000000) >> 24);
	sBuf[4]= 0;
  }

// 4.07: 0x42b710
// 4.07 allows A-Z and 0-9 only (Planet also allows '_').
BOOL LooksLikeID(const char *szText)
  {
  int cnt;
  if (SLen(szText)!=4) return FALSE;
  for (cnt=0; cnt<4; cnt++)
    if (!(Inside(szText[cnt],'A','Z') || Inside(szText[cnt],'0','9')))
      return FALSE;
  return TRUE;
  }
