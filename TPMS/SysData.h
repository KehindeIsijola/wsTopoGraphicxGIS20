#pragma once

// SysData.h : header file
//
#undef AFX_DATA
#define AFX_DATA AFX_EXT_DATA
// <body of your header file>


/////////////////////////////////////////////////////////////////////////////
// CSysData dialog

class  CSysData : public CPropertyPage
{
	DECLARE_DYNCREATE(CSysData)

// Construction
public:
	CSysData();
	~CSysData();

	CString	m_AnnPageNo;
	CString	m_AnnDocName;
	CString	m_AnnLowerLine;
	CString	m_AnnUpperLine;
// Dialog Data
	//{{AFX_DATA(CSysData)
	enum { IDD = IDD_PROPPAGE_SYSTEMS };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CSysData)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CSysData)
	afx_msg void OnButtonPageNo();
	afx_msg void OnButtonDocName();
	afx_msg void OnButtonULine();
	afx_msg void OnButtonLLine();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButtonHelp();
};
#undef AFX_DATA
#define AFX_DATA
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

