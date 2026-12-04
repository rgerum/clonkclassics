/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Some wrappers for easier access to the Windows registry */

/* Port: the registry (HKEY_CURRENT_USER) is a text file, Clonk4.ini, in
   the user's config directory (PlatformConfigPath). It is written in the
   syntax of a regedit export, so the key paths, the value names and the
   value types (REG_SZ, REG_DWORD) stay those of 4.07:

     [Software\RedWolf Design\Clonk 4\General]
     "UserName"="Freeware Player"
     [Software\RedWolf Design\Clonk 4\Graphics]
     "Resolution"=dword:00000001

   Key and value names compare without case, as in the registry. When the
   file does not exist, it is created with what the 4.07 installer set up:
   the language, the freeware registration (original/Freeware.txt) and
   the temp path. */

#include <Standard.h>
#include <StdFile.h>
#include <StdRegistry.h>
#include <PlatformSystem.h>

#include <string>
#include <vector>

namespace
  {
  const DWORD REG_SZ = 1, REG_BINARY = 3, REG_DWORD = 4;

  struct RegValue
    {
    std::string Name;
    DWORD Type;
    std::string String; // REG_SZ; REG_BINARY: the bytes
    DWORD DWord;
    };

  struct RegKey
    {
    std::string Name;
    std::vector<RegValue> Values;
    };

  typedef std::vector<RegKey> RegFile;

  const char *RegFileName = "Clonk4.ini";

  // The values that the Clonk 4 installer wrote. The registration is the
  // published freeware code (original/Freeware.txt), so the engine's
  // registration checks pass as with a registered installation.
  struct RegDefault { const char *Key, *Name; DWORD Type; const char *String; };
  const RegDefault RegDefaults[] =
    {
    { "Software\\RedWolf Design\\Clonk 4\\General", "UserName", REG_SZ, "Freeware Player" },
    { "Software\\RedWolf Design\\Clonk 4\\General", "RegCode", REG_SZ, "3212739588" },
    { "Software\\RedWolf Design\\Clonk 4\\General", "Language", REG_SZ, "US" },
    { NULL, NULL, 0, NULL }
    };

  bool NoCaseEqual(const std::string &a, const char *b)
    {
    return SEqualNoCase(a.c_str(),b)!=0;
    }

  std::string RegFilePath()
    {
    return std::string(PlatformConfigPath())+RegFileName;
    }

  std::string Escape(const std::string &s)
    {
    std::string r;
    for (char c : s) { if (c=='\\' || c=='"') r+='\\'; r+=c; }
    return r;
    }

  // Reads a quoted string at p (after the opening quote); returns the
  // position after the closing quote.
  const char *ReadQuoted(const char *p, std::string &out)
    {
    out.clear();
    while (*p && *p!='"')
      {
      if (*p=='\\' && p[1]) p++;
      out+=*p++;
      }
    if (*p=='"') p++;
    return p;
    }

  BOOL SaveRegFile(const RegFile &reg)
    {
    FILE *fh = fopen(RegFilePath().c_str(),"wb");
    if (!fh) return FALSE;
    fputs("; Clonk 4 settings: the 4.07 registry keys under HKEY_CURRENT_USER\n",fh);
    for (const RegKey &key : reg)
      {
      fprintf(fh,"\n[%s]\n",key.Name.c_str());
      for (const RegValue &val : key.Values)
        if (val.Type==REG_DWORD)
          fprintf(fh,"\"%s\"=dword:%08x\n",Escape(val.Name).c_str(),(unsigned)val.DWord);
        else if (val.Type==REG_BINARY)
          {
          // Port: binary values (the frontend's WriteProfileBinary)
          fprintf(fh,"\"%s\"=hex:",Escape(val.Name).c_str());
          for (size_t i=0; i<val.String.size(); i++)
            fprintf(fh,"%s%02x",i ? "," : "",(unsigned)(BYTE)val.String[i]);
          fprintf(fh,"\n");
          }
        else
          fprintf(fh,"\"%s\"=\"%s\"\n",Escape(val.Name).c_str(),Escape(val.String).c_str());
      }
    BOOL fOkay = !ferror(fh);
    fclose(fh);
    return fOkay;
    }

  RegKey *FindKey(RegFile &reg, const char *szKey, BOOL fCreate)
    {
    for (RegKey &key : reg)
      if (NoCaseEqual(key.Name,szKey)) return &key;
    if (!fCreate) return NULL;
    RegKey key; key.Name=szKey;
    reg.push_back(key);
    return &reg.back();
    }

  RegValue *FindValue(RegKey &key, const char *szName, BOOL fCreate)
    {
    for (RegValue &val : key.Values)
      if (NoCaseEqual(val.Name,szName)) return &val;
    if (!fCreate) return NULL;
    RegValue val; val.Name=szName; val.Type=REG_SZ; val.DWord=0;
    key.Values.push_back(val);
    return &key.Values.back();
    }

  void LoadRegFile(RegFile &reg)
    {
    reg.clear();
    FILE *fh = fopen(RegFilePath().c_str(),"rb");
    if (!fh)
      {
      // First start: the installer's settings
      for (const RegDefault *def=RegDefaults; def->Key; def++)
        {
        RegValue *val = FindValue(*FindKey(reg,def->Key,TRUE),def->Name,TRUE);
        val->Type=def->Type; val->String=def->String;
        }
      // Port: the temp path (for ~Music.tmp) is the config directory, so
      // that a read-only data directory does not stop the music
      RegValue *val = FindValue(*FindKey(reg,"Software\\RedWolf Design\\Clonk 4\\General",TRUE),"TempPath",TRUE);
      val->Type=REG_SZ; val->String=PlatformConfigPath();
      SaveRegFile(reg);
      return;
      }
    char line[4096];
    RegKey *key = NULL;
    while (fgets(line,sizeof(line),fh))
      {
      // Strip line end
      int len=SLen(line);
      while (len>0 && (line[len-1]=='\n' || line[len-1]=='\r')) line[--len]=0;
      const char *p=line;
      while (*p==' ' || *p=='\t') p++;
      if (*p=='[')
        {
        std::string name(p+1);
        size_t end=name.rfind(']');
        if (end!=std::string::npos) name.erase(end);
        // Accept exports with the root key
        const char *root="HKEY_CURRENT_USER\\";
        if (name.size()>=SLen(root) && SEqualNoCase(name.substr(0,SLen(root)).c_str(),root))
          name.erase(0,SLen(root));
        key=FindKey(reg,name.c_str(),TRUE);
        }
      else if (*p=='"' && key)
        {
        std::string name;
        p=ReadQuoted(p+1,name);
        while (*p==' ' || *p=='\t') p++;
        if (*p!='=') continue;
        p++;
        while (*p==' ' || *p=='\t') p++;
        RegValue *val=FindValue(*key,name.c_str(),TRUE);
        if (*p=='"')
          { val->Type=REG_SZ; ReadQuoted(p+1,val->String); }
        else if (!strncmp(p,"dword:",6))
          { val->Type=REG_DWORD; val->DWord=(DWORD)strtoul(p+6,NULL,16); }
        else if (!strncmp(p,"hex:",4))
          {
          val->Type=REG_BINARY; val->String.clear();
          for (p+=4; *p; )
            {
            char *pEnd; unsigned long b=strtoul(p,&pEnd,16);
            if (pEnd==p) break;
            val->String+=(char)(BYTE)b;
            p=pEnd; while (*p==',' || *p==' ') p++;
            }
          }
        }
      }
    fclose(fh);
    }
  }

