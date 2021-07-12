//{{AFX_INCLUDES()
#include "calendar.h"
//}}AFX_INCLUDES
#if !defined(AFX_INFLATIONADJUSTMENT_H__DE98CB26_4863_4BC6_9E00_D568A55B6BFD__INCLUDED_)
#define AFX_INFLATIONADJUSTMENT_H__DE98CB26_4863_4BC6_9E00_D568A55B6BFD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InflationAdjustment.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInflationAdjustment dialog

class CInflationAdjustment : public CDialog
{
// Construction
public:
	CWordArray m_PerIndices;
	CStringArray m_Years;
	CInflationAdjustment(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CInflationAdjustment)
	enum { IDD = IDD_DIALOG_INFADJ };
	CStatic	m_YearPromptCtrl;
	CStatic	m_IndexPromptCtrl;
	CEdit	m_PerCentEditCtrl;
	int		m_PerCent;
	CString	m_IndexPrompt;
	CString	m_YearPrompt;
	CCalendar	m_YearCtrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInflationAdjustment)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CInflationAdjustment)
	afx_msg void OnNewYearCalendarInf();
	afx_msg void OnChangeEditIndex();
	afx_msg void OnKillfocusEditIndex();
	afx_msg void OnSetfocusEditIndex();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int nYear;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INFLATIONADJUSTMENT_H__DE98CB26_4863_4BC6_9E00_D568A55B6BFD__INCLUDED_)
