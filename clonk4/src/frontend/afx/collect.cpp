/* Port: mini MFC 4.2 for the Clonk 4 frontend: CObject and the collections */

/* CObject/CRuntimeClass (objcore.cpp), CPlex (plex.cpp), the arrays
   (array_*.cpp), CPtrList (list_p.cpp) and the maps (map_pp.cpp,
   map_sp.cpp, map_ss.cpp) with MFC 4.2's behaviour: arrays grow by
   m_nGrowBy (or the heuristic min(1024, max(4, size/8)) when it is 0) and
   zero-fill new elements; lists and maps allocate their nodes in CPlex
   blocks of m_nBlockSize; map hash tables default to 17 buckets. The
   simple arrays share one implementation (MFC generated them from one
   template file). */

#include "stdafx.h"
#include "afxwnd_impl.h"

//==================================================================================
// CObject, CRuntimeClass
//==================================================================================

const CRuntimeClass CObject::classCObject = { "CObject", sizeof(CObject), 0xffff, NULL, NULL };

CRuntimeClass *CObject::GetRuntimeClass() const
  {
  return RUNTIME_CLASS(CObject);
  }

CObject::~CObject()
  {
  }

void CObject::Serialize(CArchive &)
  {
  // CObject does not serialize anything by default
  }

void CObject::AssertValid() const
  {
  }

void CObject::Dump(CDumpContext &) const
  {
  }

BOOL CObject::IsSerializable() const
  {
  return GetRuntimeClass()->m_wSchema != 0xffff;
  }

BOOL CObject::IsKindOf(const CRuntimeClass *pClass) const
  {
  // simple SI case
  CRuntimeClass *pClassThis = GetRuntimeClass();
  return pClassThis->IsDerivedFrom(pClass);
  }

CObject *CRuntimeClass::CreateObject()
  {
  if (m_pfnCreateObject == NULL)
    return NULL;
  return (*m_pfnCreateObject)();
  }

BOOL CRuntimeClass::IsDerivedFrom(const CRuntimeClass *pBaseClass) const
  {
  // simple SI case
  const CRuntimeClass *pClassThis = this;
  while (pClassThis != NULL)
    {
    if (pClassThis == pBaseClass)
      return TRUE;
    pClassThis = pClassThis->m_pBaseClass;
    }
  return FALSE; // walked to the top, no match
  }

//==================================================================================
// CPlex
//==================================================================================

CPlex *PASCAL CPlex::Create(CPlex *&pHead, UINT nMax, UINT cbElement)
  {
  CPlex *p = (CPlex*)new BYTE[sizeof(CPlex) + nMax * cbElement];
  // may throw exception
  p->pNext = pHead;
  pHead = p; // change head (adds in reverse order for simplicity)
  return p;
  }

void CPlex::FreeDataChain() // free this one and links
  {
  CPlex *p = this;
  while (p != NULL)
    {
    BYTE *bytes = (BYTE*)p;
    CPlex *pNext = p->pNext;
    delete[] bytes;
    p = pNext;
    }
  }

//==================================================================================
// The arrays
//==================================================================================

