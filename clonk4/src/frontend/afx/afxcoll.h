/* Port: mini MFC 4.2 for the Clonk 4 frontend: collections (afxcoll.h) */

/* The non-template collections with MFC 4.2's interface: CPtrArray (the
   pages of CPropertySheet), CUIntArray, CDWordArray, CStringArray,
   CObArray, CPtrList, CMapPtrToPtr, CMapStringToPtr and
   CMapStringToString. The simple inline accessors are inline as in
   afxcoll.inl; the rest is package F. Layout as MFC 4.2: vptr, m_pData,
   m_nSize, m_nMaxSize, m_nGrowBy (0x14 bytes in 1998). */

#pragma once

#include "afx.h"

struct __POSITION {};
typedef __POSITION *POSITION;
#define BEFORE_START_POSITION ((POSITION)-1L)

// MFC's block allocator for lists and maps
struct CPlex
  {
  CPlex *pNext;
  void *data() { return this+1; }
  static CPlex *PASCAL Create(CPlex *&head, UINT nMax, UINT cbElement);
  void FreeDataChain();
  };

// Declares a CObject-derived array of ELEM (passed as ARG) with MFC's
// interface; the classes below differ only in the element type.
#define AFX_DECLARE_SIMPLE_ARRAY(CLASS, ELEM, ARG) \
  class CLASS : public CObject \
    { \
    public: \
      CLASS(); \
      virtual ~CLASS(); \
      int GetSize() const { return m_nSize; } \
      int GetUpperBound() const { return m_nSize-1; } \
      void SetSize(int nNewSize, int nGrowBy = -1); \
      void FreeExtra(); \
      void RemoveAll() { SetSize(0); } \
      ELEM GetAt(int nIndex) const { return m_pData[nIndex]; } \
      void SetAt(int nIndex, ARG newElement) { m_pData[nIndex] = newElement; } \
      ELEM &ElementAt(int nIndex) { return m_pData[nIndex]; } \
      const ELEM *GetData() const { return (const ELEM*)m_pData; } \
      ELEM *GetData() { return (ELEM*)m_pData; } \
      void SetAtGrow(int nIndex, ARG newElement); \
      int Add(ARG newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; } \
      int Append(const CLASS &src); \
      void Copy(const CLASS &src); \
      ELEM operator[](int nIndex) const { return GetAt(nIndex); } \
      ELEM &operator[](int nIndex) { return ElementAt(nIndex); } \
      void InsertAt(int nIndex, ARG newElement, int nCount = 1); \
      void RemoveAt(int nIndex, int nCount = 1); \
      void InsertAt(int nStartIndex, CLASS *pNewArray); \
      virtual void Serialize(CArchive &ar); \
    protected: \
      ELEM *m_pData; \
      int m_nSize; \
      int m_nMaxSize; \
      int m_nGrowBy; \
    };

// 4.07 lib: CUIntArray ctor 0x43dbae, dtor 0x43dbe1, SetAtGrow 0x43dd3b
AFX_DECLARE_SIMPLE_ARRAY(CUIntArray, UINT, UINT)
AFX_DECLARE_SIMPLE_ARRAY(CDWordArray, DWORD, DWORD)
AFX_DECLARE_SIMPLE_ARRAY(CWordArray, WORD, WORD)
AFX_DECLARE_SIMPLE_ARRAY(CByteArray, BYTE, BYTE)
AFX_DECLARE_SIMPLE_ARRAY(CPtrArray, void*, void*)
AFX_DECLARE_SIMPLE_ARRAY(CObArray, CObject*, CObject*)

