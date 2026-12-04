/* Port: mini MFC for the Clonk 4 frontend: GDI text */

/* Port: every font is the engine's bitmap font (StdFontData.cpp, through
   FontGetGlyph): a 13 pixel cell with 11 pixels above the baseline, drawn
   at an integer scale. Bold is drawn twice, one pixel apart (one pixel
   more advance per character, like GDI's synthesized bold); italic is
   sheared, underline and strike-out are lines. Characters are
   Windows-1252. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <StdDDrawPort.h>

#include <algorithm>
#include <string>

static const int FontCell = 13, FontAscent = 11;

//==================================================================================
// Glyphs
//==================================================================================

int AfxFontCharWidth(AfxFont *pFont, BYTE c)
  {
  int iWdt;
  if (!FontGetGlyph(c, &iWdt, NULL)) return 0;
  return (iWdt + 1) * pFont->iScale + (pFont->fBold ? 1 : 0);
  }

int AfxFontTextWidth(AfxFont *pFont, const char *szText, int iLen)
  {
  int iWdt = 0;
  for (int i = 0; i < iLen; i++) iWdt += AfxFontCharWidth(pFont, (BYTE)szText[i]);
  return iWdt;
  }

void AfxFontDraw(AfxSurface *pSfc, AfxFont *pFont, int x, int y, const char *szText, int iLen,
                 DWORD dwColor, const RECT &rcClip)
  {
  if (!pSfc || !pSfc->Pixels) return;
  RECT rcC = rcClip, rcSfc = AfxRect(0, 0, pSfc->Wdt, pSfc->Hgt);
  if (!AfxRectIntersect(rcC, rcSfc)) return;
  int s = pFont->iScale;
  BOOL fItalic = pFont->lf.lfItalic != 0;
  for (int i = 0; i < iLen; i++)
    {
    int iWdt; const WORD *pRows;
    if (!FontGetGlyph((BYTE)szText[i], &iWdt, &pRows)) continue;
    int iAdvance = (iWdt + 1) * s + (pFont->fBold ? 1 : 0);
    if (x < rcC.right && x + iAdvance + 2 * s > rcC.left)
      for (int row = 0; row < FontCell; row++)
        {
        WORD wRow = pRows[row];
        if (!wRow) continue;
        // Italic: rows above the baseline lean right
        int iShear = fItalic ? ((FontAscent - 1 - row) * s) / 4 : 0;
        for (int sy = 0; sy < s; sy++)
          {
          int py = y + row * s + sy;
          if (py < rcC.top || py >= rcC.bottom) continue;
          DWORD *pLine = AfxSfcPixel(pSfc, 0, py);
          for (int col = 0; col < iWdt; col++)
            if (wRow & (1 << col))
              for (int b = 0; b <= (pFont->fBold ? 1 : 0); b++)
                for (int sx = 0; sx < s; sx++)
                  {
                  int px = x + col * s + sx + b + iShear;
                  if (px >= rcC.left && px < rcC.right) pLine[px] = dwColor;
                  }
          }
        }
    // Underline and strike-out
    if (pFont->lf.lfUnderline)
      {
      RECT rc = AfxRect(x, y + (FontAscent + 1) * s, x + iAdvance, y + (FontAscent + 2) * s);
      AfxSfcFill(pSfc, rc, rcC, dwColor);
      }
    if (pFont->lf.lfStrikeOut)
      {
      RECT rc = AfxRect(x, y + 7 * s, x + iAdvance, y + 8 * s);
      AfxSfcFill(pSfc, rc, rcC, dwColor);
      }
    x += iAdvance;
    }
  }

//==================================================================================
// Text output
//==================================================================================

void AfxTextExtent(HFONT hFont, const char *szText, int iLen, SIZE *pSize)
  {
  AfxFont *pFont = AfxFontFromHandle(hFont);
  if (iLen < 0) iLen = szText ? (int)strlen(szText) : 0;
  pSize->cx = szText ? AfxFontTextWidth(pFont, szText, iLen) : 0;
  pSize->cy = pFont->iHeight;
  }

// Draws a line at a surface position with the DC's font, colour and background
static void DrawTextSfc(HDC hDC, int x, int y, const char *szText, int iLen, const RECT &rcClip)
  {
  AfxFont *pFont = AfxFontFromHandle(hDC->hFont);
  if (hDC->iBkMode == OPAQUE)
    AfxSfcFill(hDC->pSurface, AfxRect(x, y, x + AfxFontTextWidth(pFont, szText, iLen), y + pFont->iHeight),
               rcClip, AfxDCColor(hDC, hDC->crBk));
  AfxFontDraw(hDC->pSurface, pFont, x, y, szText, iLen, AfxDCColor(hDC, hDC->crText), rcClip);
  }

void AfxDrawTextLine(HDC hDC, int iX, int iY, const char *szText, int iLen, const RECT *prcClip)
  {
  RECT rcClip;
  if (!szText || !AfxDCClip(hDC, rcClip)) return;
  if (iLen < 0) iLen = (int)strlen(szText);
  if (prcClip)
    {
    RECT rc = AfxDCToSfcRect(hDC, *prcClip);
    if (!AfxRectIntersect(rcClip, rc)) return;
    }
  DrawTextSfc(hDC, AfxDCToSfcX(hDC, iX), AfxDCToSfcY(hDC, iY), szText, iLen, rcClip);
  }

// The cell's top left for a reference point and the DC's text alignment
static void AlignText(HDC hdc, int &x, int &y, int iWdt)
  {
  AfxFont *pFont = AfxFontFromHandle(hdc->hFont);
  UINT nAlign = hdc->nTextAlign;
  if (nAlign & TA_UPDATECP) { x = hdc->ptPos.x; y = hdc->ptPos.y; }
  if ((nAlign & TA_CENTER) == TA_CENTER) x -= iWdt / 2;
  else if (nAlign & TA_RIGHT) x -= iWdt;
  if ((nAlign & TA_BASELINE) == TA_BASELINE) y -= pFont->iAscent;
  else if (nAlign & TA_BOTTOM) y -= pFont->iHeight;
  }

BOOL TextOut(HDC hdc, int x, int y, LPCSTR lpString, int c)
  {
  if (!hdc || !lpString) return FALSE;
  if (c < 0) c = (int)strlen(lpString);
  AfxFont *pFont = AfxFontFromHandle(hdc->hFont);
  int iWdt = AfxFontTextWidth(pFont, lpString, c);
  AlignText(hdc, x, y, iWdt);
  AfxDrawTextLine(hdc, x, y, lpString, c, NULL);
  if (hdc->nTextAlign & TA_UPDATECP)
    {
    if ((hdc->nTextAlign & TA_CENTER) != TA_CENTER && !(hdc->nTextAlign & TA_RIGHT)) hdc->ptPos.x = x + iWdt;
    else if (!((hdc->nTextAlign & TA_CENTER) == TA_CENTER)) hdc->ptPos.x = x;
    }
  return TRUE;
  }

BOOL ExtTextOut(HDC hdc, int x, int y, UINT options, const RECT *lprect, LPCSTR lpString, UINT c, const INT *lpDx)
  {
  if (!hdc) return FALSE;
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return TRUE;
  if (lprect && (options & ETO_OPAQUE))
    {
    // The rectangle is normalized (CDC::Draw3dRect passes negative sizes)
    RECT rc = AfxRect(std::min(lprect->left, lprect->right), std::min(lprect->top, lprect->bottom),
                      std::max(lprect->left, lprect->right), std::max(lprect->top, lprect->bottom));
    AfxSfcFill(hdc->pSurface, AfxDCToSfcRect(hdc, rc), rcClip, AfxDCColor(hdc, hdc->crBk));
    }
  if (lprect && (options & ETO_CLIPPED))
    {
    RECT rc = AfxDCToSfcRect(hdc, *lprect);
    if (!AfxRectIntersect(rcClip, rc)) return TRUE;
    }
  if (!lpString || !c) return TRUE;
  AfxFont *pFont = AfxFontFromHandle(hdc->hFont);
  int iWdt = 0;
  if (lpDx) for (UINT i = 0; i < c; i++) iWdt += lpDx[i];
  else iWdt = AfxFontTextWidth(pFont, lpString, c);
  AlignText(hdc, x, y, iWdt);
  int sx = AfxDCToSfcX(hdc, x), sy = AfxDCToSfcY(hdc, y);
  if (!lpDx) DrawTextSfc(hdc, sx, sy, lpString, c, rcClip);
  else
    for (UINT i = 0; i < c; i++) { DrawTextSfc(hdc, sx, sy, lpString + i, 1, rcClip); sx += lpDx[i]; }
  return TRUE;
  }

static int AveCharWidth(AfxFont *pFont)
  {
  static const char szAlpha[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int n = (int)strlen(szAlpha);
  return (AfxFontTextWidth(pFont, szAlpha, n) / 26 + 1) / 2;
  }

// Width of text with tabs expanded (tab stops in pixels from iOrigin)
static int TabbedWidth(AfxFont *pFont, const char *sz, int n, int iX, int iOrigin, int nTabs, const INT *pTabs)
  {
  int x = iX;
  int iDefTab = 8 * AveCharWidth(pFont);
  for (int i = 0; i < n; i++)
    {
    if (sz[i] == '\t')
      {
      int iRel = x - iOrigin, iNext = -1;
      if (nTabs > 1 && pTabs)
        {
        for (int t = 0; t < nTabs; t++) if (pTabs[t] > iRel) { iNext = pTabs[t]; break; }
        if (iNext < 0) iNext = iRel + 1;
        }
      else
        {
        int iStep = (nTabs == 1 && pTabs && pTabs[0] > 0) ? pTabs[0] : iDefTab;
        iNext = (iRel / iStep + 1) * iStep;
        }
      x = iOrigin + iNext;
      }
    else x += AfxFontCharWidth(pFont, (BYTE)sz[i]);
    }
  return x - iX;
  }

LONG TabbedTextOut(HDC hdc, int x, int y, LPCSTR lpString, int chCount, int nTabPositions,
                   const INT *lpnTabStopPositions, int nTabOrigin)
  {
  if (!hdc || !lpString) return 0;
  if (chCount < 0) chCount = (int)strlen(lpString);
  AfxFont *pFont = AfxFontFromHandle(hdc->hFont);
  int cx = x, iStart = 0;
  for (int i = 0; i <= chCount; i++)
    if (i == chCount || lpString[i] == '\t')
      {
      AfxDrawTextLine(hdc, cx, y, lpString + iStart, i - iStart, NULL);
      cx += AfxFontTextWidth(pFont, lpString + iStart, i - iStart);
      if (i < chCount) cx += TabbedWidth(pFont, "\t", 1, cx, nTabOrigin, nTabPositions, lpnTabStopPositions);
      iStart = i + 1;
      }
  return MAKELONG(cx - x, pFont->iHeight);
  }

BOOL GetTextExtentPoint32(HDC hdc, LPCSTR lpString, int c, LPSIZE psizl)
  {
  if (!psizl) return FALSE;
  AfxTextExtent(hdc ? hdc->hFont : NULL, lpString ? lpString : "", lpString ? c : 0, psizl);
  return TRUE;
  }

BOOL GetTextExtentPoint(HDC hdc, LPCSTR lpString, int c, LPSIZE lpsz)
  {
  return GetTextExtentPoint32(hdc, lpString, c, lpsz);
  }

BOOL GetTextMetrics(HDC hdc, LPTEXTMETRIC lptm)
  {
  if (!lptm) return FALSE;
  AfxFont *pFont = AfxFontFromHandle(hdc ? hdc->hFont : NULL);
  int s = pFont->iScale;
  memset(lptm, 0, sizeof(*lptm));
  lptm->tmHeight = pFont->iHeight;
  lptm->tmAscent = pFont->iAscent;
  lptm->tmDescent = pFont->iHeight - pFont->iAscent;
  lptm->tmInternalLeading = 2 * s;
  lptm->tmExternalLeading = 0;
  lptm->tmAveCharWidth = AveCharWidth(pFont);
  int iMax = 0;
  for (int c = 32; c < 256; c++) iMax = std::max(iMax, AfxFontCharWidth(pFont, (BYTE)c));
  lptm->tmMaxCharWidth = iMax;
  lptm->tmWeight = pFont->fBold ? FW_BOLD : FW_NORMAL;
  lptm->tmOverhang = 0;
  lptm->tmDigitizedAspectX = lptm->tmDigitizedAspectY = 96;
  lptm->tmFirstChar = 32; lptm->tmLastChar = 255; lptm->tmDefaultChar = '?'; lptm->tmBreakChar = ' ';
  lptm->tmItalic = pFont->lf.lfItalic; lptm->tmUnderlined = pFont->lf.lfUnderline; lptm->tmStruckOut = pFont->lf.lfStrikeOut;
  lptm->tmPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
  lptm->tmCharSet = ANSI_CHARSET;
  return TRUE;
  }

int GetTextFace(HDC hdc, int c, LPSTR lpName)
  {
  AfxFont *pFont = AfxFontFromHandle(hdc ? hdc->hFont : NULL);
  int n = (int)strlen(pFont->lf.lfFaceName);
  if (!lpName) return n + 1;
  if (c <= 0) return 0;
  int k = std::min(n, c - 1);
  memcpy(lpName, pFont->lf.lfFaceName, k);
  lpName[k] = 0;
  return k;
  }

//==================================================================================
// DrawText
//==================================================================================

struct TextLine
  {
  std::string strText;   // prefixes removed
  int iPrefixPos;        // the underlined character, or -1
  int iWdt;
  };

// Removes '&' prefixes: "&&" is '&', "&x" underlines x
static std::string StripPrefix(const std::string &str, int *piPrefix)
  {
  std::string strOut;
  *piPrefix = -1;
  for (size_t i = 0; i < str.size(); i++)
    {
    if (str[i] == '&')
      {
      if (i + 1 < str.size() && str[i + 1] == '&') { strOut += '&'; i++; continue; }
      if (i + 1 < str.size()) *piPrefix = (int)strOut.size();
      continue;
      }
    strOut += str[i];
    }
  return strOut;
  }

static std::string Ellipsis(AfxFont *pFont, const std::string &str, int iMaxWdt, BOOL fPath)
  {
  if (AfxFontTextWidth(pFont, str.c_str(), (int)str.size()) <= iMaxWdt) return str;
  if (fPath)
    {
    // Keep the last path component: "C:\...\file"
    size_t iSlash = str.find_last_of('\\');
    if (iSlash != std::string::npos)
      {
      std::string strTail = str.substr(iSlash);
      for (size_t n = iSlash; n > 0; n--)
        {
        std::string strTry = str.substr(0, n) + "..." + strTail;
        if (AfxFontTextWidth(pFont, strTry.c_str(), (int)strTry.size()) <= iMaxWdt) return strTry;
        }
      return "..." + strTail;
      }
    }
  for (size_t n = str.size(); n > 0; n--)
    {
    std::string strTry = str.substr(0, n - 1) + "...";
    if (AfxFontTextWidth(pFont, strTry.c_str(), (int)strTry.size()) <= iMaxWdt) return strTry;
    }
  return "...";
  }

int DrawText(HDC hDC, LPCSTR lpString, int nCount, LPRECT lpRect, UINT uFormat)
  {
  if (!hDC || !lpString || !lpRect) return 0;
  if (nCount < 0) nCount = (int)strlen(lpString);
  AfxFont *pFont = AfxFontFromHandle(hDC->hFont);
  int iLineHgt = pFont->iHeight;
  int iTabStop = 8 * AveCharWidth(pFont);
  if (uFormat & DT_TABSTOP) iTabStop = ((uFormat >> 8) & 0xff) * AveCharWidth(pFont);
  // Port: DT_TABSTOP carries the tab size in the high byte of the format
  UINT nFlags = (uFormat & DT_TABSTOP) ? (uFormat & ~0xff00) : uFormat;
  int iMaxWdt = lpRect->right - lpRect->left;
  std::string strAll(lpString, nCount);
  // Width of a piece of text, tabs expanded
  auto Width = [&](const std::string &s) -> int
    {
    if (!(nFlags & DT_EXPANDTABS)) return AfxFontTextWidth(pFont, s.c_str(), (int)s.size());
    INT iTab = iTabStop;
    return TabbedWidth(pFont, s.c_str(), (int)s.size(), 0, 0, 1, &iTab);
    };
  // Split into lines
  std::vector<std::string> Paragraphs;
  if (nFlags & DT_SINGLELINE)
    {
    std::string s;
    for (char c : strAll) if (c != '\r' && c != '\n') s += c;
    Paragraphs.push_back(s);
    }
  else
    {
    std::string s;
    for (size_t i = 0; i < strAll.size(); i++)
      {
      if (strAll[i] == '\r') { if (i + 1 < strAll.size() && strAll[i + 1] == '\n') i++; Paragraphs.push_back(s); s.clear(); }
      else if (strAll[i] == '\n') { Paragraphs.push_back(s); s.clear(); }
      else s += strAll[i];
      }
    Paragraphs.push_back(s);
    }
  std::vector<TextLine> Lines;
  for (const std::string &strPara : Paragraphs)
    {
    std::vector<std::string> Pieces;
    if ((nFlags & DT_WORDBREAK) && !(nFlags & DT_SINGLELINE))
      {
      // Break at spaces; a word that does not fit stays on its own line
      // (broken only with DT_EDITCONTROL)
      size_t iPos = 0;
      std::string strLine;
      while (iPos <= strPara.size())
        {
        size_t iEnd = strPara.find(' ', iPos);
        if (iEnd == std::string::npos) iEnd = strPara.size();
        std::string strWord = strPara.substr(iPos, iEnd - iPos);
        std::string strTry = strLine.empty() ? strWord : strLine + " " + strWord;
        int iPrefix;
        std::string strShow = (nFlags & DT_NOPREFIX) ? strTry : StripPrefix(strTry, &iPrefix);
        if (strLine.empty() || Width(strShow) <= iMaxWdt) strLine = strTry;
        else { Pieces.push_back(strLine); strLine = strWord; }
        if ((nFlags & DT_EDITCONTROL) && iMaxWdt > 0)
          while (Width(strLine) > iMaxWdt && strLine.size() > 1)
            {
            size_t n = strLine.size() - 1;
            while (n > 1 && Width(strLine.substr(0, n)) > iMaxWdt) n--;
            Pieces.push_back(strLine.substr(0, n));
            strLine = strLine.substr(n);
            }
        iPos = iEnd + 1;
        }
      Pieces.push_back(strLine);
      }
    else Pieces.push_back(strPara);
    for (const std::string &strPiece : Pieces)
      {
      TextLine Line;
      if (nFlags & DT_NOPREFIX) { Line.strText = strPiece; Line.iPrefixPos = -1; }
      else Line.strText = StripPrefix(strPiece, &Line.iPrefixPos);
      if (nFlags & (DT_END_ELLIPSIS | DT_PATH_ELLIPSIS))
        {
        std::string s = Ellipsis(pFont, Line.strText, iMaxWdt, (nFlags & DT_PATH_ELLIPSIS) != 0);
        if (s != Line.strText) { Line.strText = s; Line.iPrefixPos = -1; }
        }
      Line.iWdt = Width(Line.strText);
      Lines.push_back(Line);
      }
    }
  int iTotalHgt = (int)Lines.size() * iLineHgt;
  if (nFlags & DT_CALCRECT)
    {
    int iWdt = 0;
    for (const TextLine &Line : Lines) iWdt = std::max(iWdt, Line.iWdt);
    if (!(nFlags & DT_WORDBREAK) || iWdt > iMaxWdt || nFlags & DT_SINGLELINE) lpRect->right = lpRect->left + iWdt;
    lpRect->bottom = lpRect->top + iTotalHgt;
    return iTotalHgt;
    }
  // Vertical position
  int y = lpRect->top;
  if (nFlags & DT_SINGLELINE)
    {
    if (nFlags & DT_VCENTER) y = lpRect->top + (lpRect->bottom - lpRect->top - iLineHgt) / 2;
    else if (nFlags & DT_BOTTOM) y = lpRect->bottom - iLineHgt;
    }
  RECT rcClip;
  if (!AfxDCClip(hDC, rcClip)) return iTotalHgt;
  if (!(nFlags & DT_NOCLIP))
    {
    RECT rc = AfxDCToSfcRect(hDC, *lpRect);
    if (!AfxRectIntersect(rcClip, rc)) return iTotalHgt;
    }
  DWORD dwText = AfxDCColor(hDC, hDC->crText);
  for (const TextLine &Line : Lines)
    {
    int x = lpRect->left;
    if (nFlags & DT_CENTER) x = lpRect->left + (iMaxWdt - Line.iWdt) / 2;
    else if (nFlags & DT_RIGHT) x = lpRect->right - Line.iWdt;
    int sx = AfxDCToSfcX(hDC, x), sy = AfxDCToSfcY(hDC, y);
    // Draw the runs between tabs
    int cx = sx;
    size_t iStart = 0;
    for (size_t i = 0; i <= Line.strText.size(); i++)
      if (i == Line.strText.size() || (Line.strText[i] == '\t' && (nFlags & DT_EXPANDTABS)))
        {
        DrawTextSfc(hDC, cx, sy, Line.strText.c_str() + iStart, (int)(i - iStart), rcClip);
        if (Line.iPrefixPos >= (int)iStart && Line.iPrefixPos < (int)i)
          {
          // The mnemonic underline
          int ux = cx + AfxFontTextWidth(pFont, Line.strText.c_str() + iStart, Line.iPrefixPos - (int)iStart);
          int uw = AfxFontCharWidth(pFont, (BYTE)Line.strText[Line.iPrefixPos]) - pFont->iScale;
          AfxSfcFill(hDC->pSurface, AfxRect(ux, sy + (FontAscent + 1) * pFont->iScale, ux + std::max(uw, 1),
                     sy + (FontAscent + 2) * pFont->iScale), rcClip, dwText);
          }
        cx += AfxFontTextWidth(pFont, Line.strText.c_str() + iStart, (int)(i - iStart));
        if (i < Line.strText.size())
          {
          INT iTab = iTabStop;
          cx += TabbedWidth(pFont, "\t", 1, cx - sx, 0, 1, &iTab);
          }
        iStart = i + 1;
        }
    y += iLineHgt;
    }
  if (nFlags & DT_SINGLELINE && (nFlags & (DT_VCENTER | DT_BOTTOM))) return y - lpRect->top;
  return iTotalHgt;
  }

void AfxDrawPrefixText(HDC hDC, int x, int y, const char *szText, BOOL fGrayed)
  {
  if (!szText) return;
  RECT rc = AfxRect(x, y, x + 10000, y + 1000);
  int iOldMode = SetBkMode(hDC, TRANSPARENT);
  if (fGrayed)
    {
    // Win95 disabled text: white, then grey one pixel up and left
    COLORREF crOld = SetTextColor(hDC, AfxSysColor(COLOR_BTNHIGHLIGHT));
    RECT rc1 = rc; OffsetRect(&rc1, 1, 1);
    DrawText(hDC, szText, -1, &rc1, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOCLIP);
    SetTextColor(hDC, AfxSysColor(COLOR_GRAYTEXT));
    DrawText(hDC, szText, -1, &rc, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOCLIP);
    SetTextColor(hDC, crOld);
    }
  else
    DrawText(hDC, szText, -1, &rc, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOCLIP);
  SetBkMode(hDC, iOldMode);
  }

BOOL GrayString(HDC hDC, HBRUSH hBrush, void *lpOutputFunc, LPARAM lpData, int nCount, int X, int Y, int nWidth, int nHeight)
  {
  if (!hDC) return FALSE;
  // Port: drawn directly in the grey text colour (no monochrome bitmap)
  COLORREF crOld = SetTextColor(hDC, AfxSysColor(COLOR_GRAYTEXT));
  BOOL fResult = TRUE;
  if (lpOutputFunc)
    fResult = ((BOOL (CALLBACK *)(HDC, LPARAM, int))lpOutputFunc)(hDC, lpData, nCount);
  else if (lpData)
    {
    const char *sz = (const char*)lpData;
    int iOldMode = SetBkMode(hDC, TRANSPARENT);
    TextOut(hDC, X, Y, sz, nCount ? nCount : (int)strlen(sz));
    SetBkMode(hDC, iOldMode);
    }
  SetTextColor(hDC, crOld);
  return fResult;
  }