// MFC 4.2's array code, once for every element type. Element types with a
// constructor (CString) are constructed and destructed; the others are
// zero-filled as in array_d.cpp.
namespace
  {
  template<class TYPE> inline void ArrConstruct(TYPE *p, int n) { memset((void*)p, 0, n*sizeof(TYPE)); }
  template<class TYPE> inline void ArrDestruct(TYPE *, int) { }
  template<> inline void ArrConstruct<CString>(CString *p, int n)
    {
    memset((void*)p, 0, n*sizeof(CString));
    for (; n--; p++) ::new((void*)p) CString;
    }
  template<> inline void ArrDestruct<CString>(CString *p, int n)
    {
    for (; n--; p++) p->~CString();
    }

  template<class TYPE>
  void ArrSetSize(TYPE *&m_pData, int &m_nSize, int &m_nMaxSize, int &m_nGrowBy, int nNewSize, int nGrowBy)
    {
    if (nGrowBy != -1)
      m_nGrowBy = nGrowBy; // set new size
    if (nNewSize == 0)
      {
      // shrink to nothing
      ArrDestruct(m_pData, m_nSize);
      delete[] (BYTE*)m_pData;
      m_pData = NULL;
      m_nSize = m_nMaxSize = 0;
      }
    else if (m_pData == NULL)
      {
      // create one with exact size
      m_pData = (TYPE*)new BYTE[nNewSize * sizeof(TYPE)];
      ArrConstruct(m_pData, nNewSize);
      m_nSize = m_nMaxSize = nNewSize;
      }
    else if (nNewSize <= m_nMaxSize)
      {
      // it fits
      if (nNewSize > m_nSize)
        {
        // initialize the new elements
        ArrConstruct(&m_pData[m_nSize], nNewSize-m_nSize);
        }
      else if (m_nSize > nNewSize) // destroy the old elements
        ArrDestruct(&m_pData[nNewSize], m_nSize-nNewSize);
      m_nSize = nNewSize;
      }
    else
      {
      // otherwise, grow array
      int nGrowByNow = m_nGrowBy;
      if (nGrowByNow == 0)
        {
        // heuristically determine growth when nGrowBy == 0
        //  (this avoids heap fragmentation in many situations)
        nGrowByNow = m_nSize / 8;
        nGrowByNow = (nGrowByNow < 4) ? 4 : ((nGrowByNow > 1024) ? 1024 : nGrowByNow);
        }
      int nNewMax;
      if (nNewSize < m_nMaxSize + nGrowByNow)
        nNewMax = m_nMaxSize + nGrowByNow; // granularity
      else
        nNewMax = nNewSize; // no slush
      TYPE *pNewData = (TYPE*)new BYTE[nNewMax * sizeof(TYPE)];
      // copy new data from old (bitwise, as MFC does for CStrings too)
      memcpy((void*)pNewData, (void*)m_pData, m_nSize * sizeof(TYPE));
      // construct remaining elements
      ArrConstruct(&pNewData[m_nSize], nNewSize-m_nSize);
      // get rid of old stuff (note: no destructors called)
      delete[] (BYTE*)m_pData;
      m_pData = pNewData;
      m_nSize = nNewSize;
      m_nMaxSize = nNewMax;
      }
    }

  template<class TYPE>
  void ArrFreeExtra(TYPE *&m_pData, int &m_nSize, int &m_nMaxSize)
    {
    if (m_nSize != m_nMaxSize)
      {
      // shrink to desired size
      TYPE *pNewData = NULL;
      if (m_nSize != 0)
        {
        pNewData = (TYPE*)new BYTE[m_nSize * sizeof(TYPE)];
        // copy new data from old
        memcpy((void*)pNewData, (void*)m_pData, m_nSize * sizeof(TYPE));
        }
      // get rid of old stuff (note: no destructors called)
      delete[] (BYTE*)m_pData;
      m_pData = pNewData;
      m_nMaxSize = m_nSize;
      }
    }

  template<class TYPE>
  void ArrInsertAt(TYPE *&m_pData, int &m_nSize, int &m_nMaxSize, int &m_nGrowBy, int nIndex, const TYPE &newElement, int nCount)
    {
    if (nIndex >= m_nSize)
      {
      // adding after the end of the array
      ArrSetSize(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, nIndex + nCount, -1); // grow so nIndex is valid
      }
    else
      {
      // inserting in the middle of the array
      int nOldSize = m_nSize;
      ArrSetSize(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, m_nSize + nCount, -1); // grow it to new size
      // destroy the initial data before copying over it
      ArrDestruct(&m_pData[nOldSize], nCount);
      // shift old data up to fill gap
      memmove((void*)&m_pData[nIndex+nCount], (void*)&m_pData[nIndex], (nOldSize-nIndex) * sizeof(TYPE));
      // re-init slots we copied from
      ArrConstruct(&m_pData[nIndex], nCount);
      }
    // insert new value in the gap
    while (nCount--)
      m_pData[nIndex++] = newElement;
    }

  template<class TYPE>
  void ArrRemoveAt(TYPE *&m_pData, int &m_nSize, int nIndex, int nCount)
    {
    // just remove a range
    int nMoveCount = m_nSize - (nIndex + nCount);
    ArrDestruct(&m_pData[nIndex], nCount);
    if (nMoveCount)
      memmove((void*)&m_pData[nIndex], (void*)&m_pData[nIndex + nCount], nMoveCount * sizeof(TYPE));
    m_nSize -= nCount;
    }

  template<class TYPE>
  void ArrSerialize(CArchive &ar, TYPE *&m_pData, int &m_nSize, int &m_nMaxSize, int &m_nGrowBy)
    {
    if (ar.IsStoring())
      {
      ar.WriteCount(m_nSize);
      ar.Write(m_pData, m_nSize * sizeof(TYPE));
      }
    else
      {
      DWORD nOldSize = ar.ReadCount();
      ArrSetSize(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, (int)nOldSize, -1);
      ar.Read(m_pData, m_nSize * sizeof(TYPE));
      }
    }
  }

