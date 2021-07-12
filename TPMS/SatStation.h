#if !defined(AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_)
#define AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SatStation.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSatStation dialog
#include "MyStatic.h"

class CSatStation : public CDialogEx
{
// Construction
public:
	CSatStation(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSatStation)
	enum { IDD = IDD_DIALOG_SATPOINT };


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
	CString	m_Ae;
	CString	m_An;
	CString	m_Be;
	CString	m_Bn;
	CString	m_Ce;
	CString	m_Cn;
	void XU(double &yu, double &xu);
	void Baselines(double &b1, double &b2, double &b3);
	// To represent the static space
	CString m_DBtoU;
	CEdit m_DAtoUCtrl;
	CString m_DAtoU;
	CString m_DCtoU;

public:
	CString m_Ue;
	CString m_Un;
	CString m_Point;
private:
	afx_msg void OnEnChangeEditCn();
	afx_msg void OnEnChangeEditCe();
	afx_msg void OnEnChangeEditDctou();
	void ActivateBoxes();
	void UpdateCanvas(double x, double y);
	CRect m_DrmRect;
	CEdit m_DBtoUCtrl;
	CEdit m_DCtoUCtrl;
	CEdit m_AngleAUBCtrl;
	CEdit m_AngleBUCCtrl;
	CEdit m_UeCtrl;
	CEdit m_UnCtrl;
	CEdit	m_CnCtrl;
	CEdit	m_CeCtrl;
	CEdit	m_BnCtrl;
	CEdit	m_BeCtrl;
	CEdit	m_AnCtrl;
	CEdit	m_AeCtrl;
	bool DataIsComplete();
	CString m_AngleAUB;
	CString m_AngleBUC;
	double m_dAngleAUB, m_dAngleBUC;
	afx_msg void OnEnChangeEditAngleabu();
	afx_msg void OnEnChangeEditAnglebuc();
	afx_msg void OnBnClickedRadioDms();
	afx_msg void OnBnClickedRadioDegrees();
	afx_msg void OnBnClickedRadioRadian();
	afx_msg void OnEnChangeEditDatou();
	afx_msg void OnEnChangeEditDbtou();
	afx_msg void OnBnClickedCheckAa();
	afx_msg void OnBnClickedCheckDd();
	afx_msg void OnBnClickedRadioGrad();
	CButton m_CheckDD;
	CButton m_CheckAA;
	CButton m_RadioDms;
	CButton m_RadioDegrees;
	CButton m_RadioRadian;
	CButton m_RadioGrad;
public:
	afx_msg void OnBnClickedOk();
	/*CStatic*/ CMyStatic m_DrawCanvas;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SATSTATION_H__78C78D80_26B2_4E35_8FA2_807534B9C7E3__INCLUDED_)