// 4.07: 0x408680
BOOL GetRegistryDWord(const char *szSubKey, const char *szValueName, DWORD *lpdwValue)
  {
  // Port: RegOpenKeyEx(HKEY_CURRENT_USER,szSubKey,0,KEY_READ,&ckey)
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,FALSE);
  if (!key) return FALSE;
  // Port: RegQueryValueEx(ckey,szValueName,NULL,&valtype,lpdwValue,&valsize=4)
  RegValue *val=FindValue(*key,szValueName,FALSE);
  if (!val) return FALSE;
  if (val->Type!=REG_DWORD) return FALSE;
  *lpdwValue=val->DWord;
  return TRUE;
  }

// 4.07: 0x408710
BOOL GetRegistryString(const char *szSubKey, const char *szValueName, char *sValue, DWORD dwValSize)
  {
  // Port: RegOpenKeyEx(HKEY_CURRENT_USER,szSubKey,0,KEY_READ,&ckey)
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,FALSE);
  if (!key) return FALSE;
  // Port: RegQueryValueEx(ckey,szValueName,NULL,&valtype,sValue,&dwValSize);
  // a value that does not fit fails with ERROR_MORE_DATA
  RegValue *val=FindValue(*key,szValueName,FALSE);
  if (!val) return FALSE;
  if (val->Type!=REG_SZ) return FALSE;
  if (val->String.size()+1>dwValSize) return FALSE;
  memcpy(sValue,val->String.c_str(),val->String.size()+1);
  return TRUE;
  }

// 4.07: 0x408790
BOOL SetRegistryString(const char *szSubKey, const char *szValueName, const char *szValue)
  {
  // Port: RegCreateKeyEx(HKEY_CURRENT_USER,szSubKey,0,"",0,KEY_ALL_ACCESS,NULL,&ckey,&disp)
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,TRUE);
  // Port: RegSetValueEx(ckey,szValueName,0,REG_SZ,szValue,SLen(szValue)+1)
  RegValue *val=FindValue(*key,szValueName,TRUE);
  val->Type=REG_SZ; val->String=szValue;
  return SaveRegFile(reg);
  }

//------------------------- Port: the registry API of the frontend -------------------------

// Port: the frontend's RegOpenKeyEx/RegQueryValueEx/... (src/frontend/afx)
// work on the same file. Keys are full paths below HKEY_CURRENT_USER.

