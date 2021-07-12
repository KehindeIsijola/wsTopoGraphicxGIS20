#if !defined(AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_)
#define AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SatStation.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSatStation dialog

class CSatStation : public CDialog
{
// Construction
public:
	CSatStation(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSatStation)
	enum { IDD = IDD_DIALOG_SATPOINT };
//	CButton	m_StaDRM;
//	CButton	m_StaCCtrl;
//	CButton	m_StaBCtrl;
	CButton	m_StaACtrl;
	CEdit	m_bCtrl;
	CEdit	m_aCtrl;
	CEdit	m_AnCtrl;
	CEdit	m_AeCtrl;
	CString	m_Ae;
	CString	m_An;
	CEdit	m_BnCtrl;
	CEdit	m_BeCtrl;
	CString	m_Be;
	CString	m_Bn;
	CEdit	m_CnCtrl;
	CEdit	m_CeCtrl;
	CString	m_Ce;
//	CString	m_Nn;
	CString	m_Cn;
	CString	m_a;
	CString	m_b;
	CString	m_c;
	CString	m_StaAC;
	CString	m_StaAE;
	CString	m_StaAN;
	CString	m_StaBC;
	CString	m_StaBE;
	CString	m_StaBN;
	CString	m_StaCE;
	CString	m_StaCN;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSatStation)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSatStation)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditAe();
	afx_msg void OnChangeEditAn();
	afx_msg void OnChangeEditBe();
	afx_msg void OnChangeEditBn();
	afx_msg void OnPaint();
	afx_msg void OnChangeEditBc();
	afx_msg void OnChangeEditAc();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void PointC();
public:
	// To represent the static space
	CRect m_DrmRect;
	// Angle at point A
	double m_AngleA;
	// Angle at point B
	double m_AngleB;
	afx_msg void OnStnClickedStaticDrm();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_)
