/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Frontend-only functions from the shared engine code (0x41c5d0-0x424400):
   the members of engine classes that only Clonk4.exe has (declared in the
   src/engine headers with "4.07 Clonk4.exe:"), the frontend's Standard
   and StdRegistry functions, and the import of Clonk 3 players and of
   loose object definitions (FrontendEngine.h). */

#include "stdafx.h"
#include "FrontendEngine.h"
#include "FrontendGroup.h"
#include "ClonkApp.h"

#include <Standard.h>
#include <StdFile.h>
#include <CStdFile.h>
#include <StdRegistry.h>
#include <C4IDList.h>
#include <C4NameList.h>
#include <C4Scenario.h>
#include <C4InfoCore.h>
#include <C4Def.h>
#include <C4RankSystem.h>

//------------------------------------ C4IDList -------------------------------------

// 4.07: 0x41c880
BOOL C4IDList::SetIDCount(C4ID c_id, int iCount, BOOL fAddNewID)
  {
  int cnt;
  // Search for existing id
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==c_id)
      { Count[cnt]=iCount; return TRUE; }
  // ID not in list and no add desired
  if (!fAddNewID) return FALSE;
  // Add new id
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==C4ID_None)
      { id[cnt]=c_id; Count[cnt]=iCount; return TRUE; }
  // No space
  return FALSE;
  }

// 4.07: 0x41c9a0
BOOL C4IDList::Add(C4IDList &rList)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (rList.id[cnt])
      for (cnt2=0; cnt2<rList.Count[cnt]; cnt2++)
        if (!IncreaseIDCount(rList.id[cnt],TRUE))
          return FALSE;
  return TRUE;
  }

// 4.07: 0x41ca90
void C4IDList::SortByCategory(C4DefList &rDefs)
  {
  BOOL fBubble;
  int cnt,cnt2,ctmp;
  C4Def *pDef1,*pDef2;
  do
    {
    fBubble=FALSE;
    for (cnt=0; cnt+1<C4IDListSize; cnt++)
      if (id[cnt] && id[cnt+1])
        if ((pDef1=rDefs.ID2Def(id[cnt])))
          if ((pDef2=rDefs.ID2Def(id[cnt+1])))
            if ((pDef1->Category & C4D_SortLimit) < (pDef2->Category & C4D_SortLimit))
              {
              cnt2=id[cnt]; id[cnt]=id[cnt+1]; id[cnt+1]=cnt2;
              ctmp=Count[cnt]; Count[cnt]=Count[cnt+1]; Count[cnt+1]=ctmp;
              fBubble=TRUE;
              }
    }
  while (fBubble);
  }

//----------------------------------- C4NameList ------------------------------------

// 4.07: 0x41cb40
BOOL C4NameList::Set(const char *szName, int iCount)
  {
  int cnt;
  // Find existing name, set count
  for (cnt=0; cnt<C4MaxNameList; cnt++)
    if (SEqual(Name[cnt],szName))
      {
      Count[cnt]=iCount;
      return TRUE;
      }
  // Find empty spot, set name and count
  for (cnt=0; cnt<C4MaxNameList; cnt++)
    if (Name[cnt][0]==0)
      {
      SCopy(szName,Name[cnt],C4MaxName);
      Count[cnt]=iCount;
      return TRUE;
      }
  // No empty spots
  return FALSE;
  }

// 4.07: 0x41cbd0
BOOL C4NameList::Read(const char *szSource, int iDefValue)
  {
  char buf[50+2];
  if (!szSource) return FALSE;
  Default();
  for (int cseg=0; SCopySegment(szSource,cseg,buf,';',50); cseg++)
    {
    SClearFrontBack(buf);
    int value = iDefValue;
    if (SCharCount('=',buf))
      {
      value = strtol(buf+SCharPos('=',buf)+1,NULL,10);
      buf[SCharPos('=',buf)]=0;
      SClearFrontBack(buf);
      }
    if (!Set(buf,value)) return FALSE;
    }
  return TRUE;
  }

// 4.07: 0x41cce0
BOOL C4NameList::Write(char *szTarget, BOOL fValues)
  {
  char buf[50+2];
  if (!szTarget) return FALSE;
  szTarget[0]=0;
  for (int cnt=0; cnt<C4MaxNameList; cnt++)
    if (Name[cnt][0])
      {
      if (fValues) sprintf(buf,"%s=%d; ",Name[cnt],(int)Count[cnt]);
      else sprintf(buf,"%s; ",Name[cnt]);
      SAppend(buf,szTarget);
      }
  return TRUE;
  }

