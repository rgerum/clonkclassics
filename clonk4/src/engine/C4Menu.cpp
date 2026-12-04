/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* The player menus and the status panel below each viewport */

/* 4.07: a menu is an id in the cursor object (C4Object::Menu, MenuSelect,
   MenuData). The panel below the player's viewport shows that menu or the
   player status; DrawPlayerMenu redraws it into the panel surface. The
   name of the selected item appears as a player message. */

#include <C4Include.h>

// String table ids (C4xLng). 4.07?: names invented after the texts.
const WORD IDS_MENU_BRIDGE      = 0xfa2, // bridge types, '|' separated
           IDS_MENU_CONSTRUCTION= 0xfa3, // "Construction"
           IDS_MENU_TAKE        = 0xfa5, // "Take %s"
           IDS_MENU_ACTIVATE    = 0xfa6, // "Activate %s"
           IDS_MENU_BUY         = 0xfaa, // "Buy %s"
           IDS_MENU_SELL        = 0xfab, // "Sell %s"
           IDS_MENU_MAIN        = 0xfac, // main menu items, '|' and '/' separated
           IDS_MENU_ATTACK      = 0xfad, // hostility: player is hostile
           IDS_MENU_NOATTACK    = 0xfae, // hostility: player is not hostile
           IDS_MENU_SURRENDER   = 0xfaf, // "Really surrender?|Really quit?"
           IDS_MENU_MAGIC       = 0xfb0, // spell name
           IDS_PLR_EMPTY        = 0x3f4, // "%s is empty."
           IDS_PLR_NOBKNOW      = 5000,  // "Player %s|has no construction plans."
           IDS_PLR_NOBUY        = 0x138c,// "There is nothing to buy."
           IDS_PLR_ELIMINATED   = 0x138d,
           IDS_PLR_SURRENDERED  = 0x138f,
           IDS_PLR_NOMAGIC      = 0x1392;// "No spells available."

// The categories of objects that can be traded, taken or activated
const DWORD C4D_MenuContents = C4D_StaticBack|C4D_Structure|C4D_Vehicle|C4D_Object|C4D_TradeLiving; // 0x10017

//------------------------------- Menu control --------------------------------------

// 4.07: 0x40caf0
BOOL C4Menu::MoveSelection(C4Object *cObj, int iChange)
  {
  int iItems=0;
  C4IDList *pList;
  C4Object *pTarget;
  if (cObj->Menu<1) return FALSE;
  if (cObj->Menu>C4MN_Max) return FALSE;
  switch (cObj->Menu)
    {
    case C4MN_Construction:
      if (!ValidPlr(cObj->Owner)) return FALSE;
      iItems=Game.Players[cObj->Owner].Knowledge.GetNumberOfIDs(Game.Defs,cObj->MenuData);
      break;
    case C4MN_Bridge:
      iItems=5;
      break;
    case C4MN_Take:
      if (!(pTarget=cObj->Action.Target)) return FALSE;
      iItems=pTarget->Contents.ListIDCount(C4D_MenuContents);
      break;
    case C4MN_Buy:
      if (!cObj->Contained) return FALSE;
      if (!ValidPlr(cObj->Contained->Base)) return FALSE;
      pList=&Game.Players[cObj->Contained->Base].HomeBaseMaterial;
      iItems=pList->GetNumberOfIDs();
      break;
    case C4MN_Sell:
      if (!cObj->Contained) return FALSE;
      if (!ValidPlr(cObj->Contained->Base)) return FALSE;
      iItems=cObj->Contained->Contents.ListIDCount(C4D_MenuContents);
      break;
    case C4MN_Activate:
      if (!(pTarget=cObj->Contained)) return FALSE;
      iItems=pTarget->Contents.ListIDCount(C4D_MenuContents);
      break;
    case C4MN_Main:
      iItems=2;
      break;
    case C4MN_Hostility:
      iItems=Game.StartupPlayerCount;
      break;
    case C4MN_Surrender:
      iItems=1;
      break;
    case C4MN_Magic:
      // 4.07 bug: no ValidPlr check on the owner
      pList=&Game.Players[cObj->Owner].Magic;
      iItems=pList->GetNumberOfIDs();
      break;
    }
  // Move and bound (an empty menu ends at -1)
  int iSelect=cObj->MenuSelect+iChange;
  if (iSelect<0)
    {
    cObj->StatusRedraw=1;
    cObj->MenuSelect=0;
    return TRUE;
    }
  if (iSelect>iItems-1) iSelect=iItems-1;
  cObj->MenuSelect=iSelect;
  cObj->StatusRedraw=1;
  return TRUE;
  }

// 4.07: 0x40ccb0
void C4Menu::Control(C4Object *cObj, BYTE byCom)
  {
  switch (byCom)
    {
    case COM_MenuLeft: MoveSelection(cObj,-1); break;
    case COM_MenuRight: MoveSelection(cObj,+1); break;
    case COM_MenuClose: cObj->CloseMenu(); break;
    }
  }

//------------------------------- Drawing helpers --------------------------------------

// 4.07: 0x414760
void DrawTextClipped(const char *szText, int iX, int iY, int iWdt, int iHgt, int iAlign, BYTE byCol)
  {
  SetTextClipper(iX,iY,iWdt,iHgt);
  switch ((BYTE)iAlign)
    {
    case 0: TextOut(szText,iX,iY,byCol,0,ALeft,TRUE); break;
    case 1: TextOut(szText,iX+iWdt/2,iY,byCol,0,ACenter,TRUE); break;
    case 2: TextOut(szText,iX+iWdt-1,iY,byCol,0,ARight,TRUE); break;
    }
  NoTextClipper();
  }

