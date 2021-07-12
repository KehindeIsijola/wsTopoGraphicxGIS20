// DetailProperty.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "DetailProperty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDetailProperty dialog


CDetailProperty::CDetailProperty(CWnd* pParent /*=NULL*/)
	: CDialog(CDetailProperty::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDetailProperty)
	m_StaticDensity = _T("Enter total area of detail in square meter");
	m_AreaValue = 0;
	m_DetailNo = 0;
	//}}AFX_DATA_INIT
}


void CDetailProperty::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDetailProperty)
	DDX_Control(pDX, IDC_STATIC_AREA, m_StaticDensityCtrl);
	DDX_Text(pDX, IDC_STATIC_AREA, m_StaticDensity);
	DDV_MaxChars(pDX, m_StaticDensity, 200);
	DDX_Text(pDX, IDC_EDIT_AREA, m_AreaValue);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDetailProperty, CDialog)
	//{{AFX_MSG_MAP(CDetailProperty)
	ON_BN_CLICKED(IDC_CHECK_MEDIUM, OnCheckMedium)
	ON_BN_CLICKED(IDC_CHECK_LOW, OnCheckLow)
	ON_BN_CLICKED(IDC_CHECK_HIGH, OnCheckHigh)
	ON_EN_CHANGE(IDC_EDIT_AREA, OnChangeEditArea)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDetailProperty message handlers

void CDetailProperty::OnCheckMedium() 
{
	m_DetailType = _T("Medium Density");	
	m_DetailNo = 1;
	
}

void CDetailProperty::OnCheckLow() 
{
	m_DetailType = _T("Low Density");	
	m_DetailNo = 0;
	
}

void CDetailProperty::OnCheckHigh() 
{
	m_DetailType = _T("High Density");	
	m_DetailNo = 2;
}

void CDetailProperty::OnChangeEditArea() 
{
	UpdateData();// retreive	
}

CString CDetailProperty::GetType()
{
	return m_DetailType;
}

void CDetailProperty::SetPrompt(CString &str)
{
	m_StaticDensity = str;
	UpdateData(0);
}

int CDetailProperty::GetDetailNo()
{
	return m_DetailNo;
}
