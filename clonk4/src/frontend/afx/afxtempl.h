/* Port: mini MFC 4.2 for the Clonk 4 frontend: collection templates (afxtempl.h) */

/* CArray<TYPE, ARG_TYPE> and the element helpers ConstructElements,
   DestructElements, CopyElements and SerializeElements, as in MFC 4.2's
   afxtempl.h. Templates are complete here (header only). The frontend
   instantiates CArray four times (CPlayerInfoArray, CFolderInfoArray,
   CRoundInfoArray, CClonkInfoArray); in 1998 the instances were compiled
   into the app module (SetSize, RemoveAt, Serialize, the element helpers
   at 0x402aa3.., 0x405540..). */

#pragma once

#include "afxcoll.h"

#include <new>

// Element helpers (MFC 4.2: global function templates, which the app may
// specialize for its element types)

template<class TYPE>
inline void AFXAPI ConstructElements(TYPE *pElements, int nCount)
  {
  // MFC 4.2: zero the memory first, then call the default constructor
  memset((void*)pElements, 0, nCount * sizeof(TYPE));
  for (; nCount--; pElements++)
    ::new((void*)pElements) TYPE;
  }

template<class TYPE>
inline void AFXAPI DestructElements(TYPE *pElements, int nCount)
  {
  for (; nCount--; pElements++)
    pElements->~TYPE();
  }

template<class TYPE>
inline void AFXAPI CopyElements(TYPE *pDest, const TYPE *pSrc, int nCount)
  {
  while (nCount--)
    *pDest++ = *pSrc++;
  }

template<class TYPE>
inline void AFXAPI SerializeElements(CArchive &ar, TYPE *pElements, int nCount)
  {
  // MFC 4.2's default: the elements' bytes. 4.07: never reached with
  // CString-holding elements in practice.
  if (ar.IsStoring())
    ar.Write((void*)pElements, nCount * sizeof(TYPE));
  else
    ar.Read((void*)pElements, nCount * sizeof(TYPE));
  }

template<class TYPE, class ARG_TYPE>
inline BOOL AFXAPI CompareElements(const TYPE *pElement1, const ARG_TYPE *pElement2)
  {
  return *pElement1 == *pElement2;
  }

template<class TYPE, class ARG_TYPE>
class CArray : public CObject
  {
  public:
    CArray() : m_pData(NULL), m_nSize(0), m_nMaxSize(0), m_nGrowBy(0) {}
    virtual ~CArray()
      {
      if (m_pData != NULL)
        {
        DestructElements<TYPE>(m_pData, m_nSize);
        delete[] (BYTE*)m_pData;
        }
      }

  // Attributes
  public:
    int GetSize() const { return m_nSize; }
    int GetUpperBound() const { return m_nSize-1; }
    void SetSize(int nNewSize, int nGrowBy = -1);

  // Operations
  public:
    void FreeExtra();
    void RemoveAll() { SetSize(0, -1); }
    TYPE GetAt(int nIndex) const { return m_pData[nIndex]; }
    void SetAt(int nIndex, ARG_TYPE newElement) { m_pData[nIndex] = newElement; }
    TYPE &ElementAt(int nIndex) { return m_pData[nIndex]; }
    const TYPE *GetData() const { return (const TYPE*)m_pData; }
    TYPE *GetData() { return (TYPE*)m_pData; }
    void SetAtGrow(int nIndex, ARG_TYPE newElement);
    int Add(ARG_TYPE newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }
    int Append(const CArray &src);
    void Copy(const CArray &src);
    TYPE operator[](int nIndex) const { return GetAt(nIndex); }
    TYPE &operator[](int nIndex) { return ElementAt(nIndex); }
    void InsertAt(int nIndex, ARG_TYPE newElement, int nCount = 1);
    void RemoveAt(int nIndex, int nCount = 1);
    void InsertAt(int nStartIndex, CArray *pNewArray);

  // Implementation
  protected:
    TYPE *m_pData;   // +0x04
    int m_nSize;     // +0x08
    int m_nMaxSize;  // +0x0c
    int m_nGrowBy;   // +0x10
  public:
    virtual void Serialize(CArchive &ar);
  };

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::SetSize(int nNewSize, int nGrowBy)
  {
  if (nGrowBy != -1)
    m_nGrowBy = nGrowBy;
  if (nNewSize == 0)
    {
    if (m_pData != NULL)
      {
      DestructElements<TYPE>(m_pData, m_nSize);
      delete[] (BYTE*)m_pData;
      m_pData = NULL;
      }
    m_nSize = m_nMaxSize = 0;
    }
  else if (m_pData == NULL)
    {
    m_pData = (TYPE*) new BYTE[nNewSize * sizeof(TYPE)];
    ConstructElements<TYPE>(m_pData, nNewSize);
    m_nSize = m_nMaxSize = nNewSize;
    }
  else if (nNewSize <= m_nMaxSize)
    {
    if (nNewSize > m_nSize)
      ConstructElements<TYPE>(&m_pData[m_nSize], nNewSize-m_nSize);
    else if (m_nSize > nNewSize)
      DestructElements<TYPE>(&m_pData[nNewSize], m_nSize-nNewSize);
    m_nSize = nNewSize;
    }
  else
    {
    int nGrow = m_nGrowBy;
    if (nGrow == 0)
      {
      nGrow = m_nSize / 8;
      nGrow = (nGrow < 4) ? 4 : ((nGrow > 1024) ? 1024 : nGrow);
      }
    int nNewMax;
    if (nNewSize < m_nMaxSize + nGrow)
      nNewMax = m_nMaxSize + nGrow;
    else
      nNewMax = nNewSize;
    TYPE *pNewData = (TYPE*) new BYTE[nNewMax * sizeof(TYPE)];
    // MFC 4.2 moves the elements bytewise (memcpy), not with copy constructors
    memcpy((void*)pNewData, (void*)m_pData, m_nSize * sizeof(TYPE));
    ConstructElements<TYPE>(&pNewData[m_nSize], nNewSize-m_nSize);
    delete[] (BYTE*)m_pData;
    m_pData = pNewData;
    m_nSize = nNewSize;
    m_nMaxSize = nNewMax;
    }
  }

