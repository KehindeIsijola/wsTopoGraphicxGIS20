#if !defined(AFX_DATEPICKER_H__78AA7E5D_E865_4490_B121_3CC9F4196A8B__INCLUDED_)
#define AFX_DATEPICKER_H__78AA7E5D_E865_4490_B121_3CC9F4196A8B__INCLUDED_
#include "Resource.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DatePicker.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDatePicker dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS CDatePicker : public CDialog
{
// Construction
public:
	int GetMonth();
	int GetDay();
	int GetYear();
	CDatePicker(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDatePicker)
	enum { IDD = IDD_DIALOG_CAL };
	CMonthCalCtrl	m_DateCtrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDatePicker)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDatePicker)
	afx_msg void OnSelectMonthcalendar1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeMonthcalendar1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_day;
	int m_year;
	int m_month;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATEPICKER_H__78AA7E5D_E865_4490_B121_3CC9F4196A8B__INCLUDED_)