// 4.07: 0x414820
void DrawFacetValue(C4Facet &fctSymbol, int iPhase, int iValue, int iX, int iY, int iWdt, int iHgt, BYTE byCol, BOOL fSign)
  {
  if (iWdt<iHgt) return;
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  C4Facet::DrawAspect(fctSymbol,lpTarget,iPhase,0,iX,iY,Min(iWdt,fctSymbol.Wdt),iHgt);
  sprintf(OSTR,"%s%d",(fSign && (iValue>=0)) ? "+" : "",iValue);
  DrawTextClipped(OSTR,iX+1,iY+1,iWdt-2,iHgt-2,2,byCol);
  }

// 4.07: 0x4148e0
void DrawMenuFacetPhases(C4Facet &fctPhases, int iPhases, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<1) return;
  int iItemWdt=iWdt/iCols;
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  // Scroll the selection into the middle
  int iMax=Max(iPhases-iCols,0);
  int iFirst=iSelection-iCols/2;
  if (iFirst<0) iFirst=0; else if (iFirst>iMax) iFirst=iMax;
  for (int iPhase=0; iPhase<iPhases; iPhase++)
    if (Inside(iPhase,iFirst,iFirst+iCols-1))
      {
      if (iPhase==iSelection) DrawBox(lpTarget,iX,iY,iX+iItemWdt-1,iY+iHgt-1,10);
      C4Facet::DrawAspect(fctPhases,lpTarget,iPhase,0,iX,iY,iItemWdt,iHgt);
      iX+=iItemWdt;
      }
  }

// 4.07: 0x4149f0
void DrawMenuPlayerList(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<1) return;
  int iItemWdt=iWdt/iCols;
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  int iCount=Game.StartupPlayerCount;
  int iMax=Max(iCount-iCols,0);
  int iFirst=iSelection-iCols/2;
  if (iFirst<0) iFirst=0; else if (iFirst>iMax) iFirst=iMax;
  for (int cnt=0; cnt<iCount; cnt++)
    if (Inside(cnt,iFirst,iFirst+iCols-1))
      {
      if (cnt==iSelection) DrawBox(lpTarget,iX,iY,iX+iItemWdt-1,iY+iHgt-1,10);
      // Flag, and the hostility as seen by iPlr
      C4Facet::DrawAspect(fctFlag,lpTarget,Game.Players[cnt].Color,0,iX,iY,iItemWdt,iHgt*2/3);
      if (cnt!=iPlr)
        C4Facet::DrawAspect(fctHome,lpTarget,Game.Players[iPlr].Hostility[cnt] ? 1 : 4,0,
                            iX,iY+iHgt/3,iItemWdt,iHgt*2/3);
      iX+=iItemWdt;
      }
  }

// 4.07: 0x414bb0
void DrawDefPicture(C4ID idDef, int iColor, int iX, int iY, int iWdt, int iHgt, BOOL fSelected)
  {
  C4Def *pDef=Game.Defs.ID2Def(idDef);
  if (!pDef) return;
  if (fSelected) DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,10);
  C4Facet fctPicture;
  if (pDef->PictureRect.Wdt>0)
    C4Facet::Set(fctPicture,pDef->Bitmap[iColor],pDef->PictureRect.x,pDef->PictureRect.y,
                 pDef->PictureRect.Wdt,pDef->PictureRect.Hgt);
  else
    C4Facet::Set(fctPicture,pDef->MainFace[iColor].Surface,pDef->MainFace[iColor].X,pDef->MainFace[iColor].Y,
                 pDef->MainFace[iColor].Wdt,pDef->MainFace[iColor].Hgt);
  C4Facet::DrawAspect(fctPicture,lpTarget,0,0,iX+1,iY+1,iWdt-2,iHgt-2);
  }

// 4.07: 0x414cb0
void DrawObjectPicture(C4Object *cObj, int iX, int iY, int iWdt, int iHgt, BOOL fSelected)
  {
  if (!cObj) return;
  DrawDefPicture(cObj->Def->id,cObj->Color,iX,iY,iWdt,iHgt,fSelected);
  }

