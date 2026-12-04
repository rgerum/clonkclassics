/* Port: the EDIT window class (package A) */

/* Single-line edits (horizontal scrolling with ES_AUTOHSCROLL, ES_PASSWORD,
   ES_NUMBER, ES_UPPERCASE/LOWERCASE, alignment) and multi-line edits (word
   wrap unless ES_AUTOHSCROLL, "\r\n" line breaks, vertical scrolling with
   WS_VSCROLL, ES_WANTRETURN), read-only, the caret, mouse and keyboard
   selection, one level of undo, the clipboard (SDL), the EM_ messages and
   the EN_ notifications. Read-only and disabled edits get their colours
   from WM_CTLCOLORSTATIC, the others from WM_CTLCOLOREDIT (Win95). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <SDL.h>

#include <algorithm>

#ifndef EM_SETPASSWORDCHAR
#define EM_SETPASSWORDCHAR 0x00CC
#endif
#ifndef EM_EMPTYUNDOBUFFER
#define EM_EMPTYUNDOBUFFER 0x00CD
#endif
#ifndef EM_GETPASSWORDCHAR
#define EM_GETPASSWORDCHAR 0x00D2
#endif

namespace
  {
  const UINT_PTR CaretTimerID = 0xE1D1;
  const int DefaultLimit = 0x7FFFFFFE;

  struct EditLine
    {
    int iStart, iLen; // characters of the line, without the line break
    };

  struct EditData
    {
    int iAnchor, iCaret;    // the selection: anchor and caret
    int iLimit;
    BOOL fModified;
    BOOL fCanUndo;
    std::string strUndo;
    int iUndoAnchor, iUndoCaret;
    char chPassword;
    int iLeftMargin, iRightMargin;
    BOOL fCustomRect;
    RECT rcCustom;
    int iXOffset;           // horizontal scroll in pixels
    int iFirstLine;         // multi-line: the first visible line
    BOOL fCaretOn, fFocus;
    BOOL fDragging;
    std::vector<EditLine> Lines;
    int iLineHeight;
    };

  EditData *Data(HWND hWnd) { return (EditData*)AfxGetCtrlData(hWnd); }
  BOOL IsMulti(HWND hWnd) { return (hWnd->dwStyle & ES_MULTILINE) != 0; }
  BOOL IsReadOnly(HWND hWnd) { return (hWnd->dwStyle & ES_READONLY) != 0; }
  std::string &Text(HWND hWnd) { return hWnd->strText; }
  }

//==================================================================================
// Layout
//==================================================================================

static HFONT Font(HWND hWnd)
  {
  return AfxWindowFont(hWnd);
  }

// What is shown: the text, or password characters
static std::string Shown(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  if (!IsMulti(hWnd) && pData->chPassword) return std::string(Text(hWnd).size(), pData->chPassword);
  return Text(hWnd);
  }

static int TextWidth(HWND hWnd, const char *sz, int iLen)
  {
  if (iLen <= 0) return 0;
  SIZE size = { 0, 0 };
  AfxTextExtent(Font(hWnd), sz, iLen, &size);
  return size.cx;
  }

static int LineHeight(HWND hWnd)
  {
  SIZE size = { 0, 0 };
  AfxTextExtent(Font(hWnd), "Ay", 2, &size);
  return std::max<int>(size.cy, 1);
  }

// The formatting rectangle (client coordinates)
static RECT FormatRect(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  if (pData->fCustomRect) return pData->rcCustom;
  RECT rc;
  GetClientRect(hWnd, &rc);
  rc.left += pData->iLeftMargin;
  rc.right -= pData->iRightMargin;
  if (!IsMulti(hWnd)) rc.top += 1;
  if (rc.right < rc.left) rc.right = rc.left;
  return rc;
  }

static void Layout(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  pData->iLineHeight = LineHeight(hWnd);
  pData->Lines.clear();
  const std::string &s = Text(hWnd);
  if (!IsMulti(hWnd))
    {
    EditLine line = { 0, (int)s.size() };
    pData->Lines.push_back(line);
    return;
    }
  RECT rcFormat = FormatRect(hWnd);
  int iWidth = rcFormat.right - rcFormat.left;
  BOOL fWrap = !(hWnd->dwStyle & ES_AUTOHSCROLL) && !(hWnd->dwStyle & WS_HSCROLL);
  int i = 0, n = (int)s.size();
  for (;;)
    {
    // One paragraph up to the next line break
    int iEnd = i;
    while (iEnd < n && s[iEnd] != '\r' && s[iEnd] != '\n') iEnd++;
    int iStart = i;
    while (fWrap && iWidth > 0 && TextWidth(hWnd, s.c_str() + iStart, iEnd - iStart) > iWidth)
      {
      // Break after the last blank that fits, else after the last character that fits
      int iFit = iStart;
      while (iFit < iEnd && TextWidth(hWnd, s.c_str() + iStart, iFit + 1 - iStart) <= iWidth) iFit++;
      if (iFit == iStart) iFit = iStart + 1;
      int iBreak = iFit;
      for (int k = iFit; k > iStart; k--)
        if (s[k - 1] == ' ' || s[k - 1] == '\t') { iBreak = k; break; }
      EditLine line = { iStart, iBreak - iStart };
      pData->Lines.push_back(line);
      iStart = iBreak;
      }
    EditLine line = { iStart, iEnd - iStart };
    pData->Lines.push_back(line);
    if (iEnd >= n) break;
    // Skip the line break: "\r\n", "\r\r\n" (soft break) or "\n"
    i = iEnd;
    if (s[i] == '\r') { i++; if (i < n && s[i] == '\r') i++; if (i < n && s[i] == '\n') i++; }
    else i++;
    }
  }

static int LineFromChar(HWND hWnd, int iChar)
  {
  EditData *pData = Data(hWnd);
  for (size_t l = 0; l + 1 < pData->Lines.size(); l++)
    if (iChar < pData->Lines[l + 1].iStart) return (int)l;
  return (int)pData->Lines.size() - 1;
  }

static int VisibleLines(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  RECT rc = FormatRect(hWnd);
  return std::max(1, (int)(rc.bottom - rc.top) / std::max(pData->iLineHeight, 1));
  }

// The x of a character in its line (format coordinates, without scrolling)
static int CharX(HWND hWnd, int iChar)
  {
  EditData *pData = Data(hWnd);
  int l = LineFromChar(hWnd, iChar);
  const EditLine &line = pData->Lines[l];
  std::string shown = Shown(hWnd);
  int iInLine = std::min(std::max(iChar - line.iStart, 0), line.iLen);
  return TextWidth(hWnd, shown.c_str() + line.iStart, iInLine);
  }

// Single-line alignment: the x where the text starts in the format rect
static int AlignOffset(HWND hWnd)
  {
  if (IsMulti(hWnd) || !(hWnd->dwStyle & (ES_CENTER | ES_RIGHT))) return 0;
  RECT rc = FormatRect(hWnd);
  std::string shown = Shown(hWnd);
  int w = TextWidth(hWnd, shown.c_str(), (int)shown.size());
  int iSpace = (rc.right - rc.left) - w;
  if (iSpace <= 0) return 0;
  return (hWnd->dwStyle & ES_RIGHT) ? iSpace : iSpace / 2;
  }

// The character nearest to a client point
static int CharFromPoint(HWND hWnd, POINT pt)
  {
  EditData *pData = Data(hWnd);
  RECT rc = FormatRect(hWnd);
  int l = 0;
  if (IsMulti(hWnd))
    {
    l = pData->iFirstLine + (pt.y - rc.top) / std::max(pData->iLineHeight, 1);
    if (pt.y < rc.top) l = pData->iFirstLine - 1;
    l = std::max(0, std::min(l, (int)pData->Lines.size() - 1));
    }
  const EditLine &line = pData->Lines[l];
  std::string shown = Shown(hWnd);
  int x = pt.x - rc.left + pData->iXOffset - AlignOffset(hWnd);
  int iBest = line.iStart, iBestDist = INT_MAX;
  for (int i = 0; i <= line.iLen; i++)
    {
    int cx = TextWidth(hWnd, shown.c_str() + line.iStart, i);
    int d = abs(cx - x);
    if (d < iBestDist) { iBestDist = d; iBest = line.iStart + i; }
    else if (cx > x) break;
    }
  return iBest;
  }

static void UpdateScrollBar(HWND hWnd)
  {
  if (!IsMulti(hWnd) || !(hWnd->dwStyle & WS_VSCROLL)) return;
  EditData *pData = Data(hWnd);
  SCROLLINFO si;
  si.cbSize = sizeof(si);
  si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS | SIF_DISABLENOSCROLL;
  si.nMin = 0;
  si.nMax = std::max(0, (int)pData->Lines.size() - 1);
  si.nPage = (UINT)VisibleLines(hWnd);
  si.nPos = pData->iFirstLine;
  SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
  }

// Scrolls so that the caret is visible
static void ScrollCaret(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  RECT rc = FormatRect(hWnd);
  int iWidth = rc.right - rc.left;
  if (IsMulti(hWnd))
    {
    int l = LineFromChar(hWnd, pData->iCaret);
    int nVis = VisibleLines(hWnd);
    int iOld = pData->iFirstLine;
    if (l < pData->iFirstLine) pData->iFirstLine = l;
    else if (l >= pData->iFirstLine + nVis) pData->iFirstLine = l - nVis + 1;
    int iMaxFirst = std::max(0, (int)pData->Lines.size() - nVis);
    if (pData->iFirstLine > iMaxFirst && l <= iMaxFirst + nVis) pData->iFirstLine = std::max(std::min(pData->iFirstLine, iMaxFirst), 0);
    if (iOld != pData->iFirstLine) AfxSendCommand(hWnd, EN_VSCROLL);
    }
  if (!AfxIsLiveWindow(hWnd)) return;
  int x = CharX(hWnd, pData->iCaret);
  if (x - pData->iXOffset > iWidth - 1) pData->iXOffset = x - iWidth + 1 + iWidth / 3;
  if (x < pData->iXOffset) pData->iXOffset = std::max(0, x - iWidth / 3);
  // Nothing hidden at the left when everything fits
  std::string shown = Shown(hWnd);
  if (!IsMulti(hWnd) && TextWidth(hWnd, shown.c_str(), (int)shown.size()) <= iWidth - 1) pData->iXOffset = 0;
  UpdateScrollBar(hWnd);
  }

static void Changed(HWND hWnd, BOOL fNotify)
  {
  Layout(hWnd);
  ScrollCaret(hWnd);
  InvalidateRect(hWnd, NULL, TRUE);
  if (fNotify)
    {
    AfxSendCommand(hWnd, EN_UPDATE);
    if (AfxIsLiveWindow(hWnd)) AfxSendCommand(hWnd, EN_CHANGE);
    }
  }

//==================================================================================
// Editing
//==================================================================================

static int SelMin(EditData *p) { return std::min(p->iAnchor, p->iCaret); }
static int SelMax(EditData *p) { return std::max(p->iAnchor, p->iCaret); }

static void SetSel(HWND hWnd, int iAnchor, int iCaret)
  {
  EditData *pData = Data(hWnd);
  int n = (int)Text(hWnd).size();
  iAnchor = std::max(0, std::min(iAnchor, n));
  iCaret = std::max(0, std::min(iCaret, n));
  if (iAnchor == pData->iAnchor && iCaret == pData->iCaret) return;
  pData->iAnchor = iAnchor;
  pData->iCaret = iCaret;
  InvalidateRect(hWnd, NULL, TRUE);
  }

// Replaces the selection (EM_REPLACESEL); FALSE if nothing fit
static BOOL ReplaceSel(HWND hWnd, const char *szNew, BOOL fCanUndo, BOOL fNotify)
  {
  EditData *pData = Data(hWnd);
  std::string strNew = szNew ? szNew : "";
  if (!IsMulti(hWnd))
    {
    // A single-line edit keeps the first line only
    size_t n = strNew.find_first_of("\r\n");
    if (n != std::string::npos) strNew.resize(n);
    }
  if (hWnd->dwStyle & ES_UPPERCASE) for (char &c : strNew) c = (char)toupper((BYTE)c);
  if (hWnd->dwStyle & ES_LOWERCASE) for (char &c : strNew) c = (char)tolower((BYTE)c);
  std::string &s = Text(hWnd);
  int iMin = SelMin(pData), iMax = SelMax(pData);
  // The text limit
  int iRoom = pData->iLimit - ((int)s.size() - (iMax - iMin));
  BOOL fTruncated = FALSE;
  if ((int)strNew.size() > iRoom)
    {
    strNew.resize(std::max(iRoom, 0));
    fTruncated = TRUE;
    }
  std::string strResult = s.substr(0, iMin) + strNew + s.substr(iMax);
  // Without ES_AUTOHSCROLL a single line must fit the control
  if (!IsMulti(hWnd) && !(hWnd->dwStyle & ES_AUTOHSCROLL) && !strNew.empty())
    {
    RECT rc = FormatRect(hWnd);
    std::string shown = pData->chPassword ? std::string(strResult.size(), pData->chPassword) : strResult;
    while (!strNew.empty() && TextWidth(hWnd, shown.c_str(), (int)shown.size()) > rc.right - rc.left - 1)
      {
      strNew.pop_back();
      strResult = s.substr(0, iMin) + strNew + s.substr(iMax);
      shown = pData->chPassword ? std::string(strResult.size(), pData->chPassword) : strResult;
      fTruncated = TRUE;
      }
    }
  if (strNew.empty() && iMin == iMax)
    {
    if (fTruncated) { MessageBeep(0); AfxSendCommand(hWnd, EN_MAXTEXT); }
    return FALSE;
    }
  if (fCanUndo)
    {
    pData->strUndo = s;
    pData->iUndoAnchor = pData->iAnchor;
    pData->iUndoCaret = pData->iCaret;
    pData->fCanUndo = TRUE;
    }
  s = strResult;
  pData->iAnchor = pData->iCaret = iMin + (int)strNew.size();
  pData->fModified = TRUE;
  Changed(hWnd, fNotify);
  if (fTruncated && AfxIsLiveWindow(hWnd)) AfxSendCommand(hWnd, EN_MAXTEXT);
  return TRUE;
  }

static void Copy(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  if (pData->chPassword) return; // passwords are not copied
  int iMin = SelMin(pData), iMax = SelMax(pData);
  if (iMin == iMax) return;
  std::string s = AfxAnsiToUtf8(Text(hWnd).substr(iMin, iMax - iMin).c_str());
  SDL_SetClipboardText(s.c_str());
  }

static void Paste(HWND hWnd)
  {
  if (IsReadOnly(hWnd) || !SDL_HasClipboardText()) return;
  char *szClip = SDL_GetClipboardText();
  if (!szClip) return;
  std::string s = AfxUtf8ToAnsi(szClip);
  SDL_free(szClip);
  if (IsMulti(hWnd))
    {
    // Line breaks become "\r\n"
    std::string t;
    for (size_t i = 0; i < s.size(); i++)
      {
      if (s[i] == '\r') { if (i + 1 < s.size() && s[i + 1] == '\n') i++; t += "\r\n"; }
      else if (s[i] == '\n') t += "\r\n";
      else t += s[i];
      }
    s = t;
    }
  if (hWnd->dwStyle & ES_NUMBER)
    {
    for (char c : s) if (c < '0' || c > '9') { MessageBeep(0); return; }
    }
  ReplaceSel(hWnd, s.c_str(), TRUE, TRUE);
  }

static void Undo(HWND hWnd)
  {
  EditData *pData = Data(hWnd);
  if (!pData->fCanUndo || IsReadOnly(hWnd)) return;
  std::string strRedo = Text(hWnd);
  int iA = pData->iAnchor, iC = pData->iCaret;
  Text(hWnd) = pData->strUndo;
  pData->iAnchor = pData->iUndoAnchor;
  pData->iCaret = pData->iUndoCaret;
  // Undo can be undone
  pData->strUndo = strRedo;
  pData->iUndoAnchor = iA;
  pData->iUndoCaret = iC;
  pData->fModified = TRUE;
  Changed(hWnd, TRUE);
  }

static BOOL IsWordChar(char c)
  {
  return c != ' ' && c != '\t' && c != '\r' && c != '\n';
  }

static int WordLeft(HWND hWnd, int i)
  {
  const std::string &s = Text(hWnd);
  while (i > 0 && !IsWordChar(s[i - 1])) i--;
  while (i > 0 && IsWordChar(s[i - 1])) i--;
  return i;
  }

static int WordRight(HWND hWnd, int i)
  {
  const std::string &s = Text(hWnd);
  int n = (int)s.size();
  while (i < n && IsWordChar(s[i])) i++;
  while (i < n && !IsWordChar(s[i])) i++;
  return i;
  }

// Moves the caret; with Shift the selection grows
static void MoveCaret(HWND hWnd, int iNew, BOOL fExtend)
  {
  EditData *pData = Data(hWnd);
  int n = (int)Text(hWnd).size();
  iNew = std::max(0, std::min(iNew, n));
  if (fExtend) SetSel(hWnd, pData->iAnchor, iNew);
  else SetSel(hWnd, iNew, iNew);
  ScrollCaret(hWnd);
  pData->fCaretOn = TRUE;
  InvalidateRect(hWnd, NULL, TRUE);
  }

// The character on another line at the same x
static int CharOnLine(HWND hWnd, int l, int x)
  {
  EditData *pData = Data(hWnd);
  l = std::max(0, std::min(l, (int)pData->Lines.size() - 1));
  const EditLine &line = pData->Lines[l];
  std::string shown = Shown(hWnd);
  int iBest = line.iStart, iBestDist = INT_MAX;
  for (int i = 0; i <= line.iLen; i++)
    {
    int d = abs(TextWidth(hWnd, shown.c_str() + line.iStart, i) - x);
    if (d < iBestDist) { iBestDist = d; iBest = line.iStart + i; }
    }
  return iBest;
  }

static void KeyDown(HWND hWnd, UINT nVK)
  {
  EditData *pData = Data(hWnd);
  BOOL fShift = GetKeyState(VK_SHIFT) < 0, fCtrl = GetKeyState(VK_CONTROL) < 0;
  int iCaret = pData->iCaret;
  switch (nVK)
    {
    case VK_LEFT:
      if (!fShift && SelMin(pData) != SelMax(pData) && !fCtrl) MoveCaret(hWnd, iCaret - 1, FALSE);
      else MoveCaret(hWnd, fCtrl ? WordLeft(hWnd, iCaret) : iCaret - 1, fShift);
      break;
    case VK_RIGHT:
      MoveCaret(hWnd, fCtrl ? WordRight(hWnd, iCaret) : iCaret + 1, fShift);
      break;
    case VK_HOME:
      if (fCtrl || !IsMulti(hWnd)) MoveCaret(hWnd, 0, fShift);
      else MoveCaret(hWnd, pData->Lines[LineFromChar(hWnd, iCaret)].iStart, fShift);
      break;
    case VK_END:
      if (fCtrl || !IsMulti(hWnd)) MoveCaret(hWnd, (int)Text(hWnd).size(), fShift);
      else
        {
        const EditLine &line = pData->Lines[LineFromChar(hWnd, iCaret)];
        MoveCaret(hWnd, line.iStart + line.iLen, fShift);
        }
      break;
    case VK_UP: case VK_DOWN:
      if (!IsMulti(hWnd)) MoveCaret(hWnd, iCaret + (nVK == VK_DOWN ? 1 : -1), fShift);
      else
        {
        int l = LineFromChar(hWnd, iCaret) + (nVK == VK_DOWN ? 1 : -1);
        if (l >= 0 && l < (int)pData->Lines.size()) MoveCaret(hWnd, CharOnLine(hWnd, l, CharX(hWnd, iCaret)), fShift);
        }
      break;
    case VK_PRIOR: case VK_NEXT:
      if (IsMulti(hWnd))
        {
        int nVis = VisibleLines(hWnd);
        int l = LineFromChar(hWnd, iCaret) + (nVK == VK_NEXT ? nVis : -nVis);
        pData->iFirstLine = std::max(0, std::min(pData->iFirstLine + (nVK == VK_NEXT ? nVis : -nVis), std::max(0, (int)pData->Lines.size() - nVis)));
        MoveCaret(hWnd, CharOnLine(hWnd, l, CharX(hWnd, iCaret)), fShift);
        }
      break;
    case VK_DELETE:
      if (IsReadOnly(hWnd)) break;
      if (fShift) { SendMessage(hWnd, WM_CUT, 0, 0); break; }
      if (SelMin(pData) == SelMax(pData))
        {
        int iEnd = iCaret + 1;
        const std::string &s = Text(hWnd);
        if (iCaret < (int)s.size() && s[iCaret] == '\r' && iCaret + 1 < (int)s.size() && s[iCaret + 1] == '\n') iEnd++;
        if (iCaret >= (int)s.size()) break;
        pData->iAnchor = iCaret;
        pData->iCaret = fCtrl ? WordRight(hWnd, iCaret) : iEnd;
        }
      ReplaceSel(hWnd, "", TRUE, TRUE);
      break;
    case VK_INSERT:
      if (fShift) SendMessage(hWnd, WM_PASTE, 0, 0);
      else if (fCtrl) SendMessage(hWnd, WM_COPY, 0, 0);
      break;
    case VK_RETURN:
      // A multi-line edit in a dialog without ES_WANTRETURN: the default button
      if (IsMulti(hWnd) && !(hWnd->dwStyle & ES_WANTRETURN) && hWnd->pParent)
        {
        DWORD dw = (DWORD)SendMessage(hWnd->pParent, DM_GETDEFID, 0, 0);
        if (HIWORD(dw) == DC_HASDEFID)
          {
          HWND hDef = GetDlgItem(hWnd->pParent, LOWORD(dw));
          if (hDef)
            {
            SendMessage(hWnd->pParent, WM_NEXTDLGCTL, (WPARAM)hDef, TRUE);
            PostMessage(hDef, WM_KEYDOWN, VK_RETURN, 0);
            }
          }
        }
      break;
    case VK_TAB:
      if (IsMulti(hWnd) && !fCtrl && hWnd->pParent && AfxGetParentDialog(hWnd))
        SendMessage(hWnd->pParent, WM_NEXTDLGCTL, fShift, 0);
      break;
    case VK_ESCAPE:
      if (IsMulti(hWnd) && hWnd->pParent && AfxGetParentDialog(hWnd)) PostMessage(hWnd->pParent, WM_CLOSE, 0, 0);
      break;
    }
  }

static void Char(HWND hWnd, BYTE ch)
  {
  EditData *pData = Data(hWnd);
  switch (ch)
    {
    case 3: SendMessage(hWnd, WM_COPY, 0, 0); return;    // Ctrl+C
    case 22: SendMessage(hWnd, WM_PASTE, 0, 0); return;  // Ctrl+V
    case 24: SendMessage(hWnd, WM_CUT, 0, 0); return;    // Ctrl+X
    case 26: SendMessage(hWnd, WM_UNDO, 0, 0); return;   // Ctrl+Z
    case 8:
      if (IsReadOnly(hWnd)) return;
      if (SelMin(pData) == SelMax(pData))
        {
        if (pData->iCaret == 0) return;
        int iStart = pData->iCaret - 1;
        const std::string &s = Text(hWnd);
        if (s[iStart] == '\n' && iStart > 0 && s[iStart - 1] == '\r') iStart--;
        if (GetKeyState(VK_CONTROL) < 0) iStart = WordLeft(hWnd, pData->iCaret);
        pData->iAnchor = iStart;
        }
      ReplaceSel(hWnd, "", TRUE, TRUE);
      return;
    case '\r': case '\n':
      if (!IsMulti(hWnd)) return;
      if (!(hWnd->dwStyle & ES_WANTRETURN) && AfxGetParentDialog(hWnd)) return;
      if (IsReadOnly(hWnd)) return;
      ReplaceSel(hWnd, "\r\n", TRUE, TRUE);
      return;
    case '\t':
      if (IsMulti(hWnd) && !IsReadOnly(hWnd) && (GetKeyState(VK_CONTROL) < 0 || !AfxGetParentDialog(hWnd)))
        ReplaceSel(hWnd, "\t", TRUE, TRUE);
      return;
    }
  if (ch < 32 || ch == 127 || IsReadOnly(hWnd)) return;
  if ((hWnd->dwStyle & ES_NUMBER) && (ch < '0' || ch > '9'))
    {
    MessageBeep(0);
    return;
    }
  char sz[2] = { (char)ch, 0 };
  ReplaceSel(hWnd, sz, TRUE, TRUE);
  }

//==================================================================================
// Painting
//==================================================================================

static void Paint(HWND hWnd, HDC hDC)
  {
  EditData *pData = Data(hWnd);
  RECT rcClient;
  GetClientRect(hWnd, &rcClient);
  BOOL fDisabled = (hWnd->dwStyle & WS_DISABLED) != 0;
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, (IsReadOnly(hWnd) || fDisabled) ? CTLCOLOR_STATIC : CTLCOLOR_EDIT);
  COLORREF crText = fDisabled ? AfxSysColorRef(COLOR_GRAYTEXT) : GetTextColor(hDC);
  if (hbr) FillRect(hDC, &rcClient, hbr);
  HGDIOBJ hOld = SelectObject(hDC, Font(hWnd));
  int iOldMode = SetBkMode(hDC, TRANSPARENT);
  RECT rcFormat = FormatRect(hWnd);
  std::string shown = Shown(hWnd);
  BOOL fShowSel = pData->fFocus || (hWnd->dwStyle & ES_NOHIDESEL);
  int iSelMin = SelMin(pData), iSelMax = SelMax(pData);
  int iFirst = IsMulti(hWnd) ? pData->iFirstLine : 0;
  int x0 = rcFormat.left - pData->iXOffset + AlignOffset(hWnd);
  for (int l = iFirst; l < (int)pData->Lines.size(); l++)
    {
    int y = rcFormat.top + (l - iFirst) * pData->iLineHeight;
    if (y >= rcFormat.bottom) break;
    const EditLine &line = pData->Lines[l];
    const char *p = shown.c_str() + line.iStart;
    // Selected part of this line
    int a = std::max(iSelMin, line.iStart) - line.iStart, b = std::min(iSelMax, line.iStart + line.iLen) - line.iStart;
    BOOL fSel = fShowSel && a < b;
    SetTextColor(hDC, crText);
    if (!fSel) AfxDrawTextLine(hDC, x0, y, p, line.iLen, &rcFormat);
    else
      {
      int xa = x0 + TextWidth(hWnd, p, a), xb = x0 + TextWidth(hWnd, p, b);
      AfxDrawTextLine(hDC, x0, y, p, a, &rcFormat);
      RECT rcSel = { xa, y, xb, y + pData->iLineHeight };
      RECT rcSelClip;
      if (IntersectRect(&rcSelClip, &rcSel, &rcFormat)) AfxFillSysColor(hDC, rcSelClip, COLOR_HIGHLIGHT);
      SetTextColor(hDC, AfxSysColorRef(COLOR_HIGHLIGHTTEXT));
      AfxDrawTextLine(hDC, xa, y, p + a, b - a, &rcFormat);
      SetTextColor(hDC, crText);
      AfxDrawTextLine(hDC, xb, y, p + b, line.iLen - b, &rcFormat);
      }
    }
  // The caret
  if (pData->fFocus && pData->fCaretOn)
    {
    int l = LineFromChar(hWnd, pData->iCaret);
    if (l >= iFirst)
      {
      int x = x0 + CharX(hWnd, pData->iCaret);
      int y = rcFormat.top + (l - iFirst) * pData->iLineHeight;
      RECT rcCaret = { x, y, x + 1, y + pData->iLineHeight };
      RECT rcCaretClip;
      RECT rcBounds = rcClient;
      if (IntersectRect(&rcCaretClip, &rcCaret, &rcBounds) && y < rcFormat.bottom)
        {
        HBRUSH hbrCaret = CreateSolidBrush(AfxSysColorRef(COLOR_WINDOWTEXT));
        FillRect(hDC, &rcCaretClip, hbrCaret);
        DeleteObject(hbrCaret);
        }
      }
    }
  SetBkMode(hDC, iOldMode);
  SelectObject(hDC, hOld);
  }

//==================================================================================
// The window procedure
//==================================================================================

static int ScrollLines(HWND hWnd, int iDelta)
  {
  EditData *pData = Data(hWnd);
  int nVis = VisibleLines(hWnd);
  int iOld = pData->iFirstLine;
  pData->iFirstLine = std::max(0, std::min(pData->iFirstLine + iDelta, std::max(0, (int)pData->Lines.size() - nVis)));
  if (iOld != pData->iFirstLine)
    {
    UpdateScrollBar(hWnd);
    InvalidateRect(hWnd, NULL, TRUE);
    }
  return pData->iFirstLine - iOld;
  }

LRESULT CALLBACK AfxEditWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  EditData *pData = Data(hWnd);
  if (!pData && nMsg != WM_NCCREATE) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_NCCREATE:
      {
      pData = new EditData;
      pData->iAnchor = pData->iCaret = 0;
      pData->iLimit = DefaultLimit;
      pData->fModified = FALSE;
      pData->fCanUndo = FALSE;
      pData->iUndoAnchor = pData->iUndoCaret = 0;
      pData->chPassword = (hWnd->dwStyle & ES_PASSWORD) && !(hWnd->dwStyle & ES_MULTILINE) ? '*' : 0;
      pData->iLeftMargin = pData->iRightMargin = 1;
      pData->fCustomRect = FALSE;
      pData->iXOffset = 0;
      pData->iFirstLine = 0;
      pData->fCaretOn = FALSE;
      pData->fFocus = FALSE;
      pData->fDragging = FALSE;
      pData->iLineHeight = 13;
      AfxSetCtrlData(hWnd, pData);
      // Windows 4 applications: WS_BORDER becomes a sunken client edge
      if (hWnd->dwStyle & WS_BORDER)
        {
        SetWindowLong(hWnd, GWL_STYLE, (LONG)(hWnd->dwStyle & ~WS_BORDER));
        SetWindowLong(hWnd, GWL_EXSTYLE, (LONG)(hWnd->dwExStyle | WS_EX_CLIENTEDGE));
        }
      CREATESTRUCT *pcs = (CREATESTRUCT*)lParam;
      if (pcs && pcs->lpszName && !IS_INTRESOURCE(pcs->lpszName)) hWnd->strText = pcs->lpszName;
      Layout(hWnd);
      return TRUE;
      }
    case WM_NCDESTROY:
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_GETDLGCODE:
      {
      LRESULT lResult = DLGC_HASSETSEL | DLGC_WANTCHARS | DLGC_WANTARROWS;
      MSG *pMsg = (MSG*)lParam;
      if (IsMulti(hWnd) && pMsg && pMsg->message == WM_KEYDOWN)
        {
        if (pMsg->wParam == VK_RETURN && (hWnd->dwStyle & ES_WANTRETURN)) lResult |= DLGC_WANTALLKEYS;
        if (pMsg->wParam == VK_TAB && GetKeyState(VK_CONTROL) < 0) lResult |= DLGC_WANTALLKEYS;
        }
      return lResult;
      }
    case WM_SETCURSOR:
      if (LOWORD(lParam) == HTCLIENT)
        {
        SetCursor(LoadCursor(NULL, IDC_IBEAM));
        return TRUE;
        }
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (hDC) Paint(hWnd, hDC);
      if (AfxIsLiveWindow(hWnd)) EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SIZE:
      Layout(hWnd);
      ScrollCaret(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SETFONT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      Layout(hWnd);
      ScrollCaret(hWnd);
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SETTEXT:
      {
      std::string s = lParam ? (const char*)lParam : "";
      if (!IsMulti(hWnd))
        {
        size_t n = s.find_first_of("\r\n");
        if (n != std::string::npos) s.resize(n);
        }
      if ((int)s.size() > pData->iLimit) s.resize(pData->iLimit);
      hWnd->strText = s;
      pData->iAnchor = pData->iCaret = 0;
      pData->iXOffset = 0;
      pData->iFirstLine = 0;
      pData->fModified = FALSE;
      pData->fCanUndo = FALSE;
      // Win32: a multi-line edit does not notify on WM_SETTEXT
      Changed(hWnd, !IsMulti(hWnd));
      return TRUE;
      }
    case WM_SETFOCUS:
      pData->fFocus = TRUE;
      pData->fCaretOn = TRUE;
      SetTimer(hWnd, CaretTimerID, 500, NULL);
      InvalidateRect(hWnd, NULL, TRUE);
      AfxSendCommand(hWnd, EN_SETFOCUS);
      return 0;
    case WM_KILLFOCUS:
      pData->fFocus = FALSE;
      pData->fCaretOn = FALSE;
      KillTimer(hWnd, CaretTimerID);
      if (!IsMulti(hWnd)) pData->iXOffset = 0, ScrollCaret(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      AfxSendCommand(hWnd, EN_KILLFOCUS);
      return 0;
    case WM_TIMER:
      if (wParam == CaretTimerID)
        {
        pData->fCaretOn = !pData->fCaretOn;
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
        }
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_LBUTTONDOWN:
      {
      if (GetFocus() != hWnd) SetFocus(hWnd);
      if (!AfxIsLiveWindow(hWnd)) return 0;
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      int i = CharFromPoint(hWnd, pt);
      MoveCaret(hWnd, i, (wParam & MK_SHIFT) != 0);
      pData->fDragging = TRUE;
      SetCapture(hWnd);
      return 0;
      }
    case WM_LBUTTONDBLCLK:
      {
      // A word is selected
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      int i = CharFromPoint(hWnd, pt);
      const std::string &s = Text(hWnd);
      int a = i, b = i;
      while (a > 0 && IsWordChar(s[a - 1])) a--;
      while (b < (int)s.size() && IsWordChar(s[b])) b++;
      SetSel(hWnd, a, b);
      ScrollCaret(hWnd);
      return 0;
      }
    case WM_MOUSEMOVE:
      if (pData->fDragging && GetCapture() == hWnd)
        {
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        MoveCaret(hWnd, CharFromPoint(hWnd, pt), TRUE);
        }
      return 0;
    case WM_LBUTTONUP:
      if (pData->fDragging)
        {
        pData->fDragging = FALSE;
        if (GetCapture() == hWnd) ReleaseCapture();
        }
      return 0;
    case WM_CAPTURECHANGED:
      pData->fDragging = FALSE;
      return 0;
    case WM_KEYDOWN:
      KeyDown(hWnd, (UINT)wParam);
      return 0;
    case WM_CHAR:
      Char(hWnd, (BYTE)wParam);
      return 0;
    case WM_VSCROLL:
      if (IsMulti(hWnd))
        {
        int nVis = VisibleLines(hWnd);
        switch (LOWORD(wParam))
          {
          case SB_LINEUP: ScrollLines(hWnd, -1); break;
          case SB_LINEDOWN: ScrollLines(hWnd, 1); break;
          case SB_PAGEUP: ScrollLines(hWnd, -nVis); break;
          case SB_PAGEDOWN: ScrollLines(hWnd, nVis); break;
          case SB_TOP: ScrollLines(hWnd, -pData->iFirstLine); break;
          case SB_BOTTOM: ScrollLines(hWnd, (int)pData->Lines.size()); break;
          case SB_THUMBTRACK: ScrollLines(hWnd, hWnd->siVert.nTrackPos - pData->iFirstLine); break;
          case SB_THUMBPOSITION: ScrollLines(hWnd, (int)(short)HIWORD(wParam) - pData->iFirstLine); break;
          }
        if (LOWORD(wParam) != SB_ENDSCROLL) AfxSendCommand(hWnd, EN_VSCROLL);
        }
      return 0;
    case WM_MOUSEWHEEL:
      if (IsMulti(hWnd)) ScrollLines(hWnd, -3 * (short)HIWORD(wParam) / 120);
      return 0;
    case WM_CUT:
      if (IsReadOnly(hWnd)) return 0;
      Copy(hWnd);
      ReplaceSel(hWnd, "", TRUE, TRUE);
      return 0;
    case WM_COPY:
      Copy(hWnd);
      return 0;
    case WM_PASTE:
      Paste(hWnd);
      return 0;
    case WM_CLEAR:
      if (!IsReadOnly(hWnd)) ReplaceSel(hWnd, "", TRUE, TRUE);
      return 0;
    case WM_UNDO: case EM_UNDO:
      Undo(hWnd);
      return TRUE;
    case EM_CANUNDO:
      return pData->fCanUndo;
    case EM_EMPTYUNDOBUFFER:
      pData->fCanUndo = FALSE;
      pData->strUndo.clear();
      return 0;
    case EM_GETSEL:
      if (wParam) *(DWORD*)wParam = (DWORD)SelMin(pData);
      if (lParam) *(DWORD*)lParam = (DWORD)SelMax(pData);
      return MAKELONG(SelMin(pData), SelMax(pData));
    case EM_SETSEL:
      {
      int iStart = (int)(INT_PTR)wParam, iEnd = (int)lParam;
      int n = (int)Text(hWnd).size();
      if (iStart == -1) { SetSel(hWnd, pData->iCaret, pData->iCaret); return 0; } // deselect
      if (iEnd < 0 || iEnd > n) iEnd = n;
      if (iStart < 0 || iStart > n) iStart = n;
      SetSel(hWnd, iStart, iEnd);
      return 0;
      }
    case EM_SCROLLCARET:
      ScrollCaret(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
    case EM_GETRECT:
      if (lParam) *(RECT*)lParam = FormatRect(hWnd);
      return 0;
    case EM_SETRECT:
      if (lParam) { pData->rcCustom = *(RECT*)lParam; pData->fCustomRect = TRUE; }
      else pData->fCustomRect = FALSE;
      Layout(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case EM_SCROLL:
      {
      if (!IsMulti(hWnd)) return 0;
      int nVis = VisibleLines(hWnd), iDelta = 0;
      switch (wParam)
        {
        case SB_LINEUP: iDelta = ScrollLines(hWnd, -1); break;
        case SB_LINEDOWN: iDelta = ScrollLines(hWnd, 1); break;
        case SB_PAGEUP: iDelta = ScrollLines(hWnd, -nVis); break;
        case SB_PAGEDOWN: iDelta = ScrollLines(hWnd, nVis); break;
        default: return 0;
        }
      return MAKELONG((WORD)(short)iDelta, TRUE);
      }
    case EM_LINESCROLL:
      if (IsMulti(hWnd)) ScrollLines(hWnd, (int)lParam);
      if (wParam)
        {
        pData->iXOffset = std::max(0, pData->iXOffset + (int)(INT_PTR)wParam * TextWidth(hWnd, "x", 1));
        InvalidateRect(hWnd, NULL, TRUE);
        }
      return TRUE;
    case EM_GETMODIFY:
      return pData->fModified;
    case EM_SETMODIFY:
      pData->fModified = (BOOL)wParam;
      return 0;
    case EM_GETLINECOUNT:
      return IsMulti(hWnd) ? (LRESULT)pData->Lines.size() : 1;
    case EM_LINEINDEX:
      {
      int l = (int)(INT_PTR)wParam;
      if (l == -1) l = LineFromChar(hWnd, pData->iCaret);
      if (l < 0 || l >= (int)pData->Lines.size()) return -1;
      return pData->Lines[l].iStart;
      }
    case EM_LINELENGTH:
      {
      int i = (int)(INT_PTR)wParam;
      if (!IsMulti(hWnd)) return (LRESULT)Text(hWnd).size();
      if (i == -1)
        {
        // The unselected characters on the lines with the selection
        int la = LineFromChar(hWnd, SelMin(pData)), lb = LineFromChar(hWnd, SelMax(pData));
        return (SelMin(pData) - pData->Lines[la].iStart) + (pData->Lines[lb].iStart + pData->Lines[lb].iLen - SelMax(pData));
        }
      return pData->Lines[LineFromChar(hWnd, i)].iLen;
      }
    case EM_LINEFROMCHAR:
      {
      int i = (int)(INT_PTR)wParam;
      if (i == -1) i = pData->iCaret;
      return IsMulti(hWnd) ? LineFromChar(hWnd, i) : 0;
      }
    case EM_GETFIRSTVISIBLELINE:
      if (IsMulti(hWnd)) return pData->iFirstLine;
      return CharFromPoint(hWnd, POINT{ (LONG)FormatRect(hWnd).left, 0 });
    case EM_GETLINE:
      {
      int l = IsMulti(hWnd) ? (int)(INT_PTR)wParam : 0;
      char *pBuf = (char*)lParam;
      if (!pBuf || l < 0 || l >= (int)pData->Lines.size()) return 0;
      int iMax = *(WORD*)pBuf;
      const EditLine &line = pData->Lines[l];
      int n = std::min(iMax, line.iLen);
      memcpy(pBuf, Text(hWnd).c_str() + line.iStart, n);
      // Win32 terminates only if there is room
      if (n < iMax) pBuf[n] = 0;
      return n;
      }
    case EM_REPLACESEL:
      ReplaceSel(hWnd, (const char*)lParam, (BOOL)wParam, TRUE);
      return 0;
    case EM_LIMITTEXT: // = EM_SETLIMITTEXT
      pData->iLimit = wParam ? (int)std::min<WPARAM>(wParam, (WPARAM)DefaultLimit) : DefaultLimit;
      return 0;
    case EM_GETLIMITTEXT:
      return pData->iLimit;
    case EM_SETREADONLY:
      if (wParam) hWnd->dwStyle |= ES_READONLY;
      else hWnd->dwStyle &= ~ES_READONLY;
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
    case EM_SETMARGINS:
      if (wParam & EC_LEFTMARGIN) pData->iLeftMargin = (wParam & EC_USEFONTINFO) ? 1 : LOWORD(lParam);
      if (wParam & EC_RIGHTMARGIN) pData->iRightMargin = (wParam & EC_USEFONTINFO) ? 1 : HIWORD(lParam);
      Layout(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case EM_GETMARGINS:
      return MAKELONG(pData->iLeftMargin, pData->iRightMargin);
    case EM_SETPASSWORDCHAR:
      if (IsMulti(hWnd)) return 0;
      pData->chPassword = (char)wParam;
      if (wParam) hWnd->dwStyle |= ES_PASSWORD;
      else hWnd->dwStyle &= ~ES_PASSWORD;
      Layout(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case EM_GETPASSWORDCHAR:
      return (BYTE)pData->chPassword;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
