// FeesTypes.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "FeesTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFeesTypes dialog


CFeesTypes::CFeesTypes(CWnd* pParent /*=NULL*/)
	: CDialog(CFeesTypes::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFeesTypes)
		// NOTE: the ClassWizard will add member initialization here
	m_fTypes = _T("");
	//}}AFX_DATA_INIT(CFeesTypes)
	m_selection = 0;
}


void CFeesTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFeesTypes)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	DDX_Control(pDX, IDC_COMBO_FTYPES, m_fTypeCtrl);
	DDX_CBString(pDX, IDC_COMBO_FTYPES, m_fTypes);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFeesTypes, CDialog)
	//{{AFX_MSG_MAP(CFeesTypes)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFeesTypes message handlers
BOOL CFeesTypes::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(int i = 0; i < 6; i++)
	{
	str.LoadString(IDS_FEES0 + i);
	m_fTypeCtrl.InsertString(-1, str);
	}
	m_fTypeCtrl.SetCurSel(m_selection);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CFeesTypes::OnEditchangeComboLtypes() 
{
	UpdateData();
	m_selection = m_fTypeCtrl.GetCurSel();
}

void CFeesTypes::OnSelchangeComboLtypes() 
{
	UpdateData();	
	m_selection = m_fTypeCtrl.GetCurSel();
}

void CFeesTypes::OnOK() 
{
	m_selection = m_fTypeCtrl.GetCurSel();
	
	CDialog::OnOK();
}