#define AFX_IMPLEMENT_SIMPLE_ARRAY(CLASS, ELEM, ARG, SERIALIZE) \
  CLASS::CLASS() { m_pData = NULL; m_nSize = m_nMaxSize = m_nGrowBy = 0; } \
  CLASS::~CLASS() { ArrDestruct(m_pData, m_nSize); delete[] (BYTE*)m_pData; } \
  void CLASS::SetSize(int nNewSize, int nGrowBy) \
    { ArrSetSize(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, nNewSize, nGrowBy); } \
  void CLASS::FreeExtra() { ArrFreeExtra(m_pData, m_nSize, m_nMaxSize); } \
  void CLASS::SetAtGrow(int nIndex, ARG newElement) \
    { \
    if (nIndex >= m_nSize) SetSize(nIndex+1); \
    m_pData[nIndex] = newElement; \
    } \
  int CLASS::Append(const CLASS &src) \
    { \
    int nOldSize = m_nSize; \
    SetSize(m_nSize + src.m_nSize); \
    for (int i = 0; i < src.m_nSize; i++) m_pData[nOldSize+i] = src.m_pData[i]; \
    return nOldSize; \
    } \
  void CLASS::Copy(const CLASS &src) \
    { \
    SetSize(src.m_nSize); \
    for (int i = 0; i < src.m_nSize; i++) m_pData[i] = src.m_pData[i]; \
    } \
  void CLASS::InsertAt(int nIndex, ARG newElement, int nCount) \
    { ELEM e = newElement; ArrInsertAt(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, nIndex, e, nCount); } \
  void CLASS::RemoveAt(int nIndex, int nCount) { ArrRemoveAt(m_pData, m_nSize, nIndex, nCount); } \
  void CLASS::InsertAt(int nStartIndex, CLASS *pNewArray) \
    { \
    if (pNewArray->GetSize() > 0) \
      { \
      InsertAt(nStartIndex, pNewArray->GetAt(0), pNewArray->GetSize()); \
      for (int i = 0; i < pNewArray->GetSize(); i++) SetAt(nStartIndex + i, pNewArray->GetAt(i)); \
      } \
    } \
  void CLASS::Serialize(CArchive &ar) { SERIALIZE; }

AFX_IMPLEMENT_SIMPLE_ARRAY(CUIntArray, UINT, UINT, ArrSerialize(ar, m_pData, m_nSize, m_nMaxSize, m_nGrowBy))
AFX_IMPLEMENT_SIMPLE_ARRAY(CDWordArray, DWORD, DWORD, ArrSerialize(ar, m_pData, m_nSize, m_nMaxSize, m_nGrowBy))
AFX_IMPLEMENT_SIMPLE_ARRAY(CWordArray, WORD, WORD, ArrSerialize(ar, m_pData, m_nSize, m_nMaxSize, m_nGrowBy))
AFX_IMPLEMENT_SIMPLE_ARRAY(CByteArray, BYTE, BYTE, ArrSerialize(ar, m_pData, m_nSize, m_nMaxSize, m_nGrowBy))
// MFC: CPtrArray is not serializable; CObArray would write the objects with
// CArchive::WriteObject, which the port does not have (the app never does)
AFX_IMPLEMENT_SIMPLE_ARRAY(CPtrArray, void*, void*, CObject::Serialize(ar))
AFX_IMPLEMENT_SIMPLE_ARRAY(CObArray, CObject*, CObject*, CObject::Serialize(ar))

// CStringArray (array_s.cpp)

CStringArray::CStringArray()
  {
  m_pData = NULL;
  m_nSize = m_nMaxSize = m_nGrowBy = 0;
  }

