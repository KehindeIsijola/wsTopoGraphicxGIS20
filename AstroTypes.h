#pragma once
// AstroTypes.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAstroTypes dialog

class CAstroTypes : public CDialog
{
// Construction
public:
	CAstroTypes(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAstroTypes)
	enum { IDD = IDD_DIALOG_ASTROTYPES };
	CComboBox	m_AstroTypeCtrl;
	CString	m_strAstroType;
	//}}AFX_DATA
	int m_selection;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAstroTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAstroTypes)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboAstrotypes();
	afx_msg void OnDblclkComboAstrotypes();
	afx_msg void OnEditupdateComboAstrotypes();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

