// TimePicker.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TimePicker.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTimePicker dialog


CTimePicker::CTimePicker(CWnd* pParent /*=NULL*/)
	: CDialog(CTimePicker::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTimePicker)
	m_Time = 0;
	//}}AFX_DATA_INIT
}


void CTimePicker::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTimePicker)
	DDX_Control(pDX, IDC_DATETIMEPICKER_TP, m_TimeCtrl);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER_TP, m_Time);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTimePicker, CDialog)
	//{{AFX_MSG_MAP(CTimePicker)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DATETIMEPICKER_TP, OnDatetimechangeDatetimepickerTp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTimePicker message handlers

void CTimePicker::OnDatetimechangeDatetimepickerTp(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	CTime Time;
	m_TimeCtrl.GetTime(Time);
//	UpdateData();
	m_hour = Time.GetHour();
	m_minute = Time.GetMinute();
	m_second = Time.GetSecond();
	
	*pResult = 0;
}


int CTimePicker::GetHour()
{
	return m_hour;
}

int CTimePicker::GetMinute()
{
	return m_minute;
}

int CTimePicker::GetSecond()
{
	return m_second;
}

BOOL CTimePicker::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SYSTEMTIME systemtime;
	GetLocalTime(&systemtime);
	m_TimeCtrl.SetFormat( _T(" HH mm ss tt ") );
	m_TimeCtrl.SetTime(&systemtime);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