CStringArray::~CStringArray()
  {
  ArrDestruct(m_pData, m_nSize);
  delete[] (BYTE*)m_pData;
  }

void CStringArray::SetSize(int nNewSize, int nGrowBy)
  {
  ArrSetSize(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, nNewSize, nGrowBy);
  }

void CStringArray::FreeExtra()
  {
  ArrFreeExtra(m_pData, m_nSize, m_nMaxSize);
  }

void CStringArray::SetAtGrow(int nIndex, LPCTSTR newElement)
  {
  if (nIndex >= m_nSize)
    SetSize(nIndex+1);
  m_pData[nIndex] = newElement;
  }

int CStringArray::Append(const CStringArray &src)
  {
  int nOldSize = m_nSize;
  SetSize(m_nSize + src.m_nSize);
  for (int i = 0; i < src.m_nSize; i++)
    m_pData[nOldSize+i] = src.m_pData[i];
  return nOldSize;
  }

void CStringArray::Copy(const CStringArray &src)
  {
  SetSize(src.m_nSize);
  for (int i = 0; i < src.m_nSize; i++)
    m_pData[i] = src.m_pData[i];
  }

void CStringArray::InsertAt(int nIndex, LPCTSTR newElement, int nCount)
  {
  CString strElement = newElement;
  ArrInsertAt(m_pData, m_nSize, m_nMaxSize, m_nGrowBy, nIndex, strElement, nCount);
  }

void CStringArray::RemoveAt(int nIndex, int nCount)
  {
  ArrRemoveAt(m_pData, m_nSize, nIndex, nCount);
  }

void CStringArray::InsertAt(int nStartIndex, CStringArray *pNewArray)
  {
  if (pNewArray->GetSize() > 0)
    {
    InsertAt(nStartIndex, pNewArray->GetAt(0), pNewArray->GetSize());
    for (int i = 0; i < pNewArray->GetSize(); i++)
      SetAt(nStartIndex + i, pNewArray->GetAt(i));
    }
  }

void CStringArray::Serialize(CArchive &ar)
  {
  if (ar.IsStoring())
    {
    ar.WriteCount(m_nSize);
    for (int i = 0; i < m_nSize; i++)
      ar << m_pData[i];
    }
  else
    {
    DWORD nOldSize = ar.ReadCount();
    SetSize((int)nOldSize);
    for (int i = 0; i < m_nSize; i++)
      ar >> m_pData[i];
    }
  }

//==================================================================================
// CPtrList
//==================================================================================

CPtrList::CPtrList(int nBlockSize)
  {
  m_nCount = 0;
  m_pNodeHead = m_pNodeTail = m_pNodeFree = NULL;
  m_pBlocks = NULL;
  m_nBlockSize = nBlockSize;
  }

void CPtrList::RemoveAll()
  {
  // destroy elements
  m_nCount = 0;
  m_pNodeHead = m_pNodeTail = m_pNodeFree = NULL;
  if (m_pBlocks) m_pBlocks->FreeDataChain();
  m_pBlocks = NULL;
  }

CPtrList::~CPtrList()
  {
  RemoveAll();
  }

CPtrList::CNode *CPtrList::NewNode(CPtrList::CNode *pPrev, CPtrList::CNode *pNext)
  {
  if (m_pNodeFree == NULL)
    {
    // add another block
    CPlex *pNewBlock = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CNode));
    // chain them into free list
    CNode *pNode = (CNode*)pNewBlock->data();
    // free in reverse order to make it easier to debug
    pNode += m_nBlockSize - 1;
    for (int i = m_nBlockSize-1; i >= 0; i--, pNode--)
      {
      pNode->pNext = m_pNodeFree;
      m_pNodeFree = pNode;
      }
    }
  CPtrList::CNode *pNode = m_pNodeFree;
  m_pNodeFree = m_pNodeFree->pNext;
  pNode->pPrev = pPrev;
  pNode->pNext = pNext;
  m_nCount++;
  pNode->data = NULL; // start with zero
  return pNode;
  }

void CPtrList::FreeNode(CPtrList::CNode *pNode)
  {
  pNode->pNext = m_pNodeFree;
  m_pNodeFree = pNode;
  m_nCount--;
  // if no more elements, cleanup completely
  if (m_nCount == 0)
    RemoveAll();
  }

