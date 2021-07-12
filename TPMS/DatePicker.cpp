// DatePicker.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "DatePicker.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDatePicker dialog


CDatePicker::CDatePicker(CWnd* pParent /*=NULL*/)
	: CDialog(CDatePicker::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDatePicker)
	//}}AFX_DATA_INIT
}


void CDatePicker::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDatePicker)
	DDX_Control(pDX, IDC_MONTHCALENDAR1, m_DateCtrl);
//	DDX_MonthCalCtrl(pDX, IDC_MONTHCALENDAR1, m_Date);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDatePicker, CDialog)
	//{{AFX_MSG_MAP(CDatePicker)
	ON_NOTIFY(MCN_SELECT, IDC_MONTHCALENDAR1, OnSelectMonthcalendar1)
	ON_NOTIFY(MCN_SELCHANGE, IDC_MONTHCALENDAR1, OnSelchangeMonthcalendar1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDatePicker message handlers

void CDatePicker::OnSelectMonthcalendar1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here

	CTime Date;// = CTime::GetCurrentTime();
	m_DateCtrl.GetCurSel(Date);
	m_year = Date.GetYear();
	m_month = Date.GetMonth();
	m_day = Date.GetDay();
	*pResult = 0;
}

void CDatePicker::OnSelchangeMonthcalendar1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	CTime Date;// = CTime::GetCurrentTime();
	m_DateCtrl.GetCurSel(Date);
	m_year = Date.GetYear();
	m_month = Date.GetMonth();
	m_day = Date.GetDay();
	*pResult = 0;
}

int CDatePicker::GetYear()
{
	return m_year;
}

int CDatePicker::GetDay()
{
	return m_day;
}

int CDatePicker::GetMonth()
{
	return m_month;
}
