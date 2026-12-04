/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Clonk Properties": name, rank icon and name, the physical values as bars
   and the skills of one crew member.

   4.07: created on the stack by CCrewPage::OnProperties, which fills the
   values from the C4ObjectInfoCore (Physical +0x128..+0x154) and copies
   them back on OK. Below access level 4 the skills and bars are disabled;
   a disabled skill greys its bar. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"
#include "BarCtrl.h"

class CClonkApp;
class CDib;

// 4.07: vtable 0x456a48, sizeof 0xb84
class CClonkPropertiesDlg : public CDialog
  {
  public:
    // 4.07: 0x40574e (bar maxima 100000, breath 150000)
    CClonkPropertiesDlg(CWnd* pParent = NULL);
    virtual ~CClonkPropertiesDlg(); // 4.07: 0x405b2c (scalar deleting 0x405b10)
  public:
    //{{AFX_DATA(CClonkPropertiesDlg)
    enum { IDD = IDD_CLONKPROPERTIES };
    CTransparentStatic m_stcType;        // +0x5c  1371 'Type: %s, Experience: %d'
    CTransparentStatic m_stcPromotion;   // +0x98  1372 'Promotion to %s at %d.'
    CStatic            m_ctlRankIcon;    // +0xd4  1029 rank icon frame
    CTransparentStatic m_stcRankName;    // +0x110 1032
    CTransparentStatic m_stcWalk;        // +0x14c 1043 labels
    CTransparentStatic m_stcThrow;       // +0x188 1041
    CTransparentStatic m_stcSwim;        // +0x1c4 1039
    CTransparentStatic m_stcScale;       // +0x200 1035
    CTransparentStatic m_stcPush;        // +0x23c 1027
    CTransparentStatic m_stcMagic;       // +0x278 1023
    CTransparentStatic m_stcJump;        // +0x2b4 1021
    CTransparentStatic m_stcHangle;      // +0x2f0 1019
    CTransparentStatic m_stcFight;       // +0x32c 1016
    CTransparentStatic m_stcDig;         // +0x368 1013
    CBarCtrl m_barWalk;                  // +0x3a4 1042
    CBarCtrl m_barThrow;                 // +0x3fc 1040
    CBarCtrl m_barSwim;                  // +0x454 1038
    CBarCtrl m_barScale;                 // +0x4ac 1034
    CBarCtrl m_barPush;                  // +0x504 1026
    CBarCtrl m_barMagic;                 // +0x55c 1022
    CBarCtrl m_barJump;                  // +0x5b4 1020
    CBarCtrl m_barHangle;                // +0x60c 1018
    CBarCtrl m_barFight;                 // +0x664 1015
    CBarCtrl m_barDig;                   // +0x6bc 1012
    CTransparentButton m_chkScale;       // +0x714 1033
    CTransparentButton m_chkHangle;      // +0x750 1017
    CTransparentButton m_chkSwimDig;     // +0x78c 1014
    CTransparentButton m_chkDig;         // +0x7c8 1011
    CTransparentButton m_chkChop;        // +0x804 1010
    CTransparentButton m_chkBuild;       // +0x840 1009
    CTransparentStatic m_stcEnergy;      // +0x87c 1037
    CTransparentStatic m_stcRankLabel;   // +0x8b8 1031 '+Rank:'
    CTransparentStatic m_stcSkills;      // +0x8f4 1025
    CTransparentStatic m_stcBreath;      // +0x930 1008
    CEdit m_edtRank;                     // +0x96c 1028
    CEdit m_edtName;                     // +0x9a8 1024
    CBarCtrl m_barEnergy;                // +0x9e4 1036
    CBarCtrl m_barBreath;                // +0xa3c 1007
    CBitmapButtonEx m_btnCancel;         // +0xa94 IDCANCEL
    CBitmapButtonEx m_btnOK;             // +0xad4 IDOK
    CSpinButtonCtrl m_spnRank;           // +0xb14 1030
    CString m_strName;                   // +0xb50 1024 (DDV_MaxChars)
    BOOL m_fCanConstruct;                // +0xb54 1009
    BOOL m_fCanChop;                     // +0xb58 1010
    BOOL m_fCanDig;                      // +0xb5c 1011
    BOOL m_fCanSwimDig;                  // +0xb60 1014
    BOOL m_fCanHangle;                   // +0xb64 1017
    BOOL m_fCanScale;                    // +0xb68 1033
    int m_iRank;                         // +0xb6c 1028
    CString m_strRankName;               // +0xb70 1032
    CString m_strPromotion;              // +0xb74 1372
    CString m_strType;                   // +0xb78 1371
    //}}AFX_DATA
    CClonkApp *m_pApp;                   // +0xb7c
    CDib *m_pBackground;                 // +0xb80 &app->m_dibBackground (+0x16c)
  //{{AFX_VIRTUAL(CClonkPropertiesDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x405df8
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CClonkPropertiesDlg)
    virtual BOOL OnInitDialog();                  // 4.07: 0x4061b4 fonts, bar colours (red -> green)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);          // 4.07: 0x4066e4
    afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo); // 4.07: 0x4066fa
    afx_msg void OnPaint();                       // 4.07: 0x406717 rank icon (app+0x188, index = rank) into 1029
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4569e0, GetMessageMap 0x4061ae
  };
