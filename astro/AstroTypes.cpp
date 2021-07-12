// AstroTypes.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "AstroTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAstroTypes dialog


CAstroTypes::CAstroTypes(CWnd* pParent /*=NULL*/)
	: CDialog(CAstroTypes::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAstroTypes)
	m_strAstroType = _T("");
	//}}AFX_DATA_INIT
	m_selection = 0;
}


void CAstroTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAstroTypes)
	DDX_Control(pDX, IDC_COMBO_ASTROTYPES, m_AstroTypeCtrl);
	DDX_CBString(pDX, IDC_COMBO_ASTROTYPES, m_strAstroType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAstroTypes, CDialog)
	//{{AFX_MSG_MAP(CAstroTypes)
	ON_CBN_EDITCHANGE(IDC_COMBO_ASTROTYPES, OnEditchangeComboAstrotypes)
	ON_CBN_DBLCLK(IDC_COMBO_ASTROTYPES, OnDblclkComboAstrotypes)
	ON_CBN_EDITUPDATE(IDC_COMBO_ASTROTYPES, OnEditupdateComboAstrotypes)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAstroTypes message handlers

BOOL CAstroTypes::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(int i = 0; i < 7; i++)
	{
#pragma warning(suppress: 6031)
		str.LoadString(IDS_ASTROTYPE1 + i);
		m_AstroTypeCtrl.AddString(str);
	}
	m_AstroTypeCtrl.SetCurSel(m_selection);
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CAstroTypes::OnEditchangeComboAstrotypes() 
{
	UpdateData();
	m_selection = m_AstroTypeCtrl.GetCurSel();
}

void CAstroTypes::OnDblclkComboAstrotypes() 
{
	UpdateData();
	m_selection = m_AstroTypeCtrl.GetCurSel();
	
}

void CAstroTypes::OnEditupdateComboAstrotypes() 
{
	UpdateData();
	m_selection = m_AstroTypeCtrl.GetCurSel();
	
}

void CAstroTypes::OnOK() 
{
	m_selection = m_AstroTypeCtrl.GetCurSel();
	CDialog::OnOK();
}