// 4.07 lib: ctor 0x43dd62, dtor 0x43dd95, SetSize 0x43ddfb, SetAtGrow 0x43df4e
class CStringArray : public CObject
  {
  public:
    CStringArray();
    virtual ~CStringArray();
    int GetSize() const { return m_nSize; }
    int GetUpperBound() const { return m_nSize-1; }
    void SetSize(int nNewSize, int nGrowBy = -1);
    void FreeExtra();
    void RemoveAll() { SetSize(0); }
    CString GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAt(int nIndex, LPCTSTR newElement) { m_pData[nIndex] = newElement; }
    CString &ElementAt(int nIndex) { return m_pData[nIndex]; }
    const CString *GetData() const { return (const CString*)m_pData; }
    CString *GetData() { return (CString*)m_pData; }
    void SetAtGrow(int nIndex, LPCTSTR newElement);
    int Add(LPCTSTR newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }
    int Append(const CStringArray &src);
    void Copy(const CStringArray &src);
    CString operator[](int nIndex) const { return GetAt(nIndex); }
    CString &operator[](int nIndex) { return ElementAt(nIndex); }
    void InsertAt(int nIndex, LPCTSTR newElement, int nCount = 1);
    void RemoveAt(int nIndex, int nCount = 1);
    void InsertAt(int nStartIndex, CStringArray *pNewArray);
    virtual void Serialize(CArchive &ar);
  protected:
    CString *m_pData;
    int m_nSize;
    int m_nMaxSize;
    int m_nGrowBy;
  };

class CPtrList : public CObject
  {
  protected:
    struct CNode
      {
      CNode *pNext;
      CNode *pPrev;
      void *data;
      };
  public:
    CPtrList(int nBlockSize = 10);
    virtual ~CPtrList();
    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    void *&GetHead() { return m_pNodeHead->data; }
    void *GetHead() const { return m_pNodeHead->data; }
    void *&GetTail() { return m_pNodeTail->data; }
    void *GetTail() const { return m_pNodeTail->data; }
    void *RemoveHead();
    void *RemoveTail();
    POSITION AddHead(void *newElement);
    POSITION AddTail(void *newElement);
    void RemoveAll();
    POSITION GetHeadPosition() const { return (POSITION)m_pNodeHead; }
    POSITION GetTailPosition() const { return (POSITION)m_pNodeTail; }
    void *&GetNext(POSITION &rPosition) { CNode *pNode = (CNode*)rPosition; rPosition = (POSITION)pNode->pNext; return pNode->data; }
    void *GetNext(POSITION &rPosition) const { CNode *pNode = (CNode*)rPosition; rPosition = (POSITION)pNode->pNext; return pNode->data; }
    void *&GetPrev(POSITION &rPosition) { CNode *pNode = (CNode*)rPosition; rPosition = (POSITION)pNode->pPrev; return pNode->data; }
    void *&GetAt(POSITION position) { return ((CNode*)position)->data; }
    void *GetAt(POSITION position) const { return ((CNode*)position)->data; }
    void SetAt(POSITION pos, void *newElement) { ((CNode*)pos)->data = newElement; }
    void RemoveAt(POSITION position);
    POSITION InsertBefore(POSITION position, void *newElement);
    POSITION InsertAfter(POSITION position, void *newElement);
    POSITION Find(void *searchValue, POSITION startAfter = NULL) const;
    POSITION FindIndex(int nIndex) const;
  protected:
    CNode *m_pNodeHead;
    CNode *m_pNodeTail;
    int m_nCount;
    CNode *m_pNodeFree;
    struct CPlex *m_pBlocks;
    int m_nBlockSize;
    CNode *NewNode(CNode *, CNode *);
    void FreeNode(CNode *);
  };