// 4.07: 0x415110
void DrawMenuSymbol(int iSymbol, int iX, int iY, int iWdt, int iHgt, int iOwner, C4Object *cObj, BOOL fControl)
  {
  int iColor=0;
  int iArrowPhase,iArrowX,iArrowWdt;
  if (ValidPlr(iOwner)) iColor=Game.Players[iOwner].Color;
  switch (iSymbol)
    {
    case C4MS_Object:
      DrawObjectPicture(cObj,iX,iY,iWdt,iHgt,FALSE);
      return;
    case C4MN_Construction:
      C4Facet::DrawAspect(fctConstruction,lpTarget,0,0,iX,iY,iWdt,iHgt);
      return;
    case C4MN_Bridge:
      C4Facet::DrawAspect(fctBridge,lpTarget,0,0,iX,iY,iWdt,iHgt);
      return;
    case C4MN_Take:
      DrawObjectPicture(cObj,iX,iY,iWdt,iHgt,FALSE);
      C4Facet::DrawAspect(fctOptions,lpTarget,4,0,iX+iWdt/2,iY+iHgt/2,iWdt/2,iHgt/2);
      return;
    case C4MN_Buy:
      C4Facet::DrawAspect(fctHome,lpTarget,iColor,0,iX,iY,iWdt*3/4,iHgt*3/4);
      if (!fControl)
        {
        C4Facet::DrawAspect(fctArrow,lpTarget,0,0,iX+iWdt/2,iY-Game.Config.Resolution-1+iHgt/2,iWdt/2,iHgt/2);
        return;
        }
      iArrowWdt=iWdt*2/3; iArrowX=iWdt/3+iX; iArrowPhase=0;
      break;
    case C4MN_Sell:
      C4Facet::DrawAspect(fctHome,lpTarget,iColor,0,iX,iY,iWdt*3/4,iHgt*3/4);
      if (!fControl)
        {
        C4Facet::DrawAspect(fctArrow,lpTarget,1,0,iX+iWdt/2,iY-Game.Config.Resolution-1+iHgt/2,iWdt/2,iHgt/2);
        return;
        }
      iArrowWdt=iWdt*2/3; iArrowX=iWdt/3+iX; iArrowPhase=1;
      break;
    case C4MN_Activate:
      DrawObjectPicture(cObj,iX,iY,iWdt,iHgt,FALSE);
      if (fControl)
        {
        C4Facet::DrawAspect(fctArrow,lpTarget,2,0,iWdt/3+iX,iY,iWdt*2/3,iHgt);
        return;
        }
      iHgt=iHgt/2; iArrowWdt=iWdt/2; iY=iY+iHgt; iArrowX=iX+iArrowWdt; iArrowPhase=2;
      break;
    case C4MN_Main:
      C4Facet::DrawAspect(fctHome,lpTarget,iColor,0,iX,iY,iWdt,iHgt);
      C4Facet::DrawAspect(fctFlag,lpTarget,iColor,0,iX,iY+iHgt/2,iWdt,iHgt/2);
      return;
    case C4MN_Hostility:
      C4Facet::DrawAspect(fctMain,lpTarget,0,0,iX,iY,iWdt,iHgt);
      return;
    case C4MS_Contents:
      DrawObjectPicture(cObj,iX,iY,iWdt,iHgt,FALSE);
      if (fControl)
        {
        C4Facet::DrawAspect(fctArrow,lpTarget,3,0,iWdt/3+iX,iY,iWdt*2/3,iHgt);
        return;
        }
      iHgt=iHgt/2; iArrowWdt=iWdt/2; iY=iY+iHgt; iArrowX=iX+iArrowWdt; iArrowPhase=3;
      break;
    case C4MN_Magic:
      C4Facet::DrawAspect(fctMagic,lpTarget,0,0,iX,iY+1+Game.Config.Resolution,iWdt,iHgt-(Game.Config.Resolution*2+2));
      return;
    default: // 4.07: nothing for C4MN_Surrender and unknown symbols
      return;
    }
  C4Facet::DrawAspect(fctArrow,lpTarget,iArrowPhase,0,iArrowX,iY,iArrowWdt,iHgt);
  }

//------------------------------- Status panel ----------------------------------------

// 4.07: 0x4155e0
void DrawPlayerInfo(C4Player *pPlr, int iX, int iY, int iWdt, int iHgt)
  {
  int iHalf=iHgt/2;
  int iFull=iHalf*2;
  if (iFull<=0) return;
  int iCols=iWdt/iFull;
  if (iCols<1) return;
  C4Facet::DrawX(fctPlank,lpTarget,0,0,iX,iY,iWdt,iHgt);
  if (iCols>=2)
    {
    // Name above crew count, wealth and score
    sprintf(OSTR,"%s",pPlr->Name);
    DrawTextClipped(OSTR,iX+1,iY+1,iWdt-2,iHalf-2,0,pPlr->Winning ? 13 : 6);
    int iY2=iY+iHalf+1;
    DrawFacetValue(fctFlag,pPlr->Color,pPlr->CrewCnt,iX+1,iY2,iFull-2,iHalf-2,6,FALSE);
    DrawFacetValue(fctWealth,0,pPlr->Wealth,iX+iFull+1,iY2,iFull-2,iHalf-2,6,FALSE);
    BYTE byScoreCol=6;
    if (Game.C4S.Game.ValueGain && (pPlr->ValueGain>=Game.C4S.Game.ValueGain)) byScoreCol=13;
    DrawFacetValue(fctScore,0,pPlr->ValueGain,iX+1+iHalf*4,iY2,iFull-2,iHalf-2,byScoreCol,TRUE);
    return;
    }
  // Narrow: crew count above wealth
  DrawFacetValue(fctFlag,pPlr->Color,pPlr->CrewCnt,iX+1,iY+1,iFull-2,iHalf-2,6,FALSE);
  DrawFacetValue(fctWealth,0,pPlr->Wealth,iX+1,iY+iHalf+1,iFull-2,iHalf-2,6,FALSE);
  }