//----------------------------------- C4Scenario ------------------------------------

// 4.07: 0x41d2f0
void C4SGame::ClearCooperativeGoals()
  {
  ValueGain=0;
  CreateObjects.Default();
  ClearObjects.Default();
  ClearMaterial.Default();
  }

// 4.07: 0x41d370 (operator== of copies with the positions cleared, inline)
bool C4SPlrStart::EquipmentEqual(C4SPlrStart &rhs)
  {
  C4SPlrStart s1,s2;
  s1=*this; s2=rhs;
  s1.PositionX=s1.PositionY=0;
  s2.PositionX=s2.PositionY=0;
  return MemEqual(&s1,&s2,sizeof(C4SPlrStart));
  }

//----------------------------------- C4InfoCore ------------------------------------

// 4.07: 0x41d720
void C4PlayerInfoCore::Default(C4RankSystem *pRanks)
  {
  ZeroMem(this,sizeof(C4PlayerInfoCore));
  Ver1=0; Ver2=9;
  Rank=0;
  SCopy("Neuling",Name);
  SCopy(pRanks->Name(Rank),RankName); // 4.07: pRanks is not checked
  PrefColor=0;
  PrefControl=0;
  PrefPosition=0;
  }

// 4.07: 0x41d820
void C4PlayerInfoCore::Promote(int iRank, C4RankSystem &rRanks)
  {
  Rank=iRank;
  SCopy(rRanks.Name(Rank),RankName,C4MaxName);
  }

// 4.07: 0x41d850
BOOL C4PlayerInfoCore::CheckPromotion(C4RankSystem &rRanks)
  {
  if (Score>=rRanks.Experience(Rank+1))
    {
    Promote(Rank+1,rRanks);
    return TRUE;
    }
  return FALSE;
  }

//------------------------------------- C4Def ---------------------------------------

// 4.07: 0x420d40
int C4DefList::GetIndex(C4ID id)
  {
  C4Def *cdef;
  int cindex;
  for (cdef=FirstDef,cindex=0; cdef; cdef=cdef->Next,cindex++)
    if (cdef->id==id) return cindex;
  return -1;
  }

// 4.07: 0x420db0
int C4DefList::RemoveTemporary()
  {
  C4Def *cdef,*prev,*next;
  int removed=0;
  for (cdef=FirstDef,prev=NULL; cdef; cdef=next)
    {
    next=cdef->Next;
    if (cdef->LoadFlag40)
      {
      if (prev) prev->Next=next;
      else FirstDef=next;
      cdef->Clear(); delete cdef;
      removed++;
      }
    else
      prev=cdef;
    }
  return removed;
  }

//---------------------------------- C4RankSystem -----------------------------------

// 4.07: 0x420f80
BOOL C4RankSystem::Check(int iRank, const char *szDefRankName)
  {
  char rankname[C4MaxName+1],keyname[30];
  sprintf(keyname,"Rank%03d",iRank);
  if (GetRegistryString(Register,keyname,rankname,C4MaxName+1))
    return FALSE;
  if (!szDefRankName || (SLen(szDefRankName)>C4MaxName))
    return FALSE;
  return SetRegistryString(Register,keyname,szDefRankName);
  }

//------------------------------- Standard / StdFile --------------------------------

// 4.07: 0x422dc0
bool MemEqual(void *lpMem1, void *lpMem2, DWORD dwSize)
  {
  BYTE *bpMem1=(BYTE*)lpMem1, *bpMem2=(BYTE*)lpMem2;
  for (; dwSize; dwSize--,bpMem1++,bpMem2++)
    if (*bpMem1!=*bpMem2) return false;
  return true;
  }

// 4.07: 0x422200
BOOL EraseFiles(const char *szFilePath)
  {
  return ForEachFile(szFilePath,_A_ARCH|_A_SYSTEM|_A_HIDDEN|_A_RDONLY,&EraseFile);
  }

//----------------------------------- StdRegistry -----------------------------------

