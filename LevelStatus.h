#if !defined(AFX_LEVELSTATUS_H__A026FA8A_D4EE_4B6C_B842_FDDD042745DC__INCLUDED_)
#define AFX_LEVELSTATUS_H__A026FA8A_D4EE_4B6C_B842_FDDD042745DC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LevelStatus.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLevelStatus window

class CLevelStatus : public CStatusBarCtrl
{
// Construction
public:
	CLevelStatus();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelStatus)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL Create(CWnd* pParent =NULL);
	BOOL SetText(LPCTSTR string);
	virtual ~CLevelStatus();

	// Generated message map functions
	//{{AFX_MSG(CLevelStatus)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELSTATUS_H__A026FA8A_D4EE_4B6C_B842_FDDD042745DC__INCLUDED_)