static bool KeyPrefixOf(const std::string &strKey, const char *szSubKey)
  {
  size_t len=SLen(szSubKey);
  return (strKey.size()>len) && strKey[len]=='\\' && SEqualNoCase(strKey.substr(0,len).c_str(),szSubKey);
  }

BOOL StdRegKeyExists(const char *szSubKey)
  {
  RegFile reg; LoadRegFile(reg);
  for (const RegKey &key : reg)
    if (NoCaseEqual(key.Name,szSubKey) || KeyPrefixOf(key.Name,szSubKey)) return TRUE;
  return FALSE;
  }

BOOL StdRegCreateKey(const char *szSubKey)
  {
  RegFile reg; LoadRegFile(reg);
  if (FindKey(reg,szSubKey,FALSE)) return TRUE;
  FindKey(reg,szSubKey,TRUE);
  return SaveRegFile(reg);
  }

BOOL StdRegQueryValue(const char *szSubKey, const char *szValueName, DWORD *pdwType, BYTE *pData, DWORD *pdwSize, BOOL *pfMoreData)
  {
  if (pfMoreData) *pfMoreData=FALSE;
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,FALSE);
  if (!key) return FALSE;
  RegValue *val=FindValue(*key,szValueName ? szValueName : "",FALSE);
  if (!val) return FALSE;
  if (pdwType) *pdwType=val->Type;
  std::string data;
  if (val->Type==REG_DWORD) data.assign((const char*)&val->DWord,4);
  else if (val->Type==REG_SZ) data.assign(val->String.c_str(),val->String.size()+1);
  else data=val->String;
  if (pData && pdwSize && data.size()>*pdwSize)
    { *pdwSize=(DWORD)data.size(); if (pfMoreData) *pfMoreData=TRUE; return FALSE; }
  if (pData) memcpy(pData,data.data(),data.size());
  if (pdwSize) *pdwSize=(DWORD)data.size();
  return TRUE;
  }

BOOL StdRegSetValue(const char *szSubKey, const char *szValueName, DWORD dwType, const BYTE *pData, DWORD dwSize)
  {
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,TRUE);
  RegValue *val=FindValue(*key,szValueName ? szValueName : "",TRUE);
  val->Type=dwType;
  if (dwType==REG_DWORD)
    { val->DWord=0; memcpy(&val->DWord,pData,Min((int)dwSize,4)); val->String.clear(); }
  else if (dwType==REG_SZ || dwType==2) // REG_EXPAND_SZ is kept as a string
    {
    val->Type=REG_SZ;
    // the size includes the terminating zero
    size_t len=0; while (len<dwSize && pData[len]) len++;
    val->String.assign((const char*)pData,len);
    }
  else
    { val->Type=REG_BINARY; val->String.assign((const char*)pData,dwSize); }
  return SaveRegFile(reg);
  }

BOOL StdRegDeleteValue(const char *szSubKey, const char *szValueName)
  {
  RegFile reg; LoadRegFile(reg);
  RegKey *key=FindKey(reg,szSubKey,FALSE);
  if (!key) return FALSE;
  for (size_t i=0; i<key->Values.size(); i++)
    if (NoCaseEqual(key->Values[i].Name,szValueName ? szValueName : ""))
      { key->Values.erase(key->Values.begin()+i); return SaveRegFile(reg); }
  return FALSE;
  }

// Win95's RegDeleteKey: the key with its subkeys
BOOL StdRegDeleteKey(const char *szSubKey)
  {
  RegFile reg; LoadRegFile(reg);
  BOOL fFound=FALSE;
  for (size_t i=0; i<reg.size(); )
    if (NoCaseEqual(reg[i].Name,szSubKey) || KeyPrefixOf(reg[i].Name,szSubKey))
      { reg.erase(reg.begin()+i); fFound=TRUE; }
    else i++;
  if (!fFound) return FALSE;
  return SaveRegFile(reg);
  }

BOOL StdRegEnumKey(const char *szSubKey, DWORD dwIndex, char *szName, DWORD dwNameSize)
  {
  RegFile reg; LoadRegFile(reg);
  std::vector<std::string> names;
  size_t len=SLen(szSubKey);
  for (const RegKey &key : reg)
    {
    if (!KeyPrefixOf(key.Name,szSubKey)) continue;
    std::string name=key.Name.substr(len+1);
    size_t sep=name.find('\\');
    if (sep!=std::string::npos) name.erase(sep);
    bool fKnown=false;
    for (const std::string &n : names) if (NoCaseEqual(n,name.c_str())) fKnown=true;
    if (!fKnown) names.push_back(name);
    }
  if (dwIndex>=names.size()) return FALSE;
  if (names[dwIndex].size()+1>dwNameSize) return FALSE;
  memcpy(szName,names[dwIndex].c_str(),names[dwIndex].size()+1);
  return TRUE;
  }
