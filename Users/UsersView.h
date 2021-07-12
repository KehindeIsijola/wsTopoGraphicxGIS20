// UsersView.h : interface of the CUsersView class
//

#pragma once
#include "UserEntry.h"

class CUsersCntrItem;

class CUsersView : public CRichEditView
{
protected: // create from serialization only
	CUsersView();
	DECLARE_DYNCREATE(CUsersView)

// Attributes
public:
	CUsersDoc* GetDocument() const;

// Operations
public:

// Overrides
	public:
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CUsersView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnDestroy();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnUpdate();
	afx_msg void OnEnChange();
protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
public:
	CUserEntry* m_pUserEntry;
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnViewDataentrybox();
	int UploadByRecord(CStringArray& dataRecord);//by record
};

#ifndef _DEBUG  // debug version in UsersView.cpp
inline CUsersDoc* CUsersView::GetDocument() const
   { return reinterpret_cast<CUsersDoc*>(m_pDocument); }
#endif

