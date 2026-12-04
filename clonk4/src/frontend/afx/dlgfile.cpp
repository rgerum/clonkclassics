/* Port: mini MFC for the Clonk 4 frontend: the file dialogs (CFileDialog, GetOpenFileName) */

/* Port: comdlg32's Open and Save As dialogs are an own simple browser: a
   modal dialog with the folder above the current one ("Look in"), a list
   of the folders and the files that match the selected filter, the file
   name and the filter. The OPENFILENAME flags the frontend uses are
   honoured (OFN_FILEMUSTEXIST, OFN_PATHMUSTEXIST, OFN_OVERWRITEPROMPT,
   OFN_HIDEREADONLY, OFN_NOCHANGEDIR, lpstrDefExt, the filter index).
   OFN_ALLOWMULTISELECT returns one file; hooks and templates are not
   called. Paths keep the 1998 form with '\'. CCommonDialog and CFileDialog
   are MFC 4.2's (dlgcomm.cpp, dlgfile.cpp). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <StdFile.h>

#include <algorithm>
#include <string>

static DWORD CommDlgError = 0;

//==================================================================================
// The browser dialog
//==================================================================================

namespace
{

enum
  {
  IDC_LOOKIN = 1137,     // comdlg32's cmb2
  IDC_UP = 1101,
  IDC_FILES = 1120,      // lst1
  IDC_NAMELABEL = 1090,  // stc3
  IDC_NAME = 1152,       // edt1
  IDC_TYPELABEL = 1089,  // stc2
  IDC_TYPE = 1136,       // cmb1
  IDC_READONLY = 1040,   // chx1
  IDC_LOOKINLABEL = 1091 // stc4
  };

struct FileEntry
  {
  std::string strName;
  BOOL fDir;
  };

struct FileDlgData
  {
  LPOPENFILENAME pofn;
  BOOL fSave;
  std::string strDir;                    // without a trailing '\' (except the root)
  std::vector<std::string> FilterNames, FilterPatterns;
  int iFilter;                           // 0-based
  std::vector<FileEntry> Entries;
  std::vector<std::string> LookIn;       // the folders of the "Look in" box
  };

std::string ToLower(std::string s) { for (char &c : s) c = (char)tolower((unsigned char)c); return s; }

BOOL IsRoot(const std::string &strDir)
  {
  return strDir == "\\" || (strDir.size() == 3 && strDir[1] == ':' && strDir[2] == '\\') || strDir.empty();
  }

std::string JoinPath(const std::string &strDir, const std::string &strName)
  {
  if (strDir.empty()) return strName;
  if (strDir.back() == '\\') return strDir + strName;
  return strDir + "\\" + strName;
  }

std::string ParentDir(const std::string &strDir)
  {
  if (IsRoot(strDir)) return strDir;
  size_t i = strDir.find_last_of('\\');
  if (i == std::string::npos) return strDir;
  std::string str = strDir.substr(0, i);
  if (str.empty()) return "\\";
  if (str.size() == 2 && str[1] == ':') return str + "\\";
  return str;
  }

// The attributes of a path, or -1 if it does not exist
int PathAttributes(const std::string &strPath)
  {
  if (IsRoot(strPath)) return _A_SUBDIR;
  std::string str = strPath;
  while (str.size() > 1 && str.back() == '\\') str.pop_back();
  _finddata_t fdt;
  intptr_t h = _findfirst(str.c_str(), &fdt);
  if (h < 0) return -1;
  _findclose(h);
  return (int)fdt.attrib;
  }

BOOL HasWildcard(const std::string &str) { return str.find_first_of("*?") != std::string::npos; }

std::string MakeAbsolute(const std::string &strDir, const std::string &strName)
  {
  if (strName.empty()) return strDir;
  if (strName[0] == '\\' || (strName.size() > 1 && strName[1] == ':')) return strName;
  std::string strPath = strDir;
  // Resolve "." and ".." components
  size_t iPos = 0;
  while (iPos <= strName.size())
    {
    size_t iEnd = strName.find('\\', iPos);
    if (iEnd == std::string::npos) iEnd = strName.size();
    std::string strPart = strName.substr(iPos, iEnd - iPos);
    if (strPart == "..") strPath = ParentDir(strPath);
    else if (!strPart.empty() && strPart != ".") strPath = JoinPath(strPath, strPart);
    iPos = iEnd + 1;
    }
  return strPath;
  }

void ParseFilter(FileDlgData *pData)
  {
  const char *p = pData->pofn->lpstrFilter;
  if (p)
    while (*p)
      {
      std::string strName = p;
      p += strName.size() + 1;
      if (!*p) break;
      std::string strPattern = p;
      p += strPattern.size() + 1;
      pData->FilterNames.push_back(strName);
      pData->FilterPatterns.push_back(strPattern);
      }
  if (pData->FilterPatterns.empty()) { pData->FilterNames.push_back("All Files (*.*)"); pData->FilterPatterns.push_back("*.*"); }
  int iIndex = (int)pData->pofn->nFilterIndex;
  pData->iFilter = (iIndex >= 1 && iIndex <= (int)pData->FilterPatterns.size()) ? iIndex - 1 : 0;
  }

void Fill(HWND hDlg, FileDlgData *pData, const std::string *pPatternOverride = NULL)
  {
  pData->Entries.clear();
  _finddata_t fdt;
  // Folders
  intptr_t h = _findfirst(JoinPath(pData->strDir, "*").c_str(), &fdt);
  if (h >= 0)
    {
    do
      if ((fdt.attrib & _A_SUBDIR) && strcmp(fdt.name, ".") && strcmp(fdt.name, ".."))
        pData->Entries.push_back({ fdt.name, TRUE });
    while (_findnext(h, &fdt) == 0);
    _findclose(h);
    }
  std::sort(pData->Entries.begin(), pData->Entries.end(), [](const FileEntry &a, const FileEntry &b) { return ToLower(a.strName) < ToLower(b.strName); });
  // Files of the filter's patterns
  std::string strPatterns = pPatternOverride ? *pPatternOverride : pData->FilterPatterns[pData->iFilter];
  std::vector<FileEntry> Files;
  size_t iPos = 0;
  while (iPos <= strPatterns.size())
    {
    size_t iEnd = strPatterns.find(';', iPos);
    if (iEnd == std::string::npos) iEnd = strPatterns.size();
    std::string strPattern = strPatterns.substr(iPos, iEnd - iPos);
    while (!strPattern.empty() && strPattern[0] == ' ') strPattern.erase(0, 1);
    if (!strPattern.empty())
      {
      h = _findfirst(JoinPath(pData->strDir, strPattern).c_str(), &fdt);
      if (h >= 0)
        {
        do
          if (!(fdt.attrib & _A_SUBDIR))
            {
            BOOL fDup = FALSE;
            for (const FileEntry &e : Files) if (e.strName == fdt.name) fDup = TRUE;
            if (!fDup) Files.push_back({ fdt.name, FALSE });
            }
        while (_findnext(h, &fdt) == 0);
        _findclose(h);
        }
      }
    iPos = iEnd + 1;
    }
  std::sort(Files.begin(), Files.end(), [](const FileEntry &a, const FileEntry &b) { return ToLower(a.strName) < ToLower(b.strName); });
  pData->Entries.insert(pData->Entries.end(), Files.begin(), Files.end());
  // The list
  HWND hList = GetDlgItem(hDlg, IDC_FILES);
  SendMessage(hList, WM_SETREDRAW, FALSE, 0);
  SendMessage(hList, LB_RESETCONTENT, 0, 0);
  for (size_t i = 0; i < pData->Entries.size(); i++)
    {
    int iItem = (int)SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)pData->Entries[i].strName.c_str());
    SendMessage(hList, LB_SETITEMDATA, iItem, (LPARAM)i);
    }
  SendMessage(hList, WM_SETREDRAW, TRUE, 0);
  InvalidateRect(hList, NULL, TRUE);
  // "Look in": the folder and its parents
  HWND hLookIn = GetDlgItem(hDlg, IDC_LOOKIN);
  SendMessage(hLookIn, CB_RESETCONTENT, 0, 0);
  pData->LookIn.clear();
  std::string strDir = pData->strDir;
  for (;;)
    {
    pData->LookIn.insert(pData->LookIn.begin(), strDir);
    if (IsRoot(strDir)) break;
    std::string strParent = ParentDir(strDir);
    if (strParent == strDir) break;
    strDir = strParent;
    }
  for (size_t i = 0; i < pData->LookIn.size(); i++)
    {
    const std::string &s = pData->LookIn[i];
    std::string strShow = std::string(i * 2, ' ');
    size_t iSlash = s.find_last_of('\\');
    strShow += (IsRoot(s) || iSlash == std::string::npos) ? s : s.substr(iSlash + 1);
    SendMessage(hLookIn, CB_ADDSTRING, 0, (LPARAM)strShow.c_str());
    }
  SendMessage(hLookIn, CB_SETCURSEL, pData->LookIn.size() - 1, 0);
  EnableWindow(GetDlgItem(hDlg, IDC_UP), !IsRoot(pData->strDir));
  }

void ChangeDir(HWND hDlg, FileDlgData *pData, const std::string &strDir)
  {
  if (PathAttributes(strDir) < 0) return;
  pData->strDir = strDir;
  Fill(hDlg, pData);
  }

BOOL Ask(HWND hDlg, FileDlgData *pData, const std::string &strText, UINT nType)
  {
  char szTitle[128];
  GetWindowText(hDlg, szTitle, sizeof(szTitle));
  return MessageBox(hDlg, strText.c_str(), szTitle, nType);
  }

// The file name typed or chosen; TRUE when the dialog may close
BOOL OnOK(HWND hDlg, FileDlgData *pData)
  {
  char szName[MAX_PATH];
  GetDlgItemText(hDlg, IDC_NAME, szName, sizeof(szName));
  std::string strName = szName;
  while (!strName.empty() && strName.back() == ' ') strName.pop_back();
  while (!strName.empty() && strName[0] == ' ') strName.erase(0, 1);
  if (strName.size() > 1 && strName[0] == '"' && strName.back() == '"') strName = strName.substr(1, strName.size() - 2);
  // A folder from the list
  HWND hList = GetDlgItem(hDlg, IDC_FILES);
  if (strName.empty())
    {
    int iSel = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
    if (iSel >= 0)
      {
      size_t i = (size_t)SendMessage(hList, LB_GETITEMDATA, iSel, 0);
      if (i < pData->Entries.size() && pData->Entries[i].fDir) { ChangeDir(hDlg, pData, JoinPath(pData->strDir, pData->Entries[i].strName)); return FALSE; }
      }
    return FALSE;
    }
  // Wildcards: a new filter
  if (HasWildcard(strName))
    {
    Fill(hDlg, pData, &strName);
    return FALSE;
    }
  std::string strPath = MakeAbsolute(pData->strDir, strName);
  int iAttr = PathAttributes(strPath);
  if (iAttr >= 0 && (iAttr & _A_SUBDIR))
    {
    ChangeDir(hDlg, pData, strPath);
    SetDlgItemText(hDlg, IDC_NAME, "");
    return FALSE;
    }
  // The default extension
  size_t iSlash = strPath.find_last_of('\\');
  std::string strFile = (iSlash == std::string::npos) ? strPath : strPath.substr(iSlash + 1);
  if (strFile.find('.') == std::string::npos && pData->pofn->lpstrDefExt && *pData->pofn->lpstrDefExt)
    {
    strPath += std::string(".") + pData->pofn->lpstrDefExt;
    strFile += std::string(".") + pData->pofn->lpstrDefExt;
    iAttr = PathAttributes(strPath);
    }
  DWORD dwFlags = pData->pofn->Flags;
  std::string strFolder = (iSlash == std::string::npos) ? pData->strDir : strPath.substr(0, iSlash);
  if (strFolder.empty()) strFolder = "\\";
  if ((dwFlags & (OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST)) && PathAttributes(strFolder) < 0)
    {
    Ask(hDlg, pData, strPath + "\nPath does not exist.\nCheck the path and try again.", MB_OK | MB_ICONEXCLAMATION);
    return FALSE;
    }
  if ((dwFlags & OFN_FILEMUSTEXIST) && iAttr < 0)
    {
    Ask(hDlg, pData, strPath + "\nFile not found.\nPlease verify the correct file name was given.", MB_OK | MB_ICONEXCLAMATION);
    return FALSE;
    }
  if (pData->fSave && (dwFlags & OFN_OVERWRITEPROMPT) && iAttr >= 0)
    {
    if (Ask(hDlg, pData, strPath + " already exists.\nDo you want to replace it?", MB_YESNO | MB_ICONEXCLAMATION) != IDYES)
      return FALSE;
    }
  if (!pData->fSave && (dwFlags & OFN_CREATEPROMPT) && iAttr < 0)
    {
    if (Ask(hDlg, pData, strPath + "\nThis file does not exist.\nDo you want to create it?", MB_YESNO | MB_ICONQUESTION) != IDYES)
      return FALSE;
    }
  // The result
  LPOPENFILENAME pofn = pData->pofn;
  if (!pofn->lpstrFile || strPath.size() + 1 > pofn->nMaxFile)
    {
    CommDlgError = 0x3003; // FNERR_BUFFERTOOSMALL
    if (pofn->lpstrFile && pofn->nMaxFile >= 2) *(WORD*)pofn->lpstrFile = (WORD)(strPath.size() + 1);
    return TRUE;
    }
  strcpy(pofn->lpstrFile, strPath.c_str());
  size_t iFileOffset = strPath.size() - strFile.size();
  pofn->nFileOffset = (WORD)iFileOffset;
  size_t iDot = strFile.find_last_of('.');
  pofn->nFileExtension = (iDot == std::string::npos) ? 0 : (WORD)(iFileOffset + iDot + 1);
  if (pofn->lpstrFileTitle && pofn->nMaxFileTitle) lstrcpyn(pofn->lpstrFileTitle, strFile.c_str(), pofn->nMaxFileTitle);
  pofn->nFilterIndex = pData->iFilter + 1;
  if (pofn->lpstrDefExt && iDot != std::string::npos && ToLower(strFile.substr(iDot + 1)) != ToLower(pofn->lpstrDefExt))
    pofn->Flags |= OFN_EXTENSIONDIFFERENT;
  else
    pofn->Flags &= ~OFN_EXTENSIONDIFFERENT;
  if (!(dwFlags & OFN_HIDEREADONLY))
    {
    if (IsDlgButtonChecked(hDlg, IDC_READONLY)) pofn->Flags |= OFN_READONLY;
    else pofn->Flags &= ~OFN_READONLY;
    }
  if (!(dwFlags & OFN_NOCHANGEDIR)) SetCurrentDirectory(pData->strDir.c_str());
  return TRUE;
  }

// 16x16 folder and document pictures for the list
void DrawEntryIcon(HDC hDC, int x, int y, BOOL fDir)
  {
  HBRUSH hbrDark = CreateSolidBrush(fDir ? RGB(128, 128, 0) : RGB(0, 0, 0));
  HBRUSH hbrFill = CreateSolidBrush(fDir ? RGB(255, 255, 128) : RGB(255, 255, 255));
  RECT rc;
  if (fDir)
    {
    rc = AfxRect(x + 1, y + 3, x + 7, y + 5); FillRect(hDC, &rc, hbrDark);
    rc = AfxRect(x + 1, y + 4, x + 15, y + 14); FillRect(hDC, &rc, hbrDark);
    rc = AfxRect(x + 2, y + 5, x + 14, y + 13); FillRect(hDC, &rc, hbrFill);
    }
  else
    {
    rc = AfxRect(x + 3, y + 1, x + 13, y + 15); FillRect(hDC, &rc, hbrDark);
    rc = AfxRect(x + 4, y + 2, x + 12, y + 14); FillRect(hDC, &rc, hbrFill);
    rc = AfxRect(x + 5, y + 5, x + 11, y + 6); FillRect(hDC, &rc, (HBRUSH)GetStockObject(GRAY_BRUSH));
    rc = AfxRect(x + 5, y + 8, x + 11, y + 9); FillRect(hDC, &rc, (HBRUSH)GetStockObject(GRAY_BRUSH));
    rc = AfxRect(x + 5, y + 11, x + 9, y + 12); FillRect(hDC, &rc, (HBRUSH)GetStockObject(GRAY_BRUSH));
    }
  DeleteObject(hbrDark);
  DeleteObject(hbrFill);
  }

INT_PTR CALLBACK FileDlgProc(HWND hDlg, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  FileDlgData *pData = (FileDlgData*)GetWindowLongPtr(hDlg, DWL_USER);
  switch (nMsg)
    {
    case WM_INITDIALOG:
      {
      pData = (FileDlgData*)lParam;
      SetWindowLongPtr(hDlg, DWL_USER, (LONG_PTR)pData);
      HWND hType = GetDlgItem(hDlg, IDC_TYPE);
      for (const std::string &s : pData->FilterNames) SendMessage(hType, CB_ADDSTRING, 0, (LPARAM)s.c_str());
      SendMessage(hType, CB_SETCURSEL, pData->iFilter, 0);
      SendDlgItemMessage(hDlg, IDC_FILES, LB_SETCOLUMNWIDTH, 140, 0);
      // The initial name (without its folder)
      std::string strFile = pData->pofn->lpstrFile ? pData->pofn->lpstrFile : "";
      size_t iSlash = strFile.find_last_of('\\');
      if (iSlash != std::string::npos) strFile = strFile.substr(iSlash + 1);
      SetDlgItemText(hDlg, IDC_NAME, strFile.c_str());
      if (pData->pofn->Flags & OFN_READONLY) CheckDlgButton(hDlg, IDC_READONLY, BST_CHECKED);
      Fill(hDlg, pData);
      SetFocus(GetDlgItem(hDlg, IDC_NAME));
      SendDlgItemMessage(hDlg, IDC_NAME, EM_SETSEL, 0, -1);
      return FALSE;
      }
    case WM_MEASUREITEM:
      {
      MEASUREITEMSTRUCT *pmis = (MEASUREITEMSTRUCT*)lParam;
      if (pmis->CtlID != IDC_FILES) return FALSE;
      pmis->itemHeight = 16;
      return TRUE;
      }
    case WM_DRAWITEM:
      {
      DRAWITEMSTRUCT *pdis = (DRAWITEMSTRUCT*)lParam;
      if (pdis->CtlID != IDC_FILES || !pData) return FALSE;
      if ((int)pdis->itemID < 0) return TRUE;
      size_t i = (size_t)pdis->itemData;
      if (i >= pData->Entries.size()) return TRUE;
      const FileEntry &e = pData->Entries[i];
      HDC hDC = pdis->hDC;
      RECT rc = pdis->rcItem;
      FillRect(hDC, &rc, GetSysColorBrush(COLOR_WINDOW));
      DrawEntryIcon(hDC, rc.left + 1, rc.top, e.fDir);
      SIZE sz;
      GetTextExtentPoint32(hDC, e.strName.c_str(), (int)e.strName.size(), &sz);
      RECT rcText = AfxRect(rc.left + 19, rc.top, std::min((int)rc.right, (int)(rc.left + 19 + sz.cx + 4)), rc.bottom);
      BOOL fSel = (pdis->itemState & ODS_SELECTED) != 0;
      FillRect(hDC, &rcText, GetSysColorBrush(fSel ? COLOR_HIGHLIGHT : COLOR_WINDOW));
      SetBkMode(hDC, TRANSPARENT);
      SetTextColor(hDC, GetSysColor(fSel ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
      RECT rcDraw = rcText; rcDraw.left += 2;
      DrawText(hDC, e.strName.c_str(), -1, &rcDraw, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
      if (pdis->itemState & ODS_FOCUS) DrawFocusRect(hDC, &rcText);
      return TRUE;
      }
    case WM_COMMAND:
      if (!pData) return FALSE;
      switch (LOWORD(wParam))
        {
        case IDOK:
          if (OnOK(hDlg, pData)) EndDialog(hDlg, IDOK);
          return TRUE;
        case IDCANCEL:
          EndDialog(hDlg, IDCANCEL);
          return TRUE;
        case IDC_UP:
          if (HIWORD(wParam) == BN_CLICKED) ChangeDir(hDlg, pData, ParentDir(pData->strDir));
          return TRUE;
        case IDC_TYPE:
          if (HIWORD(wParam) == CBN_SELCHANGE)
            {
            int iSel = (int)SendDlgItemMessage(hDlg, IDC_TYPE, CB_GETCURSEL, 0, 0);
            if (iSel >= 0) { pData->iFilter = iSel; Fill(hDlg, pData); }
            }
          return TRUE;
        case IDC_LOOKIN:
          if (HIWORD(wParam) == CBN_SELCHANGE)
            {
            int iSel = (int)SendDlgItemMessage(hDlg, IDC_LOOKIN, CB_GETCURSEL, 0, 0);
            if (iSel >= 0 && iSel < (int)pData->LookIn.size()) ChangeDir(hDlg, pData, pData->LookIn[iSel]);
            }
          return TRUE;
        case IDC_FILES:
          {
          int iSel = (int)SendDlgItemMessage(hDlg, IDC_FILES, LB_GETCURSEL, 0, 0);
          size_t i = (iSel >= 0) ? (size_t)SendDlgItemMessage(hDlg, IDC_FILES, LB_GETITEMDATA, iSel, 0) : (size_t)-1;
          if (i >= pData->Entries.size()) return TRUE;
          const FileEntry e = pData->Entries[i];
          if (HIWORD(wParam) == LBN_SELCHANGE && !e.fDir) SetDlgItemText(hDlg, IDC_NAME, e.strName.c_str());
          if (HIWORD(wParam) == LBN_DBLCLK)
            {
            if (e.fDir) ChangeDir(hDlg, pData, JoinPath(pData->strDir, e.strName));
            else { SetDlgItemText(hDlg, IDC_NAME, e.strName.c_str()); if (OnOK(hDlg, pData)) EndDialog(hDlg, IDOK); }
            }
          return TRUE;
          }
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

BOOL RunFileDialog(LPOPENFILENAME lpofn, BOOL fSave)
  {
  CommDlgError = 0;
  if (!lpofn || !lpofn->lpstrFile) { CommDlgError = 0xFFFF; return FALSE; }
  FileDlgData Data;
  Data.pofn = lpofn;
  Data.fSave = fSave;
  ParseFilter(&Data);
  // The starting folder: the file name's, the initial folder or the current one
  char szCur[MAX_PATH] = "";
  GetCurrentDirectory(sizeof(szCur), szCur);
  std::string strFile = lpofn->lpstrFile;
  size_t iSlash = strFile.find_last_of('\\');
  if (iSlash != std::string::npos && PathAttributes(MakeAbsolute(szCur, strFile.substr(0, iSlash ? iSlash : 1))) >= 0)
    Data.strDir = MakeAbsolute(szCur, strFile.substr(0, iSlash ? iSlash : 1));
  else if (lpofn->lpstrInitialDir && *lpofn->lpstrInitialDir && PathAttributes(MakeAbsolute(szCur, lpofn->lpstrInitialDir)) >= 0)
    Data.strDir = MakeAbsolute(szCur, lpofn->lpstrInitialDir);
  else
    Data.strDir = szCur;
  while (Data.strDir.size() > 1 && Data.strDir.back() == '\\' && !IsRoot(Data.strDir)) Data.strDir.pop_back();
  // The dialog (dialog units)
  AfxDlgTemplate t;
  t.dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_SETFONT | DS_3DLOOK | DS_CENTER;
  t.dwExStyle = WS_EX_DLGMODALFRAME;
  t.x = t.y = 0; t.cx = 260; t.cy = (lpofn->Flags & OFN_HIDEREADONLY) ? 160 : 172;
  t.strTitle = lpofn->lpstrTitle ? lpofn->lpstrTitle : (fSave ? "Save As" : "Open");
  t.wPointSize = 8;
  t.strFont = "MS Sans Serif";
  AddItem(t, "Static", fSave ? "Save &in:" : "Look &in:", IDC_LOOKINLABEL, SS_LEFT, 7, 8, 40, 8);
  AddItem(t, "ComboBox", "", IDC_LOOKIN, CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 48, 6, 152, 120);
  AddItem(t, "Button", "Up", IDC_UP, BS_PUSHBUTTON | WS_TABSTOP, 204, 6, 24, 13);
  AddItem(t, "ListBox", "", IDC_FILES, LBS_NOTIFY | LBS_MULTICOLUMN | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT |
          WS_HSCROLL | WS_TABSTOP, 7, 24, 246, 88, WS_EX_CLIENTEDGE);
  AddItem(t, "Static", "File &name:", IDC_NAMELABEL, SS_LEFT, 7, 122, 50, 8);
  AddItem(t, "Edit", "", IDC_NAME, ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER, 60, 120, 136, 12, WS_EX_CLIENTEDGE);
  AddItem(t, "Static", fSave ? "Save as &type:" : "Files of &type:", IDC_TYPELABEL, SS_LEFT, 7, 140, 50, 8);
  AddItem(t, "ComboBox", "", IDC_TYPE, CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 60, 138, 136, 80);
  AddItem(t, "Button", fSave ? "&Save" : "&Open", IDOK, BS_DEFPUSHBUTTON | WS_TABSTOP | WS_GROUP, 203, 119, 50, 14);
  AddItem(t, "Button", "Cancel", IDCANCEL, BS_PUSHBUTTON | WS_TABSTOP, 203, 137, 50, 14);
  if (!(lpofn->Flags & OFN_HIDEREADONLY))
    AddItem(t, "Button", "Open as &read-only", IDC_READONLY, BS_AUTOCHECKBOX | WS_TABSTOP, 60, 156, 100, 10);
  HWND hDlg = AfxCreateDialog(lpofn->hInstance ? lpofn->hInstance : AfxGetResourceHandle(), t, lpofn->hwndOwner, FileDlgProc, (LPARAM)&Data);
  if (!hDlg) { CommDlgError = 0x0002; return FALSE; } // CDERR_INITIALIZATION
  ShowWindow(hDlg, SW_SHOW);
  INT_PTR iResult = AfxRunModalLoop(hDlg);
  if (IsWindow(hDlg)) DestroyWindow(hDlg);
  return iResult == IDOK && !CommDlgError;
  }

} // namespace

BOOL GetOpenFileName(LPOPENFILENAME lpofn)
  {
  return RunFileDialog(lpofn, FALSE);
  }

BOOL GetSaveFileName(LPOPENFILENAME lpofn)
  {
  return RunFileDialog(lpofn, TRUE);
  }

short GetFileTitle(LPCSTR lpszFile, LPSTR lpszTitle, WORD cchSize)
  {
  if (!lpszFile) return -1;
  const char *p = lpszFile + strlen(lpszFile);
  while (p > lpszFile && p[-1] != '\\' && p[-1] != '/' && p[-1] != ':') p--;
  if (!*p) return -1;
  short nNeeded = (short)(strlen(p) + 1);
  if (!lpszTitle || cchSize < nNeeded) return nNeeded;
  strcpy(lpszTitle, p);
  return 0;
  }

DWORD CommDlgExtendedError()
  {
  return CommDlgError;
  }

//==================================================================================
// CCommonDialog
//==================================================================================

CCommonDialog::CCommonDialog(CWnd *pParentWnd) : CDialog((UINT)0, pParentWnd)
  {
  }

void CCommonDialog::OnOK()
  {
  ASSERT_VALID(this);
  // Common dialogs do not need ::EndDialog
  if (!UpdateData(TRUE))
    {
    TRACE0("UpdateData failed during dialog termination\n");
    return;
    }
  Default();
  }

void CCommonDialog::OnCancel()
  {
  ASSERT_VALID(this);
  Default();
  }

//==================================================================================
// CFileDialog
//==================================================================================

// 4.07 lib: 0x43d0a7
CFileDialog::CFileDialog(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName, DWORD dwFlags,
                         LPCTSTR lpszFilter, CWnd *pParentWnd) : CCommonDialog(pParentWnd)
  {
  memset(&m_ofn, 0, sizeof(m_ofn));
  m_szFileName[0] = '\0';
  m_szFileTitle[0] = '\0';
  m_bOpenFileDialog = bOpenFileDialog;
  m_nIDHelp = bOpenFileDialog ? 0x7004 : 0x7005; // AFX_IDD_FILEOPEN, AFX_IDD_FILESAVE
  m_ofn.lStructSize = sizeof(m_ofn);
  m_ofn.lpstrFile = m_szFileName;
  m_ofn.nMaxFile = MAX_PATH;
  m_ofn.lpstrDefExt = lpszDefExt;
  m_ofn.lpstrFileTitle = (LPTSTR)m_szFileTitle;
  m_ofn.nMaxFileTitle = sizeof(m_szFileTitle);
  // Port: no hook procedure (MFC's _AfxCommDlgProc); the explorer style as on Win95
  m_ofn.Flags |= dwFlags | OFN_EXPLORER;
  m_ofn.hInstance = AfxGetResourceHandle();
  // The initial file name
  if (lpszFileName != NULL) lstrcpyn(m_szFileName, lpszFileName, MAX_PATH);
  // The filter in commdlg's format: MFC separates with '|', commdlg with '\0'
  if (lpszFilter != NULL)
    {
    m_strFilter = lpszFilter;
    LPTSTR pch = m_strFilter.GetBuffer(0); // modified in place
    while ((pch = strchr(pch, '|')) != NULL) *pch++ = '\0';
    m_ofn.lpstrFilter = m_strFilter;
    // no ReleaseBuffer: the string contains '\0' characters
    }
  }

// 4.07: the app has its own copy 0x41bd72
CFileDialog::~CFileDialog()
  {
  }

// 4.07 lib: 0x43d219
int CFileDialog::DoModal()
  {
  ASSERT_VALID(this);
  // Clear the buffer behind the name for consistent parsing
  DWORD nOffset = lstrlen(m_ofn.lpstrFile) + 1;
  if (nOffset < m_ofn.nMaxFile) memset(m_ofn.lpstrFile + nOffset, 0, (m_ofn.nMaxFile - nOffset) * sizeof(TCHAR));
  HWND hWndFocus = ::GetFocus();
  BOOL bEnableParent = FALSE;
  m_ofn.hwndOwner = PreModal();
  AfxUnhookWindowCreate();
  if (m_ofn.hwndOwner != NULL && ::IsWindowEnabled(m_ofn.hwndOwner))
    {
    bEnableParent = TRUE;
    ::EnableWindow(m_ofn.hwndOwner, FALSE);
    }
  // Port: the CFileDialog object is not attached to the browser window (no hooks)
  int nResult;
  if (m_bOpenFileDialog) nResult = ::GetOpenFileName(&m_ofn);
  else nResult = ::GetSaveFileName(&m_ofn);
  if (bEnableParent) ::EnableWindow(m_ofn.hwndOwner, TRUE);
  if (::IsWindow(hWndFocus)) ::SetFocus(hWndFocus);
  PostModal();
  return nResult ? nResult : IDCANCEL;
  }

// 4.07 lib: 0x43d2d6
CString CFileDialog::GetPathName() const
  {
  return m_ofn.lpstrFile;
  }

CString CFileDialog::GetFileName() const
  {
  return m_ofn.lpstrFileTitle;
  }

CString CFileDialog::GetFileExt() const
  {
  if (m_ofn.nFileExtension == 0) return CString();
  return m_ofn.lpstrFile + m_ofn.nFileExtension;
  }

CString CFileDialog::GetFileTitle() const
  {
  // The file name without its extension
  CString strResult = GetFileName();
  int iDot = strResult.ReverseFind('.');
  if (iDot >= 0) strResult = strResult.Left(iDot);
  return strResult;
  }

CString CFileDialog::GetNextPathName(POSITION &pos) const
  {
  BOOL bExplorer = (m_ofn.Flags & OFN_EXPLORER) != 0;
  TCHAR chDelimiter = bExplorer ? '\0' : ' ';
  LPTSTR lpsz = (LPTSTR)pos;
  if (lpsz == m_ofn.lpstrFile) // the first time
    {
    if ((m_ofn.Flags & OFN_ALLOWMULTISELECT) == 0)
      {
      pos = NULL;
      return m_ofn.lpstrFile;
      }
    // The character after the first delimiter
    while (*lpsz != chDelimiter && *lpsz != '\0') lpsz++;
    lpsz++;
    // A single selection: only the selection
    if ((lpsz - m_ofn.lpstrFile) > m_ofn.nFileOffset)
      {
      pos = NULL;
      return m_ofn.lpstrFile;
      }
    }
  CString strPath = m_ofn.lpstrFile;
  if (!bExplorer)
    {
    LPTSTR lpszPath = m_ofn.lpstrFile;
    while (*lpszPath != chDelimiter) lpszPath++;
    strPath = strPath.Left((int)(lpszPath - m_ofn.lpstrFile));
    }
  LPTSTR lpszFileName = lpsz;
  CString strFileName = lpsz;
  // The next delimiter
  while (*lpsz != chDelimiter && *lpsz != '\0') lpsz++;
  if (!bExplorer && *lpsz == '\0')
    pos = NULL;
  else
    {
    if (!bExplorer) strFileName = strFileName.Left((int)(lpsz - lpszFileName));
    lpsz++;
    if (*lpsz == '\0') pos = NULL; // double terminated: done
    else pos = (POSITION)lpsz;
    }
  // Add a '\' only when needed
  if (!strPath.IsEmpty())
    {
    LPCTSTR psz = strrchr(strPath, '\\');
    if (psz == NULL) psz = strrchr(strPath, '/');
    if (psz != NULL && (psz - (LPCTSTR)strPath) == strPath.GetLength() - 1) return strPath + strFileName;
    }
  return strPath + '\\' + strFileName;
  }
