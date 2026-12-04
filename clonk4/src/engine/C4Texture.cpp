/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Textures used by the landscape */

#include <C4Include.h>

// 4.07: 0x41e5f0
C4Texture::C4Texture()
  {
  Name[0]=0;
  Surface=NULL;
  Next=NULL;
  }

// 4.07: 0x41e600
C4Texture::~C4Texture()
  {
  if (Surface) DestroySurface(Surface);
  }

// 4.07: 0x41e630
BOOL C4TextureMap::AddEntry(BYTE byIndex, const char *szMaterialTexture)
  {
  C4TexMapEntry *pEntry;
  if (!(pEntry=new C4TexMapEntry)) return FALSE;
  pEntry->Index=byIndex;
  SCopy(szMaterialTexture,pEntry->MaterialTexture,2*C4M_MaxName+1);
  pEntry->Next=FirstEntry;
  FirstEntry=pEntry;
  return TRUE;
  }

// 4.07: 0x41e680
BOOL C4TextureMap::AddTexture(const char *szTexture, SURFACE sfcSurface)
  {
  C4Texture *pTexture;
  if (!(pTexture=new C4Texture)) return FALSE;
  SCopy(szTexture,pTexture->Name,C4M_MaxName);
  pTexture->Surface=sfcSurface;
  pTexture->Next=FirstTexture;
  FirstTexture=pTexture;
  return TRUE;
  }

// 4.07: 0x41e730
void C4TextureMap::Clear()
  {
  C4TexMapEntry *centry,*next;
  for (centry=FirstEntry; centry; centry=next)
    { next=centry->Next; delete centry; }
  FirstEntry=NULL;
  C4Texture *ctex,*next2;
  for (ctex=FirstTexture; ctex; ctex=next2)
    { next2=ctex->Next; delete ctex; }
  FirstTexture=NULL;
  }

// 4.07: 0x41e790
int C4TextureMap::LoadMap(C4Group &hGroup, const char *szEntryName)
  {
  BYTE *bpMap;
  char szLine[100+1];
  int iTextures=0,cnt;
  int iIndex;
  int iSize;
  // Load text file into memory
  if (!hGroup.LoadEntry(szEntryName,&bpMap,&iSize)) return 0;
  // Port: 4.07's LoadEntry does not terminate the text and SCopySegment
  // reads past the buffer's end; copy it into a terminated buffer.
  BYTE *bpText=new BYTE [iSize+1];
  memcpy(bpText,bpMap,iSize); bpText[iSize]=0;
  delete [] bpMap; bpMap=bpText;
  // Scan text buffer lines
  for (cnt=0; SCopySegment((char*)bpMap,cnt,szLine,0x0A,100); cnt++)
    if ( (szLine[0]!='#') && (SCharCount('=',szLine)==1) )
      {
      SReplaceChar(szLine,0x0D,0x00);
      // 4.07: clamps the index (Planet skips lines outside 0..126)
      iIndex=BoundBy(strtol(szLine,NULL,10),0,C4M_MaxTexIndex);
      if (AddEntry( iIndex, szLine+SCharPos('=',szLine)+1 ))
        iTextures++;
      }
  // Delete buffer, return entry count
  delete [] bpMap;
  return iTextures;
  }

// 4.07: 0x41e890
// 4.07 does not call SurfaceAllowColor on the textures (Planet does).
int C4TextureMap::LoadTextures(C4Group &hGroup)
  {
  int texnum=0;
  char texname[256+1];
  SURFACE ctex;
  int binlen;
  // Load all bitmap files from group
  hGroup.ResetSearch();
  while (hGroup.AccessNextEntry("*.bmp",&binlen,texname))
    if ((ctex=GroupReadSurface(hGroup)))
      {
      SReplaceChar(texname,'.',0);
      if (AddTexture(texname,ctex)) texnum++;
      else DestroySurface(ctex);
      }
  return texnum;
  }

// 4.07: 0x41e930
const char* C4TextureMap::GetMaterialTexture(BYTE byIndex)
  {
  C4TexMapEntry *pEntry;
  for (pEntry=FirstEntry; pEntry; pEntry=pEntry->Next)
    if (pEntry->Index==byIndex)
      return pEntry->MaterialTexture;
  return NULL;
  }

// 4.07: 0x41e960
// 4.07 tries the free indices 1..127 (Planet 1..126).
BYTE C4TextureMap::GetIndex(const char *szMaterialTexture, BOOL fAddIfNotExist)
  {
  C4TexMapEntry *pEntry;
  BYTE byIndex;
  // Find existing
  for (pEntry=FirstEntry; pEntry; pEntry=pEntry->Next)
    if (SEqualNoCase(pEntry->MaterialTexture,szMaterialTexture))
      return pEntry->Index;
  // Add new entry
  if (fAddIfNotExist)
    for (byIndex=1; byIndex<=C4M_MaxTexIndex; byIndex++)
      if (!GetMaterialTexture(byIndex))
        {
        if (AddEntry(byIndex,szMaterialTexture)) return byIndex;
        return 0;
        }
  // Else, fail
  return 0;
  }

// 4.07: 0x41e9f0
SURFACE C4TextureMap::GetTexture(const char *szTexture)
  {
  C4Texture *pTexture;
  for (pTexture=FirstTexture; pTexture; pTexture=pTexture->Next)
    if (SEqualNoCase(pTexture->Name,szTexture))
      return pTexture->Surface;
  return NULL;
  }
