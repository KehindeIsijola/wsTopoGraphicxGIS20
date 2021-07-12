// TopoEditDoc.h : interface of the CTopoEditDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_TopoEditDOC_H__CBEED795_B3EC_470B_9D57_FD8BF8B9C7EC__INCLUDED_)
#define AFX_TopoEditDOC_H__CBEED795_B3EC_470B_9D57_FD8BF8B9C7EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Interpolater.h"
#include <vector>

class CTopoEditDoc : public CDocument
{
protected: // create from serialization only
	CTopoEditDoc();
	DECLARE_DYNCREATE(CTopoEditDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTopoEditDoc)
	public:
//	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
//	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTopoEditDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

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
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TopoEditDOC_H__CBEED795_B3EC_470B_9D57_FD8BF8B9C7EC__INCLUDED_)
