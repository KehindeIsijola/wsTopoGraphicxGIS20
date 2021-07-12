// InflationAdjustment.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "InflationAdjustment.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInflationAdjustment dialog


CInflationAdjustment::CInflationAdjustment(CWnd* pParent /*=NULL*/)
	: CDialog(CInflationAdjustment::IDD, pParent)
{
	nYear = 0;
	//{{AFX_DATA_INIT(CInflationAdjustment)
	m_PerCent = 0;
	m_IndexPrompt = _T("Enter % index for");
	m_YearPrompt = _T("Select Year");
	//}}AFX_DATA_INIT
}


void CInflationAdjustment::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInflationAdjustment)
	DDX_Control(pDX, IDC_STATIC_YEARPROMPT, m_YearPromptCtrl);
	DDX_Control(pDX, IDC_STATIC_INDEXPROMPT, m_IndexPromptCtrl);
	DDX_Control(pDX, IDC_EDIT_INDEX, m_PerCentEditCtrl);
	DDX_Text(pDX, IDC_EDIT_INDEX, m_PerCent);
	DDV_MinMaxInt(pDX, m_PerCent, 0, 100);
	DDX_Text(pDX, IDC_STATIC_INDEXPROMPT, m_IndexPrompt);
	DDV_MaxChars(pDX, m_IndexPrompt, 40);
	DDX_Text(pDX, IDC_STATIC_YEARPROMPT, m_YearPrompt);
	DDV_MaxChars(pDX, m_YearPrompt, 40);
	DDX_Control(pDX, IDC_CALENDAR_INF, m_YearCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInflationAdjustment, CDialog)
	//{{AFX_MSG_MAP(CInflationAdjustment)
	ON_EN_CHANGE(IDC_EDIT_INDEX, OnChangeEditIndex)
	ON_EN_KILLFOCUS(IDC_EDIT_INDEX, OnKillfocusEditIndex)
	ON_EN_SETFOCUS(IDC_EDIT_INDEX, OnSetfocusEditIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInflationAdjustment message handlers

BEGIN_EVENTSINK_MAP(CInflationAdjustment, CDialog)
    //{{AFX_EVENTSINK_MAP(CInflationAdjustment)
	ON_EVENT(CInflationAdjustment, IDC_CALENDAR_INF, 4 /* NewYear */, OnNewYearCalendarInf, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CInflationAdjustment::OnNewYearCalendarInf() 
{
	m_PerCentEditCtrl.EnableWindow();
	CString str;
	m_YearCtrl.GetDlgItemText(IDC_CALENDAR_INF, str);
	m_Years.SetAtGrow(nYear, str);
	m_YearCtrl.EnableWindow(FALSE);// close window after retreiving one
	m_IndexPrompt.Format(IDS_YEAR_INDEX, str);// = _T("Enter % Index for year") + str;
}

void CInflationAdjustment::OnChangeEditIndex() 
{
	UpdateData();// Retrieve data
	m_PerIndices.SetAtGrow(nYear,(WORD)m_PerCent);
	nYear++;
	m_PerCentEditCtrl.EnableWindow(FALSE);// no entry until another year is selected
	m_YearCtrl.EnableWindow();// open the year control
	m_YearPrompt.LoadString(IDS_YEAR_SEL);
	UpdateData(0);
	
}

void CInflationAdjustment::OnKillfocusEditIndex() 
{
	// TODO: Add your control notification handler code here
	
}

void CInflationAdjustment::OnSetfocusEditIndex() 
{
	// TODO: Add your control notification handler code here
	
}