POSITION CPtrList::AddHead(void *newElement)
  {
  CNode *pNewNode = NewNode(NULL, m_pNodeHead);
  pNewNode->data = newElement;
  if (m_pNodeHead != NULL)
    m_pNodeHead->pPrev = pNewNode;
  else
    m_pNodeTail = pNewNode;
  m_pNodeHead = pNewNode;
  return (POSITION)pNewNode;
  }

POSITION CPtrList::AddTail(void *newElement)
  {
  CNode *pNewNode = NewNode(m_pNodeTail, NULL);
  pNewNode->data = newElement;
  if (m_pNodeTail != NULL)
    m_pNodeTail->pNext = pNewNode;
  else
    m_pNodeHead = pNewNode;
  m_pNodeTail = pNewNode;
  return (POSITION)pNewNode;
  }

void *CPtrList::RemoveHead()
  {
  CNode *pOldNode = m_pNodeHead;
  void *returnValue = pOldNode->data;
  m_pNodeHead = pOldNode->pNext;
  if (m_pNodeHead != NULL)
    m_pNodeHead->pPrev = NULL;
  else
    m_pNodeTail = NULL;
  FreeNode(pOldNode);
  return returnValue;
  }

void *CPtrList::RemoveTail()
  {
  CNode *pOldNode = m_pNodeTail;
  void *returnValue = pOldNode->data;
  m_pNodeTail = pOldNode->pPrev;
  if (m_pNodeTail != NULL)
    m_pNodeTail->pNext = NULL;
  else
    m_pNodeHead = NULL;
  FreeNode(pOldNode);
  return returnValue;
  }

POSITION CPtrList::InsertBefore(POSITION position, void *newElement)
  {
  if (position == NULL)
    return AddHead(newElement); // insert before nothing -> head of the list
  // Insert it before position
  CNode *pOldNode = (CNode*)position;
  CNode *pNewNode = NewNode(pOldNode->pPrev, pOldNode);
  pNewNode->data = newElement;
  if (pOldNode->pPrev != NULL)
    pOldNode->pPrev->pNext = pNewNode;
  else
    m_pNodeHead = pNewNode;
  pOldNode->pPrev = pNewNode;
  return (POSITION)pNewNode;
  }

POSITION CPtrList::InsertAfter(POSITION position, void *newElement)
  {
  if (position == NULL)
    return AddTail(newElement); // insert after nothing -> tail of the list
  // Insert it after position
  CNode *pOldNode = (CNode*)position;
  CNode *pNewNode = NewNode(pOldNode, pOldNode->pNext);
  pNewNode->data = newElement;
  if (pOldNode->pNext != NULL)
    pOldNode->pNext->pPrev = pNewNode;
  else
    m_pNodeTail = pNewNode;
  pOldNode->pNext = pNewNode;
  return (POSITION)pNewNode;
  }

void CPtrList::RemoveAt(POSITION position)
  {
  CNode *pOldNode = (CNode*)position;
  // remove pOldNode from list
  if (pOldNode == m_pNodeHead)
    m_pNodeHead = pOldNode->pNext;
  else
    pOldNode->pPrev->pNext = pOldNode->pNext;
  if (pOldNode == m_pNodeTail)
    m_pNodeTail = pOldNode->pPrev;
  else
    pOldNode->pNext->pPrev = pOldNode->pPrev;
  FreeNode(pOldNode);
  }

POSITION CPtrList::FindIndex(int nIndex) const
  {
  if (nIndex >= m_nCount || nIndex < 0)
    return NULL; // went too far
  CNode *pNode = m_pNodeHead;
  while (nIndex--)
    pNode = pNode->pNext;
  return (POSITION)pNode;
  }

POSITION CPtrList::Find(void *searchValue, POSITION startAfter) const
  {
  CNode *pNode = (CNode*)startAfter;
  if (pNode == NULL)
    pNode = m_pNodeHead; // start at head
  else
    pNode = pNode->pNext; // start after the one specified
  for (; pNode != NULL; pNode = pNode->pNext)
    if (pNode->data == searchValue)
      return (POSITION)pNode;
  return NULL;
  }

//==================================================================================
// The maps
//==================================================================================

