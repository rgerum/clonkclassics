/* Port: mini MFC 4.2 for the Clonk 4 frontend: standard resource IDs (afxres.h) */

/* The IDs MFC reserves (ID_APP_ABOUT, ID_HELP_FINDER ...) and the Win32
   ones that resource scripts use (IDC_STATIC). The app's own IDs are in
   src/frontend/resource.h. */

#pragma once

#ifndef IDC_STATIC
#define IDC_STATIC (-1)
#endif

// Application commands
#define ID_APP_ABOUT    0xE140
#define ID_APP_EXIT     0xE141
#define ID_HELP_INDEX   0xE142
#define ID_HELP_FINDER  0xE143
#define ID_HELP_USING   0xE144
#define ID_CONTEXT_HELP 0xE145
#define ID_HELP         0xE146
#define ID_DEFAULT_HELP 0xE147

// Standard strings
#define AFX_IDS_APP_TITLE   0xE000
#define AFX_IDS_IDLEMESSAGE 0xE001
#define AFX_IDS_HELPMODEMESSAGE 0xE002

// MFC's own bitmap for CCheckListBox (the language DLL has a copy, 30996)
#define AFX_IDB_CHECKLISTBOX_95 30996

// Help IDs MFC gives dialogs
#define HID_BASE_COMMAND  0x00010000UL
#define HID_BASE_RESOURCE 0x00020000UL
#define HID_BASE_PROMPT   0x00030000UL
