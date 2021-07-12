// LevelTypes.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "LevelTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLevelTypes dialog


CLevelTypes::CLevelTypes(CWnd* pParent /*=NULL*/)
	: CDialog(CLevelTypes::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLevelTypes)
	m_lTypes = _T("");
	//}}AFX_DATA_INIT
	m_selection = 0;
}


void CLevelTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLevelTypes)
	DDX_Control(pDX, IDC_COMBO_LEVELTYPES, m_lTypeCtrl);
	DDX_CBString(pDX, IDC_COMBO_LEVELTYPES, m_lTypes);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLevelTypes, CDialog)
	//{{AFX_MSG_MAP(CLevelTypes)
	ON_CBN_EDITCHANGE(IDC_COMBO_LEVELTYPES, OnEditchangeComboLtypes)
	ON_CBN_SELCHANGE(IDC_COMBO_LEVELTYPES, OnSelchangeComboLtypes)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLevelTypes message handlers

BOOL CLevelTypes::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(int i = 0; i < 3; i++)
	{
	str.LoadString(IDS_LEVELING0 + i);
	m_lTypeCtrl.InsertString(i, str);
	}
	m_lTypeCtrl.SetCurSel(m_selection);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLevelTypes::OnEditchangeComboLtypes() 
{
	UpdateData();
	m_selection = m_lTypeCtrl.GetCurSel();
}

void CLevelTypes::OnSelchangeComboLtypes() 
{
	UpdateData();	
	m_selection = m_lTypeCtrl.GetCurSel();
}

void CLevelTypes::OnOK() 
{
	m_selection = m_lTypeCtrl.GetCurSel();
	
	CDialog::OnOK();
}
