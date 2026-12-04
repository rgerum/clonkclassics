/* Checks that the whole engine header set compiles: C4Include.h pulls in
   every header in src/standard and src/engine. Built as an object library
   (no link); C4Globals.cpp is part of c4engine. */

#include <C4Include.h>
#include <C4Include.h> // twice: every header must be include-guarded

int HeadersCompileCheck()
  {
  return sizeof(C4Game) > 0;
  }
