#pragma once

// PrjNames.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrjNames dialog

class  CLASS_DECL_TPMS CPrjNames : public CPropertyPage
{
	DECLARE_DYNCREATE(CPrjNames)

// Construction
public:
	CPrjNames();
	~CPrjNames();

// Dialog Data
	//{{AFX_DATA(CPrjNames)
	enum { IDD = IDD_PROPPAGE_NAMES };
	CEdit	m_CheckerEditCtrl;
	CEdit	m_SurvEditCtrl;
	CEdit	m_ProjectEditCtrl;
	CEdit	m_ConEditCtrl;
	CEdit	m_CoyEditCtrl;
	CEdit	m_ClientRepCtrl;
	CEdit	m_ClientEditCtrl;
	CString	m_AnnClient;
	CString	m_AnnClientRep;
	CString	m_AnnCompany;
	CString	m_AnnConsultant;
	CString	m_AnnProject;
	CString	m_AnnSurveyor;
	CString	m_AnnChecker;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPrjNames)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPrjNames)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	afx_msg void OnChangeEditCtrl( UINT nID );
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