// 4.07: 0x4242c0
// Port: HKEY_CLASSES_ROOT is accepted and ignored by the frontend's
// registry (src/frontend/afx/registry.cpp): nothing is written.
BOOL SetRegClassesRoot(const char *szSubKey, const char *szValueName, const char *szStringValue)
  {
  long qerr;
  HKEY ckey;
  DWORD disposition;
  // Open the key
  if ((qerr=RegCreateKeyEx(HKEY_CLASSES_ROOT,szSubKey,0,(LPSTR)"",0,KEY_ALL_ACCESS,NULL,&ckey,&disposition))!=ERROR_SUCCESS)
    return FALSE;
  // Set the value
  if ((qerr=RegSetValueEx(ckey,szValueName,0,REG_SZ,(const BYTE*)szStringValue,SLen(szStringValue)+1))!=ERROR_SUCCESS)
    { RegCloseKey(ckey); return FALSE; }
  // Close the key
  RegCloseKey(ckey);
  return TRUE;
  }

// 4.07: 0x424340
BOOL SetRegFileClass(const char *szClassRoot, const char *szExtension,
                     const char *szClassName, const char *szIconPath, int iIconNum)
  {
  char keyname[100];
  char iconpath[512];
  // Create root class entry
  if (!SetRegClassesRoot(szClassRoot,NULL,szClassName)) return FALSE;
  // Set root class icon
  sprintf(keyname,"%s\\DefaultIcon",szClassRoot);
  sprintf(iconpath,"%s,%d",szIconPath,iIconNum);
  if (!SetRegClassesRoot(keyname,NULL,iconpath)) return FALSE;
  // Set extension map entry
  sprintf(keyname,".%s",szExtension);
  if (!SetRegClassesRoot(keyname,NULL,szClassRoot)) return FALSE;
  // Success
  return TRUE;
  }

// 4.07: 0x41c680
BOOL RegisterFileClasses(const char *szExePath)
  {
  SetRegFileClass("Clonk4.Executable","c4x","Clonk 4 Engine",szExePath,5);
  SetRegFileClass("Clonk4.Folder","c4f","Clonk 4 Folder",szExePath,3);
  SetRegFileClass("Clonk4.Group","c4g","Clonk 4 Group",szExePath,2);
  SetRegFileClass("Clonk4.Scenario","c4s","Clonk 4 Scenario",szExePath,1);
  SetRegFileClass("Clonk4.Player","c4p","Clonk 4 Player",szExePath,4);
  SetRegFileClass("Clonk4.Definition","c4d","Clonk 4 Object Definition",szExePath,6);
  SetRegFileClass("Clonk4.Object","c4o","Clonk 4 Object Info",szExePath,7);
  SetRegFileClass("Clonk4.Material","c4m","Clonk 4 Material",szExePath,8);
  SetRegFileClass("Clonk4.Binary","c4b","Clonk 4 Binary",szExePath,9);
  return TRUE;
  }

//----------------------------------- StdJoystick -----------------------------------

// 4.07: 0x4241a0
int GetJoyButtonIndex(DWORD dwButtons)
  {
  for (int iButton=0; iButton<32; iButton++)
    if (dwButtons & (1<<iButton))
      return iButton;
  return -1;
  }

//------------------------------- Importing old data --------------------------------

// 4.07: 0x420ff0
BOOL ImportExtractSounds(const char *szDefinition)
  {
  C4FrontendGroup hGroup;
  _chmod(szDefinition,_S_IWRITE);
  if (!hGroup.Open(szDefinition)) return FALSE;
  if (hGroup.ExtractEntry("*.wav","~Import.tmp"))
    hGroup.Delete("*.wav");
  if (!hGroup.Close()) return FALSE;
  return TRUE;
  }

// 4.07: 0x421100
BOOL ImportNewObjects(const char *szDefinitions, const char *szObjectsGroup,
                      const char *szSoundGroup, const char *szQuestion)
  {
  int iAttrib;
  // Loose definitions (4.07: the first one found must not be a folder)
  if (!FileExists(szDefinitions,&iAttrib)) return TRUE;
  if (iAttrib & _A_SUBDIR) return TRUE;
  // Confirm
  if (MessageBox(NULL,szQuestion,"Clonk 4 Import",MB_OKCANCEL)!=IDOK) return TRUE;
  // Make the groups writable
  _chmod(szObjectsGroup,_S_IWRITE);
  _chmod(szSoundGroup,_S_IWRITE);
  // Extract the sounds of the definitions
  if (_mkdir("~Import.tmp")!=0) return FALSE;
  ForEachFile(szDefinitions,_A_ARCH|_A_SYSTEM|_A_HIDDEN|_A_RDONLY,&ImportExtractSounds);
  C4FrontendGroup hGroup;
  // Add the sounds to the sound group
  if (!hGroup.Open(szSoundGroup)) return FALSE;
  if (!hGroup.Add("~Import.tmp\\*.wav")) { hGroup.Close(); return FALSE; }
  if (!hGroup.Close()) return FALSE;
  EraseItem("~Import.tmp");
  // Add the definitions to the objects group
  if (!hGroup.Open(szObjectsGroup)) return FALSE;
  if (!hGroup.Add(szDefinitions)) { hGroup.Close(); return FALSE; }
  if (!hGroup.Close()) return FALSE;
  // Remove the loose definitions
  EraseFiles(szDefinitions);
  return TRUE;
  }

