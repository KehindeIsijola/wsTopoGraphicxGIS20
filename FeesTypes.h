#if !defined(AFX_FEESTYPES_H__2393870C_945C_4A2D_8A0F_5C443A1ECD31__INCLUDED_)
#define AFX_FEESTYPES_H__2393870C_945C_4A2D_8A0F_5C443A1ECD31__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FeesTypes.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFeesTypes dialog

class CFeesTypes : public CDialog
{
// Construction
public:
	CFeesTypes(CWnd* pParent = NULL);   // standard constructor
	int m_selection;

// Dialog Data
	//{{AFX_DATA(CFeesTypes)
	enum { IDD = IDD_DLG_FTYPES };
	CComboBox	m_fTypeCtrl;
	CString	m_fTypes;
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFeesTypes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFeesTypes)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboLtypes();
	afx_msg void OnSelchangeComboLtypes();
	virtual void OnOK();
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FEESTYPES_H__2393870C_945C_4A2D_8A0F_5C443A1ECD31__INCLUDED_)
