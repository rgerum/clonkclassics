/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Load strings from the resource string table */

/* Port: Win32 LoadString on a module handle is replaced by a small PE
   resource reader. LoadResourceModule (LoadLibrary) reads the RT_STRING
   table of Clonk.c4x or of a language DLL (C4XLngUS.dll) into memory; the
   module handle points to that table. ResourceString and ResourceInstance
   are defined in C4Globals.cpp. */

#include <Standard.h>
#include <StdFile.h>
#include <StdResStr.h>

#include <map>
#include <string>
#include <vector>

namespace
  {
  // A loaded module: its string table, by id.
  struct StdResModule
    {
    std::map<unsigned, std::string> Strings;
    };

  // Windows-1252 for the code points 0x80..0x9f (LoadStringA converts the
  // UTF-16 strings to the ANSI code page)
  const WORD Cp1252High[32] =
    {
    0x20AC,0,0x201A,0x0192,0x201E,0x2026,0x2020,0x2021,0x02C6,0x2030,0x0160,0x2039,0x0152,0,0x017D,0,
    0,0x2018,0x2019,0x201C,0x201D,0x2022,0x2013,0x2014,0x02DC,0x2122,0x0161,0x203A,0x0153,0,0x017E,0x0178
    };

  char UTF16ToAnsi(WORD wc)
    {
    if (wc<0x80 || (wc>=0xA0 && wc<0x100)) return (char)wc;
    for (int i=0; i<32; i++) if (Cp1252High[i]==wc) return (char)(0x80+i);
    return '?';
    }

  struct PEImage
    {
    std::vector<BYTE> Data;
    DWORD Get32(size_t off) const { if (off+4>Data.size()) return 0; DWORD v; memcpy(&v,&Data[off],4); return v; }
    WORD Get16(size_t off) const { if (off+2>Data.size()) return 0; WORD v; memcpy(&v,&Data[off],2); return v; }
    };

  // Opens szFilename; if that fails, looks for the name case-insensitively
  // (the code asks for "C4XLngUS.dll", the file is "C4xLngUS.dll").
  FILE *OpenNoCase(const char *szFilename)
    {
    char szOSPath[StdOSMaxPath];
    FILE *fh = fopen(StdOSPath(szFilename,szOSPath),"rb");
    if (fh) return fh;
    _finddata_t fdt; intptr_t hFind = _findfirst(szFilename,&fdt);
    if (hFind==-1) return NULL;
    _findclose(hFind);
    char szPath[_MAX_PATH+1]; SCopyL(szFilename,szPath,_MAX_PATH);
    *GetFilename(szPath)=0;
    SAppend(fdt.name,szPath);
    return fopen(StdOSPath(szPath,szOSPath),"rb");
    }

  // Reads the RT_STRING (6) entries of a PE file's resource directory.
  BOOL ReadStringTable(const PEImage &pe, StdResModule &mod)
    {
    if (pe.Get16(0)!=0x5A4D) return FALSE; // MZ
    DWORD dwPE = pe.Get32(0x3c);
    if (pe.Get32(dwPE)!=0x00004550) return FALSE; // PE\0\0
    WORD wSections = pe.Get16(dwPE+6);
    WORD wOptSize = pe.Get16(dwPE+20);
    size_t opt = dwPE+24;
    WORD wMagic = pe.Get16(opt);
    size_t dirs = opt + ((wMagic==0x20b) ? 112 : 96);
    DWORD dwRsrcRVA = pe.Get32(dirs+2*8);
    if (!dwRsrcRVA) return FALSE;
    // Section table: RVA to file offset
    size_t sect = opt+wOptSize;
    auto RVAToOffset = [&](DWORD rva) -> size_t
      {
      for (int i=0; i<wSections; i++)
        {
        size_t s = sect+40*i;
        DWORD va = pe.Get32(s+12), vsize = pe.Get32(s+8), rawsize = pe.Get32(s+16), raw = pe.Get32(s+20);
        DWORD size = vsize ? vsize : rawsize;
        if (rva>=va && rva<va+size) return raw+(rva-va);
        }
      return 0;
      };
    size_t rsrc = RVAToOffset(dwRsrcRVA);
    if (!rsrc) return FALSE;
    // Walks one directory level; returns its entries (id, offset to the
    // next level relative to rsrc with the subdirectory bit)
    auto Entries = [&](size_t dir, std::vector<std::pair<DWORD,DWORD> > &out)
      {
      WORD named = pe.Get16(dir+12), ids = pe.Get16(dir+14);
      for (int i=0; i<named+ids; i++)
        out.push_back(std::make_pair(pe.Get32(dir+16+8*i),pe.Get32(dir+16+8*i+4)));
      };
    std::vector<std::pair<DWORD,DWORD> > types;
    Entries(rsrc,types);
    for (auto &type : types)
      {
      if (type.first!=6 || !(type.second&0x80000000)) continue; // RT_STRING
      std::vector<std::pair<DWORD,DWORD> > blocks;
      Entries(rsrc+(type.second&0x7fffffff),blocks);
      for (auto &block : blocks)
        {
        if (block.first&0x80000000 || !(block.second&0x80000000)) continue;
        std::vector<std::pair<DWORD,DWORD> > langs;
        Entries(rsrc+(block.second&0x7fffffff),langs);
        if (langs.empty() || (langs[0].second&0x80000000)) continue;
        // First language: the data entry
        size_t entry = rsrc+langs[0].second;
        size_t data = RVAToOffset(pe.Get32(entry));
        DWORD size = pe.Get32(entry+4);
        if (!data || data+size>pe.Data.size()) continue;
        // 16 length-prefixed UTF-16 strings
        size_t pos = data, end = data+size;
        for (unsigned i=0; i<16 && pos+2<=end; i++)
          {
          WORD len = pe.Get16(pos); pos+=2;
          if (len)
            {
            std::string s;
            for (WORD c=0; c<len && pos+2<=end; c++, pos+=2) s+=UTF16ToAnsi(pe.Get16(pos));
            mod.Strings[((block.first-1)<<4)+i]=s;
            }
          }
        }
      }
    return TRUE;
    }
  }