// 4.07: 0x421320
void Clonk3OemToAnsi(char *szText)
  {
  for (; *szText; szText++)
    {
    if (*szText==(char)0x84) *szText=(char)0xe4; // ä
    if (*szText==(char)0x8e) *szText=(char)0xc4; // Ä
    if (*szText==(char)0x94) *szText=(char)0xf6; // ö
    if (*szText==(char)0x99) *szText=(char)0xd6; // Ö
    if (*szText==(char)0x81) *szText=(char)0xfc; // ü
    if (*szText==(char)0x9a) *szText=(char)0xdc; // Ü
    if (*szText==(char)0xe1) *szText=(char)0xdf; // ß
    }
  }

// 4.07: 0x421370
void Clonk3CapitalizeName(char *szText)
  {
  BOOL fCapital=TRUE;
  for (; *szText; szText++)
    {
    if (fCapital)
      {
      if (Inside(*szText,'a','z')) *szText-=0x20;
      if (*szText==(char)0xe4) *szText=(char)0xc4; // ä
      if (*szText==(char)0xf6) *szText=(char)0xd6; // ö
      if (*szText==(char)0xfc) *szText=(char)0xdc; // ü
      }
    fCapital=FALSE;
    if ((*szText==' ') || (*szText=='-')) fCapital=TRUE;
    }
  }

// 4.07: the rank names that ImportClonk3Players gives the crew (a global
// pointer at 0x46a05c to the string at 0x46a060)
static const char *Clonk3ImportRankNames="Clonk|F\xe4hnrich|Leutnant|Hauptmann|Major|Oberst|Brigadegeneral|Generalmajor|Generalleutnant|General|Feldmarschall";

// Port: the Clonk 3 data are read into byte buffers; the fields are
// little-endian and unaligned
static inline int Clonk3Short(const BYTE *bp) { return (short)(bp[0]|(bp[1]<<8)); }
static inline int Clonk3Int(const BYTE *bp) { return (int)(bp[0]|(bp[1]<<8)|(bp[2]<<16)|((DWORD)bp[3]<<24)); }

