/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Load strings from the resource string table */

/* Port: Win32 LoadString on a module handle is replaced by a small PE
   resource reader. LoadResourceModule (LoadLibrary) reads Clonk.c4x, a
   language DLL (C4XLngUS.dll, C4LngUS.dll) or Clonk4.exe into memory with
   its resource directory and RT_STRING table; the module handle points to
   that. The frontend (src/frontend/afx) finds all its resources with
   StdFindResource. ResourceString and ResourceInstance
   are defined in C4Globals.cpp. */

#include <Standard.h>
#include <StdFile.h>
#include <StdResStr.h>

#include <map>
#include <string>
#include <vector>

namespace
  {
  // One resource of a module: its type and name ("#<id>" for integer ids,
  // else the name in upper case) and where its data is in the image
  struct StdResEntry
    {
    std::string Type, Name;
    size_t Offset;
    DWORD Size;
    };

  // A loaded module: the whole PE file, its resources and its string
  // table by id. Port: the frontend (package F) needs every resource
  // (dialogs, bitmaps, menus, icons, WAVE, VERSION ...) and the export
  // table of the language DLLs; the engine only the strings.
  struct StdResModule
    {
    std::vector<BYTE> Image;
    std::vector<StdResEntry> Resources;
    std::map<unsigned, std::string> Strings;
    // PE layout for StdReadModuleMemory/StdFindExport
    DWORD ImageBase;
    std::vector<DWORD> SectVA, SectSize, SectRaw, SectRawSize;
    DWORD ExportRVA;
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
    const std::vector<BYTE> &Data;
    PEImage(const std::vector<BYTE> &rData): Data(rData) { }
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

  // A resource directory entry's name: "#<id>", or the UTF-16 name in upper case
  std::string EntryName(const PEImage &pe, size_t rsrc, DWORD dwName)
    {
    char szId[16];
    if (!(dwName&0x80000000)) { snprintf(szId,sizeof(szId),"#%u",(unsigned)dwName); return szId; }
    size_t pos = rsrc+(dwName&0x7fffffff);
    WORD len = pe.Get16(pos);
    std::string s;
    for (WORD c=0; c<len; c++) s+=CharCapital(UTF16ToAnsi(pe.Get16(pos+2+2*c)));
    return s;
    }

  // Reads the resource directory of a PE file: every resource (first
  // language), and the RT_STRING (6) entries into the string table.
  BOOL ReadResources(StdResModule &mod)
    {
    PEImage pe(mod.Image);
    if (pe.Get16(0)!=0x5A4D) return FALSE; // MZ
    DWORD dwPE = pe.Get32(0x3c);
    if (pe.Get32(dwPE)!=0x00004550) return FALSE; // PE\0\0
    WORD wSections = pe.Get16(dwPE+6);
    WORD wOptSize = pe.Get16(dwPE+20);
    size_t opt = dwPE+24;
    WORD wMagic = pe.Get16(opt);
    mod.ImageBase = (wMagic==0x20b) ? 0 : pe.Get32(opt+28);
    size_t dirs = opt + ((wMagic==0x20b) ? 112 : 96);
    mod.ExportRVA = pe.Get32(dirs+0*8);
    DWORD dwRsrcRVA = pe.Get32(dirs+2*8);
    // Section table: RVA to file offset
    size_t sect = opt+wOptSize;
    for (int i=0; i<wSections; i++)
      {
      size_t s = sect+40*i;
      mod.SectVA.push_back(pe.Get32(s+12)); mod.SectSize.push_back(pe.Get32(s+8));
      mod.SectRawSize.push_back(pe.Get32(s+16)); mod.SectRaw.push_back(pe.Get32(s+20));
      }
    auto RVAToOffset = [&](DWORD rva) -> size_t
      {
      for (size_t i=0; i<mod.SectVA.size(); i++)
        {
        DWORD size = mod.SectSize[i] ? mod.SectSize[i] : mod.SectRawSize[i];
        if (rva>=mod.SectVA[i] && rva<mod.SectVA[i]+size) return mod.SectRaw[i]+(rva-mod.SectVA[i]);
        }
      return 0;
      };
    if (!dwRsrcRVA) return FALSE;
    size_t rsrc = RVAToOffset(dwRsrcRVA);
    if (!rsrc) return FALSE;
    // Walks one directory level; returns its entries (name, offset to the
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
      if (!(type.second&0x80000000)) continue;
      std::string strType = EntryName(pe,rsrc,type.first);
      std::vector<std::pair<DWORD,DWORD> > names;
      Entries(rsrc+(type.second&0x7fffffff),names);
      for (auto &name : names)
        {
        if (!(name.second&0x80000000)) continue;
        std::vector<std::pair<DWORD,DWORD> > langs;
        Entries(rsrc+(name.second&0x7fffffff),langs);
        if (langs.empty() || (langs[0].second&0x80000000)) continue;
        // First language: the data entry
        size_t entry = rsrc+langs[0].second;
        size_t data = RVAToOffset(pe.Get32(entry));
        DWORD size = pe.Get32(entry+4);
        if (!data || data+size>pe.Data.size()) continue;
        StdResEntry res;
        res.Type = strType; res.Name = EntryName(pe,rsrc,name.first);
        res.Offset = data; res.Size = size;
        mod.Resources.push_back(res);
        if (type.first!=6 || (name.first&0x80000000)) continue; // RT_STRING
        // 16 length-prefixed UTF-16 strings
        size_t pos = data, end = data+size;
        for (unsigned i=0; i<16 && pos+2<=end; i++)
          {
          WORD len = pe.Get16(pos); pos+=2;
          if (len)
            {
            std::string s;
            for (WORD c=0; c<len && pos+2<=end; c++, pos+=2) s+=UTF16ToAnsi(pe.Get16(pos));
            mod.Strings[((name.first-1)<<4)+i]=s;
            }
          }
        }
      }
    return TRUE;
    }

  // "#<id>" for MAKEINTRESOURCE ids and "#123" strings, else the name in upper case
  std::string ResKey(const char *szName)
    {
    char szId[16];
    if (((uintptr_t)szName>>16)==0) { snprintf(szId,sizeof(szId),"#%u",(unsigned)(uintptr_t)szName); return szId; }
    if (szName[0]=='#') { snprintf(szId,sizeof(szId),"#%u",(unsigned)strtoul(szName+1,NULL,10)); return szId; }
    std::string s;
    for (const char *p=szName; *p; p++) s+=CharCapital(*p);
    return s;
    }
  }