// Port: LoadLibrary for resource modules. NULL if the file cannot be read.
HINSTANCE LoadResourceModule(const char *szFilename)
  {
  FILE *fh = OpenNoCase(szFilename);
  if (!fh) return NULL;
  PEImage pe;
  BYTE buf[65536]; size_t n;
  while ((n=fread(buf,1,sizeof(buf),fh))>0) pe.Data.insert(pe.Data.end(),buf,buf+n);
  fclose(fh);
  StdResModule *pMod = new StdResModule;
  if (!ReadStringTable(pe,*pMod)) { delete pMod; return NULL; }
  return (HINSTANCE) pMod;
  }

// Port: FreeLibrary
void FreeResourceModule(HINSTANCE hModule)
  {
  if (ResourceInstance==hModule) ResourceInstance=NULL;
  delete (StdResModule *) hModule;
  }

// Port: LoadStringA(hInstance,uID,lpBuffer,nBufferMax). Returns the number
// of characters copied; truncates to nBufferMax-1.
static int StdLoadString(HINSTANCE hInstance, unsigned uID, char *lpBuffer, int nBufferMax)
  {
  if (!hInstance || nBufferMax<1) return 0;
  StdResModule *pMod = (StdResModule *) hInstance;
  auto it = pMod->Strings.find(uID);
  if (it==pMod->Strings.end()) return 0;
  int iLen = Min((int)it->second.size(),nBufferMax-1);
  memcpy(lpBuffer,it->second.data(),iLen);
  lpBuffer[iLen]=0;
  return iLen;
  }

// 4.07: 0x405c60
void SetStringResource(HINSTANCE hResInst)
  {
  ResourceInstance=hResInst;
  }

// 4.07: 0x405c70
char *LoadResStr(WORD id)
  {
  // Set empty string
  ResourceString[0]=0;
  // Load string
  StdLoadString(ResourceInstance,id,ResourceString,ResStrMaxLen);
  // Return string
  return ResourceString;
  }