// 4.07: 0x4157b0
void DrawCursorTitle(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  int iSize=iHgt*3/4;
  if (iSize<=0) return;
  int iCols=iWdt/iSize;
  if (iCols<=0) return;
  int iPos=0;
  // Rank
  if (cObj->Info && (iCols>0))
    {
    C4Facet::DrawAspect(fctRank,lpTarget,Min(cObj->Info->Rank,RankCount-1),0,iX,iY,iSize,iHgt);
    iPos=1; iX+=iSize;
    }
  // Picture
  if (iPos<iCols)
    {
    DrawObjectPicture(cObj,iX,iY,iSize,iHgt,FALSE);
    iPos++; iX+=iSize;
    }
  // Container
  if (cObj->Contained && (iPos+1<iCols))
    {
    C4Facet::DrawAspect(fctInside,lpTarget,0,0,iX,iY,iSize,iHgt);
    DrawObjectPicture(cObj->Contained,iX+iSize,iY,iSize,iHgt,FALSE);
    iPos+=2; iX+=iSize+iSize;
    }
  // Captain
  if (ValidPlr(cObj->Owner) && (cObj==Game.Players[cObj->Owner].Captain) && (iPos+1<iCols))
    {
    C4Facet::DrawAspect(fctCaptain,lpTarget,0,0,iX,iY,iSize,iHgt);
    iX+=iSize; iPos++;
    }
  // Name (and the number of other selected crew members)
  int iRest=iCols-iPos-1;
  if (iRest>=3)
    {
    SetTextClipper(iX,iY,iSize*iRest,iHgt);
    int iOthers=0;
    if (cObj->Owner!=-1) iOthers=Game.Players[cObj->Owner].SelectCount-1;
    if (iOthers>0) sprintf(OSTR,"%s+%d",cObj->GetName(),iOthers);
    else sprintf(OSTR,"%s",cObj->GetName());
    StringOutShadow(OSTR,iX,iY,cObj->Select ? 6 : 4,0,ALeft);
    NoTextClipper();
    }
  }

// 4.07: 0x4159d0
void DrawContainedControls(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  int iSize=Min(iHgt*3/2,iWdt/6);
  if (iSize<=0) return;
  if (iWdt/iSize<=0) return;
  if (cObj->Menu) return;
  if (!cObj->Contained) return;
  // Throw: activate or contents
  if (!cObj->Contents.GetObject(0))
    {
    DrawControlKey(CON_Throw,NULL,FALSE,iX,iY,iSize,iHgt);
    DrawMenuSymbol(C4MN_Activate,iX+iSize,iY,iSize,iHgt,0,cObj->Contained,TRUE);
    }
  else
    {
    DrawControlKey(CON_Throw,NULL,FALSE,iX,iY,iSize,iHgt);
    DrawMenuSymbol(C4MS_Contents,iX+iSize,iY,iSize,iHgt,0,cObj->Contained,TRUE);
    }
  int iCols=iWdt/iSize-2;
  int iX2=iX+iSize*2;
  // Base: buy and sell
  if (ValidPlr(cObj->Contained->Base))
    {
    DrawControlKey(CON_Up,NULL,FALSE,iX2,iY,iSize,iHgt);
    DrawMenuSymbol(C4MN_Buy,iX2+iSize,iY,iSize,iHgt,cObj->Contained->Base,cObj->Contained,TRUE);
    iX2+=iSize+iSize;
    DrawControlKey(CON_Dig,NULL,FALSE,iX2,iY,iSize,iHgt);
    DrawMenuSymbol(C4MN_Sell,iX2+iSize,iY,iSize,iHgt,cObj->Contained->Base,cObj->Contained,TRUE);
    return;
    }
  // Container script controls
  static const int iCom[4] = { COM_Left, COM_Up, COM_Down, COM_Right };
  static const int iCon[4] = { CON_Left, CON_Up, CON_Down, CON_Right };
  BOOL fAny=FALSE;
  for (int cnt=0; cnt<4; cnt++)
    {
    sprintf(OSTR,"Contained%s",ComName(iCom[cnt]));
    SAppend(":",OSTR);
    if (SSearch(cObj->Contained->Def->Script,OSTR,FALSE))
      {
      DrawControlKey(iCon[cnt],NULL,FALSE,iX2,iY,iSize,iHgt);
      iX2+=iSize;
      iCols--;
      fAny=TRUE;
      }
    }
  if (fAny && (iCols>0))
    DrawMenuSymbol(C4MS_Object,iX2,iY,iSize,iHgt,cObj->Contained->Base,cObj->Contained,TRUE);
  }

// 4.07: 0x415c80
void DrawCursorContents(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<=0) return;
  int iRes=Game.Config.Resolution;
  int iPos=0;
  // Contents
  if (iCols>0)
    {
    C4ObjectList::DrawList(&cObj->Contents,-1,iX+1+iRes,iY+1+iRes,iHgt-(iRes*2+2),iHgt-(iRes*2+2),0);
    if (cObj->NoCollectDelay)
      C4Facet::DrawAspect(fctOptions,lpTarget,5,0,iX+1+iRes,iY+1+iRes,iHgt-(iRes*2+2),iHgt-(iRes*2+2));
    iPos=1;
    iX+=iHgt;
    }
  // Magic energy
  if ((iPos+1<iCols) && cObj->MagicEnergy)
    {
    DrawFacetValue(fctMagic,0,cObj->MagicEnergy/1000,iX+1+iRes,iY,(iHgt-iRes)*2-2,iHgt,6,FALSE);
    iPos+=2;
    iX+=iHgt*2;
    }
  // Container controls
  if (Game.Config.ShowBaseCommandOptions)
    DrawContainedControls(cObj,iX,iY,(iCols-iPos)*iHgt,iHgt);
  }

// 4.07: 0x415db0
void DrawEnergyBar(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  DrawBox(lpTarget,iX+1,iY+1,iX+cObj->Energy*(iWdt-2)/cObj->GetPhysical()->Energy-1,iY+iHgt-2,44);
  }

