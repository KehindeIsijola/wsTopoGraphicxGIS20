
#pragma once
#include "Resource.h"
// StarDirection.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStarDirection dialog

class CStarDirection : public CDialog
{
// Construction
public:
	double m_R;
	CString GetDirection();
	void SetDirection(int direction);
	int m_direction;
	CStarDirection(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStarDirection)
	enum { IDD = IDD_DIALOG_DIR };
	CStatic	m_StarDirCtrl;
	CStatic	m_sCorrectionsCtrl;
	CButton	m_bRefractionCtrl;
	CButton	m_bCurvatureCtrl;
	BOOL	m_bCurvature;
	BOOL	m_bRefraction;
	CString	m_sCurrections;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStarDirection)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStarDirection)
	afx_msg void OnRadioNe();
	afx_msg void OnRadioNw();
	afx_msg void OnRadioSe();
	afx_msg void OnRadioSw();
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CString m_txtDirection;
	BOOL	m_bNorthWest;
	BOOL	m_bNorthEast;
	BOOL	m_bSouthWest;
	BOOL	m_bSouthEast;
	CRect m_StarRect;
};

