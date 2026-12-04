/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Executes C4Script */

/* 4.07: the label interpreter. A thread starts behind a "Label:" and runs
   one statement after the other until a function sets Return (return,
   goto) or an error occurs. A statement is a string, an integer, an id or
   a function call; Fn_if suppresses the ';' check for itself and lets
   Execute skip the next statement up to its ';' if the condition fails. */

#include <C4Include.h>

// 4.07: 0x42b760
BOOL LooksLikeInteger(const char *str)
  {
  while (*str)
    {
    if (!Inside(*str,'0','9') && (*str!='+') && (*str!='-'))
      return FALSE;
    str++;
    }
  return TRUE;
  }

// 4.07: 0x4292c0
C4Thread::C4Thread(const char *szScript, C4Object *pObj)
  {
  ZeroMem(this,sizeof(C4Thread));
  cPos=szScript;
  cObj=pObj;
	PortScriptStart=szScript; // Port: see Execute
  }

// 4.07: 0x4292f0
C4Thread::~C4Thread()
  {
  if (ErrorMessage) delete [] ErrorMessage;
  }

// 4.07: 0x429310
void C4Thread::SetError(int iType, const char *szMessage)
  {
  ErrorType=iType;
  if (ErrorMessage) delete [] ErrorMessage;
  ErrorMessage=NULL;
  // 4.07 bug: allocates SLen(szMessage) bytes and copies SLen+1 (one byte
  // past the block). Port: allocates the terminator too.
  ErrorMessage=new char [SLen(szMessage)+1];
  if (ErrorMessage) SCopy(szMessage,ErrorMessage);
  }

// 4.07: 0x42b7a0
C4Value C4Thread::ExecuteStatement()
  {

  // Advance to value or function
  cPos=SAdvanceSpace(cPos);

  // String value: the pointer to the opening quote (FnStringPar strips the quotes)
  if (cPos[0]=='"')
    {
    const char *cpString=cPos;
    cPos=SAdvancePast(cPos+1,'"');
    return (C4Value) cpString;
    }

  // Get identifier
  // Port: 4.07 uses SCopyIdentifier into a 52 byte buffer, unbounded.
  // The copy is bounded here; identifiers of the original data are short.
  char szIdentifier[256+1];
  int iIdLen=0;
  while (IsIdentifier(cPos[iIdLen]) && (iIdLen<256)) { szIdentifier[iIdLen]=cPos[iIdLen]; iIdLen++; }
  szIdentifier[iIdLen]=0;
  cPos+=SLen(szIdentifier);

  // No identifier
  if (!szIdentifier[0])
    {
    if (!ErrorType) SetError(C4SCR_Syntax,"Identifier exspected");
    return 0;
    }

  // Integer value
  if (LooksLikeInteger(szIdentifier))
    {
    int iValue;
    sscanf(szIdentifier,"%d",&iValue);
    return (C4Value) iValue;
    }

  // ID value
  if (LooksLikeID(szIdentifier))
    return (C4Value) (int) C4Id(szIdentifier);

  // Function
  int iFunction;
  for (iFunction=0; iFunction<C4ScriptFnMapSize; iFunction++)
    if (SEqual(szIdentifier,C4ScriptFnMap[iFunction].Identifier))
      break;
  if (iFunction>=C4ScriptFnMapSize)
    {
    sprintf(ScriptMessageBuffer,"Undefined Function '%s'",szIdentifier);
    SetError(C4SCR_UndefinedFn,ScriptMessageBuffer);
    return 0;
    }

  // Parameter list
  cPos=SAdvanceSpace(cPos);
  if (cPos[0]!='(')
    {
    if (!ErrorType) SetError(C4SCR_Syntax,"'(' exspected");
    return 0;
    }
  cPos++;

  // Parameters
  C4Value Par[C4MaxFnPar];
  int iPar;
  for (iPar=0; iPar<C4MaxFnPar; iPar++) Par[iPar]=0;
  iPar=0;
  do
    {
    // End of list
    cPos=SAdvanceSpace(cPos);
    if (cPos[0]==')') { cPos++; break; }
    // Parameter
    Par[iPar]=ExecuteStatement();
    cPos=SAdvanceSpace(cPos);
    if (cPos[0]==')') { cPos++; break; }
    // Next parameter
    if (cPos[0]!=',')
      {
      if (!ErrorType) SetError(C4SCR_Syntax,"',' exspected");
      return 0;
      }
    iPar++; cPos++;
    }
  while (iPar<C4MaxFnPar);
  // 4.07 bug: a ',' after the tenth parameter is an error, but a
  // ')' right after it is not detected either (the loop ends first).
  if (iPar>=C4MaxFnPar)
    {
    SetError(C4SCR_Syntax,"Too many parameters");
    return 0;
    }

  // Call the function
  return C4ScriptFnMap[iFunction].Function(this,Par[0],Par[1],Par[2],Par[3],Par[4],
                                           Par[5],Par[6],Par[7],Par[8],Par[9]);
  }

// 4.07: 0x42ba00
C4Value C4Thread::Execute()
  {
  // 4.07: the result is an uninitialized register unless a statement ran
  C4Value cResult=0;

  if (!cPos) return 0;

  while (TRUE)
    {
    NextStatementAdjacent=FALSE;
    // Skip statement (if)
    if (SkipNextStatement)
      {
      cPos=SAdvancePast(cPos,';');
      SkipNextStatement=FALSE;
      }
    // Execute statement
    else
      {
      cResult=ExecuteStatement();
      if (!NextStatementAdjacent)
        {
        cPos=SAdvanceSpace(cPos);
        if ((cPos[0]!=';') && !ErrorType)
          SetError(C4SCR_Syntax,"';' exspected");
        // Port: 4.07 steps over the terminator too (then always with an
        // error set, so only the error message would read past the text).
        if (cPos[0]) cPos++;
        }
      }
    // Error
    if (ErrorType) break;
    // Return
    if (Return) return cResult;
    }

  // Error message
  if (ErrorMessage)
    {
    // Port: 4.07 shows the 20 characters before cPos, which may lie before
    // the script text; they are clamped to the start of the thread here.
    const char *cpBefore=cPos-20;
    if (cpBefore<PortScriptStart) cpBefore=PortScriptStart;
    sprintf(ScriptMessageBuffer,"%s|%.20s * %.20s",ErrorMessage,cpBefore,cPos);
    if (Game.Config.DebugMode)
      {
      if (cObj) GameMsgObject(ScriptMessageBuffer,cObj,6);
      else GameMsgGlobal(ScriptMessageBuffer,6);
      }
    }

  return 0;
  }