// 4.07: 0x4213d0
// A "CLONK 3.x DAT-File" (x = 0..5) holds, after a header of 0x12 bytes and
// 0x436 bytes of settings (0x332 in 3.0, 0x96 less before 3.2): the
// player count; per player a record of 0xaf bytes (0x7d in 3.0), the crew
// count and a record of 0x23 bytes (0x19 in 3.0) per crew member; then the
// rank names (21 bytes each). Faces.dat ("AGC", a 6-bit palette and a
// 320x100 picture of 8x2 faces of 40x50 pixels) gives the portraits.
BOOL ImportClonk3Players(const char *szDatFile, const char *szPlayerPath,
                         const char *szOverwriteQuestion, C4RankSystem *pRanks,
                         C4DefList *pDefs)
  {
  CStdFile hDat,hFaces;
  C4PlayerInfoCore PlrCore;
  BYTE Header[0x12+2];
  BYTE PlrRec[0xaf+1];
  BYTE *bpRankNames,*bpFaces=NULL,*bpCrewRec,*bpBitmap=NULL;
  C4ObjectInfoCore *pCrew;
  int iVersion,iSkip=0x436,iRecSize;
  int iPlayers,iCrew,iRanks,cnt,cplr,ccrew;
  char szFacesFile[_MAX_PATH+1],szFilename[_MAX_PATH+1],szMessage[1024];
  int iFacesSize;

  // Port: 4.07 passes &theApp.m_Defs (C4ObjectInfoCore::Default needs them)
  if (!pDefs) pDefs=&theApp.m_Defs;

  // Open the file, check the header
  if (!hDat.Open(szDatFile)) return FALSE;
  if (!hDat.Read(Header,0x12)) return FALSE;
  iVersion=Header[8]-'0';
  Header[8]='x'; Header[0x12]=0;
  if (!SEqual((char*)Header,"CLONK 3.x DAT-File")) return FALSE;
  if (!Inside(iVersion,0,5)) return FALSE;
  if (iVersion==0) iSkip=0x332;
  if (iVersion<2) iSkip-=0x96;

  // Skip the settings and the players to find the rank names
  if (!hDat.Advance(iSkip)) return FALSE;
  WORD wCount;
  if (!hDat.Read(&wCount,2)) return FALSE;
  iPlayers=(short)wCount;
  int iOld=(iVersion==0);
  for (cplr=0; cplr<iPlayers; cplr++)
    {
    if (!hDat.Advance(0xaf-50*iOld)) return FALSE;
    if (!hDat.Read(&wCount,2)) return FALSE;
    iCrew=(short)wCount;
    if (!hDat.Advance((0x23-10*iOld)*iCrew)) return FALSE;
    }
  if (!hDat.Read(&wCount,2)) return FALSE;
  iRanks=(short)wCount;

  // The rank names: into the player rank system unless it has them
  bpRankNames=new BYTE[Max(iRanks,0)*21+1];
  hDat.Read(bpRankNames,iRanks*21);
  for (cnt=0; cnt<iRanks; cnt++)
    {
    char *szRank=(char*)bpRankNames+21*cnt;
    Clonk3OemToAnsi(szRank);
    Clonk3CapitalizeName(szRank);
    pRanks->Check(cnt+1,szRank);
    }

  // The faces
  SCopy(szDatFile,szFacesFile);
  SCopy("Faces.dat",GetFilename(szFacesFile));
  iFacesSize=FileSize(szFacesFile);
  if (hFaces.Open(szFacesFile))
    {
    bpFaces=new BYTE[Max(iFacesSize,0)+1];
    hFaces.Read(bpFaces,iFacesSize);
    hFaces.Close();
    if (!MemEqual(bpFaces,(void*)"AGC",3))
      { delete [] bpFaces; bpFaces=NULL; }
    }

  // Back to the players
  hDat.Rewind();
  hDat.Advance(iSkip+0x14);
  iRecSize=0xaf-50*iOld;
  for (cplr=0; cplr<iPlayers; cplr++)
    {

    // Player record and crew
    hDat.Read(PlrRec,iRecSize);
    hDat.Read(&wCount,2);
    iCrew=(short)wCount;
    bpCrewRec=new BYTE[Max(iCrew,0)*0x23+1];
    pCrew=new C4ObjectInfoCore[Max(iCrew,0)];
    // 4.07 bug: 3.0 crew records are 0x19 bytes but read with a stride of 0x23 below
    hDat.Read(bpCrewRec,(0x23-10*iOld)*iCrew);

    // Player core
    PlrCore.Default(pRanks);
    SCopy((char*)PlrRec+0x00,PlrCore.Name,C4MaxName);
    Clonk3OemToAnsi(PlrCore.Name);
    Clonk3CapitalizeName(PlrCore.Name);
    SCopy((char*)PlrRec+0x20,PlrCore.Comment,C4MaxComment);
    Clonk3OemToAnsi(PlrCore.Comment);
    PlrCore.Rank=Clonk3Short(PlrRec+0x53);
    SCopy((char*)bpRankNames+21*PlrCore.Rank,PlrCore.RankName,20);
    PlrCore.Score=Clonk3Int(PlrRec+0x61)+Clonk3Int(PlrRec+0x65)+Clonk3Int(PlrRec+0x69);
    PlrCore.Rounds=Clonk3Short(PlrRec+0x55)+Clonk3Short(PlrRec+0x57)+Clonk3Short(PlrRec+0x59);
    PlrCore.RoundsWon=Clonk3Short(PlrRec+0x5b)+Clonk3Short(PlrRec+0x5d)+Clonk3Short(PlrRec+0x5f);
    PlrCore.RoundsLost=PlrCore.Rounds-PlrCore.RoundsWon;
    PlrCore.TotalPlayingTime=Clonk3Int(PlrRec+0x71);
    PlrCore.PrefColor=Clonk3Short(PlrRec+0x77)%4;
    PlrCore.PrefControl=0;
    if (Clonk3Short(PlrRec+0x79)>0) PlrCore.PrefControl=3-Clonk3Short(PlrRec+0x79);
    PlrCore.PrefPosition=Clonk3Short(PlrRec+0x79)*4/3; // 4.07?: from the control field as well

    // Player file name
    szFilename[0]=0;
    if (szPlayerPath && szPlayerPath[0])
      { SCopy(szPlayerPath,szFilename); AppendBackslash(szFilename); }
    SAppend(PlrCore.Name,szFilename);
    SAppend(".c4p",szFilename);

    // Overwrite?
    if (FileExists(szFilename))
      {
      sprintf(szMessage,szOverwriteQuestion,PlrCore.Name);
      if (MessageBox(NULL,szMessage,"Clonk 3 Import",MB_YESNO)!=IDYES)
        {
        delete [] bpCrewRec;
        delete [] pCrew; // Port: 4.07 uses operator delete on the array
        continue;
        }
      EraseItem(szFilename);
      }

    // Create the player file
    C4FrontendGroup hGroup;
    hGroup.Open(szFilename,TRUE);
    PlrCore.Save(hGroup);

    // Crew
    for (ccrew=0; ccrew<iCrew; ccrew++)
      {
      BYTE *bpRec=bpCrewRec+0x23*ccrew;
      C4ObjectInfoCore *pCore=&pCrew[ccrew];
      pCore->Default(C4Id("CLNK"),pDefs,NULL);
      SCopy((char*)bpRec+0x00,pCore->Name,C4MaxName);
      Clonk3OemToAnsi(pCore->Name);
      Clonk3CapitalizeName(pCore->Name);
      pCore->Participation=1;
      pCore->Rank=Clonk3Short(bpRec+0x10);
      pCore->Physical.PromotionUpdate(pCore->Rank);
      SCopySegment(Clonk3ImportRankNames,pCore->Rank,pCore->RankName,'|',C4MaxName);
      pCore->Experience=Clonk3Short(bpRec+0x12);
      pCore->Rounds=Clonk3Short(bpRec+0x14);
      pCore->DeathCount=Clonk3Short(bpRec+0x16);
      pCore->Add(hGroup);
      }

    // Portrait
    if (bpFaces)
      {
      const int iBmpSize=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD)+40*50;
      bpBitmap=new BYTE[iBmpSize];
      BITMAPFILEHEADER bmfh;
      BITMAPINFOHEADER bmih;
      RGBQUAD rgb;
      ZeroMem(&bmih,sizeof(BITMAPINFOHEADER));
      bmih.biSize=sizeof(BITMAPINFOHEADER);
      bmih.biWidth=40; bmih.biHeight=50;
      bmih.biPlanes=1; bmih.biBitCount=8;
      bmih.biCompression=0;
      bmih.biSizeImage=40*50;
      bmih.biClrUsed=bmih.biClrImportant=256;
      ZeroMem(&bmfh,sizeof(BITMAPFILEHEADER));
      bmfh.bfType=*(WORD*)"BM";
      bmfh.bfSize=iBmpSize;
      bmfh.bfOffBits=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD);
      MemCopy(&bmfh,bpBitmap,sizeof(BITMAPFILEHEADER));
      BYTE *bpPos=bpBitmap+sizeof(BITMAPFILEHEADER);
      MemCopy(&bmih,bpPos,sizeof(BITMAPINFOHEADER)); bpPos+=sizeof(BITMAPINFOHEADER);
      // The palette: 6-bit VGA RGB after the 9-byte header
      BYTE *bpPal=bpFaces+9;
      rgb.rgbReserved=0; // Port: 4.07 leaves it uninitialized (stack contents)
      for (cnt=0; cnt<256; cnt++,bpPal+=3,bpPos+=4)
        {
        rgb.rgbRed=bpPal[0]<<2; rgb.rgbGreen=bpPal[1]<<2; rgb.rgbBlue=bpPal[2]<<2;
        MemCopy(&rgb,bpPos,sizeof(RGBQUAD));
        }
      // The face: 320x100 top-down after the palette, 8 faces per row
      int iFace=Clonk3Short(PlrRec+0x75);
      BufferBlit(bpFaces+9+0x300,320,-100,
                 (iFace%8)*40,(iFace/8)*50,40,50,
                 bpPos,40,50,0,0,40,50);
      hGroup.Add("Portrait.bmp",bpBitmap,iBmpSize);
      }

    hGroup.SetMaker("Clonk 3 Import");
    hGroup.SetPassword("7548476146");
    hGroup.Close();
    delete [] bpCrewRec;
    delete [] pCrew; // Port: 4.07 uses operator delete on the array
    if (bpBitmap) { delete [] bpBitmap; bpBitmap=NULL; }
    }

  if (bpRankNames) delete [] bpRankNames;
  if (bpFaces) delete [] bpFaces;
  return TRUE;
  }
