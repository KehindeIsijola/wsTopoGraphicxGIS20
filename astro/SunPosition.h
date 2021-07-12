
#pragma once
// SunPosition.h : header file
//
#include "Resource.h"
/////////////////////////////////////////////////////////////////////////////
// CSunPosition dialog

class CSunPosition : public CPropertyPage
{
	DECLARE_DYNCREATE(CSunPosition)

// Construction
public:
	float m_Readingface;
	float m_SDtoHor;// semi diameter correction to horizontal
	float m_SDtoAlt;// semi diameter correction to altitude
	CSunPosition();
	~CSunPosition();

// Dialog Data
	//{{AFX_DATA(CSunPosition)
	enum { IDD = IDD_PROPPAGE_CRTS };
	CStatic	m_StaticSunPos;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CSunPosition)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CSunPosition)
	afx_msg void OnChkUr();
	afx_msg void OnChkUl();
	afx_msg void OnChkMean();
	afx_msg void OnChkLr();
	afx_msg void OnChkLl();
	afx_msg void OnChkFro();
	afx_msg void OnChkFlo();
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnChkCentre();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	BOOL	m_bUpperRight;
	BOOL	m_bUpperLeft;
	BOOL	m_bMean;
	BOOL	m_bLowerRight;
	BOOL	m_bLowerLeft;
	BOOL	m_bFr;
	BOOL	m_bFl;
	BOOL	m_bCentre;
	void CheckButtons(BOOL sun = TRUE);
	CRect m_SunRect;
};

