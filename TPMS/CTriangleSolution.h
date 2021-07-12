#pragma once
#include <afxdialogex.h>
#include "MyStatic.h"

class CTriangleSolution :	public CDialogEx
{
public:
	CTriangleSolution(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CIntersection)
	enum { IDD = IDD_DLG_3ANGLE	};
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
public:
	CString m_Point;
	// a is the side opposite Angle A
	// b is the side opposite Angle B
	// c is the side opposite Angle C
/*
					 A
					 *
				   *   *
				 *       *c
			 b *           *
			 *               *
		   *         a         *
		C * * * * * * * * * * * *B
*/
	void TriangleSolutionabc(double &a, double &b, double &c, double &A, double &B, double &C);
	void TriangleSolutionAbC(double &a, double &b, double &c, double &A, double &B, double &C);
	void TriangleSolutionbAB(double &a, double &b, double &c, double &A, double &B, double &C);
	void TriangleSolutionbAc(double &a, double &b, double &c, double &A, double &B, double &C);
	void TriangleSolutionbcB(double &a, double &b, double &c, double &A, double &B, double &C);

	double m_SideA;
	double m_SideB;
	double m_SideC;
	CString m_AngleA;
	CString m_AngleB;
	CString m_AngleC;
private:
	double m_dAngleA;
	double m_dAngleB;
	double m_dAngleC;
	CEdit m_editAngleA;
	CEdit m_editAngleB;
	CEdit m_editAngleC;
	CEdit m_editSideA;
	CEdit m_editSideB;
	CEdit m_editSideC;
	afx_msg void OnBnClickedRadioSol1();
	afx_msg void OnBnClickedRadioSol2();
	afx_msg void OnChangeEditSidea();
	afx_msg void OnChangeEditSideb();
	afx_msg void OnChangeEditSidec();
	afx_msg void OnChangeEditAnglea();
	afx_msg void OnEnChangeEditAngleb();
	afx_msg void OnEnChangeEditAnglec();
	afx_msg void OnBnClickedRadioGrad();
	void SufficientCondition();
	void UpdateCanvas();
	CButton m_RadioDms;
	CButton m_RadioDegrees;
	CButton m_RadioRadian;
	CButton m_RadioGrad;
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnHelp();
	CStatic m_StcSoluCtrl;
	CButton m_Solution1;
	CButton m_Solution2;
	afx_msg void OnBnClickedChkSol1();
	afx_msg void OnBnClickedChkSol2();
//	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	/*CStatic*/ CMyStatic  m_DrawCanvas;
};

