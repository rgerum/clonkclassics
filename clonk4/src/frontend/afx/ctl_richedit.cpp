/* Port: mini MFC for the Clonk 4 frontend: the rich edit control (RICHEDIT) */

/* Port: RichEd32.dll's RICHEDIT class (RichEdit 1.0) as the frontend uses
   it: CRoundSelectPage shows the scenario and folder descriptions
   (DescUS.rtf) read-only through EM_STREAMIN SF_RTF and then sets the face
   of the whole text with EM_SETCHARFORMAT. The document is a list of
   paragraphs with a character format per character and a paragraph format
   per paragraph; it is laid out with word wrap in the frontend's bitmap
   font (every face maps to it, sizes are integer scales) and scrolled
   vertically in pixels.

   The RTF reader knows the subset of the 1998 descriptions and the common
   RichEdit 1.0 output: groups, the font and colour tables, \pard \plain
   \par \line \tab \b \i \ul \strike \f \fs \cf \q* \li \ri \fi \tx \sa \sb,
   \'hh (Windows-1252), \u, the typographic symbols; other destinations
   (\stylesheet, \info, \pict, \* ...) are skipped. Positions count a
   paragraph end as two characters ("\r\n"), as WM_GETTEXT returns it.
   There is no undo, clipboard or OLE; editing is limited to typing,
   Backspace/Delete and EM_REPLACESEL. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <map>
#include <string>

namespace
{

// RichEdit 1.0 structures and values the headers leave out
struct RE_SELCHANGE
  {
  NMHDR nmhdr;
  CHARRANGE chrg;
  WORD seltyp;
  };
struct RE_REQRESIZE
  {
  NMHDR nmhdr;
  RECT rc;
  };
const WORD SelEmpty = 0x0000, SelText = 0x0001, SelMultiChar = 0x0004;
const DWORD EnmRequestResize = 0x00040000;
const int WheelDelta = 120;

//==================================================================================
// Document
//==================================================================================

struct CharFmt
  {
  DWORD dwEffects;   // CFE_BOLD ... CFE_AUTOCOLOR
  LONG yHeight;      // twips
  COLORREF crColor;
  std::string strFace;
  bool operator==(const CharFmt &o) const
    { return dwEffects == o.dwEffects && yHeight == o.yHeight && crColor == o.crColor && strFace == o.strFace; }
  };

struct ParaFmt
  {
  WORD wAlignment;   // PFA_LEFT/RIGHT/CENTER
  LONG dxStartIndent, dxRightIndent, dxOffset; // twips (first line at StartIndent, the others at +Offset)
  std::vector<LONG> Tabs;                      // twips
  LONG dySpaceBefore, dySpaceAfter;            // twips
  ParaFmt() : wAlignment(PFA_LEFT), dxStartIndent(0), dxRightIndent(0), dxOffset(0), dySpaceBefore(0), dySpaceAfter(0) {}
  };

struct Para
  {
  std::string strText;
  std::vector<int> Fmt;  // a CharFmt index per character
  int iEndFmt;           // the paragraph mark's format
  ParaFmt pf;
  };

struct Line
  {
  int iPara, iStart, iEnd;  // characters [iStart,iEnd) of the paragraph
  int y, iHgt, iAscent;
  std::vector<int> X;       // x of each character and of the end (client coordinates)
  };

struct Doc
  {
  std::vector<Para> Paras;
  };

struct RichEditData
  {
  std::vector<CharFmt> Fmts;   // interned formats
  Doc D;
  int iDefFmt;                 // the default format (WM_SETFONT, SCF_DEFAULT)
  int iInsertFmt;              // the format of typed text (SCF_SELECTION on an empty selection), -1: from the text
  std::vector<Line> Lines;
  BOOL fLayoutValid;
  int iLayoutWdt;
  int iTotalHgt;
  int iScrollY;
  LONG cpMin, cpMax;           // the selection; cpMax is the caret end
  BOOL fHideSel;
  BOOL fRedraw;
  BOOL fFocus;
  BOOL fBkSys;
  COLORREF crBk;
  DWORD dwEventMask;
  DWORD dwOptions;
  LONG lLimit;
  BOOL fModified;
  BOOL fRectSet;
  RECT rcFormat;
  BOOL fTracking;
  BOOL fInUpdate;
  std::map<std::string, HFONT> Fonts;
  RichEditData() : iDefFmt(0), iInsertFmt(-1), fLayoutValid(FALSE), iLayoutWdt(0), iTotalHgt(0), iScrollY(0),
                   cpMin(0), cpMax(0), fHideSel(FALSE), fRedraw(TRUE), fFocus(FALSE), fBkSys(TRUE),
                   crBk(0), dwEventMask(0), dwOptions(0), lLimit(32767), fModified(FALSE), fRectSet(FALSE),
                   fTracking(FALSE), fInUpdate(FALSE)
    {
    SetRectEmpty(&rcFormat);
    }
  };

int Intern(RichEditData *pData, const CharFmt &cf)
  {
  for (size_t i = 0; i < pData->Fmts.size(); i++) if (pData->Fmts[i] == cf) return (int)i;
  pData->Fmts.push_back(cf);
  return (int)pData->Fmts.size() - 1;
  }

CharFmt DefaultCharFmt()
  {
  CharFmt cf;
  cf.dwEffects = CFE_AUTOCOLOR;
  cf.yHeight = 160; // MS Sans Serif 8
  cf.crColor = 0;
  cf.strFace = "MS Sans Serif";
  return cf;
  }

RichEditData *GetData(HWND hWnd)
  {
  RichEditData *pData = (RichEditData*)AfxGetCtrlData(hWnd);
  if (!pData)
    {
    pData = new RichEditData;
    pData->iDefFmt = Intern(pData, DefaultCharFmt());
    Para p; p.iEndFmt = pData->iDefFmt;
    pData->D.Paras.push_back(p);
    AfxSetCtrlData(hWnd, pData);
    }
  return pData;
  }

void FreeData(HWND hWnd, RichEditData *pData)
  {
  for (auto &it : pData->Fonts) DeleteObject(it.second);
  delete pData;
  AfxSetCtrlData(hWnd, NULL);
  }

// Positions: a paragraph end counts as two characters ("\r\n")
LONG TextLength(const Doc &D)
  {
  LONG n = 0;
  for (size_t i = 0; i < D.Paras.size(); i++) n += (LONG)D.Paras[i].strText.size() + (i + 1 < D.Paras.size() ? 2 : 0);
  return n;
  }

// cp to paragraph and offset (a cp inside a "\r\n" is the paragraph's end)
void CpToPos(const Doc &D, LONG cp, int &iPara, int &iOff)
  {
  if (cp < 0) cp = 0;
  LONG iStart = 0;
  for (size_t i = 0; i < D.Paras.size(); i++)
    {
    LONG n = (LONG)D.Paras[i].strText.size();
    if (cp <= iStart + n || i + 1 == D.Paras.size())
      {
      iPara = (int)i;
      iOff = (int)std::min<LONG>(std::max<LONG>(cp - iStart, 0), n);
      return;
      }
    iStart += n + 2;
    if (cp < iStart) { iPara = (int)i; iOff = (int)n; return; }
    }
  iPara = 0; iOff = 0;
  }

LONG PosToCp(const Doc &D, int iPara, int iOff)
  {
  LONG cp = 0;
  for (int i = 0; i < iPara && i < (int)D.Paras.size(); i++) cp += (LONG)D.Paras[i].strText.size() + 2;
  return cp + iOff;
  }

std::string GetText(const Doc &D, LONG cpMin, LONG cpMax)
  {
  std::string str;
  for (size_t i = 0; i < D.Paras.size(); i++)
    {
    str += D.Paras[i].strText;
    if (i + 1 < D.Paras.size()) str += "\r\n";
    }
  LONG n = (LONG)str.size();
  if (cpMax < 0 || cpMax > n) cpMax = n;
  if (cpMin < 0) cpMin = 0;
  if (cpMin >= cpMax) return std::string();
  return str.substr(cpMin, cpMax - cpMin);
  }

void DeleteRange(Doc &D, LONG cpMin, LONG cpMax)
  {
  if (cpMin >= cpMax) return;
  int p1, o1, p2, o2;
  CpToPos(D, cpMin, p1, o1);
  CpToPos(D, cpMax, p2, o2);
  if (p1 == p2) { Para &p = D.Paras[p1]; p.strText.erase(o1, o2 - o1); p.Fmt.erase(p.Fmt.begin() + o1, p.Fmt.begin() + o2); return; }
  Para &a = D.Paras[p1], &b = D.Paras[p2];
  a.strText = a.strText.substr(0, o1) + b.strText.substr(o2);
  std::vector<int> Fmt(a.Fmt.begin(), a.Fmt.begin() + o1);
  Fmt.insert(Fmt.end(), b.Fmt.begin() + o2, b.Fmt.end());
  a.Fmt = Fmt;
  a.iEndFmt = b.iEndFmt;
  D.Paras.erase(D.Paras.begin() + p1 + 1, D.Paras.begin() + p2 + 1);
  }

// Inserts a document (formats already interned) at cp; returns the cp after it
LONG InsertDoc(Doc &D, LONG cp, const Doc &Ins)
  {
  if (Ins.Paras.empty()) return cp;
  int iPara, iOff;
  CpToPos(D, cp, iPara, iOff);
  Para Tail;
  Para &Head = D.Paras[iPara];
  Tail.strText = Head.strText.substr(iOff);
  Tail.Fmt.assign(Head.Fmt.begin() + iOff, Head.Fmt.end());
  Tail.iEndFmt = Head.iEndFmt;
  Tail.pf = Head.pf;
  Head.strText.erase(iOff);
  Head.Fmt.erase(Head.Fmt.begin() + iOff, Head.Fmt.end());
  // First inserted paragraph joins the head
  const Para &First = Ins.Paras[0];
  Head.strText += First.strText;
  Head.Fmt.insert(Head.Fmt.end(), First.Fmt.begin(), First.Fmt.end());
  if (Ins.Paras.size() == 1)
    {
    LONG cpEnd = PosToCp(D, iPara, (int)Head.strText.size());
    Head.strText += Tail.strText;
    Head.Fmt.insert(Head.Fmt.end(), Tail.Fmt.begin(), Tail.Fmt.end());
    return cpEnd;
    }
  Head.iEndFmt = First.iEndFmt;
  Head.pf = First.pf;
  std::vector<Para> Mid(Ins.Paras.begin() + 1, Ins.Paras.end());
  Para &Last = Mid.back();
  int iLastLen = (int)Last.strText.size();
  Last.strText += Tail.strText;
  Last.Fmt.insert(Last.Fmt.end(), Tail.Fmt.begin(), Tail.Fmt.end());
  Last.iEndFmt = Tail.iEndFmt;
  D.Paras.insert(D.Paras.begin() + iPara + 1, Mid.begin(), Mid.end());
  return PosToCp(D, iPara + (int)Mid.size(), iLastLen);
  }

// Plain text to a document in one format
Doc TextToDoc(const char *sz, size_t n, int iFmt, const ParaFmt &pf)
  {
  Doc D;
  Para p; p.iEndFmt = iFmt; p.pf = pf;
  D.Paras.push_back(p);
  for (size_t i = 0; i < n; i++)
    {
    char c = sz[i];
    if (c == '\r' || c == '\n')
      {
      if (c == '\r' && i + 1 < n && sz[i + 1] == '\n') i++;
      D.Paras.push_back(p);
      continue;
      }
    if (!c) break;
    D.Paras.back().strText += c;
    D.Paras.back().Fmt.push_back(iFmt);
    }
  return D;
  }

//==================================================================================
// RTF reader
//==================================================================================

enum { DestText, DestFontTable, DestColorTable, DestSkip };

struct RtfState
  {
  CharFmt cf;
  ParaFmt pf;
  int iDest;
  int iFont;      // the \f of the font table entry being read
  int iUC;
  };

class RtfReader
  {
  public:
    RtfReader(RichEditData *pData, const CharFmt &cfBase) : m_pData(pData), m_cfBase(cfBase) {}
    Doc Read(const std::string &str);
  private:
    RichEditData *m_pData;
    CharFmt m_cfBase;
    Doc m_Doc;
    std::vector<RtfState> m_Stack;
    RtfState m_S;
    std::map<int, std::string> m_FontTable;
    std::vector<COLORREF> m_Colors;
    std::vector<bool> m_ColorAuto;
    int m_iRed, m_iGreen, m_iBlue;
    bool m_fColorSet;
    std::string m_strFontName;
    int m_iDefFont;
    int m_iSkipChars;
    void PutChar(char c);
    void EndPara();
    void ControlWord(const std::string &strWord, bool fParam, int iParam);
    CharFmt PlainFmt();
  };

CharFmt RtfReader::PlainFmt()
  {
  CharFmt cf = m_cfBase;
  cf.dwEffects = CFE_AUTOCOLOR;
  cf.yHeight = 240; // \plain: 12 pt
  auto it = m_FontTable.find(m_iDefFont);
  if (it != m_FontTable.end()) cf.strFace = it->second;
  return cf;
  }

void RtfReader::PutChar(char c)
  {
  if (m_iSkipChars > 0) { m_iSkipChars--; return; }
  switch (m_S.iDest)
    {
    case DestText:
      {
      Para &p = m_Doc.Paras.back();
      if (p.strText.empty()) p.pf = m_S.pf;
      p.strText += c;
      p.Fmt.push_back(Intern(m_pData, m_S.cf));
      break;
      }
    case DestFontTable:
      if (c == ';')
        {
        // trim
        size_t a = m_strFontName.find_first_not_of(' '), b = m_strFontName.find_last_not_of(' ');
        m_FontTable[m_S.iFont] = (a == std::string::npos) ? std::string() : m_strFontName.substr(a, b - a + 1);
        m_strFontName.clear();
        }
      else m_strFontName += c;
      break;
    case DestColorTable:
      if (c == ';')
        {
        m_Colors.push_back(RGB(m_iRed, m_iGreen, m_iBlue));
        m_ColorAuto.push_back(!m_fColorSet);
        m_iRed = m_iGreen = m_iBlue = 0;
        m_fColorSet = false;
        }
      break;
    }
  }

void RtfReader::EndPara()
  {
  if (m_S.iDest != DestText) return;
  Para &p = m_Doc.Paras.back();
  if (p.strText.empty()) p.pf = m_S.pf;
  p.iEndFmt = Intern(m_pData, m_S.cf);
  Para n;
  n.iEndFmt = p.iEndFmt;
  n.pf = m_S.pf;
  m_Doc.Paras.push_back(n);
  }

void RtfReader::ControlWord(const std::string &w, bool fParam, int n)
  {
  RtfState &s = m_S;
  if (s.iDest == DestSkip) return;
  // Destinations
  if (w == "fonttbl") { s.iDest = DestFontTable; return; }
  if (w == "colortbl") { s.iDest = DestColorTable; m_iRed = m_iGreen = m_iBlue = 0; m_fColorSet = false; return; }
  static const char *const Skip[] = { "stylesheet", "info", "pict", "object", "header", "footer", "headerl", "headerr",
    "headerf", "footerl", "footerr", "footerf", "footnote", "field", "fldinst", "xe", "tc", "listtable", "listoverridetable",
    "revtbl", "rsidtbl", "generator", "themedata", "colorschememapping", "latentstyles", "datastore", "filetbl", "bkmkstart", "bkmkend" };
  for (const char *sz : Skip) if (w == sz) { s.iDest = DestSkip; return; }
  if (s.iDest == DestFontTable)
    {
    if (w == "f") { s.iFont = n; m_strFontName.clear(); }
    return;
    }
  if (s.iDest == DestColorTable)
    {
    if (w == "red") { m_iRed = n; m_fColorSet = true; }
    else if (w == "green") { m_iGreen = n; m_fColorSet = true; }
    else if (w == "blue") { m_iBlue = n; m_fColorSet = true; }
    return;
    }
  // Header
  if (w == "deff") { m_iDefFont = n; return; }
  if (w == "uc") { s.iUC = fParam ? n : 1; return; }
  // Text
  if (w == "par") { EndPara(); return; }
  if (w == "line") { PutChar('\n'); return; }   // shown as a line break within the paragraph
  if (w == "tab") { PutChar('\t'); return; }
  if (w == "emdash") { PutChar('\x97'); return; }
  if (w == "endash") { PutChar('\x96'); return; }
  if (w == "bullet") { PutChar('\x95'); return; }
  if (w == "lquote") { PutChar('\x91'); return; }
  if (w == "rquote") { PutChar('\x92'); return; }
  if (w == "ldblquote") { PutChar('\x93'); return; }
  if (w == "rdblquote") { PutChar('\x94'); return; }
  if (w == "u")
    {
    int u = n < 0 ? n + 65536 : n;
    PutChar(u < 256 ? (char)u : '?');
    m_iSkipChars = s.iUC;
    return;
    }
  // Character format
  bool fOn = !fParam || n != 0;
  if (w == "plain") { s.cf = PlainFmt(); return; }
  if (w == "b") { if (fOn) s.cf.dwEffects |= CFE_BOLD; else s.cf.dwEffects &= ~CFE_BOLD; return; }
  if (w == "i") { if (fOn) s.cf.dwEffects |= CFE_ITALIC; else s.cf.dwEffects &= ~CFE_ITALIC; return; }
  if (w == "ul" || w == "uld" || w == "uldb" || w == "ulw")
    { if (fOn) s.cf.dwEffects |= CFE_UNDERLINE; else s.cf.dwEffects &= ~CFE_UNDERLINE; return; }
  if (w == "ulnone") { s.cf.dwEffects &= ~CFE_UNDERLINE; return; }
  if (w == "strike") { if (fOn) s.cf.dwEffects |= CFE_STRIKEOUT; else s.cf.dwEffects &= ~CFE_STRIKEOUT; return; }
  if (w == "f")
    {
    auto it = m_FontTable.find(n);
    if (it != m_FontTable.end()) s.cf.strFace = it->second;
    return;
    }
  if (w == "fs") { if (fParam && n > 0) s.cf.yHeight = n * 10; return; }
  if (w == "cf")
    {
    if (n > 0 && n < (int)m_Colors.size() && !m_ColorAuto[n]) { s.cf.crColor = m_Colors[n]; s.cf.dwEffects &= ~CFE_AUTOCOLOR; }
    else if (n == 0 && !m_Colors.empty() && !m_ColorAuto[0]) { s.cf.crColor = m_Colors[0]; s.cf.dwEffects &= ~CFE_AUTOCOLOR; }
    else s.cf.dwEffects |= CFE_AUTOCOLOR;
    return;
    }
  // Paragraph format
  if (w == "pard") { s.pf = ParaFmt(); return; }
  if (w == "ql" || w == "qj") { s.pf.wAlignment = PFA_LEFT; return; }
  if (w == "qc") { s.pf.wAlignment = PFA_CENTER; return; }
  if (w == "qr") { s.pf.wAlignment = PFA_RIGHT; return; }
  if (w == "li") { s.pf.dxStartIndent = n; return; }
  if (w == "ri") { s.pf.dxRightIndent = n; return; }
  if (w == "fi") { s.pf.dxOffset = n; return; } // first line indent, relative to \li
  if (w == "tx") { s.pf.Tabs.push_back(n); return; }
  if (w == "sb") { s.pf.dySpaceBefore = n; return; }
  if (w == "sa") { s.pf.dySpaceAfter = n; return; }
  // anything else (\rtf \ansi \deftab \deflang \fswiss \fcharset ...) is ignored
  }

Doc RtfReader::Read(const std::string &str)
  {
  m_Doc = Doc();
  Para p0; p0.iEndFmt = Intern(m_pData, m_cfBase);
  m_Doc.Paras.push_back(p0);
  m_S.cf = m_cfBase;
  m_S.iDest = DestText;
  m_S.iFont = 0;
  m_S.iUC = 1;
  m_iRed = m_iGreen = m_iBlue = 0;
  m_fColorSet = false;
  m_iDefFont = 0;
  m_iSkipChars = 0;
  int iDepth = 0;
  size_t i = 0, n = str.size();
  while (i < n)
    {
    char c = str[i];
    if (c == '{')
      {
      m_Stack.push_back(m_S);
      iDepth++; i++;
      // "{\*\dest ...}": an ignorable destination
      if (i + 1 < n && str[i] == '\\' && str[i + 1] == '*') { m_S.iDest = DestSkip; i += 2; }
      continue;
      }
    if (c == '}')
      {
      if (!m_Stack.empty())
        {
        // A font name without its ';'
        if (m_S.iDest == DestFontTable && !m_strFontName.empty()) PutChar(';');
        m_S = m_Stack.back();
        m_Stack.pop_back();
        }
      i++;
      if (--iDepth <= 0) break; // the outer group closes
      continue;
      }
    if (c == '\\')
      {
      i++;
      if (i >= n) break;
      char d = str[i];
      if (isalpha((unsigned char)d))
        {
        size_t a = i;
        while (i < n && isalpha((unsigned char)str[i]) && i - a < 32) i++;
        std::string strWord = str.substr(a, i - a);
        bool fParam = false; int iParam = 0, iSign = 1;
        if (i < n && str[i] == '-' && i + 1 < n && isdigit((unsigned char)str[i + 1])) { iSign = -1; i++; }
        while (i < n && isdigit((unsigned char)str[i])) { fParam = true; iParam = iParam * 10 + (str[i] - '0'); if (iParam > 100000000) iParam = 100000000; i++; }
        iParam *= iSign;
        if (i < n && str[i] == ' ') i++;
        // \bin: skip binary data
        if (strWord == "bin" && fParam) { i += std::max(iParam, 0); continue; }
        if (m_iSkipChars > 0 && m_S.iDest == DestText) m_iSkipChars = 0;
        ControlWord(strWord, fParam, iParam);
        continue;
        }
      i++;
      switch (d)
        {
        case '\'':
          {
          int v = 0, k = 0;
          while (k < 2 && i < n && isxdigit((unsigned char)str[i]))
            { char h = (char)tolower((unsigned char)str[i]); v = v * 16 + (isdigit((unsigned char)h) ? h - '0' : h - 'a' + 10); i++; k++; }
          PutChar((char)v);
          break;
          }
        case '\\': case '{': case '}': PutChar(d); break;
        case '~': PutChar('\xa0'); break;
        case '_': PutChar('-'); break;
        case '-': break; // optional hyphen
        case '*': m_S.iDest = DestSkip; break;
        case '\r': case '\n': EndPara(); break; // "\<newline>" = \par
        case '\t': PutChar('\t'); break;
        default: break;
        }
      continue;
      }
    if (c == '\r' || c == '\n' || c == 0) { i++; continue; }
    PutChar(c);
    i++;
    }
  return m_Doc;
  }

//==================================================================================
// Fonts and layout
//==================================================================================

int TwipsToPx(LONG tw) { return (int)((tw * 96 + (tw >= 0 ? 720 : -720)) / 1440); }

HFONT FontFor(RichEditData *pData, int iFmt)
  {
  const CharFmt &cf = pData->Fmts[std::max(0, std::min(iFmt, (int)pData->Fmts.size() - 1))];
  char szKey[160];
  snprintf(szKey, sizeof(szKey), "%ld|%lx|%s", (long)cf.yHeight, (unsigned long)(cf.dwEffects & 0xf), cf.strFace.c_str());
  auto it = pData->Fonts.find(szKey);
  if (it != pData->Fonts.end()) return it->second;
  LOGFONT lf;
  memset(&lf, 0, sizeof(lf));
  lf.lfHeight = -TwipsToPx(cf.yHeight);
  if (!lf.lfHeight) lf.lfHeight = -1;
  lf.lfWeight = (cf.dwEffects & CFE_BOLD) ? FW_BOLD : FW_NORMAL;
  lf.lfItalic = (cf.dwEffects & CFE_ITALIC) ? 1 : 0;
  lf.lfUnderline = (cf.dwEffects & CFE_UNDERLINE) ? 1 : 0;
  lf.lfStrikeOut = (cf.dwEffects & CFE_STRIKEOUT) ? 1 : 0;
  lf.lfCharSet = ANSI_CHARSET;
  lstrcpyn(lf.lfFaceName, cf.strFace.c_str(), LF_FACESIZE);
  HFONT hFont = CreateFontIndirect(&lf);
  pData->Fonts[szKey] = hFont;
  return hFont;
  }

RECT FormatRect(HWND hWnd, RichEditData *pData)
  {
  if (pData->fRectSet) return pData->rcFormat;
  RECT rc;
  GetClientRect(hWnd, &rc);
  rc.left += 1; rc.top += 1; rc.right -= 1;
  if (rc.right < rc.left) rc.right = rc.left;
  return rc;
  }

int CharWidth(AfxFont *pFont, char c) { return AfxFontCharWidth(pFont, (BYTE)c); }

void Layout(HWND hWnd, RichEditData *pData)
  {
  RECT rc = FormatRect(hWnd, pData);
  int iWdt = rc.right - rc.left;
  BOOL fWrap = (GetWindowLong(hWnd, GWL_STYLE) & ES_MULTILINE) || !(GetWindowLong(hWnd, GWL_STYLE) & ES_AUTOHSCROLL);
  pData->Lines.clear();
  int y = 0;
  for (size_t ip = 0; ip < pData->D.Paras.size(); ip++)
    {
    const Para &p = pData->D.Paras[ip];
    int iIndent = TwipsToPx(p.pf.dxStartIndent), iRight = TwipsToPx(p.pf.dxRightIndent), iOffset = TwipsToPx(p.pf.dxOffset);
    // RTF \fi is relative to \li for the first line: StartIndent + fi, the others StartIndent
    int iFirstX = iIndent + iOffset, iRestX = iIndent;
    y += TwipsToPx(p.pf.dySpaceBefore);
    int n = (int)p.strText.size();
    int iPos = 0;
    bool fFirst = true;
    do
      {
      Line L;
      L.iPara = (int)ip;
      L.iStart = iPos;
      int x0 = std::max(0, fFirst ? iFirstX : iRestX);
      int iMax = std::max(iWdt - iRight, x0 + 1);
      std::vector<int> X;
      int x = x0, iBreak = -1, k = iPos;
      int iEnd = n;
      for (; k < n; k++)
        {
        char c = p.strText[k];
        if (c == '\n') { X.push_back(x); iEnd = k + 1; break; }
        AfxFont *pFont = AfxFontFromHandle(FontFor(pData, p.Fmt[k]));
        int w;
        if (c == '\t')
          {
          // The next tab stop (\tx, else every half inch) from the left edge
          int iNext = -1;
          for (LONG t : p.pf.Tabs) { int tx = TwipsToPx(t); if (tx > x) { iNext = tx; break; } }
          if (iNext < 0) { int iStep = 48; iNext = (x / iStep + 1) * iStep; }
          w = iNext - x;
          }
        else w = CharWidth(pFont, c);
        if (fWrap && x + w > iMax && c != ' ' && k > iPos)
          {
          // Wrap after the last space (or hyphen), else within the word
          if (iBreak >= 0) iEnd = iBreak + 1; else iEnd = k;
          break;
          }
        X.push_back(x);
        if (c == ' ' || c == '-') iBreak = k;
        x += w;
        }
      if (k >= n) iEnd = n;
      // The end position: the start of the first character not on the line
      int xEnd = (iEnd - iPos < (int)X.size()) ? X[iEnd - iPos] : x;
      if (iEnd > iPos && p.strText[iEnd - 1] == '\n') xEnd = X[iEnd - 1 - iPos];
      X.resize(iEnd - iPos);
      X.push_back(xEnd);
      L.iEnd = iEnd;
      // Height: the largest font in the line (the paragraph mark's for an empty line)
      int iHgt = 0, iAsc = 0;
      if (iEnd == iPos)
        {
        AfxFont *pFont = AfxFontFromHandle(FontFor(pData, p.iEndFmt));
        iHgt = pFont->iHeight; iAsc = pFont->iAscent;
        }
      for (int j = iPos; j < iEnd; j++)
        {
        AfxFont *pFont = AfxFontFromHandle(FontFor(pData, p.Fmt[j]));
        iAsc = std::max(iAsc, pFont->iAscent);
        iHgt = std::max(iHgt, pFont->iHeight - pFont->iAscent);
        }
      if (iEnd > iPos) iHgt += iAsc;
      // Alignment (trailing spaces do not count)
      int iVisEnd = iEnd;
      while (iVisEnd > iPos && (p.strText[iVisEnd - 1] == ' ' || p.strText[iVisEnd - 1] == '\n')) iVisEnd--;
      int iLineWdt = X[iVisEnd - iPos] - x0;
      int iShift = 0;
      if (p.pf.wAlignment == PFA_CENTER) iShift = (iMax - x0 - iLineWdt) / 2;
      else if (p.pf.wAlignment == PFA_RIGHT) iShift = iMax - x0 - iLineWdt;
      iShift = std::max(iShift, 0);
      for (int &xx : X) xx += iShift + rc.left;
      L.X = X;
      L.y = y; L.iHgt = iHgt; L.iAscent = iAsc;
      y += iHgt;
      pData->Lines.push_back(L);
      iPos = iEnd;
      fFirst = false;
      }
    while (iPos < n);
    y += TwipsToPx(p.pf.dySpaceAfter);
    }
  pData->iTotalHgt = y;
  pData->iLayoutWdt = iWdt;
  pData->fLayoutValid = TRUE;
  }

int ViewHgt(HWND hWnd, RichEditData *pData)
  {
  RECT rc = FormatRect(hWnd, pData);
  return std::max(1, (int)(rc.bottom - rc.top));
  }

void ClampScroll(HWND hWnd, RichEditData *pData)
  {
  int iMax = std::max(0, pData->iTotalHgt - ViewHgt(hWnd, pData));
  pData->iScrollY = std::max(0, std::min(pData->iScrollY, iMax));
  }

// Lays out the text and sets the scroll bar; repeats when the bar changes the width
void Update(HWND hWnd, RichEditData *pData)
  {
  if (pData->fInUpdate) { pData->fLayoutValid = FALSE; return; }
  pData->fInUpdate = TRUE;
  DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
  for (int iPass = 0; iPass < 3; iPass++)
    {
    Layout(hWnd, pData);
    ClampScroll(hWnd, pData);
    if (!(dwStyle & (WS_VSCROLL | ES_AUTOVSCROLL))) break;
    RECT rcBefore; GetClientRect(hWnd, &rcBefore);
    SCROLLINFO si;
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS | ((dwStyle & ES_DISABLENOSCROLL) ? SIF_DISABLENOSCROLL : 0);
    si.nMin = 0;
    si.nMax = std::max(pData->iTotalHgt - 1, 0);
    si.nPage = ViewHgt(hWnd, pData);
    si.nPos = pData->iScrollY;
    if (dwStyle & WS_VSCROLL || dwStyle & ES_AUTOVSCROLL) SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
    RECT rcAfter; GetClientRect(hWnd, &rcAfter);
    if (rcAfter.right == rcBefore.right && pData->fLayoutValid) break;
    pData->fLayoutValid = FALSE;
    }
  if (!pData->fLayoutValid) Layout(hWnd, pData);
  ClampScroll(hWnd, pData);
  pData->fInUpdate = FALSE;
  }

void EnsureLayout(HWND hWnd, RichEditData *pData)
  {
  RECT rc = FormatRect(hWnd, pData);
  if (!pData->fLayoutValid || pData->iLayoutWdt != rc.right - rc.left) Update(hWnd, pData);
  }

void Redraw(HWND hWnd, RichEditData *pData)
  {
  if (pData->fRedraw) InvalidateRect(hWnd, NULL, TRUE);
  }

void Changed(HWND hWnd, RichEditData *pData)
  {
  pData->fLayoutValid = FALSE;
  if (pData->fRedraw) Update(hWnd, pData);
  Redraw(hWnd, pData);
  }

int LineOfCp(HWND hWnd, RichEditData *pData, LONG cp)
  {
  EnsureLayout(hWnd, pData);
  int iPara, iOff;
  CpToPos(pData->D, cp, iPara, iOff);
  for (size_t i = 0; i < pData->Lines.size(); i++)
    {
    const Line &L = pData->Lines[i];
    if (L.iPara != iPara) continue;
    bool fLastOfPara = i + 1 == pData->Lines.size() || pData->Lines[i + 1].iPara != iPara;
    if (iOff < L.iEnd || fLastOfPara) return (int)i;
    }
  return 0;
  }

LONG LineStartCp(RichEditData *pData, int iLine)
  {
  if (iLine < 0 || iLine >= (int)pData->Lines.size()) return -1;
  const Line &L = pData->Lines[iLine];
  return PosToCp(pData->D, L.iPara, L.iStart);
  }

int LineLen(RichEditData *pData, int iLine)
  {
  const Line &L = pData->Lines[iLine];
  int n = L.iEnd - L.iStart;
  if (n > 0 && pData->D.Paras[L.iPara].strText[L.iEnd - 1] == '\n') n--;
  return n;
  }

LONG CpFromPoint(HWND hWnd, RichEditData *pData, POINT pt)
  {
  EnsureLayout(hWnd, pData);
  if (pData->Lines.empty()) return 0;
  RECT rc = FormatRect(hWnd, pData);
  int y = pt.y - rc.top + pData->iScrollY;
  int iLine = (int)pData->Lines.size() - 1;
  for (size_t i = 0; i < pData->Lines.size(); i++)
    if (y < pData->Lines[i].y + pData->Lines[i].iHgt) { iLine = (int)i; break; }
  const Line &L = pData->Lines[iLine];
  int iOff = L.iStart;
  int n = LineLen(pData, iLine);
  for (int k = 0; k < n; k++)
    {
    int xm = (L.X[k] + L.X[k + 1]) / 2;
    if (pt.x >= xm) iOff = L.iStart + k + 1;
    }
  // A wrapped line's end is the start of the next line
  if (iOff == L.iEnd && iLine + 1 < (int)pData->Lines.size() && pData->Lines[iLine + 1].iPara == L.iPara && iOff > L.iStart) iOff--;
  return PosToCp(pData->D, L.iPara, iOff);
  }

//==================================================================================
// Painting
//==================================================================================

COLORREF TextColor(const CharFmt &cf)
  {
  return (cf.dwEffects & CFE_AUTOCOLOR) ? GetSysColor(COLOR_WINDOWTEXT) : cf.crColor;
  }

COLORREF BkColor(RichEditData *pData)
  {
  return pData->fBkSys ? GetSysColor(COLOR_WINDOW) : pData->crBk;
  }

void Paint(HWND hWnd, HDC hDC, RichEditData *pData)
  {
  EnsureLayout(hWnd, pData);
  RECT rcClient, rc = FormatRect(hWnd, pData);
  GetClientRect(hWnd, &rcClient);
  int iSaved = SaveDC(hDC);
  IntersectClipRect(hDC, rcClient.left, rcClient.top, rcClient.right, rcClient.bottom);
  SetBkMode(hDC, TRANSPARENT);
  LONG cpSelMin = std::min(pData->cpMin, pData->cpMax), cpSelMax = std::max(pData->cpMin, pData->cpMax);
  BOOL fShowSel = !pData->fHideSel && (pData->fFocus || (GetWindowLong(hWnd, GWL_STYLE) & ES_NOHIDESEL)) && cpSelMin < cpSelMax;
  HBRUSH hbrSel = GetSysColorBrush(COLOR_HIGHLIGHT);
  for (const Line &L : pData->Lines)
    {
    int y = rc.top + L.y - pData->iScrollY;
    if (y + L.iHgt <= rcClient.top) continue;
    if (y >= rcClient.bottom) break;
    const Para &p = pData->D.Paras[L.iPara];
    LONG cpLine = PosToCp(pData->D, L.iPara, 0);
    // Runs of one format and selection state, split at tabs and line breaks
    int k = L.iStart;
    while (k < L.iEnd)
      {
      char c = p.strText[k];
      bool fSel = fShowSel && cpLine + k >= cpSelMin && cpLine + k < cpSelMax;
      if (c == '\t' || c == '\n')
        {
        if (fSel) { RECT r = AfxRect(L.X[k - L.iStart], y, L.X[k - L.iStart + 1], y + L.iHgt); FillRect(hDC, &r, hbrSel); }
        k++;
        continue;
        }
      int iFmt = p.Fmt[k];
      int e = k + 1;
      while (e < L.iEnd && p.Fmt[e] == iFmt && p.strText[e] != '\t' && p.strText[e] != '\n'
             && (fShowSel ? ((cpLine + e >= cpSelMin && cpLine + e < cpSelMax) == fSel) : true)) e++;
      HFONT hFont = FontFor(pData, iFmt);
      AfxFont *pFont = AfxFontFromHandle(hFont);
      int x = L.X[k - L.iStart];
      if (fSel)
        {
        RECT r = AfxRect(x, y, L.X[e - L.iStart], y + L.iHgt);
        FillRect(hDC, &r, hbrSel);
        }
      SelectObject(hDC, hFont);
      SetTextColor(hDC, fSel ? GetSysColor(COLOR_HIGHLIGHTTEXT) : TextColor(pData->Fmts[iFmt]));
      TextOut(hDC, x, y + L.iAscent - pFont->iAscent, p.strText.c_str() + k, e - k);
      k = e;
      }
    }
  // The caret of an editable control
  if (pData->fFocus && cpSelMin == cpSelMax && !(GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY) && !pData->Lines.empty())
    {
    int iLine = LineOfCp(hWnd, pData, pData->cpMax);
    const Line &L = pData->Lines[iLine];
    int iPara, iOff;
    CpToPos(pData->D, pData->cpMax, iPara, iOff);
    int ix = std::max(0, std::min(iOff - L.iStart, (int)L.X.size() - 1));
    int y = rc.top + L.y - pData->iScrollY;
    RECT r = AfxRect(L.X[ix], y, L.X[ix] + 1, y + L.iHgt);
    InvertRect(hDC, &r);
    }
  RestoreDC(hDC, iSaved);
  }

//==================================================================================
// Operations
//==================================================================================

void ScrollTo(HWND hWnd, RichEditData *pData, int y)
  {
  EnsureLayout(hWnd, pData);
  int iOld = pData->iScrollY;
  pData->iScrollY = y;
  ClampScroll(hWnd, pData);
  if (pData->iScrollY == iOld) return;
  SCROLLINFO si;
  si.cbSize = sizeof(si); si.fMask = SIF_POS; si.nPos = pData->iScrollY;
  if (GetWindowLong(hWnd, GWL_STYLE) & WS_VSCROLL) SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
  Redraw(hWnd, pData);
  }

int FirstVisibleLine(HWND hWnd, RichEditData *pData)
  {
  EnsureLayout(hWnd, pData);
  for (size_t i = 0; i < pData->Lines.size(); i++)
    if (pData->Lines[i].y + pData->Lines[i].iHgt > pData->iScrollY) return (int)i;
  return 0;
  }

void ScrollLines(HWND hWnd, RichEditData *pData, int iLines)
  {
  EnsureLayout(hWnd, pData);
  if (pData->Lines.empty()) return;
  int iLine = std::max(0, std::min(FirstVisibleLine(hWnd, pData) + iLines, (int)pData->Lines.size() - 1));
  ScrollTo(hWnd, pData, pData->Lines[iLine].y);
  }

void ScrollIntoView(HWND hWnd, RichEditData *pData, LONG cp)
  {
  EnsureLayout(hWnd, pData);
  if (pData->Lines.empty()) return;
  const Line &L = pData->Lines[LineOfCp(hWnd, pData, cp)];
  int h = ViewHgt(hWnd, pData);
  if (L.y < pData->iScrollY) ScrollTo(hWnd, pData, L.y);
  else if (L.y + L.iHgt > pData->iScrollY + h) ScrollTo(hWnd, pData, L.y + L.iHgt - h);
  }

WORD SelType(RichEditData *pData)
  {
  LONG n = std::abs(pData->cpMax - pData->cpMin);
  return n == 0 ? SelEmpty : (n == 1 ? SelText : (SelText | SelMultiChar));
  }

void NotifySel(HWND hWnd, RichEditData *pData)
  {
  if (!(pData->dwEventMask & ENM_SELCHANGE)) return;
  RE_SELCHANGE sc;
  sc.chrg.cpMin = std::min(pData->cpMin, pData->cpMax);
  sc.chrg.cpMax = std::max(pData->cpMin, pData->cpMax);
  sc.seltyp = SelType(pData);
  AfxSendNotify(hWnd, EN_SELCHANGE, &sc.nmhdr);
  }

void NotifyChange(HWND hWnd, RichEditData *pData)
  {
  pData->fModified = TRUE;
  if (pData->dwEventMask & ENM_CHANGE) AfxSendCommand(hWnd, EN_CHANGE);
  }

void SetSel(HWND hWnd, RichEditData *pData, LONG cpMin, LONG cpMax)
  {
  LONG n = TextLength(pData->D);
  if (cpMin < 0) { cpMin = cpMax = std::max(pData->cpMin, pData->cpMax); }        // -1: deselect
  else if (cpMax < 0 || cpMax > n) cpMax = n;                                      // to the end
  cpMin = std::max<LONG>(0, std::min(cpMin, n));
  cpMax = std::max<LONG>(0, std::min(cpMax, n));
  if (cpMin == pData->cpMin && cpMax == pData->cpMax) return;
  pData->cpMin = cpMin; pData->cpMax = cpMax;
  pData->iInsertFmt = -1;
  Redraw(hWnd, pData);
  NotifySel(hWnd, pData);
  }

int SelFmt(RichEditData *pData)
  {
  if (pData->iInsertFmt >= 0) return pData->iInsertFmt;
  int iPara, iOff;
  CpToPos(pData->D, std::min(pData->cpMin, pData->cpMax), iPara, iOff);
  const Para &p = pData->D.Paras[iPara];
  if (pData->cpMin == pData->cpMax && iOff > 0) return p.Fmt[iOff - 1];     // the format typed text gets
  if (iOff < (int)p.Fmt.size()) return p.Fmt[iOff];
  return p.iEndFmt;
  }

CharFmt MergeFmt(const CharFmt &cfOld, const CHARFORMAT &cf)
  {
  CharFmt r = cfOld;
  static const DWORD Flags[] = { CFM_BOLD, CFM_ITALIC, CFM_UNDERLINE, CFM_STRIKEOUT, CFM_PROTECTED };
  for (DWORD f : Flags)
    if (cf.dwMask & f) r.dwEffects = (r.dwEffects & ~f) | (cf.dwEffects & f);
  if (cf.dwMask & CFM_COLOR)
    {
    r.dwEffects = (r.dwEffects & ~CFE_AUTOCOLOR) | (cf.dwEffects & CFE_AUTOCOLOR);
    r.crColor = cf.crTextColor;
    }
  if ((cf.dwMask & CFM_SIZE) && cf.yHeight > 0) r.yHeight = cf.yHeight;
  if (cf.dwMask & CFM_FACE) r.strFace = std::string(cf.szFaceName, strnlen(cf.szFaceName, LF_FACESIZE));
  return r;
  }

void FmtToCharFormat(const CharFmt &f, CHARFORMAT *pcf)
  {
  UINT cbSize = pcf->cbSize;
  memset(pcf, 0, std::min<size_t>(cbSize ? cbSize : sizeof(CHARFORMAT), sizeof(CHARFORMAT)));
  pcf->cbSize = cbSize;
  pcf->dwMask = CFM_BOLD | CFM_ITALIC | CFM_UNDERLINE | CFM_STRIKEOUT | CFM_PROTECTED | CFM_SIZE | CFM_COLOR | CFM_FACE | CFM_OFFSET | CFM_CHARSET;
  pcf->dwEffects = f.dwEffects;
  pcf->yHeight = f.yHeight;
  pcf->crTextColor = f.crColor;
  pcf->bCharSet = ANSI_CHARSET;
  pcf->bPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
  lstrcpyn(pcf->szFaceName, f.strFace.c_str(), LF_FACESIZE);
  }

// Applies a CHARFORMAT to the characters [cpMin,cpMax) and the paragraph marks inside
void ApplyCharFormat(RichEditData *pData, LONG cpMin, LONG cpMax, const CHARFORMAT &cf)
  {
  int p1, o1, p2, o2;
  CpToPos(pData->D, cpMin, p1, o1);
  CpToPos(pData->D, cpMax, p2, o2);
  LONG cpEnd = TextLength(pData->D);
  for (int ip = p1; ip <= p2; ip++)
    {
    Para &p = pData->D.Paras[ip];
    int a = (ip == p1) ? o1 : 0, b = (ip == p2) ? o2 : (int)p.strText.size();
    for (int k = a; k < b; k++) p.Fmt[k] = Intern(pData, MergeFmt(pData->Fmts[p.Fmt[k]], cf));
    // the mark at the paragraph's end is inside, or the paragraph is the last one and all of it is selected
    if (ip < p2 || (cpMax >= cpEnd && b == (int)p.strText.size()))
      p.iEndFmt = Intern(pData, MergeFmt(pData->Fmts[p.iEndFmt], cf));
    }
  }

void ReplaceSel(HWND hWnd, RichEditData *pData, const Doc &Ins)
  {
  LONG a = std::min(pData->cpMin, pData->cpMax), b = std::max(pData->cpMin, pData->cpMax);
  DeleteRange(pData->D, a, b);
  LONG cp = InsertDoc(pData->D, a, Ins);
  pData->cpMin = pData->cpMax = cp;
  pData->iInsertFmt = -1;
  Changed(hWnd, pData);
  }

void ReplaceAll(HWND hWnd, RichEditData *pData, const Doc &New)
  {
  pData->D = New;
  if (pData->D.Paras.empty()) { Para p; p.iEndFmt = pData->iDefFmt; pData->D.Paras.push_back(p); }
  pData->cpMin = pData->cpMax = 0;
  pData->iScrollY = 0;
  pData->iInsertFmt = -1;
  Changed(hWnd, pData);
  }

//==================================================================================
// Streams
//==================================================================================

LRESULT StreamIn(HWND hWnd, RichEditData *pData, UINT nFormat, EDITSTREAM *pes)
  {
  if (!pes || !pes->pfnCallback) return 0;
  std::string strData;
  BYTE Buf[4096];
  int iDepth = 0;
  bool fStarted = false, fDone = false, fEscape = false;
  BOOL fRTF = (nFormat & 0xff) == SF_RTF || (nFormat & 0xff) == SF_RTFNOOBJS;
  pes->dwError = 0;
  while (!fDone && strData.size() < 16 * 1024 * 1024)
    {
    LONG cb = 0;
    DWORD dwErr = pes->pfnCallback(pes->dwCookie, Buf, (LONG)sizeof(Buf), &cb);
    if (dwErr) { pes->dwError = dwErr; break; }
    if (cb <= 0) break;
    cb = std::min<LONG>(cb, (LONG)sizeof(Buf));
    if (fRTF)
      {
      // Stop at the end of the outer group
      for (LONG i = 0; i < cb; i++)
        {
        BYTE c = Buf[i];
        if (fEscape) { fEscape = false; continue; }
        if (c == '\\') { fEscape = true; continue; }
        if (c == '{') { iDepth++; fStarted = true; }
        else if (c == '}' && --iDepth <= 0 && fStarted) { strData.append((const char*)Buf, i + 1); fDone = true; break; }
        }
      if (fDone) break;
      }
    strData.append((const char*)Buf, cb);
    // A short read is the end: the app's callbacks start over after it
    if (cb < (LONG)sizeof(Buf)) break;
    }
  Doc New;
  CharFmt cfBase = pData->Fmts[(nFormat & SFF_SELECTION) ? SelFmt(pData) : pData->iDefFmt];
  if (fRTF && strData.compare(0, 5, "{\\rtf") == 0)
    {
    RtfReader Reader(pData, cfBase);
    New = Reader.Read(strData);
    }
  else
    New = TextToDoc(strData.data(), strData.size(), Intern(pData, cfBase), ParaFmt());
  if (nFormat & SFF_SELECTION) ReplaceSel(hWnd, pData, New);
  else ReplaceAll(hWnd, pData, New);
  return TextLength(New);
  }

std::string RtfEscape(const std::string &str)
  {
  std::string r;
  for (unsigned char c : str)
    {
    if (c == '\\' || c == '{' || c == '}') { r += '\\'; r += (char)c; }
    else if (c == '\t') r += "\\tab ";
    else if (c == '\n') r += "\\line ";
    else if (c >= 0x80 || c < 0x20) { char sz[8]; snprintf(sz, sizeof(sz), "\\'%02x", c); r += sz; }
    else r += (char)c;
    }
  return r;
  }

LRESULT StreamOut(HWND hWnd, RichEditData *pData, UINT nFormat, EDITSTREAM *pes)
  {
  if (!pes || !pes->pfnCallback) return 0;
  LONG a = 0, b = TextLength(pData->D);
  if (nFormat & SFF_SELECTION) { a = std::min(pData->cpMin, pData->cpMax); b = std::max(pData->cpMin, pData->cpMax); }
  std::string strOut;
  LONG nChars = b - a;
  if ((nFormat & 0xff) == SF_TEXT) strOut = GetText(pData->D, a, b);
  else
    {
    // A minimal RTF: font and colour tables, the character formats per run
    std::vector<std::string> Faces;
    std::vector<COLORREF> Colors;
    auto FaceIndex = [&](const std::string &s) { for (size_t i = 0; i < Faces.size(); i++) if (Faces[i] == s) return (int)i; Faces.push_back(s); return (int)Faces.size() - 1; };
    auto ColorIndex = [&](COLORREF c) { for (size_t i = 0; i < Colors.size(); i++) if (Colors[i] == c) return (int)i + 1; Colors.push_back(c); return (int)Colors.size(); };
    std::string strBody;
    int p1, o1, p2, o2;
    CpToPos(pData->D, a, p1, o1);
    CpToPos(pData->D, b, p2, o2);
    for (int ip = p1; ip <= p2; ip++)
      {
      const Para &p = pData->D.Paras[ip];
      strBody += "\\pard";
      if (p.pf.wAlignment == PFA_CENTER) strBody += "\\qc"; else if (p.pf.wAlignment == PFA_RIGHT) strBody += "\\qr";
      if (p.pf.dxStartIndent) strBody += "\\li" + std::to_string(p.pf.dxStartIndent);
      if (p.pf.dxOffset) strBody += "\\fi" + std::to_string(p.pf.dxOffset);
      strBody += " ";
      int s = (ip == p1) ? o1 : 0, e = (ip == p2) ? o2 : (int)p.strText.size();
      int k = s;
      while (k < e)
        {
        int f = p.Fmt[k], j = k;
        while (j < e && p.Fmt[j] == f) j++;
        const CharFmt &cf = pData->Fmts[f];
        strBody += "\\plain\\f" + std::to_string(FaceIndex(cf.strFace)) + "\\fs" + std::to_string(cf.yHeight / 10);
        if (cf.dwEffects & CFE_BOLD) strBody += "\\b";
        if (cf.dwEffects & CFE_ITALIC) strBody += "\\i";
        if (cf.dwEffects & CFE_UNDERLINE) strBody += "\\ul";
        if (cf.dwEffects & CFE_STRIKEOUT) strBody += "\\strike";
        if (!(cf.dwEffects & CFE_AUTOCOLOR)) strBody += "\\cf" + std::to_string(ColorIndex(cf.crColor));
        strBody += " " + RtfEscape(p.strText.substr(k, j - k));
        k = j;
        }
      if (ip < p2) strBody += "\\par\r\n";
      }
    strOut = "{\\rtf1\\ansi\\deff0{\\fonttbl";
    if (Faces.empty()) Faces.push_back("MS Sans Serif");
    for (size_t i = 0; i < Faces.size(); i++) strOut += "{\\f" + std::to_string(i) + "\\fswiss " + Faces[i] + ";}";
    strOut += "}\r\n{\\colortbl ;";
    for (COLORREF c : Colors)
      strOut += "\\red" + std::to_string(GetRValue(c)) + "\\green" + std::to_string(GetGValue(c)) + "\\blue" + std::to_string(GetBValue(c)) + ";";
    strOut += "}\r\n" + strBody + "\r\n}\r\n";
    }
  pes->dwError = 0;
  size_t iPos = 0;
  while (iPos < strOut.size())
    {
    LONG cb = (LONG)std::min<size_t>(4096, strOut.size() - iPos), cbDone = 0;
    DWORD dwErr = pes->pfnCallback(pes->dwCookie, (LPBYTE)strOut.data() + iPos, cb, &cbDone);
    if (dwErr) { pes->dwError = dwErr; break; }
    if (cbDone <= 0) break;
    iPos += cbDone;
    }
  return nChars;
  }

//==================================================================================
// Keyboard
//==================================================================================

void KeyDown(HWND hWnd, RichEditData *pData, UINT nKey)
  {
  BOOL fReadOnly = (GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY) != 0;
  int h = ViewHgt(hWnd, pData);
  if (fReadOnly)
    {
    switch (nKey)
      {
      case VK_UP: ScrollLines(hWnd, pData, -1); break;
      case VK_DOWN: ScrollLines(hWnd, pData, 1); break;
      case VK_PRIOR: ScrollTo(hWnd, pData, pData->iScrollY - h); break;
      case VK_NEXT: ScrollTo(hWnd, pData, pData->iScrollY + h); break;
      case VK_HOME: ScrollTo(hWnd, pData, 0); break;
      case VK_END: ScrollTo(hWnd, pData, pData->iTotalHgt); break;
      }
    return;
    }
  LONG n = TextLength(pData->D), cp = pData->cpMax;
  switch (nKey)
    {
    case VK_LEFT: cp = std::max<LONG>(0, std::min(pData->cpMin, pData->cpMax) - (pData->cpMin == pData->cpMax ? 1 : 0));
      { std::string s = GetText(pData->D, cp, cp + 2); if (s == "\r\n" && cp > 0 && pData->cpMin == pData->cpMax) {} }
      SetSel(hWnd, pData, cp, cp); break;
    case VK_RIGHT: cp = std::min<LONG>(n, std::max(pData->cpMin, pData->cpMax) + (pData->cpMin == pData->cpMax ? 1 : 0));
      if (GetText(pData->D, cp - 1, cp + 1) == "\r\n") cp++;
      SetSel(hWnd, pData, cp, cp); break;
    case VK_HOME: { int iLine = LineOfCp(hWnd, pData, cp); cp = LineStartCp(pData, iLine); SetSel(hWnd, pData, cp, cp); break; }
    case VK_END: { int iLine = LineOfCp(hWnd, pData, cp); cp = LineStartCp(pData, iLine) + LineLen(pData, iLine); SetSel(hWnd, pData, cp, cp); break; }
    case VK_UP: case VK_DOWN:
      {
      EnsureLayout(hWnd, pData);
      int iLine = LineOfCp(hWnd, pData, cp) + (nKey == VK_UP ? -1 : 1);
      if (iLine < 0 || iLine >= (int)pData->Lines.size()) break;
      int iPara, iOff; CpToPos(pData->D, cp, iPara, iOff);
      const Line &Cur = pData->Lines[LineOfCp(hWnd, pData, cp)];
      int x = Cur.X[std::max(0, std::min(iOff - Cur.iStart, (int)Cur.X.size() - 1))];
      RECT rc = FormatRect(hWnd, pData);
      POINT pt = { x, rc.top + pData->Lines[iLine].y - pData->iScrollY };
      cp = CpFromPoint(hWnd, pData, pt);
      SetSel(hWnd, pData, cp, cp);
      break;
      }
    case VK_DELETE: case VK_BACK:
      {
      LONG a = std::min(pData->cpMin, pData->cpMax), b = std::max(pData->cpMin, pData->cpMax);
      if (a == b)
        {
        if (nKey == VK_BACK) { if (a == 0) return; a--; if (a > 0 && GetText(pData->D, a - 1, a + 1) == "\r\n") a--; }
        else { if (b >= n) return; b++; if (GetText(pData->D, b - 1, b + 1) == "\r\n") b++; }
        }
      pData->cpMin = a; pData->cpMax = b;
      ReplaceSel(hWnd, pData, Doc());
      NotifyChange(hWnd, pData);
      break;
      }
    default: return;
    }
  ScrollIntoView(hWnd, pData, pData->cpMax);
  }

void Char(HWND hWnd, RichEditData *pData, UINT nChar)
  {
  if (GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY) { MessageBeep(0); return; }
  if (nChar == '\b' || nChar == 27 || (nChar < 32 && nChar != '\r' && nChar != '\t')) return;
  if (nChar == '\r' && !(GetWindowLong(hWnd, GWL_STYLE) & ES_MULTILINE)) return;
  LONG lSel = std::abs(pData->cpMax - pData->cpMin);
  if (TextLength(pData->D) - lSel >= pData->lLimit) { MessageBeep(0); return; }
  char c = (char)nChar;
  int iFmt = SelFmt(pData);
  int iPara, iOff; CpToPos(pData->D, std::min(pData->cpMin, pData->cpMax), iPara, iOff);
  Doc Ins = TextToDoc(&c, 1, iFmt, pData->D.Paras[iPara].pf);
  ReplaceSel(hWnd, pData, Ins);
  NotifyChange(hWnd, pData);
  ScrollIntoView(hWnd, pData, pData->cpMax);
  }

} // namespace

//==================================================================================
// The window procedure
//==================================================================================

LRESULT CALLBACK AfxRichEditProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  RichEditData *pData = GetData(hWnd);
  switch (nMsg)
    {
    case WM_NCCREATE:
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_CREATE:
      {
      const CREATESTRUCT *pcs = (const CREATESTRUCT*)lParam;
      if (pcs && pcs->lpszName && *pcs->lpszName)
        ReplaceAll(hWnd, pData, TextToDoc(pcs->lpszName, strlen(pcs->lpszName), pData->iDefFmt, ParaFmt()));
      return 0;
      }
    case WM_NCDESTROY:
      FreeData(hWnd, pData);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_SIZE:
      pData->fLayoutValid = FALSE;
      if (!pData->fInUpdate) { Update(hWnd, pData); Redraw(hWnd, pData); }
      return 0;
    case WM_SETFONT:
      {
      // The default format, applied to the whole text (RichEdit 1.0)
      AfxFont *pFont = AfxFontFromHandle((HFONT)wParam);
      CHARFORMAT cf;
      memset(&cf, 0, sizeof(cf));
      cf.cbSize = sizeof(cf);
      cf.dwMask = CFM_BOLD | CFM_ITALIC | CFM_UNDERLINE | CFM_STRIKEOUT | CFM_SIZE | CFM_FACE | CFM_COLOR;
      cf.dwEffects = CFE_AUTOCOLOR | (pFont->lf.lfWeight >= FW_SEMIBOLD ? CFE_BOLD : 0) | (pFont->lf.lfItalic ? CFE_ITALIC : 0)
                   | (pFont->lf.lfUnderline ? CFE_UNDERLINE : 0) | (pFont->lf.lfStrikeOut ? CFE_STRIKEOUT : 0);
      LONG lHgt = pFont->lf.lfHeight < 0 ? -pFont->lf.lfHeight : (pFont->lf.lfHeight ? pFont->lf.lfHeight * 11 / 13 : 11);
      cf.yHeight = lHgt * 1440 / 96;
      lstrcpyn(cf.szFaceName, pFont->lf.lfFaceName, LF_FACESIZE);
      pData->iDefFmt = Intern(pData, MergeFmt(pData->Fmts[pData->iDefFmt], cf));
      ApplyCharFormat(pData, 0, TextLength(pData->D), cf);
      pData->fLayoutValid = FALSE;
      if (LOWORD(lParam)) Changed(hWnd, pData);
      return 0;
      }
    case WM_GETFONT:
      return (LRESULT)FontFor(pData, pData->iDefFmt);
    case WM_SETTEXT:
      {
      const char *sz = (const char*)lParam;
      ReplaceAll(hWnd, pData, TextToDoc(sz ? sz : "", sz ? strlen(sz) : 0, pData->iDefFmt, ParaFmt()));
      pData->fModified = FALSE;
      return TRUE;
      }
    case WM_GETTEXT:
      {
      if (!lParam || (int)wParam <= 0) return 0;
      std::string s = GetText(pData->D, 0, -1);
      int n = std::min((int)wParam - 1, (int)s.size());
      memcpy((char*)lParam, s.data(), n);
      ((char*)lParam)[n] = 0;
      return n;
      }
    case WM_GETTEXTLENGTH:
      return TextLength(pData->D);
    case WM_SETREDRAW:
      pData->fRedraw = wParam != 0;
      if (pData->fRedraw) { Update(hWnd, pData); InvalidateRect(hWnd, NULL, TRUE); }
      return 0;
    case WM_ERASEBKGND:
      {
      RECT rc;
      GetClientRect(hWnd, &rc);
      HBRUSH hbr = CreateSolidBrush(BkColor(pData));
      FillRect((HDC)wParam, &rc, hbr);
      DeleteObject(hbr);
      return TRUE;
      }
    case WM_PAINT:
      {
      if (wParam) { if (pData->fRedraw) Paint(hWnd, (HDC)wParam, pData); return 0; }
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (pData->fRedraw) Paint(hWnd, hDC, pData);
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_GETDLGCODE:
      {
      UINT nCode = DLGC_WANTARROWS;
      if (!(GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY)) nCode |= DLGC_WANTCHARS | DLGC_HASSETSEL;
      if (GetWindowLong(hWnd, GWL_STYLE) & ES_WANTRETURN) nCode |= DLGC_WANTMESSAGE;
      return nCode;
      }
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
      pData->fFocus = nMsg == WM_SETFOCUS;
      Redraw(hWnd, pData);
      AfxSendCommand(hWnd, nMsg == WM_SETFOCUS ? EN_SETFOCUS : EN_KILLFOCUS);
      return 0;
    case WM_LBUTTONDOWN:
      {
      SetFocus(hWnd);
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      LONG cp = CpFromPoint(hWnd, pData, pt);
      if (wParam & MK_SHIFT) SetSel(hWnd, pData, pData->cpMin, cp);
      else SetSel(hWnd, pData, cp, cp);
      SetCapture(hWnd);
      pData->fTracking = TRUE;
      return 0;
      }
    case WM_MOUSEMOVE:
      if (pData->fTracking)
        {
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        RECT rc = FormatRect(hWnd, pData);
        if (pt.y < rc.top) ScrollLines(hWnd, pData, -1);
        else if (pt.y >= rc.bottom) ScrollLines(hWnd, pData, 1);
        SetSel(hWnd, pData, pData->cpMin, CpFromPoint(hWnd, pData, pt));
        }
      return 0;
    case WM_LBUTTONUP:
      if (pData->fTracking) { pData->fTracking = FALSE; ReleaseCapture(); }
      return 0;
    case WM_CAPTURECHANGED:
      pData->fTracking = FALSE;
      return 0;
    case WM_LBUTTONDBLCLK:
      {
      // Select the word
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      LONG cp = CpFromPoint(hWnd, pData, pt);
      int iPara, iOff; CpToPos(pData->D, cp, iPara, iOff);
      const std::string &s = pData->D.Paras[iPara].strText;
      int a = iOff, b = iOff;
      while (a > 0 && s[a - 1] != ' ' && s[a - 1] != '\t') a--;
      while (b < (int)s.size() && s[b] != ' ' && s[b] != '\t') b++;
      while (b < (int)s.size() && s[b] == ' ') b++;
      SetSel(hWnd, pData, PosToCp(pData->D, iPara, a), PosToCp(pData->D, iPara, b));
      return 0;
      }
    case WM_KEYDOWN:
      KeyDown(hWnd, pData, (UINT)wParam);
      return 0;
    case WM_CHAR:
      Char(hWnd, pData, (UINT)wParam);
      return 0;
    case WM_VSCROLL:
      {
      int h = ViewHgt(hWnd, pData);
      switch (LOWORD(wParam))
        {
        case SB_LINEUP: ScrollLines(hWnd, pData, -1); break;
        case SB_LINEDOWN: ScrollLines(hWnd, pData, 1); break;
        case SB_PAGEUP: ScrollTo(hWnd, pData, pData->iScrollY - h); break;
        case SB_PAGEDOWN: ScrollTo(hWnd, pData, pData->iScrollY + h); break;
        case SB_THUMBTRACK: case SB_THUMBPOSITION:
          {
          SCROLLINFO si; si.cbSize = sizeof(si); si.fMask = SIF_TRACKPOS | SIF_POS; si.nTrackPos = (short)HIWORD(wParam);
          if (!GetScrollInfo(hWnd, SB_VERT, &si)) si.nTrackPos = (short)HIWORD(wParam);
          ScrollTo(hWnd, pData, LOWORD(wParam) == SB_THUMBTRACK ? si.nTrackPos : (short)HIWORD(wParam));
          break;
          }
        case SB_TOP: ScrollTo(hWnd, pData, 0); break;
        case SB_BOTTOM: ScrollTo(hWnd, pData, pData->iTotalHgt); break;
        }
      return 0;
      }
    case WM_MOUSEWHEEL:
      ScrollLines(hWnd, pData, -3 * (short)HIWORD(wParam) / WheelDelta);
      return 0;
    case WM_COPY: case WM_CUT: case WM_PASTE: case WM_CLEAR:
      // Port: no clipboard; WM_CLEAR deletes the selection
      if (nMsg == WM_CLEAR && !(GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY)) { ReplaceSel(hWnd, pData, Doc()); NotifyChange(hWnd, pData); }
      return 0;

    // Edit messages
    case EM_GETSEL:
      {
      LONG a = std::min(pData->cpMin, pData->cpMax), b = std::max(pData->cpMin, pData->cpMax);
      if (wParam) *(DWORD*)wParam = (DWORD)a;
      if (lParam) *(DWORD*)lParam = (DWORD)b;
      return MAKELRESULT(std::min<LONG>(a, 0xffff), std::min<LONG>(b, 0xffff));
      }
    case EM_SETSEL:
      SetSel(hWnd, pData, (LONG)(int)wParam, (LONG)(int)lParam);
      return 0;
    case EM_EXGETSEL:
      if (lParam)
        {
        CHARRANGE *pcr = (CHARRANGE*)lParam;
        pcr->cpMin = std::min(pData->cpMin, pData->cpMax);
        pcr->cpMax = std::max(pData->cpMin, pData->cpMax);
        }
      return 0;
    case EM_EXSETSEL:
      if (lParam)
        {
        const CHARRANGE *pcr = (const CHARRANGE*)lParam;
        SetSel(hWnd, pData, pcr->cpMin, pcr->cpMax);
        }
      return std::max(pData->cpMin, pData->cpMax);
    case EM_HIDESELECTION:
      pData->fHideSel = wParam != 0;
      if (lParam)
        {
        DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
        SetWindowLong(hWnd, GWL_STYLE, wParam ? (dwStyle & ~ES_NOHIDESEL) : (dwStyle | ES_NOHIDESEL));
        }
      Redraw(hWnd, pData);
      return 0;
    case EM_GETSELTEXT:
      {
      std::string s = GetText(pData->D, std::min(pData->cpMin, pData->cpMax), std::max(pData->cpMin, pData->cpMax));
      if (lParam) { memcpy((char*)lParam, s.c_str(), s.size() + 1); }
      return (LRESULT)s.size();
      }
    case EM_SELECTIONTYPE:
      return SelType(pData);
    case EM_REPLACESEL:
      {
      const char *sz = (const char*)lParam;
      if (!sz) sz = "";
      int iPara, iOff; CpToPos(pData->D, std::min(pData->cpMin, pData->cpMax), iPara, iOff);
      ReplaceSel(hWnd, pData, TextToDoc(sz, strlen(sz), SelFmt(pData), pData->D.Paras[iPara].pf));
      NotifyChange(hWnd, pData);
      return 0;
      }
    case EM_SETCHARFORMAT:
      {
      const CHARFORMAT *pcf = (const CHARFORMAT*)lParam;
      if (!pcf) return FALSE;
      if (wParam & SCF_ALL)
        {
        ApplyCharFormat(pData, 0, TextLength(pData->D), *pcf);
        pData->iDefFmt = Intern(pData, MergeFmt(pData->Fmts[pData->iDefFmt], *pcf));
        }
      else if (wParam & SCF_SELECTION)
        {
        LONG a = std::min(pData->cpMin, pData->cpMax), b = std::max(pData->cpMin, pData->cpMax);
        if (wParam & SCF_WORD)
          {
          int iPara, iOff; CpToPos(pData->D, a, iPara, iOff);
          const std::string &s = pData->D.Paras[iPara].strText;
          int x = iOff, y = iOff;
          while (x > 0 && s[x - 1] != ' ') x--;
          while (y < (int)s.size() && s[y] != ' ') y++;
          if (a == b) { a = PosToCp(pData->D, iPara, x); b = PosToCp(pData->D, iPara, y); }
          }
        if (a == b) pData->iInsertFmt = Intern(pData, MergeFmt(pData->Fmts[SelFmt(pData)], *pcf));
        else ApplyCharFormat(pData, a, b, *pcf);
        }
      else
        {
        // SCF_DEFAULT: the default format; an empty control takes it
        pData->iDefFmt = Intern(pData, MergeFmt(pData->Fmts[pData->iDefFmt], *pcf));
        if (TextLength(pData->D) == 0) pData->D.Paras[0].iEndFmt = pData->iDefFmt;
        }
      Changed(hWnd, pData);
      return TRUE;
      }
    case EM_GETCHARFORMAT:
      {
      CHARFORMAT *pcf = (CHARFORMAT*)lParam;
      if (!pcf) return 0;
      FmtToCharFormat(pData->Fmts[wParam ? SelFmt(pData) : pData->iDefFmt], pcf);
      if (wParam)
        {
        // Mask out what differs within the selection
        LONG a = std::min(pData->cpMin, pData->cpMax), b = std::max(pData->cpMin, pData->cpMax);
        const CharFmt &f0 = pData->Fmts[SelFmt(pData)];
        int p1, o1, p2, o2;
        CpToPos(pData->D, a, p1, o1); CpToPos(pData->D, b, p2, o2);
        for (int ip = p1; ip <= p2; ip++)
          {
          const Para &p = pData->D.Paras[ip];
          int s = (ip == p1) ? o1 : 0, e = (ip == p2) ? o2 : (int)p.strText.size();
          for (int k = s; k < e; k++)
            {
            const CharFmt &f = pData->Fmts[p.Fmt[k]];
            if ((f.dwEffects ^ f0.dwEffects) & CFE_BOLD) pcf->dwMask &= ~CFM_BOLD;
            if ((f.dwEffects ^ f0.dwEffects) & CFE_ITALIC) pcf->dwMask &= ~CFM_ITALIC;
            if ((f.dwEffects ^ f0.dwEffects) & CFE_UNDERLINE) pcf->dwMask &= ~CFM_UNDERLINE;
            if ((f.dwEffects ^ f0.dwEffects) & CFE_STRIKEOUT) pcf->dwMask &= ~CFM_STRIKEOUT;
            if (f.yHeight != f0.yHeight) pcf->dwMask &= ~CFM_SIZE;
            if (f.crColor != f0.crColor || ((f.dwEffects ^ f0.dwEffects) & CFE_AUTOCOLOR)) pcf->dwMask &= ~CFM_COLOR;
            if (f.strFace != f0.strFace) pcf->dwMask &= ~CFM_FACE;
            }
          }
        }
      return pcf->dwMask;
      }
    case EM_SETPARAFORMAT:
      {
      const PARAFORMAT *ppf = (const PARAFORMAT*)lParam;
      if (!ppf) return FALSE;
      int p1, o1, p2, o2;
      CpToPos(pData->D, std::min(pData->cpMin, pData->cpMax), p1, o1);
      CpToPos(pData->D, std::max(pData->cpMin, pData->cpMax), p2, o2);
      for (int ip = p1; ip <= p2; ip++)
        {
        ParaFmt &pf = pData->D.Paras[ip].pf;
        if (ppf->dwMask & PFM_ALIGNMENT) pf.wAlignment = ppf->wAlignment;
        if (ppf->dwMask & PFM_STARTINDENT) pf.dxStartIndent = ppf->dxStartIndent;
        if (ppf->dwMask & PFM_RIGHTINDENT) pf.dxRightIndent = ppf->dxRightIndent;
        if (ppf->dwMask & PFM_OFFSET) pf.dxOffset = ppf->dxOffset;
        if (ppf->dwMask & 0x00000010) // PFM_TABSTOPS
          pf.Tabs.assign(ppf->rgxTabs, ppf->rgxTabs + std::max(0, std::min((int)ppf->cTabCount, MAX_TAB_STOPS)));
        }
      Changed(hWnd, pData);
      return TRUE;
      }
    case EM_GETPARAFORMAT:
      {
      PARAFORMAT *ppf = (PARAFORMAT*)lParam;
      if (!ppf) return 0;
      int iPara, iOff;
      CpToPos(pData->D, std::min(pData->cpMin, pData->cpMax), iPara, iOff);
      const ParaFmt &pf = pData->D.Paras[iPara].pf;
      UINT cbSize = ppf->cbSize;
      memset(ppf, 0, sizeof(PARAFORMAT));
      ppf->cbSize = cbSize;
      ppf->dwMask = PFM_ALIGNMENT | PFM_STARTINDENT | PFM_RIGHTINDENT | PFM_OFFSET | 0x00000010;
      ppf->wAlignment = pf.wAlignment;
      ppf->dxStartIndent = pf.dxStartIndent;
      ppf->dxRightIndent = pf.dxRightIndent;
      ppf->dxOffset = pf.dxOffset;
      ppf->cTabCount = (short)std::min((int)pf.Tabs.size(), MAX_TAB_STOPS);
      for (int i = 0; i < ppf->cTabCount; i++) ppf->rgxTabs[i] = pf.Tabs[i];
      return ppf->dwMask;
      }
    case EM_SETBKGNDCOLOR:
      {
      COLORREF crOld = BkColor(pData);
      pData->fBkSys = wParam != 0;
      pData->crBk = (COLORREF)lParam;
      Redraw(hWnd, pData);
      return crOld;
      }
    case EM_SETREADONLY:
      {
      DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
      SetWindowLong(hWnd, GWL_STYLE, wParam ? (dwStyle | ES_READONLY) : (dwStyle & ~ES_READONLY));
      return TRUE;
      }
    case EM_SETEVENTMASK:
      {
      DWORD dwOld = pData->dwEventMask;
      pData->dwEventMask = (DWORD)lParam;
      return dwOld;
      }
    case EM_GETEVENTMASK:
      return pData->dwEventMask;
    case EM_SETOPTIONS:
      {
      // ECOOP_SET 1, ECOOP_OR 2, ECOOP_AND 3, ECOOP_XOR 4
      switch (wParam)
        {
        case 1: pData->dwOptions = (DWORD)lParam; break;
        case 2: pData->dwOptions |= (DWORD)lParam; break;
        case 3: pData->dwOptions &= (DWORD)lParam; break;
        case 4: pData->dwOptions ^= (DWORD)lParam; break;
        }
      // ECO_READONLY 0x800
      DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
      SetWindowLong(hWnd, GWL_STYLE, (pData->dwOptions & 0x800) ? (dwStyle | ES_READONLY) : (dwStyle & ~ES_READONLY));
      return pData->dwOptions;
      }
    case EM_GETOPTIONS:
      return pData->dwOptions | ((GetWindowLong(hWnd, GWL_STYLE) & ES_READONLY) ? 0x800 : 0);
    case WM_USER + 37: // EM_GETLIMITTEXT (RichEdit; CRichEditCtrl::GetLimitText)
      return pData->lLimit;
    case EM_EXLIMITTEXT:
      pData->lLimit = lParam ? (LONG)lParam : 65535;
      return 0;
    case EM_LIMITTEXT:
      pData->lLimit = wParam ? (LONG)wParam : 65535;
      return 0;
    case EM_CANPASTE:
    case EM_CANUNDO:
    case EM_UNDO:
      return FALSE;
    case EM_GETMODIFY:
      return pData->fModified;
    case EM_SETMODIFY:
      pData->fModified = wParam != 0;
      return 0;
    case EM_GETRECT:
      if (lParam) *(RECT*)lParam = FormatRect(hWnd, pData);
      return 0;
    case EM_SETRECT:
      if (lParam) { pData->rcFormat = *(const RECT*)lParam; pData->fRectSet = TRUE; }
      else pData->fRectSet = FALSE;
      Changed(hWnd, pData);
      return 0;
    case EM_REQUESTRESIZE:
      {
      EnsureLayout(hWnd, pData);
      RE_REQRESIZE rr;
      rr.rc = FormatRect(hWnd, pData);
      rr.rc.bottom = rr.rc.top + pData->iTotalHgt;
      if (pData->dwEventMask & EnmRequestResize) AfxSendNotify(hWnd, EN_REQUESTRESIZE, &rr.nmhdr);
      return 0;
      }
    case EM_STREAMIN:
      return StreamIn(hWnd, pData, (UINT)wParam, (EDITSTREAM*)lParam);
    case EM_STREAMOUT:
      return StreamOut(hWnd, pData, (UINT)wParam, (EDITSTREAM*)lParam);
    case EM_GETLINECOUNT:
      EnsureLayout(hWnd, pData);
      return std::max<LRESULT>(1, pData->Lines.size());
    case EM_GETFIRSTVISIBLELINE:
      return FirstVisibleLine(hWnd, pData);
    case EM_LINESCROLL:
      ScrollLines(hWnd, pData, (int)lParam);
      return TRUE;
    case EM_SCROLL:
      {
      int iOld = pData->iScrollY;
      SendMessage(hWnd, WM_VSCROLL, wParam, 0);
      return MAKELRESULT(0, 1) | (WORD)abs(pData->iScrollY - iOld);
      }
    case EM_LINEINDEX:
      {
      EnsureLayout(hWnd, pData);
      int iLine = (int)wParam;
      if (iLine < 0) iLine = LineOfCp(hWnd, pData, pData->cpMax);
      return LineStartCp(pData, iLine);
      }
    case EM_LINELENGTH:
      {
      EnsureLayout(hWnd, pData);
      int iCp = (int)wParam;
      if (iCp < 0)
        {
        // The unselected characters on the lines of the selection
        if (pData->cpMin == pData->cpMax) return LineLen(pData, LineOfCp(hWnd, pData, pData->cpMax));
        return 0;
        }
      return LineLen(pData, LineOfCp(hWnd, pData, iCp));
      }
    case EM_GETLINE:
      {
      EnsureLayout(hWnd, pData);
      int iLine = (int)wParam;
      if (!lParam || iLine < 0 || iLine >= (int)pData->Lines.size()) return 0;
      WORD wMax = *(WORD*)lParam;
      const Line &L = pData->Lines[iLine];
      int n = std::min((int)wMax, LineLen(pData, iLine));
      memcpy((char*)lParam, pData->D.Paras[L.iPara].strText.c_str() + L.iStart, n);
      // the paragraph's end comes with its "\r\n" (when there is room)
      bool fParaEnd = L.iEnd == (int)pData->D.Paras[L.iPara].strText.size() && L.iPara + 1 < (int)pData->D.Paras.size();
      if (fParaEnd && n + 2 <= wMax) { ((char*)lParam)[n++] = '\r'; ((char*)lParam)[n++] = '\n'; }
      return n;
      }
    case EM_LINEFROMCHAR:
      return LineOfCp(hWnd, pData, (int)wParam < 0 ? pData->cpMax : (LONG)(int)wParam);
    case EM_EXLINEFROMCHAR:
      return LineOfCp(hWnd, pData, (LONG)lParam);
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
