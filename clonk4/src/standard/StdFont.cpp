/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Font creation */

/* 4.07: CreateFont builds a GDI font that InitFont selects into the back
   surface's DC; TextExtent and StringOut (StdDDraw.cpp) measure and draw
   with GetTextExtentPoint32 and ExtTextOut.

   Port: there is no GDI. The font is a bitmap font (StdFontData.cpp)
   drawn straight into the 8-bit surface. Its cell height is the height
   4.07 asked GDI for (InitFont: size*16/10 scaled by ResY/480), at least
   the 13 pixels of the smallest "MS Sans Serif" raster font GDI would have
   picked; the glyphs are drawn larger (by whole pixels) only for cells of
   26 pixels and more. Characters are Windows-1252. */

#include <Standard.h>
#include <StdFont.h>
#include <StdDDraw.h>
#include <StdDDrawPort.h>

extern const char *StdFontArt;

// The font GDI made of the LOGFONT
struct HFONT__
  {
  int Height; // cell height (tmHeight)
  int Scale;  // glyph pixel size
  int YOff;   // glyph rows above the bitmap's first row
  };

//----------------------------- Port: glyph table -----------------------------

const int FontArtRows = 10,  // art rows are the cell rows 3..12
          FontArtTop  = 3,
          FontCellHgt = 13,  // the unscaled cell
          FontMaxWdt  = 12;

struct CFontGlyph
  {
  BOOL Defined;
  int Wdt;                    // ink columns; the advance is Wdt+1
  WORD Rows[FontCellHgt];     // bit x set = ink in column x
  };

static CFontGlyph FontGlyphs[256];
static BOOL FontGlyphsLoaded=FALSE;

static void FontAddDots(int iTarget, int iBase, int iRow)
  {
  // An umlaut: the base glyph with two dots over its second and
  // second-to-last columns
  CFontGlyph &rGlyph=FontGlyphs[iTarget];
  rGlyph=FontGlyphs[iBase];
  if (!rGlyph.Defined) return;
  rGlyph.Rows[iRow] |= (1<<1) | (1<<(rGlyph.Wdt-2));
  }

static void FontAlias(int iTarget, int iBase)
  {
  if (!FontGlyphs[iTarget].Defined) FontGlyphs[iTarget]=FontGlyphs[iBase];
  }

static void FontLoadGlyphs()
  {
  if (FontGlyphsLoaded) return;
  FontGlyphsLoaded=TRUE;
  ZeroMem(FontGlyphs,sizeof(FontGlyphs));
  const char *szPos=StdFontArt;
  int iChar=-1,iRow=0;
  while (*szPos)
    {
    // Next line
    const char *szLine=szPos;
    int iLen=0; while (szLine[iLen] && (szLine[iLen]!='\n')) iLen++;
    szPos=szLine+iLen; if (*szPos) szPos++;
    if (!iLen) continue;
    // Glyph header
    if (szLine[0]=='=')
      {
      if ((iLen>=4) && (szLine[1]=='x'))
        iChar=(int)strtol(szLine+2,NULL,16);
      else
        iChar=(iLen>1) ? (BYTE) szLine[1] : ' ';
      iRow=0;
      if ((iChar>=0) && (iChar<256))
        { ZeroMem(&FontGlyphs[iChar],sizeof(CFontGlyph)); FontGlyphs[iChar].Defined=TRUE; }
      continue;
      }
    // Glyph row
    if ((iChar<0) || (iChar>255) || (iRow>=FontArtRows)) continue;
    CFontGlyph &rGlyph=FontGlyphs[iChar];
    rGlyph.Wdt=Min(iLen,FontMaxWdt);
    for (int x=0; x<rGlyph.Wdt; x++)
      if (szLine[x]=='#') rGlyph.Rows[FontArtTop+iRow] |= (1<<x);
    iRow++;
    }
  // Umlauts (Windows-1252): dots on cell row 1 over capitals, row 3 over small letters
  FontAddDots(0xC4,'A',1); FontAddDots(0xD6,'O',1); FontAddDots(0xDC,'U',1);
  FontAddDots(0xE4,'a',FontArtTop); FontAddDots(0xF6,'o',FontArtTop); FontAddDots(0xFC,'u',FontArtTop);
  // Other accented letters show without their accent
  const char *szAccented="\xC0" "A" "\xC1" "A" "\xC2" "A" "\xC3" "A" "\xC5" "A" "\xC7" "C"
                         "\xC8" "E" "\xC9" "E" "\xCA" "E" "\xCB" "E" "\xCC" "I" "\xCD" "I"
                         "\xCE" "I" "\xCF" "I" "\xD1" "N" "\xD2" "O" "\xD3" "O" "\xD4" "O"
                         "\xD5" "O" "\xD9" "U" "\xDA" "U" "\xDB" "U" "\xDD" "Y"
                         "\xE0" "a" "\xE1" "a" "\xE2" "a" "\xE3" "a" "\xE5" "a" "\xE7" "c"
                         "\xE8" "e" "\xE9" "e" "\xEA" "e" "\xEB" "e" "\xEC" "i" "\xED" "i"
                         "\xEE" "i" "\xEF" "i" "\xF1" "n" "\xF2" "o" "\xF3" "o" "\xF4" "o"
                         "\xF5" "o" "\xF9" "u" "\xFA" "u" "\xFB" "u" "\xFD" "y" "\xFF" "y"
                         "\x91" "'" "\x92" "'" "\x93" "\"" "\x94" "\"" "\x96" "-" "\x97" "-"
                         "\xA0" " " "\xB4" "'";
  for (const char *cp=szAccented; cp[0] && cp[1]; cp+=2)
    FontAlias((BYTE) cp[0],(BYTE) cp[1]);
  }

