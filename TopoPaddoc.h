// TopoPaddoc.h : interface of the CTopoPadDoc class
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.


#ifndef __PADDOC_H__
#define __PADDOC_H__

class CEmbeddedItem;
#include "Interpolater.h"
#include <vector>
#define WM_USER_DATAPLOT (WM_USER + 62)

class CTopoPadDoc : public COleServerDoc
{
	DECLARE_DYNCREATE(CTopoPadDoc)

// Constructors
public:
	CTopoPadDoc();

//Operations
public:
	void SetSelection(int nBeg, int nEnd);
	BOOL m_EditLock;
	BOOL m_ViewLock;//m_DocOpenWithPassWord
	BOOL m_PrintLock;
	// To save file as text
	BOOL m_SaveAsText;
	// To save as encripted file
	BOOL m_SaveAsEncripted;
	// number of data per row
	int m_NDPR;

// Implementation
public:
	virtual COleServerItem* OnGetEmbeddedItem();
	virtual COleServerItem* OnGetLinkedItem(LPCTSTR lpszItemName);
	
	CString m_strText;
protected:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	virtual void DeleteContents();
	virtual ~CTopoPadDoc();
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	BOOL m_IsOpen;
	//{{AFX_MSG(CTopoPadDoc)
	afx_msg void OnViewUpdatenow();
	afx_msg void OnCancelInplace();
protected:
	bool m_UseKriggingMethod;
	//    bool m_pDrawingViewIsAvailable;
		//CString GetFilePath();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTopoEditDoc)
	afx_msg void OnCSVPlot();
	afx_msg void On2dcontour();
	afx_msg void On3dcontour();
	afx_msg void OnCheckSurface();
	afx_msg void OnUpdateCheckSurface(CCmdUI *pCmdUI);
	afx_msg void OnDataPlot();
	afx_msg void OnUpdateDataPlot(CCmdUI *pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	friend class CEmbeddedItem;
};

#endif  // __TopoPadDOC_H__

/////////////////////////////////////////////////////////////////////////////
