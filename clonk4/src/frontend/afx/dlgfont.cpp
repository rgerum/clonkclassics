/* Port: mini MFC for the Clonk 4 frontend: the font dialog (CFontDialog, ChooseFont) */

/* Port: comdlg32's Font dialog as an own modal dialog: face, style and
   size lists, the effects (strike-out, underline, colour) and a sample.
   The faces are the frontend's fonts under their 1998 names; they all draw
   with the one bitmap font (gditext.cpp). CF_LIMITSIZE, CF_EFFECTS,
   CF_INITTOLOGFONTSTRUCT, CF_USESTYLE, CF_NOSTYLESEL/NOSIZESEL/NOFACESEL
   are honoured; hooks and templates are not called. CProgramPage uses it
   for the frontend font. CFontDialog is MFC 4.2's (dlgfnt.cpp). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <string>

#ifndef BOLD_FONTTYPE
#define BOLD_FONTTYPE    0x0100
#define ITALIC_FONTTYPE  0x0200
#define REGULAR_FONTTYPE 0x0400
#endif
#ifndef WM_CHOOSEFONT_GETLOGFONT
#define WM_CHOOSEFONT_GETLOGFONT (WM_USER + 1)
#endif

//==================================================================================
// The font dialog
//==================================================================================

namespace
{

enum
  {
  IDC_FACELABEL = 1088, IDC_FACE = 1136,  // stc1, cmb1 (a list here)
  IDC_STYLELABEL = 1089, IDC_STYLE = 1137, // stc2, cmb2
  IDC_SIZELABEL = 1090, IDC_SIZE = 1138,  // stc3, cmb3
  IDC_EFFECTS = 1072,                     // grp1
  IDC_STRIKEOUT = 1040, IDC_UNDERLINE = 1041, // chx1, chx2
  IDC_COLORLABEL = 1091, IDC_COLOR = 1139, // stc4, cmb4
  IDC_SAMPLEGROUP = 1073, IDC_SAMPLE = 1092 // grp2, stc5
  };

const char *const Faces[] = { "Arial", "Courier New", "MS Sans Serif", "MS Serif", "System", "Times New Roman" };
const int Sizes[] = { 8, 9, 10, 11, 12, 14, 16, 18, 20, 22, 24, 26, 28, 36, 48, 72 };
const char *const Styles[] = { "Regular", "Italic", "Bold", "Bold Italic" };
struct NamedColor { const char *szName; COLORREF cr; };
const NamedColor Colors[] = {
  { "Black", RGB(0, 0, 0) }, { "Maroon", RGB(128, 0, 0) }, { "Green", RGB(0, 128, 0) }, { "Olive", RGB(128, 128, 0) },
  { "Navy", RGB(0, 0, 128) }, { "Purple", RGB(128, 0, 128) }, { "Teal", RGB(0, 128, 128) }, { "Gray", RGB(128, 128, 128) },
  { "Silver", RGB(192, 192, 192) }, { "Red", RGB(255, 0, 0) }, { "Lime", RGB(0, 255, 0) }, { "Yellow", RGB(255, 255, 0) },
  { "Blue", RGB(0, 0, 255) }, { "Fuchsia", RGB(255, 0, 255) }, { "Aqua", RGB(0, 255, 255) }, { "White", RGB(255, 255, 255) } };

struct FontDlgData
  {
  LPCHOOSEFONT pcf;
  LOGFONT lf;
  int iSize;      // points
  COLORREF crColor;
  HFONT hSample;
  };

int CurSel(HWND hDlg, int id) { return (int)SendDlgItemMessage(hDlg, id, LB_GETCURSEL, 0, 0); }

// The dialog's choice into the LOGFONT
void ReadChoice(HWND hDlg, FontDlgData *pData)
  {
  char szBuf[LF_FACESIZE];
  int i = CurSel(hDlg, IDC_FACE);
  if (i >= 0 && SendDlgItemMessage(hDlg, IDC_FACE, LB_GETTEXT, i, (LPARAM)szBuf) > 0) lstrcpyn(pData->lf.lfFaceName, szBuf, LF_FACESIZE);
  i = CurSel(hDlg, IDC_STYLE);
  if (i >= 0)
    {
    pData->lf.lfWeight = (i >= 2) ? FW_BOLD : FW_NORMAL;
    pData->lf.lfItalic = (i & 1) ? TRUE : FALSE;
    }
  i = CurSel(hDlg, IDC_SIZE);
  if (i >= 0) pData->iSize = (int)SendDlgItemMessage(hDlg, IDC_SIZE, LB_GETITEMDATA, i, 0);
  if (pData->pcf->Flags & CF_EFFECTS)
    {
    pData->lf.lfStrikeOut = IsDlgButtonChecked(hDlg, IDC_STRIKEOUT) ? TRUE : FALSE;
    pData->lf.lfUnderline = IsDlgButtonChecked(hDlg, IDC_UNDERLINE) ? TRUE : FALSE;
    int iColor = (int)SendDlgItemMessage(hDlg, IDC_COLOR, CB_GETCURSEL, 0, 0);
    if (iColor >= 0) pData->crColor = Colors[iColor].cr;
    }
  // 96 dpi
  pData->lf.lfHeight = -MulDiv(pData->iSize, 96, 72);
  pData->lf.lfWidth = 0;
  }

void UpdateSample(HWND hDlg, FontDlgData *pData)
  {
  ReadChoice(hDlg, pData);
  HFONT hOld = pData->hSample;
  pData->hSample = CreateFontIndirect(&pData->lf);
  SendDlgItemMessage(hDlg, IDC_SAMPLE, WM_SETFONT, (WPARAM)pData->hSample, TRUE);
  if (hOld) DeleteObject(hOld);
  InvalidateRect(GetDlgItem(hDlg, IDC_SAMPLE), NULL, TRUE);
  }

void SelectString(HWND hDlg, int id, const char *sz)
  {
  int i = (int)SendDlgItemMessage(hDlg, id, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)sz);
  SendDlgItemMessage(hDlg, id, LB_SETCURSEL, i >= 0 ? i : 0, 0);
  }

INT_PTR CALLBACK FontDlgProc(HWND hDlg, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  FontDlgData *pData = (FontDlgData*)GetWindowLongPtr(hDlg, DWL_USER);
  switch (nMsg)
    {
    case WM_INITDIALOG:
      {
      pData = (FontDlgData*)lParam;
      SetWindowLongPtr(hDlg, DWL_USER, (LONG_PTR)pData);
      LPCHOOSEFONT pcf = pData->pcf;
      for (const char *szFace : Faces) SendDlgItemMessage(hDlg, IDC_FACE, LB_ADDSTRING, 0, (LPARAM)szFace);
      for (const char *szStyle : Styles) SendDlgItemMessage(hDlg, IDC_STYLE, LB_ADDSTRING, 0, (LPARAM)szStyle);
      for (int iSize : Sizes)
        {
        if ((pcf->Flags & CF_LIMITSIZE) && (iSize < pcf->nSizeMin || iSize > pcf->nSizeMax)) continue;
        char szSize[16];
        sprintf(szSize, "%d", iSize);
        int i = (int)SendDlgItemMessage(hDlg, IDC_SIZE, LB_ADDSTRING, 0, (LPARAM)szSize);
        SendDlgItemMessage(hDlg, IDC_SIZE, LB_SETITEMDATA, i, iSize);
        }
      for (const NamedColor &c : Colors) SendDlgItemMessage(hDlg, IDC_COLOR, CB_ADDSTRING, 0, (LPARAM)c.szName);
      // The initial choice
      SelectString(hDlg, IDC_FACE, pData->lf.lfFaceName[0] ? pData->lf.lfFaceName : "MS Sans Serif");
      int iStyle = ((pData->lf.lfWeight >= FW_SEMIBOLD) ? 2 : 0) + (pData->lf.lfItalic ? 1 : 0);
      if ((pcf->Flags & CF_USESTYLE) && pcf->lpszStyle)
        for (int i = 0; i < 4; i++) if (!lstrcmpi(pcf->lpszStyle, Styles[i])) iStyle = i;
      SendDlgItemMessage(hDlg, IDC_STYLE, LB_SETCURSEL, iStyle, 0);
      char szSize[16];
      sprintf(szSize, "%d", pData->iSize);
      int iSizeSel = (int)SendDlgItemMessage(hDlg, IDC_SIZE, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)szSize);
      if (iSizeSel < 0)
        {
        // The nearest size in the list
        int n = (int)SendDlgItemMessage(hDlg, IDC_SIZE, LB_GETCOUNT, 0, 0), iBest = INT_MAX;
        for (int i = 0; i < n; i++)
          {
          int d = abs((int)SendDlgItemMessage(hDlg, IDC_SIZE, LB_GETITEMDATA, i, 0) - pData->iSize);
          if (d < iBest) { iBest = d; iSizeSel = i; }
          }
        }
      SendDlgItemMessage(hDlg, IDC_SIZE, LB_SETCURSEL, iSizeSel, 0);
      if (pcf->Flags & CF_EFFECTS)
        {
        CheckDlgButton(hDlg, IDC_STRIKEOUT, pData->lf.lfStrikeOut ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_UNDERLINE, pData->lf.lfUnderline ? BST_CHECKED : BST_UNCHECKED);
        int iColor = 0;
        for (int i = 0; i < 16; i++) if (Colors[i].cr == (pcf->rgbColors & 0xffffff)) iColor = i;
        SendDlgItemMessage(hDlg, IDC_COLOR, CB_SETCURSEL, iColor, 0);
        }
      EnableWindow(GetDlgItem(hDlg, IDC_FACE), !(pcf->Flags & CF_NOFACESEL));
      EnableWindow(GetDlgItem(hDlg, IDC_STYLE), !(pcf->Flags & CF_NOSTYLESEL));
      EnableWindow(GetDlgItem(hDlg, IDC_SIZE), !(pcf->Flags & CF_NOSIZESEL));
      UpdateSample(hDlg, pData);
      return TRUE;
      }
    case WM_CTLCOLORSTATIC:
      if (pData && (HWND)lParam == GetDlgItem(hDlg, IDC_SAMPLE))
        {
        SetTextColor((HDC)wParam, pData->crColor);
        SetBkColor((HDC)wParam, GetSysColor(COLOR_BTNFACE));
        return (INT_PTR)GetSysColorBrush(COLOR_BTNFACE);
        }
      return FALSE;
    case WM_CHOOSEFONT_GETLOGFONT:
      if (pData && lParam)
        {
        ReadChoice(hDlg, pData);
        *(LOGFONT*)lParam = pData->lf;
        }
      return TRUE;
    case WM_COMMAND:
      if (!pData) return FALSE;
      switch (LOWORD(wParam))
        {
        case IDOK:
          ReadChoice(hDlg, pData);
          EndDialog(hDlg, IDOK);
          return TRUE;
        case IDCANCEL:
          EndDialog(hDlg, IDCANCEL);
          return TRUE;
        case IDC_FACE: case IDC_STYLE: case IDC_SIZE:
          if (HIWORD(wParam) == LBN_SELCHANGE) UpdateSample(hDlg, pData);
          if (HIWORD(wParam) == LBN_DBLCLK) { ReadChoice(hDlg, pData); EndDialog(hDlg, IDOK); }
          return TRUE;
        case IDC_STRIKEOUT: case IDC_UNDERLINE:
          if (HIWORD(wParam) == BN_CLICKED) UpdateSample(hDlg, pData);
          return TRUE;
        case IDC_COLOR:
          if (HIWORD(wParam) == CBN_SELCHANGE) UpdateSample(hDlg, pData);
          return TRUE;
        }
      return FALSE;
    }
  return FALSE;
  }

void AddItem(AfxDlgTemplate &t, const char *szClass, const char *szText, WORD wID, DWORD dwStyle, short x, short y, short cx, short cy, DWORD dwExStyle = 0)
  {
  AfxDlgItem Item;
  Item.dwStyle = WS_CHILD | WS_VISIBLE | dwStyle;
  Item.dwExStyle = dwExStyle;
  Item.x = x; Item.y = y; Item.cx = cx; Item.cy = cy;
  Item.wID = wID;
  Item.strClass = szClass;
  Item.strText = szText ? szText : "";
  Item.wTextOrdinal = 0;
  t.Items.push_back(Item);
  }

} // namespace

BOOL ChooseFont(LPCHOOSEFONT lpcf)
  {
  if (!lpcf || !lpcf->lpLogFont) return FALSE;
  FontDlgData Data;
  Data.pcf = lpcf;
  Data.hSample = NULL;
  Data.crColor = lpcf->rgbColors & 0xffffff;
  if (lpcf->Flags & CF_INITTOLOGFONTSTRUCT) Data.lf = *lpcf->lpLogFont;
  else { memset(&Data.lf, 0, sizeof(Data.lf)); strcpy(Data.lf.lfFaceName, "MS Sans Serif"); Data.lf.lfHeight = -11; Data.lf.lfWeight = FW_NORMAL; }
  // Points from the LOGFONT (96 dpi)
  if (Data.lf.lfHeight < 0) Data.iSize = MulDiv(-Data.lf.lfHeight, 72, 96);
  else if (Data.lf.lfHeight > 0) Data.iSize = MulDiv(Data.lf.lfHeight * 8 / 10, 72, 96);
  else Data.iSize = 8;
  if (Data.iSize <= 0) Data.iSize = 8;
  // The dialog (dialog units)
  BOOL fEffects = (lpcf->Flags & CF_EFFECTS) != 0;
  AfxDlgTemplate t;
  t.dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_SETFONT | DS_3DLOOK | DS_CENTER;
  t.dwExStyle = WS_EX_DLGMODALFRAME;
  t.x = t.y = 0; t.cx = 264; t.cy = 156;
  t.strTitle = "Font";
  t.wPointSize = 8;
  t.strFont = "MS Sans Serif";
  AddItem(t, "Static", "&Font:", IDC_FACELABEL, SS_LEFT, 7, 7, 98, 9);
  AddItem(t, "ListBox", "", IDC_FACE, LBS_NOTIFY | LBS_SORT | LBS_HASSTRINGS | WS_VSCROLL | WS_TABSTOP | WS_GROUP, 7, 17, 98, 76, WS_EX_CLIENTEDGE);
  AddItem(t, "Static", "Font st&yle:", IDC_STYLELABEL, SS_LEFT, 110, 7, 74, 9);
  AddItem(t, "ListBox", "", IDC_STYLE, LBS_NOTIFY | LBS_HASSTRINGS | WS_VSCROLL | WS_TABSTOP | WS_GROUP, 110, 17, 74, 76, WS_EX_CLIENTEDGE);
  AddItem(t, "Static", "&Size:", IDC_SIZELABEL, SS_LEFT, 189, 7, 30, 9);
  AddItem(t, "ListBox", "", IDC_SIZE, LBS_NOTIFY | LBS_HASSTRINGS | WS_VSCROLL | WS_TABSTOP | WS_GROUP, 189, 17, 30, 76, WS_EX_CLIENTEDGE);
  AddItem(t, "Button", "OK", IDOK, BS_DEFPUSHBUTTON | WS_TABSTOP | WS_GROUP, 226, 17, 30, 14);
  AddItem(t, "Button", "Cancel", IDCANCEL, BS_PUSHBUTTON | WS_TABSTOP, 226, 35, 30, 14);
  if (fEffects)
    {
    AddItem(t, "Button", "Effects", IDC_EFFECTS, BS_GROUPBOX | WS_GROUP, 7, 98, 98, 52);
    AddItem(t, "Button", "Stri&keout", IDC_STRIKEOUT, BS_AUTOCHECKBOX | WS_TABSTOP | WS_GROUP, 13, 109, 49, 10);
    AddItem(t, "Button", "&Underline", IDC_UNDERLINE, BS_AUTOCHECKBOX | WS_TABSTOP, 13, 121, 51, 10);
    AddItem(t, "Static", "&Color:", IDC_COLORLABEL, SS_LEFT, 13, 135, 24, 9);
    AddItem(t, "ComboBox", "", IDC_COLOR, CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 38, 133, 61, 100);
    }
  AddItem(t, "Button", "Sample", IDC_SAMPLEGROUP, BS_GROUPBOX | WS_GROUP, 110, 98, 146, 52);
  AddItem(t, "Static", "AaBbYyZz", IDC_SAMPLE, SS_CENTER | SS_CENTERIMAGE | SS_NOPREFIX, 116, 108, 134, 36);
  HWND hDlg = AfxCreateDialog(lpcf->hInstance ? lpcf->hInstance : AfxGetResourceHandle(), t, lpcf->hwndOwner, FontDlgProc, (LPARAM)&Data);
  if (!hDlg) return FALSE;
  ShowWindow(hDlg, SW_SHOW);
  INT_PTR iResult = AfxRunModalLoop(hDlg);
  if (IsWindow(hDlg)) DestroyWindow(hDlg);
  if (Data.hSample) DeleteObject(Data.hSample);
  if (iResult != IDOK) return FALSE;
  // The choice
  *lpcf->lpLogFont = Data.lf;
  lpcf->iPointSize = Data.iSize * 10;
  lpcf->rgbColors = Data.crColor;
  lpcf->nFontType = SCREEN_FONTTYPE | (Data.lf.lfWeight >= FW_SEMIBOLD ? BOLD_FONTTYPE : REGULAR_FONTTYPE) | (Data.lf.lfItalic ? ITALIC_FONTTYPE : 0);
  if ((lpcf->Flags & CF_USESTYLE) && lpcf->lpszStyle)
    strcpy(lpcf->lpszStyle, Styles[(Data.lf.lfWeight >= FW_SEMIBOLD ? 2 : 0) + (Data.lf.lfItalic ? 1 : 0)]);
  return TRUE;
  }

//==================================================================================
// CFontDialog
//==================================================================================

// 4.07 lib: 0x43cd51
CFontDialog::CFontDialog(LPLOGFONT lplfInitial, DWORD dwFlags, CDC *pdcPrinter, CWnd *pParentWnd) : CCommonDialog(pParentWnd)
  {
  memset(&m_cf, 0, sizeof(m_cf));
  memset(&m_lf, 0, sizeof(m_lf));
  memset(&m_szStyleName, 0, sizeof(m_szStyleName));
  m_nIDHelp = 0x7008; // AFX_IDD_FONT
  m_cf.lStructSize = sizeof(m_cf);
  m_cf.lpszStyle = (LPTSTR)&m_szStyleName;
  // Port: no hook procedure (MFC's _AfxCommDlgProc)
  m_cf.Flags = dwFlags;
  if (lplfInitial)
    {
    m_cf.lpLogFont = lplfInitial;
    m_cf.Flags |= CF_INITTOLOGFONTSTRUCT;
    memcpy(&m_lf, m_cf.lpLogFont, sizeof(m_lf));
    }
  else
    m_cf.lpLogFont = &m_lf;
  if (pdcPrinter)
    {
    m_cf.hDC = pdcPrinter->m_hDC;
    m_cf.Flags |= CF_PRINTERFONTS;
    }
  }

CFontDialog::~CFontDialog()
  {
  }

// 4.07 lib: 0x43ce4f
int CFontDialog::DoModal()
  {
  ASSERT_VALID(this);
  m_cf.hwndOwner = PreModal();
  int nResult = ::ChooseFont(&m_cf);
  PostModal();
  if (nResult == IDOK && m_cf.lpLogFont != NULL) memcpy(&m_lf, m_cf.lpLogFont, sizeof(m_lf));
  return nResult ? nResult : IDCANCEL;
  }

void CFontDialog::GetCurrentFont(LPLOGFONT lplf)
  {
  ASSERT(lplf != NULL);
  if (m_hWnd != NULL) SendMessage(WM_CHOOSEFONT_GETLOGFONT, 0, (LPARAM)lplf);
  else *lplf = *m_cf.lpLogFont;
  }
