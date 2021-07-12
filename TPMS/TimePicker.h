#if !defined(AFX_TIMEPICKER_H__96694773_B314_4370_B7F9_01E5C222B767__INCLUDED_)
#define AFX_TIMEPICKER_H__96694773_B314_4370_B7F9_01E5C222B767__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TimePicker.h : header file
//
#include "Resource.h"
/////////////////////////////////////////////////////////////////////////////
// CTimePicker dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS  CTimePicker : public CDialog
{
// Construction
public:
	int GetSecond();
	int GetMinute();
	int GetHour();
	CTimePicker(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTimePicker)
	enum { IDD = IDD_DIALOG_TP };
	CDateTimeCtrl	m_TimeCtrl;
	CTime	m_Time;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTimePicker)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTimePicker)
	afx_msg void OnDatetimechangeDatetimepickerTp(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_second;
	int m_minute;
	int m_hour;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TIMEPICKER_H__96694773_B314_4370_B7F9_01E5C222B767__INCLUDED_)
