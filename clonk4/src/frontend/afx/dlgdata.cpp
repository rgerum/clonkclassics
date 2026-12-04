/* Port: dialog data exchange and validation (package A) */

/* MFC 4.2's CDataExchange, the DDX_ and DDV_ functions and
   CWnd::UpdateData. Port: MFC throws a CUserException when validation
   fails; here CDataExchange::Fail sets m_bFailed, every DDX/DDV function
   does nothing once it is set, and UpdateData returns FALSE. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <cfloat>
#include <cmath>

// MFC's prompt ids (afxres.h); the 1998 resources do not have the
// strings, so MFC's English texts are used when they cannot be loaded
#define AFX_IDP_PARSE_INT          0xF110
#define AFX_IDP_PARSE_REAL         0xF111
#define AFX_IDP_PARSE_INT_RANGE    0xF112
#define AFX_IDP_PARSE_REAL_RANGE   0xF113
#define AFX_IDP_PARSE_STRING_SIZE  0xF114
#define AFX_IDP_PARSE_RADIO_BUTTON 0xF115
#define AFX_IDP_PARSE_BYTE         0xF116
#define AFX_IDP_PARSE_UINT         0xF117

static CString Prompt(UINT nIDPrompt)
  {
  CString str;
  if (str.LoadString(nIDPrompt)) return str;
  switch (nIDPrompt)
    {
    case AFX_IDP_PARSE_INT: return CString("Please enter an integer.");
    case AFX_IDP_PARSE_REAL: return CString("Please enter a number.");
    case AFX_IDP_PARSE_INT_RANGE: return CString("Please enter an integer between %1 and %2.");
    case AFX_IDP_PARSE_REAL_RANGE: return CString("Please enter a number between %1 and %2.");
    case AFX_IDP_PARSE_STRING_SIZE: return CString("Please enter no more than %1 characters.");
    case AFX_IDP_PARSE_RADIO_BUTTON: return CString("Please select a button.");
    case AFX_IDP_PARSE_BYTE: return CString("Please enter an integer between 0 and 255.");
    case AFX_IDP_PARSE_UINT: return CString("Please enter a positive integer.");
    }
  return str;
  }

// AfxFormatString2: %1 and %2 replaced
static CString FormatPrompt(UINT nIDPrompt, LPCTSTR sz1, LPCTSTR sz2)
  {
  CString strFormat = Prompt(nIDPrompt);
  std::string s;
  for (LPCTSTR p = strFormat; *p; p++)
    {
    if (p[0] == '%' && p[1] == '1' && sz1) { s += sz1; p++; }
    else if (p[0] == '%' && p[1] == '2' && sz2) { s += sz2; p++; }
    else s += *p;
    }
  return CString(s.c_str());
  }

// MFC's AfxSetWindowText: only if the text changes (less flicker)
static void SetWindowTextIfChanged(HWND hWndCtrl, LPCTSTR lpszNew)
  {
  int nNewLen = lstrlen(lpszNew);
  TCHAR szOld[256];
  if (nNewLen > (int)sizeof(szOld) - 1 || ::GetWindowText(hWndCtrl, szOld, sizeof(szOld)) != nNewLen || strcmp(szOld, lpszNew) != 0)
    ::SetWindowText(hWndCtrl, lpszNew);
  }

//==================================================================================
// CDataExchange
//==================================================================================

CDataExchange::CDataExchange(CWnd *pDlgWnd, BOOL bSaveAndValidate)
  {
  m_bSaveAndValidate = bSaveAndValidate;
  m_pDlgWnd = pDlgWnd;
  m_hWndLastControl = NULL;
  m_bEditLastControl = FALSE;
  m_bFailed = FALSE;
  }

HWND CDataExchange::PrepareCtrl(int nIDC)
  {
  HWND hWndCtrl;
  m_pDlgWnd->GetDlgItem(nIDC, &hWndCtrl);
  // Port: MFC throws CNotSupportedException for a missing control
  if (hWndCtrl == NULL) fprintf(stderr, "[afx] DDX: dialog item %d not found\n", nIDC);
  m_hWndLastControl = hWndCtrl;
  m_bEditLastControl = FALSE; // not an edit item by default
  return hWndCtrl;
  }

HWND CDataExchange::PrepareEditCtrl(int nIDC)
  {
  HWND hWndCtrl = PrepareCtrl(nIDC);
  m_bEditLastControl = TRUE;
  return hWndCtrl;
  }

void CDataExchange::Fail()
  {
  if (m_bSaveAndValidate && m_hWndLastControl != NULL && !m_bFailed)
    {
    // restore focus and selection to offending field
    ::SetFocus(m_hWndLastControl);
    if (m_bEditLastControl) ::SendMessage(m_hWndLastControl, EM_SETSEL, 0, -1);
    }
  // Port: instead of AfxThrowUserException
  m_bFailed = TRUE;
  }

//==================================================================================
// DDX_Text
//==================================================================================

// _AfxSimpleScanf for %d/%u: blanks, an optional sign, digits, blanks
static BOOL ScanInt(LPCTSTR sz, BOOL fSigned, long long &rValue)
  {
  const char *p = sz;
  while (*p == ' ' || *p == '\t') p++;
  BOOL fNeg = FALSE;
  if (*p == '-') { if (!fSigned) return FALSE; fNeg = TRUE; p++; }
  else if (*p == '+') p++;
  if (*p < '0' || *p > '9') return FALSE;
  unsigned long long n = 0;
  while (*p >= '0' && *p <= '9')
    {
    n = n * 10 + (unsigned)(*p++ - '0');
    if (n > 0xFFFFFFFFull) return FALSE;
    }
  while (*p == ' ' || *p == '\t') p++;
  if (*p) return FALSE;
  rValue = fNeg ? -(long long)n : (long long)n;
  return TRUE;
  }

// The integer DDX_Text variants: save parses, load prints
static BOOL DDXInt(CDataExchange *pDX, int nIDC, long long &value, BOOL fSigned, UINT nIDPrompt)
  {
  if (pDX->m_bFailed) return FALSE;
  HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
  if (!hWndCtrl) return FALSE;
  if (pDX->m_bSaveAndValidate)
    {
    TCHAR szT[32];
    ::GetWindowText(hWndCtrl, szT, sizeof(szT));
    if (!ScanInt(szT, fSigned, value))
      {
      AfxMessageBox(Prompt(nIDPrompt));
      pDX->Fail();
      return FALSE;
      }
    }
  else
    {
    TCHAR szT[32];
    if (fSigned) snprintf(szT, sizeof(szT), "%d", (int)value);
    else snprintf(szT, sizeof(szT), "%u", (unsigned)value);
    SetWindowTextIfChanged(hWndCtrl, szT);
    }
  return TRUE;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, BYTE &value)
  {
  long long n = value;
  if (pDX->m_bSaveAndValidate)
    {
    if (!DDXInt(pDX, nIDC, n, FALSE, AFX_IDP_PARSE_BYTE)) return;
    if (n > 255)
      {
      AfxMessageBox(Prompt(AFX_IDP_PARSE_BYTE));
      pDX->Fail();
      return;
      }
    value = (BYTE)n;
    }
  else DDXInt(pDX, nIDC, n, FALSE, AFX_IDP_PARSE_BYTE);
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, short &value)
  {
  long long n = value;
  if (DDXInt(pDX, nIDC, n, TRUE, AFX_IDP_PARSE_INT) && pDX->m_bSaveAndValidate) value = (short)n;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, int &value)
  {
  long long n = value;
  if (DDXInt(pDX, nIDC, n, TRUE, AFX_IDP_PARSE_INT) && pDX->m_bSaveAndValidate) value = (int)n;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, UINT &value)
  {
  long long n = value;
  if (DDXInt(pDX, nIDC, n, FALSE, AFX_IDP_PARSE_UINT) && pDX->m_bSaveAndValidate) value = (UINT)n;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, long &value)
  {
  long long n = value;
  if (DDXInt(pDX, nIDC, n, TRUE, AFX_IDP_PARSE_INT) && pDX->m_bSaveAndValidate) value = (long)n;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, DWORD_PTR &value)
  {
  long long n = (long long)(DWORD)value;
  if (DDXInt(pDX, nIDC, n, FALSE, AFX_IDP_PARSE_UINT) && pDX->m_bSaveAndValidate) value = (DWORD_PTR)(DWORD)n;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, CString &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate)
    {
    int nLen = ::GetWindowTextLength(hWndCtrl);
    ::GetWindowText(hWndCtrl, value.GetBufferSetLength(nLen), nLen + 1);
    value.ReleaseBuffer();
    }
  else SetWindowTextIfChanged(hWndCtrl, value);
  }

// dlgfloat.cpp: %.*g with FLT_DIG/DBL_DIG digits
static void DDXReal(CDataExchange *pDX, int nIDC, double &value, int nDigits)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
  if (!hWndCtrl) return;
  TCHAR szBuffer[400];
  if (pDX->m_bSaveAndValidate)
    {
    ::GetWindowText(hWndCtrl, szBuffer, sizeof(szBuffer));
    char *pEnd = NULL;
    const char *p = szBuffer;
    while (*p == ' ' || *p == '\t') p++;
    double d = strtod(p, &pEnd);
    if (pEnd == p) { AfxMessageBox(Prompt(AFX_IDP_PARSE_REAL)); pDX->Fail(); return; }
    while (*pEnd == ' ' || *pEnd == '\t') pEnd++;
    if (*pEnd) { AfxMessageBox(Prompt(AFX_IDP_PARSE_REAL)); pDX->Fail(); return; }
    value = d;
    }
  else
    {
    snprintf(szBuffer, sizeof(szBuffer), "%.*g", nDigits, value);
    SetWindowTextIfChanged(hWndCtrl, szBuffer);
    }
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, float &value)
  {
  double d = value;
  DDXReal(pDX, nIDC, d, FLT_DIG);
  if (pDX->m_bSaveAndValidate && !pDX->m_bFailed) value = (float)d;
  }

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, double &value)
  {
  DDXReal(pDX, nIDC, value, DBL_DIG);
  }

//==================================================================================
// Buttons, list boxes, combo boxes, scroll bars, controls
//==================================================================================

void AFXAPI DDX_Check(CDataExchange *pDX, int nIDC, int &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate)
    value = (int)::SendMessage(hWndCtrl, BM_GETCHECK, 0, 0L);
  else
    {
    if (value < 0 || value > 2) value = 0; // default to off
    ::SendMessage(hWndCtrl, BM_SETCHECK, (WPARAM)value, 0L);
    }
  }

void AFXAPI DDX_Radio(CDataExchange *pDX, int nIDC, int &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  // assume all radio buttons are in the same group
  if (pDX->m_bSaveAndValidate) value = -1; // value if none found
  // walk all children in group
  int iButton = 0;
  do
    {
    if (::SendMessage(hWndCtrl, WM_GETDLGCODE, 0, 0L) & DLGC_RADIOBUTTON)
      {
      // control in group is a radio button
      if (pDX->m_bSaveAndValidate)
        {
        if (::SendMessage(hWndCtrl, BM_GETCHECK, 0, 0L) != 0) value = iButton;
        }
      else
        ::SendMessage(hWndCtrl, BM_SETCHECK, (iButton == value), 0L); // select button
      iButton++;
      }
    hWndCtrl = ::GetWindow(hWndCtrl, GW_HWNDNEXT);
    }
  while (hWndCtrl != NULL && !(GetWindowLong(hWndCtrl, GWL_STYLE) & WS_GROUP));
  }

void AFXAPI DDX_LBString(CDataExchange *pDX, int nIDC, CString &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate)
    {
    int nIndex = (int)::SendMessage(hWndCtrl, LB_GETCURSEL, 0, 0L);
    if (nIndex != -1)
      {
      int nLen = (int)::SendMessage(hWndCtrl, LB_GETTEXTLEN, nIndex, 0L);
      ::SendMessage(hWndCtrl, LB_GETTEXT, nIndex, (LPARAM)(LPVOID)value.GetBufferSetLength(nLen));
      }
    else value.Empty(); // no selection
    value.ReleaseBuffer();
    }
  else
    // set current selection based on data string
    ::SendMessage(hWndCtrl, LB_SELECTSTRING, (WPARAM)-1, (LPARAM)(LPCTSTR)value);
  }

void AFXAPI DDX_LBStringExact(CDataExchange *pDX, int nIDC, CString &value)
  {
  if (pDX->m_bFailed) return;
  if (pDX->m_bSaveAndValidate)
    {
    DDX_LBString(pDX, nIDC, value);
    return;
    }
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  // set current selection based on data string
  int nIndex = (int)::SendMessage(hWndCtrl, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)(LPCTSTR)value);
  if (nIndex >= 0) ::SendMessage(hWndCtrl, LB_SETCURSEL, nIndex, 0L);
  }

void AFXAPI DDX_LBIndex(CDataExchange *pDX, int nIDC, int &index)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate) index = (int)::SendMessage(hWndCtrl, LB_GETCURSEL, 0, 0L);
  else ::SendMessage(hWndCtrl, LB_SETCURSEL, (WPARAM)index, 0L);
  }

void AFXAPI DDX_CBString(CDataExchange *pDX, int nIDC, CString &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate)
    {
    // just get current edit item text (or drop list static)
    int nLen = ::GetWindowTextLength(hWndCtrl);
    if (nLen > 0) ::GetWindowText(hWndCtrl, value.GetBufferSetLength(nLen), nLen + 1);
    else ::GetWindowText(hWndCtrl, value.GetBuffer(255), 255 + 1); // drop lists: assume max of 255 characters
    value.ReleaseBuffer();
    }
  else
    {
    // set current selection based on model string
    if (::SendMessage(hWndCtrl, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)(LPCTSTR)value) == CB_ERR)
      SetWindowTextIfChanged(hWndCtrl, value); // just set the edit text (ignored if DROPDOWNLIST)
    }
  }

void AFXAPI DDX_CBStringExact(CDataExchange *pDX, int nIDC, CString &value)
  {
  if (pDX->m_bFailed) return;
  if (pDX->m_bSaveAndValidate)
    {
    DDX_CBString(pDX, nIDC, value);
    return;
    }
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  // set current selection based on data string
  int nIndex = (int)::SendMessage(hWndCtrl, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)(LPCTSTR)value);
  if (nIndex < 0) SetWindowTextIfChanged(hWndCtrl, value); // no selection match: set the edit text
  else ::SendMessage(hWndCtrl, CB_SETCURSEL, nIndex, 0L);
  }

void AFXAPI DDX_CBIndex(CDataExchange *pDX, int nIDC, int &index)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate) index = (int)::SendMessage(hWndCtrl, CB_GETCURSEL, 0, 0L);
  else ::SendMessage(hWndCtrl, CB_SETCURSEL, (WPARAM)index, 0L);
  }

void AFXAPI DDX_Scroll(CDataExchange *pDX, int nIDC, int &value)
  {
  if (pDX->m_bFailed) return;
  HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
  if (!hWndCtrl) return;
  if (pDX->m_bSaveAndValidate) value = GetScrollPos(hWndCtrl, SB_CTL);
  else SetScrollPos(hWndCtrl, SB_CTL, value, TRUE);
  }

void AFXAPI DDX_Control(CDataExchange *pDX, int nIDC, CWnd &rControl)
  {
  if (pDX->m_bFailed) return;
  if (rControl.m_hWnd == NULL) // not subclassed yet
    {
    HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
    if (!hWndCtrl) return;
    // Port: MFC throws CNotSupportedException if it cannot subclass
    if (!rControl.SubclassWindow(hWndCtrl))
      fprintf(stderr, "[afx] DDX_Control: dialog item %d cannot be subclassed\n", nIDC);
    }
  }

//==================================================================================
// DDV
//==================================================================================

static void FailMinMax(CDataExchange *pDX, LPCTSTR szMin, LPCTSTR szMax, UINT nIDPrompt)
  {
  if (!pDX->m_bSaveAndValidate) return; // initial dialog data is out of range: don't stop now
  CString prompt = FormatPrompt(nIDPrompt, szMin, szMax);
  AfxMessageBox(prompt, MB_ICONEXCLAMATION, nIDPrompt);
  pDX->Fail();
  }

static void FailMinMaxLong(CDataExchange *pDX, long long minVal, long long maxVal, BOOL fUnsigned, UINT nIDPrompt)
  {
  TCHAR szMin[32], szMax[32];
  if (fUnsigned)
    {
    snprintf(szMin, sizeof(szMin), "%lu", (unsigned long)minVal);
    snprintf(szMax, sizeof(szMax), "%lu", (unsigned long)maxVal);
    }
  else
    {
    snprintf(szMin, sizeof(szMin), "%ld", (long)minVal);
    snprintf(szMax, sizeof(szMax), "%ld", (long)maxVal);
    }
  FailMinMax(pDX, szMin, szMax, nIDPrompt);
  }

void AFXAPI DDV_MaxChars(CDataExchange *pDX, CString const &value, int nChars)
  {
  if (pDX->m_bFailed) return;
  if (pDX->m_bSaveAndValidate && value.GetLength() > nChars)
    {
    TCHAR szT[32];
    snprintf(szT, sizeof(szT), "%d", nChars);
    CString prompt = FormatPrompt(AFX_IDP_PARSE_STRING_SIZE, szT, NULL);
    AfxMessageBox(prompt, MB_ICONEXCLAMATION, AFX_IDP_PARSE_STRING_SIZE);
    pDX->Fail();
    }
  else if (pDX->m_hWndLastControl != NULL && pDX->m_bEditLastControl)
    // limit the control max-chars automatically
    ::SendMessage(pDX->m_hWndLastControl, EM_LIMITTEXT, nChars, 0);
  }

void AFXAPI DDV_MinMaxByte(CDataExchange *pDX, BYTE value, BYTE minVal, BYTE maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, TRUE, AFX_IDP_PARSE_INT_RANGE);
  }

void AFXAPI DDV_MinMaxShort(CDataExchange *pDX, short value, short minVal, short maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, FALSE, AFX_IDP_PARSE_INT_RANGE);
  }

void AFXAPI DDV_MinMaxInt(CDataExchange *pDX, int value, int minVal, int maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, FALSE, AFX_IDP_PARSE_INT_RANGE);
  }

void AFXAPI DDV_MinMaxLong(CDataExchange *pDX, long value, long minVal, long maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, FALSE, AFX_IDP_PARSE_INT_RANGE);
  }

void AFXAPI DDV_MinMaxUInt(CDataExchange *pDX, UINT value, UINT minVal, UINT maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, TRUE, AFX_IDP_PARSE_INT_RANGE);
  }

void AFXAPI DDV_MinMaxDWord(CDataExchange *pDX, DWORD value, DWORD minVal, DWORD maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxLong(pDX, minVal, maxVal, TRUE, AFX_IDP_PARSE_INT_RANGE);
  }

static void FailMinMaxReal(CDataExchange *pDX, double minVal, double maxVal, int precision)
  {
  TCHAR szMin[64], szMax[64];
  snprintf(szMin, sizeof(szMin), "%.*g", precision, minVal);
  snprintf(szMax, sizeof(szMax), "%.*g", precision, maxVal);
  FailMinMax(pDX, szMin, szMax, AFX_IDP_PARSE_REAL_RANGE);
  }

void AFXAPI DDV_MinMaxFloat(CDataExchange *pDX, float const &value, float minVal, float maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxReal(pDX, minVal, maxVal, FLT_DIG);
  }

void AFXAPI DDV_MinMaxDouble(CDataExchange *pDX, double const &value, double minVal, double maxVal)
  {
  if (pDX->m_bFailed) return;
  if (value < minVal || value > maxVal) FailMinMaxReal(pDX, minVal, maxVal, DBL_DIG);
  }

//==================================================================================
// UpdateData
//==================================================================================

BOOL CWnd::UpdateData(BOOL bSaveAndValidate)
  {
  CDataExchange dx(this, bSaveAndValidate);
  // prevent control notifications from being dispatched during UpdateData
  HWND hWndOldLockout = AfxLockoutNotifyWindow();
  AfxLockoutNotifyWindow() = m_hWnd;
  DoDataExchange(&dx);
  // Port: the CUserException of a failed validation
  BOOL bOK = !dx.m_bFailed;
  AfxLockoutNotifyWindow() = hWndOldLockout;
  return bOK;
  }
