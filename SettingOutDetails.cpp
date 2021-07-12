// SettingOutDetails.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "SettingOutDetails.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSettingOutDetails dialog


CSettingOutDetails::CSettingOutDetails(CWnd* pParent /*=NULL*/)
	: CDialog(CSettingOutDetails::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSettingOutDetails)
	m_SettingOutLength = 0;
	m_SettingOutPrompt = _T("Length of Setting Out Work in Metre");
	//}}AFX_DATA_INIT
}


void CSettingOutDetails::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSettingOutDetails)
	DDX_Control(pDX, IDC_STATIC_SETTINGOUT, m_SettingOutPromptCtrl);
	DDX_Control(pDX, IDC_EDIT_SETTINGOUT, m_SettingOutLengthCtrl);
	DDX_Text(pDX, IDC_EDIT_SETTINGOUT, m_SettingOutLength);
	DDX_Text(pDX, IDC_STATIC_SETTINGOUT, m_SettingOutPrompt);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSettingOutDetails, CDialog)
	//{{AFX_MSG_MAP(CSettingOutDetails)
	ON_EN_CHANGE(IDC_EDIT_SETTINGOUT, OnChangeEditSettingout)
	ON_BN_CLICKED(IDC_CHECK_CENTRE, OnCheckCentre)
	ON_BN_CLICKED(IDC_CHECK_CURVE, OnCheckCurve)
	ON_BN_CLICKED(IDC_CHECK_LPROFILING, OnCheckLprofiling)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSettingOutDetails message handlers

void CSettingOutDetails::OnChangeEditSettingout() 
{
	UpdateData();	
}

void CSettingOutDetails::OnCheckCentre() 
{
	m_SettingOutType = _T("Centre Line Routing");
	m_SettingOutTypeNo = 0;
	
}

void CSettingOutDetails::OnCheckCurve() 
{
	m_SettingOutType = _T("Curve Ranging");	
	m_SettingOutTypeNo = 1;
	
}

void CSettingOutDetails::OnCheckLprofiling() 
{
	m_SettingOutType = _T("Longitudinal Profiling");	
	m_SettingOutTypeNo = 2;
}

void CSettingOutDetails::SetPrompt(CString &str)
{
	m_SettingOutPrompt = str;
	UpdateData(0);
}

double CSettingOutDetails::GetLength()
{
	return double(m_SettingOutLength);
}

CString CSettingOutDetails::GetType()
{
	return m_SettingOutType;
}

int CSettingOutDetails::GetTypeNo()
{
	return m_SettingOutTypeNo;
}
