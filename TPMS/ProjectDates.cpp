// ProjectDates.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "ProjectDates.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProjectDates property page

IMPLEMENT_DYNCREATE(CProjectDates, CPropertyPage)

CProjectDates::CProjectDates() : CPropertyPage(CProjectDates::IDD)
{

	//{{AFX_DATA_INIT(CProjectDates)
	m_DTPSelect = 0;
	m_CMBDates = _T("");
	//}}AFX_DATA_INIT
}

CProjectDates::~CProjectDates()
{
}

void CProjectDates::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjectDates)
	DDX_Control(pDX, IDC_COMBO_DATES, m_CMBDatesCtrl);
	DDX_Control(pDX, IDC_DTP_SELECT, m_DTPSelectCtrl);
	DDX_Control(pDX, IDC_EDIT_YEAR, m_YearCtrl);
	DDX_Text(pDX, IDC_EDIT_YEAR, m_Year);
	DDX_DateTimeCtrl(pDX, IDC_DTP_SELECT, m_DTPSelect);
	DDX_CBString(pDX, IDC_COMBO_DATES, m_CMBDates);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProjectDates, CPropertyPage)
	//{{AFX_MSG_MAP(CProjectDates)
	ON_EN_CHANGE(IDC_EDIT_YEAR, &CProjectDates::OnChangeEditYear)
	ON_EN_UPDATE(IDC_EDIT_YEAR, &CProjectDates::OnUpdateEditYear)
	ON_CBN_SELCHANGE(IDC_COMBO_DATES,&CProjectDates:: OnSelchangeComboDates)
	ON_CBN_EDITCHANGE(IDC_COMBO_DATES, &CProjectDates::OnEditchangeComboDates)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DTP_SELECT, &CProjectDates::OnDatetimechangeDtpSelect)
	//}}AFX_MSG_MAP
	ON_NOTIFY(DTN_DROPDOWN, IDC_DTP_SELECT, &CProjectDates::OnDtnDropdownDtpSelect)
	ON_NOTIFY(DTN_WMKEYDOWN, IDC_DTP_SELECT, &CProjectDates::OnDtnWmkeydownDtpSelect)
	ON_BN_CLICKED(IDOK, &CProjectDates::OnBnClickedOk)
	ON_NOTIFY(DTN_CLOSEUP, IDC_DTP_SELECT, &CProjectDates::OnDtnCloseupDtpSelect)
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CProjectDates::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProjectDates message handlers


void CProjectDates::OnChangeEditYear() 
{

// TODO: Add your control notification handler code here
	OnUpdateEditYear();	
}

BOOL CProjectDates::OnInitDialog() 
{
	CString str;
	m_DTPSelect = CTime::GetCurrentTime();
	m_Year = m_DTPSelect.GetYear();

	CPropertyPage::OnInitDialog();
	DateStrings();
	m_staGoYear.LoadString(IDS_GOYEAR);
	str.LoadString(IDS_FS_START);
	m_CMBDatesCtrl.AddString(str);
	str.LoadString(IDS_COMMISSION_DATE);
	m_CMBDatesCtrl.AddString(str);
	str.LoadString(IDS_FS_END);
	m_CMBDatesCtrl.AddString(str);
	str.LoadString(IDS_COMPUTATION_DATE);
	m_CMBDatesCtrl.AddString(str);
	str.LoadString(IDS_DELIVERY_DATE);
	m_CMBDatesCtrl.AddString(str);
	m_CMBDatesCtrl.SetCurSel(0);
	UpdateData();		
	m_CurrentDateItem = 0;
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProjectDates::OnUpdateEditYear() 
{
	UpdateData();
	// TODO: Add your control notification handler code here
	
}

void CProjectDates::OnSelchangeComboDates() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_CurrentDateItem = m_CMBDatesCtrl.GetCurSel();
	DateStrings();
	m_Year = m_DTPSelect.GetYear();

}

void CProjectDates::OnEditchangeComboDates() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_Year = m_DTPSelect.GetYear();
	
}

void CProjectDates::OnDatetimechangeDtpSelect(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here

    UpdateData();
	DateStrings();
    m_Year = m_DTPSelect.GetYear();
	*pResult = 0;
}
void  CProjectDates::DateStrings()
{
	
	DWORD Result = m_DTPSelectCtrl.GetTime(m_DTPSelect);
	switch(m_CurrentDateItem)
	{
	case 0:
		m_dateCommencement = m_DTPSelect.Format(_T("%A, %B %d, %Y"));
		break;
	case 1:
		m_dateCommissioning = m_DTPSelect.Format(_T("%A, %B %d, %Y"));
		break;
	case 2:
		m_dateCompletion = m_DTPSelect.Format(_T("%A, %B %d, %Y"));
		break;
	case 3:
		m_dateComputation = m_DTPSelect.Format(_T("%A, %B %d, %Y"));
		break;
	case 4:
		m_dateDelivery = m_DTPSelect.Format(_T("%A, %B %d, %Y"));
		break;
	}
}


void CProjectDates::OnDtnDropdownDtpSelect(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CProjectDates::OnDtnWmkeydownDtpSelect(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMEWMKEYDOWN pDTKeyDown = reinterpret_cast<LPNMDATETIMEWMKEYDOWN>(pNMHDR);
		*pResult = 0;
	// TODO: Add your control notification handler code here
}


void CProjectDates::OnBnClickedOk()
{
	DateStrings();
	m_Year = m_DTPSelect.GetYear();
}


void CProjectDates::OnDtnCloseupDtpSelect(NMHDR *pNMHDR, LRESULT *pResult)
{
	DateStrings();
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CProjectDates::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_afx_project_details.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
}
