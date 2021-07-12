#pragma once
#include "MyStatic.h"

class CIntersection :	public CDialogEx
{
public:
	CIntersection(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CIntersection)
	enum { IDD = IDD_DLG_INTERSECTION };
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
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CEdit m_AeCtrl;
	CString m_Ae;
	CEdit m_AnCtrl;
	CString m_An;
	CEdit m_BeCtrl;
	CString m_Be;
	CEdit m_BnCtrl;
	CString m_Bn;
public:
	CString m_Ue;
	CString m_Un;
	CString m_Ue2;
	CString m_Un2;
	CString m_BAtoU;
	CString m_BBtoU;
	CString m_DAtoU;
	CString m_DBtoU;
	CString m_AngleA;
	CString m_AngleB;
private:
	CEdit m_UeCtrl;
	CEdit m_UnCtrl;
	CEdit m_Ue2Ctrl;
	CEdit m_Un2Ctrl;
	CEdit m_BAtoUCtrl;
	CEdit m_BBtoUCtrl;
	CEdit m_DAtoUCtrl;
	CEdit m_DBtoUCtrl;
	CEdit m_AngleACtrl;
	CEdit m_AngleBCtrl;
	afx_msg void OnEnChangeEditAngleatb();
	afx_msg void OnEnChangeEditBbtou();
	afx_msg void OnEnChangeEditDbtou();
	afx_msg void OnEnChangeEditBe();
	afx_msg void OnEnChangeEditBn();
	afx_msg void OnEnChangeEditAngleata();
	afx_msg void OnEnChangeEditBatou();
	afx_msg void OnEnChangeEditDatou();
	afx_msg void OnEnChangeEditAe();
	afx_msg void OnEnChangeEditAn();
	double G1, G2, G;
	double m_AngleAtA;
	double m_AngleAtB;
	double m_BearingAtoU;
	double m_BearingBtoU;
	double m_DistanceAtoU;
	double m_DistanceBtoU;
	void PointU();
	double GetAngle(double bearing, double G, int j = 1);
	void GetPoint(int J);
	void GetSecondBearing();
	void UpdateCanvas();
	int J;
	int nIntersectionMethod;
	bool m_SufficientCondition;
	bool Baselines(double &b);
	int Gradient();
	void ActivateBoxes();
	int m_AngularUnit;
	CButton m_CheckDD;
	CButton m_CheckBB;
	CButton m_CheckBD;
	CButton m_CheckBA;
	CButton m_CheckAA;
	afx_msg void OnBnClickedCheckDd();
	afx_msg void OnBnClickedCheckBb();
	afx_msg void OnBnClickedCheckBa();
	afx_msg void OnBnClickedCheckAa();
	afx_msg void OnBnClickedCheckBd();
	CButton m_CheckDms;
	CButton m_CheckGrad;
	CButton m_CheckRadian;
	CButton m_CheckDegrees;
	afx_msg void OnBnClickedCheckDms();
	afx_msg void OnBnClickedCheckDegrees();
	afx_msg void OnBnClickedCheckRadian();
	afx_msg void OnBnClickedCheckGrad();
	afx_msg void OnBnClickedOk();
public:
	CString m_Point;
	CString m_Point2;
	afx_msg void OnBnClickedBtnHelp();
	/*CStatic*/ CMyStatic  m_DriCanvas;
	afx_msg void OnPaint();
};