class CMapPtrToPtr : public CObject
  {
  protected:
    struct CAssoc
      {
      CAssoc *pNext;
      void *key;
      void *value;
      };
  public:
    CMapPtrToPtr(int nBlockSize = 10); // 4.07 lib: 0x43e531
    virtual ~CMapPtrToPtr();
    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    BOOL Lookup(void *key, void *&rValue) const;
    void *&operator[](void *key);
    void SetAt(void *key, void *newValue) { (*this)[key] = newValue; }
    BOOL RemoveKey(void *key);
    void RemoveAll();
    POSITION GetStartPosition() const { return (m_nCount == 0) ? NULL : BEFORE_START_POSITION; }
    void GetNextAssoc(POSITION &rNextPosition, void *&rKey, void *&rValue) const;
    UINT GetHashTableSize() const { return m_nHashTableSize; }
    void InitHashTable(UINT hashSize, BOOL bAllocNow = TRUE);
    UINT HashKey(void *key) const { return (UINT)(((UINT_PTR)key) >> 4); }
  protected:
    CAssoc **m_pHashTable;
    UINT m_nHashTableSize;
    int m_nCount;
    CAssoc *m_pFreeList;
    struct CPlex *m_pBlocks;
    int m_nBlockSize;
    CAssoc *NewAssoc();
    void FreeAssoc(CAssoc *);
    CAssoc *GetAssocAt(void *, UINT &) const;
  };

class CMapStringToPtr : public CObject
  {
  protected:
    struct CAssoc
      {
      CAssoc *pNext;
      UINT nHashValue;
      CString key;
      void *value;
      };
  public:
    CMapStringToPtr(int nBlockSize = 10);
    virtual ~CMapStringToPtr();
    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    BOOL Lookup(LPCTSTR key, void *&rValue) const;
    void *&operator[](LPCTSTR key);
    void SetAt(LPCTSTR key, void *newValue) { (*this)[key] = newValue; }
    BOOL RemoveKey(LPCTSTR key);
    void RemoveAll();
    POSITION GetStartPosition() const { return (m_nCount == 0) ? NULL : BEFORE_START_POSITION; }
    void GetNextAssoc(POSITION &rNextPosition, CString &rKey, void *&rValue) const;
    void InitHashTable(UINT hashSize, BOOL bAllocNow = TRUE);
    UINT HashKey(LPCTSTR key) const;
  protected:
    CAssoc **m_pHashTable;
    UINT m_nHashTableSize;
    int m_nCount;
    CAssoc *m_pFreeList;
    struct CPlex *m_pBlocks;
    int m_nBlockSize;
    CAssoc *NewAssoc();
    void FreeAssoc(CAssoc *);
    CAssoc *GetAssocAt(LPCTSTR, UINT &) const;
  };

class CMapStringToString : public CObject
  {
  protected:
    struct CAssoc
      {
      CAssoc *pNext;
      UINT nHashValue;
      CString key;
      CString value;
      };
  public:
    CMapStringToString(int nBlockSize = 10); // 4.07 lib: 0x43e22a
    virtual ~CMapStringToString();
    int GetCount() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }
    BOOL Lookup(LPCTSTR key, CString &rValue) const; // 4.07 lib: 0x43e3c4
    CString &operator[](LPCTSTR key);                // 4.07 lib: 0x43e3ea
    void SetAt(LPCTSTR key, LPCTSTR newValue) { (*this)[key] = newValue; }
    BOOL RemoveKey(LPCTSTR key);
    void RemoveAll();                                // 4.07 lib: 0x43e2c7
    POSITION GetStartPosition() const { return (m_nCount == 0) ? NULL : BEFORE_START_POSITION; }
    void GetNextAssoc(POSITION &rNextPosition, CString &rKey, CString &rValue) const;
    UINT GetHashTableSize() const { return m_nHashTableSize; }
    void InitHashTable(UINT hashSize, BOOL bAllocNow = TRUE);
    UINT HashKey(LPCTSTR key) const;
    virtual void Serialize(CArchive &ar);
  protected:
    CAssoc **m_pHashTable;
    UINT m_nHashTableSize;
    int m_nCount;
    CAssoc *m_pFreeList;
    struct CPlex *m_pBlocks;
    int m_nBlockSize;
    CAssoc *NewAssoc();
    void FreeAssoc(CAssoc *);
    CAssoc *GetAssocAt(LPCTSTR, UINT &) const;
  };
