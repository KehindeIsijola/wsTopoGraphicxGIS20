// TransTypes.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TransTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTransTypes dialog


CTransTypes::CTransTypes(CWnd* pParent /*=NULL*/)
	: CDialog(CTransTypes::IDD, pParent)
{
	m_selection = 0;
	//{{AFX_DATA_INIT(CTransTypes)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CTransTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTransTypes)
	DDX_Control(pDX, IDC_COMBO_TRANSTYPES, m_TransTypeCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTransTypes, CDialog)
	//{{AFX_MSG_MAP(CTransTypes)
	ON_CBN_EDITCHANGE(IDC_COMBO_TRANSTYPES, OnEditchangeComboTranstypes)
	ON_CBN_EDITUPDATE(IDC_COMBO_TRANSTYPES, OnEditupdateComboTranstypes)
	ON_CBN_SELCHANGE(IDC_COMBO_TRANSTYPES, OnSelchangeComboTranstypes)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTransTypes message handlers

void CTransTypes::OnEditchangeComboTranstypes() 
{
	UpdateData();
	m_selection = m_TransTypeCtrl.GetCurSel();
	
}

void CTransTypes::OnEditupdateComboTranstypes() 
{
	UpdateData();
	m_selection = m_TransTypeCtrl.GetCurSel();
	
}

void CTransTypes::OnSelchangeComboTranstypes() 
{
	UpdateData();
	m_selection = m_TransTypeCtrl.GetCurSel();
	
}

void CTransTypes::OnOK() 
{
	UpdateData();
	m_selection = m_TransTypeCtrl.GetCurSel();
	
	CDialog::OnOK();
}

BOOL CTransTypes::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(int i = 0; i < 5; i++)
	{
		str.LoadString(IDS_TRANSTYPE1 + i);
		m_TransTypeCtrl.AddString(str);
	}
	m_TransTypeCtrl.SetCurSel(m_selection);
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
