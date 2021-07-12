#if !defined(AFX_REGADJ_H__2D0A819C_80DE_4BEF_A013_23073C943A11__INCLUDED_)
#define AFX_REGADJ_H__2D0A819C_80DE_4BEF_A013_23073C943A11__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RegAdj.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRegAdj dialog

class CRegAdj : public CDialog
{
// Construction
public:
	int GetRegType();
	CRegAdj(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CRegAdj)
	enum { IDD = IDD_DLG_REGADJ };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegAdj)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CRegAdj)
	afx_msg void OnChkDeciduos();
	afx_msg void OnChkSavannah();
	afx_msg void OnChkSwamp();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_RegType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGADJ_H__2D0A819C_80DE_4BEF_A013_23073C943A11__INCLUDED_)