// 4.07: 0x415e20
void DrawCursorInfo(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  if (!cObj) return;
  C4Facet::DrawX(fctPlank,lpTarget,0,0,iX,iY,iWdt,iHgt);
  int iLineHgt=(iHgt-iHgt/9)/2;
  DrawCursorTitle(cObj,iX,iY,iWdt,iLineHgt);
  DrawEnergyBar(cObj,iX+1+Game.Config.Resolution,iY+iLineHgt,iWdt-(Game.Config.Resolution*2+2),iHgt/9);
  DrawCursorContents(cObj,iX,iY+iHgt-iLineHgt,iWdt,iLineHgt);
  }

// 4.07: 0x415ee0
void DrawMagicCaster(C4Object *cObj, int iX, int iY, int iWdt, int iHgt)
  {
  if (!cObj) return;
  int iHalf=iHgt/2;
  int iRes=Game.Config.Resolution;
  DrawDefPicture(cObj->Def->id,cObj->Color,iX,iY,iWdt,iHalf,FALSE);
  DrawFacetValue(fctMagic,0,cObj->MagicEnergy/1000,iX+1+iRes,iY+iRes+1+iHalf,iWdt-(iRes*2+2),iHalf-iRes-1,6,FALSE);
  }

// The main menu and the elimination texts are "cooperative/melee" pairs
// separated by '/': melee (C4S Game.Mode set) shows the first part.
static void SelectModeSegment(char *szText)
  {
  if (SCharCount('/',szText))
    {
    if (!Game.C4S.Game.Mode) SCopySegment(szText,1,szText,'/',0);
    else SReplaceChar(szText,'/',0);
    }
  }

// 4.07: 0x415f80
void DrawPlayerEliminated(int iPlr, int iX, int iY, int iWdt, int iHgt)
  {
  const char *szName=Game.Players[iPlr].Name;
  sprintf(OSTR,LoadResStr(Game.Players[iPlr].Surrendered ? IDS_PLR_SURRENDERED : IDS_PLR_ELIMINATED),szName,szName);
  SelectModeSegment(OSTR);
  int iTextWdt,iTextHgt;
  TextExtent(OSTR,iTextWdt,iTextHgt);
  DrawTextClipped(OSTR,iX,iY+iHgt/2-iTextHgt/2,iWdt,iTextHgt,1,10);
  }

// 4.07: 0x416060
void DrawPlayerStartup(int iPlr, int iX, int iY, int iWdt, int iHgt)
  {
  int iRes=Game.Config.Resolution;
  int iSize=Min(iWdt,iHgt*5);
  int iX2=iWdt/2-iSize/2+iX;
  // Control facet
  C4Facet *pFacet=&fctKeyboard;
  int iPhase=Game.Players[iPlr].Control;
  if (iPhase>=4) { iPhase-=4; pFacet=&fctGamepad; }
  C4Facet::DrawAspect(*pFacet,lpTarget,iPhase,0,iX2+1+iRes,iY+1+iRes,(iHgt-iRes)*2-2,iHgt-(iRes*2+2));
  // Rank and name
  sprintf(OSTR,"%s|%s",Game.Players[iPlr].RankName,Game.Players[iPlr].Name);
  DrawTextClipped(OSTR,iX2+iHgt*2+1+iRes,iY+1+iRes,iWdt-(iRes*2+2),iHgt-(iRes*2+2),0,
                  (BYTE)(Game.Players[iPlr].Color*8+39));
  }

// 4.07: 0x416170
void DrawControlKey(int iCom, const char *szKeyName, BOOL fPressed, int iX, int iY, int iWdt, int iHgt)
  {
  C4Facet::DrawX(fctKey,lpTarget,fPressed,0,iX,iY,iWdt,iHgt);
  C4Facet::DrawAspect(fctCommand,lpTarget,iCom,0,iX,iY,iWdt,iHgt);
  if (szKeyName)
    {
    SetTextClipper(iX+2,iY+2,iWdt-4,iHgt-4);
    StringOutShadow(szKeyName,iX+iWdt/2,iY+iHgt-TextHeight(NULL)-2,6,0,ACenter);
    NoTextClipper();
    }
  }

// 4.07: 0x416560
void DrawPlayerStatus(int iPlr, int iX, int iY, int iWdt, int iHgt)
  {
  int iCursorCols=0;
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<=0) return;
  if (Game.Players[iPlr].Cursor) iCursorCols=Min(iCols-1,5);
  int iInfoCols=Min(iCols-iCursorCols,5);
  int iOff=(iWdt-(iInfoCols+iCursorCols)*iHgt)/2;
  if (iInfoCols)
    DrawPlayerInfo(&Game.Players[iPlr],iOff+iX,iY,iInfoCols*iHgt,iHgt);
  if (iCursorCols)
    DrawCursorInfo(Game.Players[iPlr].Cursor,iInfoCols*iHgt+iOff+iX,iY,iCursorCols*iHgt,iHgt);
  }

//------------------------------- Menus ---------------------------------------------

// The layout of the simple menus: a symbol (from three columns on) and the
// item row, at most six columns, centered.
static void SimpleMenuLayout(int iWdt, int iHgt, int &rSymbol, int &rItems, int &rOff)
  {
  int iCols=Min(iWdt/iHgt,6);
  rItems=iCols;
  if (iCols>2) rItems=iCols-1;
  rSymbol=(iCols>2);
  rOff=(iWdt-(rSymbol+rItems)*iHgt)/2;
  }

