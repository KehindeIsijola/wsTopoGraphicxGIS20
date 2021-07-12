// NumberSystem.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "NumberSystem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNumberSystem dialog


CNumberSystem::CNumberSystem(CWnd* pParent /*=NULL*/)
	: CDialog(CNumberSystem::IDD, pParent)
{
		m_NumberType = 0;
	//{{AFX_DATA_INIT(CNumberSystem)
	m_CmbNumberType = _T("");
	//}}AFX_DATA_INIT
}


void CNumberSystem::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNumberSystem)
	DDX_Control(pDX, IDC_COMBO_NUMBERTYPE, m_CmbNumberTypeCtrl);
	DDX_CBString(pDX, IDC_COMBO_NUMBERTYPE, m_CmbNumberType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNumberSystem, CDialog)
	//{{AFX_MSG_MAP(CNumberSystem)
	ON_CBN_EDITCHANGE(IDC_COMBO_NUMBERTYPE, OnEditchangeComboNumbertype)
	ON_CBN_SELCHANGE(IDC_COMBO_NUMBERTYPE, OnSelchangeComboNumbertype)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNumberSystem message handlers

BOOL CNumberSystem::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CString str;
	str.LoadString(IDS_SETBLOCK_NUMBER);
	SetWindowText(str);
	str.LoadString(IDS_BP_NUMBERTYPE);
	m_CmbNumberTypeCtrl.SetWindowText(str);
	for(int i = 0; i < 4; i++)
	{
	str.LoadString(IDS_ROMANS + i);
	m_CmbNumberTypeCtrl.AddString(str);
	}
	m_CmbNumberTypeCtrl.SetCurSel(m_NumberType);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNumberSystem::OnEditchangeComboNumbertype() 
{
	// TODO: Add your control notification handler code here
	UpdateData(FALSE);
	m_NumberType = m_CmbNumberTypeCtrl.GetCurSel();
	
}

void CNumberSystem::OnSelchangeComboNumbertype() 
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_NumberType = m_CmbNumberTypeCtrl.GetCurSel();
	
}