// MFC 4.2's HashKey for strings
static inline UINT AfxHashString(LPCTSTR key)
  {
  UINT nHash = 0;
  while (*key)
    nHash = (nHash<<5) + nHash + (BYTE)*key++;
  return nHash;
  }

// The common map code (map_pp.cpp/map_sp.cpp/map_ss.cpp differ only in
// the key and value types)
#define AFX_IMPLEMENT_MAP_COMMON(CLASS) \
  CLASS::CLASS(int nBlockSize) \
    { \
    m_pHashTable = NULL; \
    m_nHashTableSize = 17; /* default size */ \
    m_nCount = 0; \
    m_pFreeList = NULL; \
    m_pBlocks = NULL; \
    m_nBlockSize = nBlockSize; \
    } \
  void CLASS::InitHashTable(UINT nHashSize, BOOL bAllocNow) \
    { \
    if (m_pHashTable != NULL) \
      { \
      /* free hash table */ \
      delete[] m_pHashTable; \
      m_pHashTable = NULL; \
      } \
    if (bAllocNow) \
      { \
      m_pHashTable = new CAssoc*[nHashSize]; \
      memset(m_pHashTable, 0, sizeof(CAssoc*) * nHashSize); \
      } \
    m_nHashTableSize = nHashSize; \
    } \
  CLASS::~CLASS() \
    { \
    RemoveAll(); \
    }

AFX_IMPLEMENT_MAP_COMMON(CMapPtrToPtr)
AFX_IMPLEMENT_MAP_COMMON(CMapStringToPtr)
AFX_IMPLEMENT_MAP_COMMON(CMapStringToString)

// CMapPtrToPtr (map_pp.cpp)

void CMapPtrToPtr::RemoveAll()
  {
  if (m_pHashTable != NULL)
    {
    // free hash table
    delete[] m_pHashTable;
    m_pHashTable = NULL;
    }
  m_nCount = 0;
  m_pFreeList = NULL;
  if (m_pBlocks) m_pBlocks->FreeDataChain();
  m_pBlocks = NULL;
  }

CMapPtrToPtr::CAssoc *CMapPtrToPtr::NewAssoc()
  {
  if (m_pFreeList == NULL)
    {
    // add another block
    CPlex *newBlock = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CMapPtrToPtr::CAssoc));
    // chain them into free list
    CMapPtrToPtr::CAssoc *pAssoc = (CMapPtrToPtr::CAssoc*)newBlock->data();
    // free in reverse order to make it easier to debug
    pAssoc += m_nBlockSize - 1;
    for (int i = m_nBlockSize-1; i >= 0; i--, pAssoc--)
      {
      pAssoc->pNext = m_pFreeList;
      m_pFreeList = pAssoc;
      }
    }
  CMapPtrToPtr::CAssoc *pAssoc = m_pFreeList;
  m_pFreeList = m_pFreeList->pNext;
  m_nCount++;
  pAssoc->key = 0;
  pAssoc->value = 0;
  return pAssoc;
  }

void CMapPtrToPtr::FreeAssoc(CMapPtrToPtr::CAssoc *pAssoc)
  {
  pAssoc->pNext = m_pFreeList;
  m_pFreeList = pAssoc;
  m_nCount--;
  // if no more elements, cleanup completely
  if (m_nCount == 0)
    RemoveAll();
  }

CMapPtrToPtr::CAssoc *CMapPtrToPtr::GetAssocAt(void *key, UINT &nHash) const
  {
  nHash = HashKey(key) % m_nHashTableSize;
  if (m_pHashTable == NULL)
    return NULL;
  // see if it exists
  for (CAssoc *pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext)
    if (pAssoc->key == key)
      return pAssoc;
  return NULL;
  }

BOOL CMapPtrToPtr::Lookup(void *key, void *&rValue) const
  {
  UINT nHash;
  CAssoc *pAssoc = GetAssocAt(key, nHash);
  if (pAssoc == NULL)
    return FALSE; // not in map
  rValue = pAssoc->value;
  return TRUE;
  }

void *&CMapPtrToPtr::operator[](void *key)
  {
  UINT nHash;
  CAssoc *pAssoc;
  if ((pAssoc = GetAssocAt(key, nHash)) == NULL)
    {
    if (m_pHashTable == NULL)
      InitHashTable(m_nHashTableSize);
    // it doesn't exist, add a new Association
    pAssoc = NewAssoc();
    pAssoc->key = key;
    // put into hash table
    pAssoc->pNext = m_pHashTable[nHash];
    m_pHashTable[nHash] = pAssoc;
    }
  return pAssoc->value; // return new reference
  }

