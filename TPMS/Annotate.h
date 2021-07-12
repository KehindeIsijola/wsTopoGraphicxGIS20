#if !defined(AFX_ANNOTATE_H__E91AA981_81B5_11D5_808A_FD1AA5163272__INCLUDED_)
#define AFX_ANNOTATE_H__E91AA981_81B5_11D5_808A_FD1AA5163272__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Annotate.h : header file

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

#define IDD_PROPPAGE_ANOTS              2006

/////////////////////////////////////////////////////////////////////////////
// CAnnotate dialog

class CLASS_DECL_TPMS CAnnotate : public CPropertyPage
{
	DECLARE_DYNCREATE(CAnnotate)

// Construction
public:
	CAnnotate();
	~CAnnotate();

	// Dialog Data
	//{{AFX_DATA(CAnnotate)
	enum { IDD = IDD_PROPPAGE_ANOTS };
	CComboBox	m_ComboAnnTravOrigin;
	CEdit	m_EditAnnItemNo;
	CEdit	m_EditAnnTracingNo;
	CEdit	m_EditAnnComputationNo;
	CEdit	m_EditAnnRefNo;
	CEdit	m_EditAnnTravOf;
	CEdit	m_EditAnnTown;
	CEdit	m_EditAnnSurvey;
	CEdit	m_EditAnnStandardSheet;
	CEdit	m_EditAnnStation;
	CEdit	m_EditAnnPlanNo;
	CEdit	m_EditAnnLGA;
	CEdit	m_EditAnnFileNo;
	CString	m_AnnItemNo;
	CString	m_AnnTracingNo;
	CString	m_AnnComputationNo;
	CString	m_AnnRefNo;
	CString	m_AnnFileNo;
	CString	m_AnnLGA;
	CString	m_AnnPlanNo;
	CString	m_AnnSection;
	CString	m_AnnStandardSheet;
	CString	m_AnnSurvey;
	CString	m_AnnTown;
	CString	m_AnnTravOf;
	CString	m_AnnTravOrigin;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CAnnotate)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CAnnotate)
	afx_msg void OnEditchangeComboOrigin();
	//}}AFX_MSG
	afx_msg void OnChangeEditCtrl( UINT nID );
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButtonHelp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANNOTATE_H__E91AA981_81B5_11D5_808A_FD1AA5163272__INCLUDED_)