// 4.07: 0x416640
void DrawMenuBridge(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  int iSymbol,iItems,iOff,iRes=Game.Config.Resolution;
  SimpleMenuLayout(iWdt,iHgt,iSymbol,iItems,iOff);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Bridge,iOff+iX,iY,iSymbol*iHgt,iHgt,0,NULL,FALSE);
  if (iItems)
    DrawMenuFacetPhases(fctOptions,5,iSelection,iSymbol*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                        iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  SCopySegment(LoadResStr(IDS_MENU_BRIDGE),iSelection,OSTR,'|',0);
  GameMsgPlayer(OSTR,iPlr,6);
  }

// 4.07: 0x416740
void DrawMenuMain(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  int iSymbol,iItems,iOff,iRes=Game.Config.Resolution;
  SimpleMenuLayout(iWdt,iHgt,iSymbol,iItems,iOff);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Main,iOff+iX,iY,iSymbol*iHgt,iHgt,iPlr,NULL,FALSE);
  if (iItems)
    DrawMenuFacetPhases(fctMain,2,iSelection,iSymbol*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                        iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  SCopySegment(LoadResStr(IDS_MENU_MAIN),iSelection,OSTR,'|',0);
  SelectModeSegment(OSTR);
  GameMsgPlayer(OSTR,iPlr,6);
  }

// 4.07: 0x416880
void DrawMenuSurrender(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  int iSymbol,iItems,iOff,iRes=Game.Config.Resolution;
  SimpleMenuLayout(iWdt,iHgt,iSymbol,iItems,iOff);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Main,iOff+iX,iY,iSymbol*iHgt,iHgt,iPlr,NULL,FALSE);
  if (iItems)
    DrawMenuFacetPhases(fctSurrender,1,iSelection,iSymbol*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                        iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  SCopySegment(LoadResStr(IDS_MENU_SURRENDER),Game.C4S.Game.Mode==0,OSTR,'|',0);
  GameMsgPlayer(OSTR,iPlr,6);
  }

// 4.07: 0x416990
void DrawMenuHostility(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  int iSymbol,iItems,iOff,iRes=Game.Config.Resolution;
  SimpleMenuLayout(iWdt,iHgt,iSymbol,iItems,iOff);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Hostility,iOff+iX,iY,iSymbol*iHgt,iHgt,0,NULL,FALSE);
  if (iItems)
    DrawMenuPlayerList(iPlr,iSelection,iSymbol*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                       iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  if (ValidPlr(iSelection) && (iSelection!=iPlr))
    {
    sprintf(OSTR,LoadResStr(Game.Players[iPlr].Hostility[iSelection] ? IDS_MENU_ATTACK : IDS_MENU_NOATTACK),
            Game.Players[iSelection].Name);
    GameMsgPlayer(OSTR,iPlr,6);
    }
  }

// 4.07: 0x416ad0
void DrawDefComponents(C4ID idDef, int iX, int iY, int iWdt, int iHgt)
  {
  C4Def *pDef=Game.Defs.ID2Def(idDef);
  if (!pDef) return;
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<1) return;
  int iItemWdt=iWdt/iCols;
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  int iDrawn=0;
  for (int cnt=0; (iDrawn<iCols) && (cnt<C4IDListSize); cnt++)
    if (pDef->Component.GetID(cnt) && (pDef->Component.GetCount(cnt)>0))
      {
      DrawDefPicture(pDef->Component.GetID(cnt),0,iX,iY,iItemWdt,iHgt,FALSE);
      if (pDef->Component.GetCount(cnt)>1)
        {
        sprintf(OSTR,"%dx",pDef->Component.GetCount(cnt));
        StringOutShadow(OSTR,iX+iItemWdt-1,iY+iHgt-TextHeight(NULL)-1,5,1,ARight);
        }
      iDrawn++;
      iX+=iItemWdt;
      }
  }

// 4.07: 0x416c20
void DrawMenuConstruction(int iPlr, int iSelection, DWORD dwCategory, int iX, int iY, int iWdt, int iHgt)
  {
  int iComponents=0,iRes=Game.Config.Resolution;
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  // Layout: symbol, plans, components (for material construction)
  int iCols=Min(iWdt/iHgt,11);
  int iItems=iCols;
  if (iCols>2) iItems=iCols-1;
  int iSymbol=(iCols>2);
  if ((Game.C4S.Realism.ConstructionNeedsMaterial || !(dwCategory & C4D_Structure)) && (iItems>4))
    {
    iComponents=iItems/3;
    iItems-=iComponents;
    }
  int iOff=(iWdt-(iComponents+iSymbol+iItems)*iHgt)/2;
  C4Player &rPlr=Game.Players[iPlr];
  C4ID idSel=rPlr.Knowledge.GetID(Game.Defs,dwCategory,iSelection,NULL);
  C4Def *pDef=Game.Defs.ID2Def(idSel);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Construction,iOff+iX,iY,iSymbol*iHgt,iHgt,0,NULL,FALSE);
  if (iItems)
    C4IDList::Draw(&rPlr.Knowledge,iSelection,dwCategory,iSymbol*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                   iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2),FALSE,FALSE);
  if (iComponents)
    DrawDefComponents(idSel,(iSymbol+iItems)*iHgt+iOff+iX,iY+1+iRes,iComponents*iHgt-iRes-1,iHgt/2);
  // Message
  if (rPlr.Knowledge.GetNumberOfIDs(Game.Defs,dwCategory)<1)
    sprintf(OSTR,LoadResStr(IDS_PLR_NOBKNOW),rPlr.Name);
  else if (pDef)
    sprintf(OSTR,"%s: %s",LoadResStr(IDS_MENU_CONSTRUCTION),pDef->Name);
  else
    {
    sprintf(OSTR,"%s: ",LoadResStr(IDS_MENU_CONSTRUCTION));
    GetC4IdText(idSel,OSTR+SLen(OSTR));
    }
  GameMsgPlayer(OSTR,iPlr,6);
  }