BOOL CMapPtrToPtr::RemoveKey(void *key)
  {
  if (m_pHashTable == NULL)
    return FALSE; // nothing in the table
  CAssoc **ppAssocPrev = &m_pHashTable[HashKey(key) % m_nHashTableSize];
  for (CAssoc *pAssoc = *ppAssocPrev; pAssoc != NULL; pAssoc = pAssoc->pNext)
    {
    if (pAssoc->key == key)
      {
      // remove it
      *ppAssocPrev = pAssoc->pNext; // remove from list
      FreeAssoc(pAssoc);
      return TRUE;
      }
    ppAssocPrev = &pAssoc->pNext;
    }
  return FALSE; // not found
  }

void CMapPtrToPtr::GetNextAssoc(POSITION &rNextPosition, void *&rKey, void *&rValue) const
  {
  CAssoc *pAssocRet = (CAssoc*)rNextPosition;
  if (pAssocRet == (CAssoc*)BEFORE_START_POSITION)
    {
    // find the first association
    for (UINT nBucket = 0; nBucket < m_nHashTableSize; nBucket++)
      if ((pAssocRet = m_pHashTable[nBucket]) != NULL)
        break;
    }
  // find next association
  CAssoc *pAssocNext;
  if ((pAssocNext = pAssocRet->pNext) == NULL)
    {
    // go to next bucket
    for (UINT nBucket = (UINT)(HashKey(pAssocRet->key) % m_nHashTableSize) + 1; nBucket < m_nHashTableSize; nBucket++)
      if ((pAssocNext = m_pHashTable[nBucket]) != NULL)
        break;
    }
  rNextPosition = (POSITION)pAssocNext;
  // fill in return data
  rKey = pAssocRet->key;
  rValue = pAssocRet->value;
  }

// CMapStringToPtr (map_sp.cpp) and CMapStringToString (map_ss.cpp): the
// associations hold CStrings, which are constructed in NewAssoc and
// destructed in FreeAssoc/RemoveAll