static const CFontGlyph *FontGetGlyph(char cChar)
  {
  FontLoadGlyphs();
  const CFontGlyph *pGlyph=&FontGlyphs[(BYTE) cChar];
  if (pGlyph->Defined) return pGlyph;
  // Control characters are not drawn; anything else unknown shows as '?'
  if ((BYTE) cChar<' ') return NULL;
  return &FontGlyphs[(BYTE) '?'];
  }

// Port: the glyph table for the frontend's GDI (StdDDrawPort.h)
BOOL FontGetGlyph(BYTE byChar, int *piWdt, const WORD **ppRows)
  {
  const CFontGlyph *pGlyph=FontGetGlyph((char) byChar);
  if (!pGlyph) return FALSE;
  if (piWdt) *piWdt=pGlyph->Wdt;
  if (ppRows) *ppRows=pGlyph->Rows;
  return TRUE;
  }

//------------------------------- 4.07 CreateFont ------------------------------

// 4.07: 0x401380
HFONT CreateFont(HDC hdc, const char *szFacename, int iPtHeight)
  {
  // 4.07: SaveDC, SetGraphicsMode(GM_ADVANCED), ModifyWorldTransform(
  // MWT_IDENTITY), viewport and window origin 0, then CreateFontIndirect
  // with lfHeight=iPtHeight, everything else 0, and the face name; RestoreDC.
  // Port: the face name is not used; the bitmap font stands in for it.
  HFONT hFont=new HFONT__;
  // lfHeight>0 is the cell height, <0 the character height, 0 the default
  int iHeight=iPtHeight;
  if (iHeight<0) iHeight=-iHeight*FontCellHgt/8;
  hFont->Scale=Max(1,iHeight/FontCellHgt);
  hFont->Height=Max(iHeight,FontCellHgt*hFont->Scale);
  hFont->YOff=(hFont->Height-FontCellHgt*hFont->Scale)/2;
  return hFont;
  }

//--------------------------- Port: GDI text functions -------------------------

void DeleteFont(HFONT hFont)
  {
  delete hFont;
  }

static HFONT GetFont(HFONT hFont)
  {
  // Without a selected font the DC uses the system font
  static HFONT__ SystemFont = { FontCellHgt, 1, 0 };
  return hFont ? hFont : &SystemFont;
  }

BOOL FontTextExtent(HFONT hFont, const char *szText, int iLen, LONG *lpWdt, LONG *lpHgt)
  {
  hFont=GetFont(hFont);
  int iWdt=0;
  for (int cnt=0; cnt<iLen; cnt++)
    if (const CFontGlyph *pGlyph=FontGetGlyph(szText[cnt]))
      iWdt+=(pGlyph->Wdt+1)*hFont->Scale;
  *lpWdt=iWdt;
  *lpHgt=hFont->Height;
  return TRUE;
  }

void FontTextOut(HFONT hFont, SURFACE sfcTarget, int iX, int iY, const RECT *pClip,
                 const char *szText, int iLen, BYTE byFCol, int iBkCol)
  {
  if (!sfcTarget) return;
  hFont=GetFont(hFont);
  // Clip rect: ETO_CLIPPED rect and the surface
  int cx1=0,cy1=0,cx2=sfcTarget->Wdt,cy2=sfcTarget->Hgt;
  if (pClip)
    {
    cx1=Max(cx1,pClip->left); cy1=Max(cy1,pClip->top);
    cx2=Min(cx2,pClip->right); cy2=Min(cy2,pClip->bottom);
    }
  if ((cx1>=cx2) || (cy1>=cy2)) return;
  BYTE *pBits=sfcTarget->Bits; int iPitch=sfcTarget->Pitch;
  int iScale=hFont->Scale;
  for (int cnt=0; cnt<iLen; cnt++)
    {
    const CFontGlyph *pGlyph=FontGetGlyph(szText[cnt]);
    if (!pGlyph) continue;
    int iAdvance=(pGlyph->Wdt+1)*iScale;
    // Opaque background: the whole character cell
    if (iBkCol>=0)
      for (int y=Max(iY,cy1); y<Min(iY+hFont->Height,cy2); y++)
        for (int x=Max(iX,cx1); x<Min(iX+iAdvance,cx2); x++)
          pBits[iPitch*y+x]=(BYTE) iBkCol;
    // Glyph
    for (int row=0; row<FontCellHgt; row++)
      {
      WORD wRow=pGlyph->Rows[row];
      if (!wRow) continue;
      for (int col=0; col<pGlyph->Wdt; col++)
        if (wRow & (1<<col))
          for (int sy=0; sy<iScale; sy++)
            {
            int y=iY+hFont->YOff+row*iScale+sy;
            if ((y<cy1) || (y>=cy2)) continue;
            for (int sx=0; sx<iScale; sx++)
              {
              int x=iX+col*iScale+sx;
              if ((x<cx1) || (x>=cx2)) continue;
              pBits[iPitch*y+x]=byFCol;
              }
            }
      }
    iX+=iAdvance;
    }
  }