// 4.07: 0x416e90
void DrawMenuMagic(int iPlr, C4Object *pCaster, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  int iRes=Game.Config.Resolution;
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  // Layout: caster, symbol, spells, value
  int iCols=Min(iWdt/iHgt,11);
  int iItems=iCols;
  if (iCols>3) iItems=iCols-1;
  int iCaster=(iCols>3);
  int iSymbol=(iItems>2);
  if (iSymbol) iItems--;
  int iValue=(iItems>3);
  if (iValue) iItems--;
  int iOff=(iWdt-(iValue+iSymbol+iCaster+iItems)*iHgt)/2;
  C4Def *pDef=Game.Defs.ID2Def(Game.Players[iPlr].Magic.GetID(iSelection,NULL));
  if (iCaster)
    DrawMagicCaster(pCaster,iOff+iX,iY,iCaster*iHgt,iHgt);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Magic,iCaster*iHgt+iOff+iX,iY,iSymbol*iHgt,iHgt,0,NULL,FALSE);
  if (iItems)
    C4IDList::Draw(&Game.Players[iPlr].Magic,iSelection,C4D_Magic,
                   (iSymbol+iCaster)*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                   iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2),FALSE,FALSE);
  if (iValue)
    DrawFacetValue(fctMagic,0,pDef ? pDef->Value : 0,
                   (iSymbol+iCaster+iItems)*iHgt+iOff+iX,iY+1+iRes,
                   iValue*iHgt-iRes-1,iHgt/2-iRes-1,6,FALSE);
  // Message
  if (pDef)
    {
    sprintf(OSTR,LoadResStr(IDS_MENU_MAGIC),pDef->Name);
    GameMsgPlayer(OSTR,iPlr,6);
    return;
    }
  GameMsgPlayer(LoadResStr(IDS_PLR_NOMAGIC),iPlr,6);
  }

// 4.07: 0x4170d0
void DrawMenuBuy(int iPlr, int iBasePlr, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  int iRes=Game.Config.Resolution;
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  // Layout: player info, symbol, material, value
  int iCols=Min(iWdt/iHgt,11);
  int iItems=iCols;
  if (iCols>3) iItems=iCols-1;
  int iInfo=(iCols>3);
  int iSymbol=(iItems>2);
  if (iSymbol) iItems--;
  int iValue=(iItems>3);
  if (iValue) iItems--;
  int iOff=(iWdt-(iValue+iSymbol+iInfo+iItems)*iHgt)/2;
  // 4.07 bug: iBasePlr is not checked (DrawPlayerMenu passes -1 when not contained)
  C4IDList *pList=&Game.Players[iBasePlr].HomeBaseMaterial;
  C4Def *pDef=Game.Defs.ID2Def(pList->GetID(iSelection,NULL));
  if (iInfo)
    DrawPlayerInfo(&Game.Players[iPlr],iOff+iX,iY,iInfo*iHgt,iHgt);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Buy,iInfo*iHgt+iOff+iX,iY,iSymbol*iHgt,iHgt,iBasePlr,NULL,FALSE);
  if (iItems)
    C4IDList::Draw(pList,iSelection,C4D_All,
                   (iSymbol+iInfo)*iHgt+iOff+iX+1+iRes,iY+1+iRes,
                   iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2),TRUE,TRUE);
  if (iValue)
    DrawFacetValue(fctWealth,0,pDef ? pDef->Value : 0,
                   (iSymbol+iInfo+iItems)*iHgt+iOff+iX,iY+1+iRes,
                   iValue*iHgt-iRes-1,iHgt/2-iRes-1,6,FALSE);
  // Message
  if (pDef)
    {
    sprintf(OSTR,LoadResStr(IDS_MENU_BUY),pDef->Name);
    GameMsgPlayer(OSTR,iPlr,6);
    return;
    }
  if (pList->GetNumberOfIDs()<1)
    GameMsgPlayer(LoadResStr(IDS_PLR_NOBUY),iPlr,6);
  }

