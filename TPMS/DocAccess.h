#if !defined(AFX_DOCACCESS_H__636E990D_4163_40A5_951E_8821B18AFB78__INCLUDED_)
#define AFX_DOCACCESS_H__636E990D_4163_40A5_951E_8821B18AFB78__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DocAccess.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDocAccess dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS  CDocAccess : public CDialog
{
// Construction
public:
	CStringArray m_names;
	void SetNames(CStringArray& sArray);
	void GetNames();
	BOOL m_OpenToAll;
	CDocAccess(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDocAccess)
	enum { IDD = IDD_DIALOG_DOCACCESS };
	CButton	m_DocPLockCtrl;
	CButton	m_DocOpenCtrl;
	CButton	m_DocLockCtrl;
	CButton	m_DelNameCtrl;
	CButton	m_AddAdminCtrl;
	CButton	m_AddNameCtrl;
	BOOL	m_DocLock;
	BOOL	m_DocOpen;
	BOOL	m_DocPLock;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDocAccess)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDocAccess)
	afx_msg void OnButtonAddname();
	afx_msg void OnButtonChgadmin();
	afx_msg void OnButtonDelname();
	afx_msg void OnCheckDoclock();
	afx_msg void OnCheckOlock();
	afx_msg void OnCheckPlock();
	afx_msg void OnRadioNames();
	afx_msg void OnRadioOpen();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CString m_password;
	CString m_name;
	void ConfirmPassWord();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DOCACCESS_H__636E990D_4163_40A5_951E_8821B18AFB78__INCLUDED_)