// Port: LoadLibrary for resource modules. NULL if the file cannot be read.
HINSTANCE LoadResourceModule(const char *szFilename)
  {
  FILE *fh = OpenNoCase(szFilename);
  if (!fh) return NULL;
  StdResModule *pMod = new StdResModule;
  BYTE buf[65536]; size_t n;
  while ((n=fread(buf,1,sizeof(buf),fh))>0) pMod->Image.insert(pMod->Image.end(),buf,buf+n);
  fclose(fh);
  if (!ReadResources(*pMod)) { delete pMod; return NULL; }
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
int StdLoadString(HINSTANCE hInstance, unsigned uID, char *lpBuffer, int nBufferMax)
  {
  if (!hInstance || nBufferMax<1) return 0;
  StdResModule *pMod = (StdResModule *) hInstance;
  auto it = pMod->Strings.find(uID);
  if (it==pMod->Strings.end()) { lpBuffer[0]=0; return 0; }
  int iLen = Min((int)it->second.size(),nBufferMax-1);
  memcpy(lpBuffer,it->second.data(),iLen);
  lpBuffer[iLen]=0;
  return iLen;
  }

// Port: FindResource/LoadResource/LockResource/SizeofResource
const BYTE *StdFindResource(HINSTANCE hModule, const char *szName, const char *szType, DWORD *pdwSize)
  {
  if (pdwSize) *pdwSize=0;
  if (!hModule || !szName || !szType) return NULL;
  StdResModule *pMod = (StdResModule *) hModule;
  std::string strName = ResKey(szName), strType = ResKey(szType);
  for (const StdResEntry &res : pMod->Resources)
    if (res.Type==strType && res.Name==strName)
      {
      if (pdwSize) *pdwSize=res.Size;
      return &pMod->Image[res.Offset];
      }
  return NULL;
  }

// Port: reads dwSize bytes at the virtual address dwVA (ImageBase + RVA)
// of a module's image; returns the number of bytes read
DWORD StdReadModuleMemory(HINSTANCE hModule, DWORD dwVA, void *pBuffer, DWORD dwSize)
  {
  if (!hModule) return 0;
  StdResModule *pMod = (StdResModule *) hModule;
  DWORD rva = dwVA-pMod->ImageBase;
  for (size_t i=0; i<pMod->SectVA.size(); i++)
    if (rva>=pMod->SectVA[i] && rva<pMod->SectVA[i]+Max(pMod->SectSize[i],pMod->SectRawSize[i]))
      {
      DWORD dwOff = rva-pMod->SectVA[i];
      if (dwOff>=pMod->SectRawSize[i]) return 0;
      DWORD dwRead = Min(dwSize,pMod->SectRawSize[i]-dwOff);
      size_t pos = pMod->SectRaw[i]+dwOff;
      if (pos+dwRead>pMod->Image.size()) return 0;
      memcpy(pBuffer,&pMod->Image[pos],dwRead);
      return dwRead;
      }
  return 0;
  }

// Port: the virtual address of an exported function (GetProcAddress); 0 if none
DWORD StdFindExport(HINSTANCE hModule, const char *szName)
  {
  if (!hModule || !szName) return 0;
  StdResModule *pMod = (StdResModule *) hModule;
  if (!pMod->ExportRVA) return 0;
  DWORD dwDir = pMod->ImageBase+pMod->ExportRVA;
  BYTE dir[40];
  if (StdReadModuleMemory(hModule,dwDir,dir,40)!=40) return 0;
  DWORD dwNames, dwFuncs, dwOrds, dwNumNames;
  memcpy(&dwNumNames,dir+24,4); memcpy(&dwFuncs,dir+28,4); memcpy(&dwNames,dir+32,4); memcpy(&dwOrds,dir+36,4);
  for (DWORD i=0; i<dwNumNames; i++)
    {
    DWORD dwNameRVA=0; WORD wOrd=0; DWORD dwFunc=0;
    StdReadModuleMemory(hModule,pMod->ImageBase+dwNames+4*i,&dwNameRVA,4);
    char szExport[256]; ZeroMem(szExport,sizeof(szExport));
    StdReadModuleMemory(hModule,pMod->ImageBase+dwNameRVA,szExport,sizeof(szExport)-1);
    if (!SEqual(szExport,szName)) continue;
    StdReadModuleMemory(hModule,pMod->ImageBase+dwOrds+2*i,&wOrd,2);
    StdReadModuleMemory(hModule,pMod->ImageBase+dwFuncs+4*wOrd,&dwFunc,4);
    return dwFunc ? pMod->ImageBase+dwFunc : 0;
    }
  return 0;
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
