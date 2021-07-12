// RegisterDoc.h : interface of the CRegisterDoc class
//
#pragma once
#include "Resource.h"
#include "RegisterSet.h"
#include "afxdb.h"

#ifdef CREG_IMPL
   #define CLASS_DECL_CREG   __declspec(dllexport)
#else
	#define CLASS_DECL_CREG   __declspec(dllimport)
#endif

class CLASS_DECL_CREG CRegisterDoc : public CDocument
{
protected: // create from serialization only
	CRegisterDoc();
	DECLARE_DYNCREATE(CRegisterDoc)

// Attributes
public:
	CRegisterSet m_RegisterSet;

// Operations
public:

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CRegisterDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	// database instance in document
	CStringArray m_HFArray;
	CDBVariant m_Bookmarks;
	CWordArray m_BookmarkArray;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	CDatabase m_database;
	CDatabase* GetDatabase(void);
	// //data source name
	CString m_DSN;
};


