#if !defined(AFX_PASSWORD_H__ADFD7E19_19B2_4D8D_B9E9_5FDE88F06D6D__INCLUDED_)
#define AFX_PASSWORD_H__ADFD7E19_19B2_4D8D_B9E9_5FDE88F06D6D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PassWord.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPassWord dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS   CPassWord : public CDialog
{
// Construction
public:
	CPassWord(CWnd* pParent = NULL);   // standard constructor

	CPassWord::~CPassWord()
	{
	}

// Dialog Data
	//{{AFX_DATA(CPassWord)
	enum { IDD = IDD_DIALOG_PW };
	CEdit	m_NamesCtrl;
	CEdit	m_PassWordCtrl;
	CStatic	m_StaVerifyCtrl;
	CEdit	m_EditVerifyCtrl;
	CStatic	m_StaPwCtrl;
	CStatic	m_StaNamesCtrl;
	CString	m_Names;
	CString	m_PassWord;
	CString	m_EditVerify;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPassWord)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPassWord)
	afx_msg void OnChangeEditNames();
	afx_msg void OnChangeEditPw();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditVerifypw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSWORD_H__ADFD7E19_19B2_4D8D_B9E9_5FDE88F06D6D__INCLUDED_)
