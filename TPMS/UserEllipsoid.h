#if !defined(AFX_USERELLIPSOID_H__B9C41672_C157_47B2_B5E8_D0994F9EBE34__INCLUDED_)
#define AFX_USERELLIPSOID_H__B9C41672_C157_47B2_B5E8_D0994F9EBE34__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserEllipsoid.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CUserEllipsoid dialog

class CUserEllipsoid : public CDialog
{
// Construction
public:
	CUserEllipsoid(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CUserEllipsoid)
	enum { IDD = IDD_DIALOG_UELLIP };
	CString	m_EllName;
	CString	m_Flattening;
	CString	m_SMA;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUserEllipsoid)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CUserEllipsoid)
	afx_msg void OnChangeEditEname();
	afx_msg void OnChangeEditFlat();
	afx_msg void OnChangeEditSma();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_USERELLIPSOID_H__B9C41672_C157_47B2_B5E8_D0994F9EBE34__INCLUDED_)