// 4.07: 0x417330
void DrawMenuSell(int iPlr, C4Object *pBase, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  int iRes=Game.Config.Resolution;
  if (!pBase) return;
  if (iHgt<=0) return;
  if (iWdt/iHgt<=0) return;
  // Layout: player info, symbol, contents
  int iCols=Min(iWdt/iHgt,11);
  int iSymbol=(iCols>2);
  if (iSymbol) iCols--;
  int iItems=iCols;
  if (iCols>3) iItems=iCols-1;
  int iInfo=(iCols>3);
  C4ObjectList *pList=&pBase->Contents;
  int iOff=(iWdt-(iItems+iSymbol+iInfo)*iHgt)/2;
  C4Def *pDef=Game.Defs.ID2Def(pList->GetListID(C4D_MenuContents,iSelection));
  if (iInfo)
    DrawPlayerInfo(&Game.Players[iPlr],iOff+iX,iY,iInfo*iHgt,iHgt);
  if (iSymbol)
    DrawMenuSymbol(C4MN_Sell,iInfo*iHgt+iOff+iX,iY,iSymbol*iHgt,iHgt,pBase->Base,NULL,FALSE);
  if (iItems)
    C4ObjectList::DrawIDList(pList,C4D_MenuContents,iSelection,
                             iHgt*(iSymbol+iInfo)+iOff+iX+1+iRes,iY+1+iRes,
                             iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  // Message
  if (pDef)
    {
    sprintf(OSTR,LoadResStr(IDS_MENU_SELL),pDef->Name);
    GameMsgPlayer(OSTR,iPlr,6);
    }
  if (!pList->ListIDCount(C4D_MenuContents))
    {
    sprintf(OSTR,LoadResStr(IDS_PLR_EMPTY),pBase->GetName());
    GameMsgPlayer(OSTR,iPlr,6);
    }
  }

// Take and activate: cursor info, symbol, contents of pTarget
static void DrawMenuContents(int iMenu, WORD idsSelected, int iPlr, C4Object *cObj, C4Object *pTarget, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  if (!pTarget) return;
  if (iHgt<=0) return;
  int iCols=iWdt/iHgt;
  if (iCols<=0) return;
  int iRes=Game.Config.Resolution;
  int iItems=Min(iCols,7);
  int iSymbol=Min(iCols-iItems,1);
  int iInfo=iCols-iItems-iSymbol;
  if ((iSymbol==0) && (iItems>2)) { iSymbol=1; iItems--; }
  iInfo=Min(iInfo,3);
  if ((iInfo==0) && (iItems>2)) { iInfo=1; iItems--; }
  int iOff=(iWdt-(iInfo+iSymbol+iItems)*iHgt)/2;
  if (iInfo)
    {
    DrawCursorInfo(cObj,iOff+iX,iY,iInfo*iHgt,iHgt);
    iOff+=iInfo*iHgt;
    }
  if (iSymbol)
    {
    DrawMenuSymbol(iMenu,iOff+iX,iY,iSymbol*iHgt,iHgt,0,pTarget,FALSE);
    iOff+=iSymbol*iHgt;
    }
  if (iItems)
    C4ObjectList::DrawIDList(&pTarget->Contents,C4D_MenuContents,iSelection,iOff+iX+1+iRes,iY+1+iRes,
                             iItems*iHgt-(iRes*2+2),iHgt-(iRes*2+2));
  // Message
  if (!pTarget->Contents.ListIDCount(C4D_MenuContents))
    {
    sprintf(OSTR,LoadResStr(IDS_PLR_EMPTY),pTarget->GetName());
    GameMsgPlayer(OSTR,iPlr,6);
    return;
    }
  C4ID idSel=pTarget->Contents.GetListID(C4D_MenuContents,iSelection);
  C4Def *pDef;
  if (idSel && (pDef=Game.Defs.ID2Def(idSel)))
    {
    sprintf(OSTR,LoadResStr(idsSelected),pDef->Name);
    GameMsgPlayer(OSTR,iPlr,6);
    }
  }

// 4.07: 0x417520
void DrawMenuTake(int iPlr, C4Object *cObj, C4Object *pTarget, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  DrawMenuContents(C4MN_Take,IDS_MENU_TAKE,iPlr,cObj,pTarget,iSelection,iX,iY,iWdt,iHgt);
  }

// 4.07: 0x417700
void DrawMenuActivate(int iPlr, C4Object *cObj, C4Object *pTarget, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  DrawMenuContents(C4MN_Activate,IDS_MENU_ACTIVATE,iPlr,cObj,pTarget,iSelection,iX,iY,iWdt,iHgt);
  }

// 4.07: 0x4178e0
void DrawPlayerMenu(int iPlr)
  {
  if (!ValidPlr(iPlr)) return;
  C4Object *cObj=Game.Players[iPlr].Cursor;
  // 4.07 bug: the panel is the one of viewport iPlr; it is not checked against ViewportCount
  C4Facet &rPanel=Viewports[iPlr].fctPanel;
  C4Facet::DrawTile(fctWood,rPanel.Surface,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
  lpTarget=rPanel.Surface;
  Viewports[iPlr].SetStatusRedraw(2);
  // Eliminated
  if (Game.Players[iPlr].Eliminated)
    { DrawPlayerEliminated(iPlr,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt); return; }
  // Startup
  if (Game.Players[iPlr].ShowStartup)
    { DrawPlayerStartup(iPlr,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt); return; }
  // Menu of the cursor
  int iMenu=C4MN_None,iSelection=0;
  DWORD dwData=0;
  if (cObj) { iMenu=cObj->Menu; iSelection=cObj->MenuSelect; dwData=cObj->MenuData; }
  switch (iMenu)
    {
    case C4MN_None:
      DrawPlayerStatus(iPlr,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Construction:
      DrawMenuConstruction(iPlr,iSelection,dwData,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Bridge:
      DrawMenuBridge(iPlr,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Take:
      DrawMenuTake(iPlr,cObj,cObj->Action.Target,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Buy:
      DrawMenuBuy(iPlr,cObj->Contained ? cObj->Contained->Base : -1,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Sell:
      DrawMenuSell(iPlr,cObj->Contained,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Activate:
      DrawMenuActivate(iPlr,cObj,cObj->Contained,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Main:
      DrawMenuMain(iPlr,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Hostility:
      DrawMenuHostility(iPlr,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Surrender:
      DrawMenuSurrender(iPlr,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    case C4MN_Magic:
      DrawMenuMagic(iPlr,cObj->Contained ? cObj->Contained : cObj,iSelection,rPanel.X,rPanel.Y,rPanel.Wdt,rPanel.Hgt);
      break;
    }
  }