#define AFX_IMPLEMENT_MAP_STRING(CLASS, VALUE, VALUEARG, VALUEINIT, VALUEDONE) \
  UINT CLASS::HashKey(LPCTSTR key) const { return AfxHashString(key); } \
  void CLASS::RemoveAll() \
    { \
    if (m_pHashTable != NULL) \
      { \
      /* destroy elements */ \
      for (UINT nHash = 0; nHash < m_nHashTableSize; nHash++) \
        { \
        for (CAssoc *pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext) \
          { \
          pAssoc->key.~CString(); \
          VALUEDONE; \
          } \
        } \
      /* free hash table */ \
      delete[] m_pHashTable; \
      m_pHashTable = NULL; \
      } \
    m_nCount = 0; \
    m_pFreeList = NULL; \
    if (m_pBlocks) m_pBlocks->FreeDataChain(); \
    m_pBlocks = NULL; \
    } \
  CLASS::CAssoc *CLASS::NewAssoc() \
    { \
    if (m_pFreeList == NULL) \
      { \
      CPlex *newBlock = CPlex::Create(m_pBlocks, m_nBlockSize, sizeof(CLASS::CAssoc)); \
      CLASS::CAssoc *pAssoc = (CLASS::CAssoc*)newBlock->data(); \
      pAssoc += m_nBlockSize - 1; \
      for (int i = m_nBlockSize-1; i >= 0; i--, pAssoc--) \
        { \
        pAssoc->pNext = m_pFreeList; \
        m_pFreeList = pAssoc; \
        } \
      } \
    CLASS::CAssoc *pAssoc = m_pFreeList; \
    m_pFreeList = m_pFreeList->pNext; \
    m_nCount++; \
    ::new((void*)&pAssoc->key) CString; \
    VALUEINIT; \
    return pAssoc; \
    } \
  void CLASS::FreeAssoc(CLASS::CAssoc *pAssoc) \
    { \
    pAssoc->key.~CString(); \
    VALUEDONE; \
    pAssoc->pNext = m_pFreeList; \
    m_pFreeList = pAssoc; \
    m_nCount--; \
    if (m_nCount == 0) \
      RemoveAll(); \
    } \
  CLASS::CAssoc *CLASS::GetAssocAt(LPCTSTR key, UINT &nHash) const \
    { \
    nHash = HashKey(key) % m_nHashTableSize; \
    if (m_pHashTable == NULL) \
      return NULL; \
    for (CAssoc *pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext) \
      if (pAssoc->key == key) \
        return pAssoc; \
    return NULL; \
    } \
  BOOL CLASS::Lookup(LPCTSTR key, VALUE &rValue) const \
    { \
    UINT nHash; \
    CAssoc *pAssoc = GetAssocAt(key, nHash); \
    if (pAssoc == NULL) \
      return FALSE; \
    rValue = pAssoc->value; \
    return TRUE; \
    } \
  VALUE &CLASS::operator[](LPCTSTR key) \
    { \
    UINT nHash; \
    CAssoc *pAssoc; \
    if ((pAssoc = GetAssocAt(key, nHash)) == NULL) \
      { \
      if (m_pHashTable == NULL) \
        InitHashTable(m_nHashTableSize); \
      pAssoc = NewAssoc(); \
      pAssoc->nHashValue = nHash; \
      pAssoc->key = key; \
      pAssoc->pNext = m_pHashTable[nHash]; \
      m_pHashTable[nHash] = pAssoc; \
      } \
    return pAssoc->value; \
    } \
  BOOL CLASS::RemoveKey(LPCTSTR key) \
    { \
    if (m_pHashTable == NULL) \
      return FALSE; \
    CAssoc **ppAssocPrev = &m_pHashTable[HashKey(key) % m_nHashTableSize]; \
    for (CAssoc *pAssoc = *ppAssocPrev; pAssoc != NULL; pAssoc = pAssoc->pNext) \
      { \
      if (pAssoc->key == key) \
        { \
        *ppAssocPrev = pAssoc->pNext; \
        FreeAssoc(pAssoc); \
        return TRUE; \
        } \
      ppAssocPrev = &pAssoc->pNext; \
      } \
    return FALSE; \
    } \
  void CLASS::GetNextAssoc(POSITION &rNextPosition, CString &rKey, VALUE &rValue) const \
    { \
    CAssoc *pAssocRet = (CAssoc*)rNextPosition; \
    if (pAssocRet == (CAssoc*)BEFORE_START_POSITION) \
      { \
      for (UINT nBucket = 0; nBucket < m_nHashTableSize; nBucket++) \
        if ((pAssocRet = m_pHashTable[nBucket]) != NULL) \
          break; \
      } \
    CAssoc *pAssocNext; \
    if ((pAssocNext = pAssocRet->pNext) == NULL) \
      { \
      for (UINT nBucket = pAssocRet->nHashValue + 1; nBucket < m_nHashTableSize; nBucket++) \
        if ((pAssocNext = m_pHashTable[nBucket]) != NULL) \
          break; \
      } \
    rNextPosition = (POSITION)pAssocNext; \
    rKey = pAssocRet->key; \
    rValue = pAssocRet->value; \
    }

AFX_IMPLEMENT_MAP_STRING(CMapStringToPtr, void*, void*, pAssoc->value = NULL, (void)0)
AFX_IMPLEMENT_MAP_STRING(CMapStringToString, CString, LPCTSTR,
                         ::new((void*)&pAssoc->value) CString, pAssoc->value.~CString())

void CMapStringToString::Serialize(CArchive &ar)
  {
  if (ar.IsStoring())
    {
    ar.WriteCount(m_nCount);
    if (m_nCount == 0)
      return; // nothing more to do
    for (UINT nHash = 0; nHash < m_nHashTableSize; nHash++)
      {
      for (CAssoc *pAssoc = m_pHashTable[nHash]; pAssoc != NULL; pAssoc = pAssoc->pNext)
        {
        ar << pAssoc->key;
        ar << pAssoc->value;
        }
      }
    }
  else
    {
    DWORD nNewCount = ar.ReadCount();
    CString newKey;
    CString newValue;
    while (nNewCount--)
      {
      ar >> newKey;
      ar >> newValue;
      SetAt(newKey, newValue);
      }
    }
  }