template<class TYPE, class ARG_TYPE>
int CArray<TYPE, ARG_TYPE>::Append(const CArray &src)
  {
  int nOldSize = m_nSize;
  SetSize(m_nSize + src.m_nSize);
  CopyElements<TYPE>(m_pData + nOldSize, src.m_pData, src.m_nSize);
  return nOldSize;
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::Copy(const CArray &src)
  {
  SetSize(src.m_nSize);
  CopyElements<TYPE>(m_pData, src.m_pData, src.m_nSize);
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::FreeExtra()
  {
  if (m_nSize != m_nMaxSize)
    {
    TYPE *pNewData = NULL;
    if (m_nSize != 0)
      {
      pNewData = (TYPE*) new BYTE[m_nSize * sizeof(TYPE)];
      memcpy((void*)pNewData, (void*)m_pData, m_nSize * sizeof(TYPE));
      }
    delete[] (BYTE*)m_pData;
    m_pData = pNewData;
    m_nMaxSize = m_nSize;
    }
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::SetAtGrow(int nIndex, ARG_TYPE newElement)
  {
  if (nIndex >= m_nSize)
    SetSize(nIndex+1, -1);
  m_pData[nIndex] = newElement;
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::InsertAt(int nIndex, ARG_TYPE newElement, int nCount)
  {
  if (nIndex >= m_nSize)
    {
    SetSize(nIndex + nCount, -1);
    }
  else
    {
    int nOldSize = m_nSize;
    SetSize(m_nSize + nCount, -1);
    // destroy the new elements at the end, move the others up, reconstruct the gap
    DestructElements<TYPE>(&m_pData[nOldSize], nCount);
    memmove((void*)&m_pData[nIndex+nCount], (void*)&m_pData[nIndex], (nOldSize-nIndex) * sizeof(TYPE));
    ConstructElements<TYPE>(&m_pData[nIndex], nCount);
    }
  while (nCount--)
    m_pData[nIndex++] = newElement;
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::RemoveAt(int nIndex, int nCount)
  {
  int nMoveCount = m_nSize - (nIndex + nCount);
  DestructElements<TYPE>(&m_pData[nIndex], nCount);
  if (nMoveCount)
    memmove((void*)&m_pData[nIndex], (void*)&m_pData[nIndex + nCount], nMoveCount * sizeof(TYPE));
  m_nSize -= nCount;
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::InsertAt(int nStartIndex, CArray *pNewArray)
  {
  if (pNewArray->GetSize() > 0)
    {
    InsertAt(nStartIndex, pNewArray->GetAt(0), pNewArray->GetSize());
    for (int i = 0; i < pNewArray->GetSize(); i++)
      SetAt(nStartIndex + i, pNewArray->GetAt(i));
    }
  }

template<class TYPE, class ARG_TYPE>
void CArray<TYPE, ARG_TYPE>::Serialize(CArchive &ar)
  {
  CObject::Serialize(ar);
  if (ar.IsStoring())
    {
    ar.WriteCount(m_nSize);
    }
  else
    {
    DWORD nOldSize = ar.ReadCount();
    SetSize(nOldSize, -1);
    }
  SerializeElements<TYPE>(ar, m_pData, m_nSize);
  }
