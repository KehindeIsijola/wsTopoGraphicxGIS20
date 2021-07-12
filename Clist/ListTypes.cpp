// ListTypes.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ListTypes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListTypes dialog


CListTypes::CListTypes(CWnd* pParent /*=NULL*/)
	: CDialog(CListTypes::IDD, pParent)
{
	//{{AFX_DATA_INIT(CListTypes)
	m_lTypes = _T("");
	//}}AFX_DATA_INIT
	m_selection = 0;
}


void CListTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CListTypes)
	DDX_Control(pDX, IDC_COMBO_LTYPES, m_lTypeCtrl);
	DDX_CBString(pDX, IDC_COMBO_LTYPES, m_lTypes);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CListTypes, CDialog)
	//{{AFX_MSG_MAP(CListTypes)
	ON_CBN_EDITCHANGE(IDC_COMBO_LTYPES, OnEditchangeComboLtypes)
	ON_CBN_SELCHANGE(IDC_COMBO_LTYPES, OnSelchangeComboLtypes)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListTypes message handlers

BOOL CListTypes::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(UINT ID = IDS_LISTING0; ID < IDS_LISTING_NEW; ID++)
	{
	str.LoadString(ID);
	m_lTypeCtrl.InsertString(-1, str);
	}
	m_lTypeCtrl.SetCurSel(m_selection);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CListTypes::OnEditchangeComboLtypes() 
{
	UpdateData();
	m_selection = m_lTypeCtrl.GetCurSel();
}

void CListTypes::OnSelchangeComboLtypes() 
{
	UpdateData();	
	m_selection = m_lTypeCtrl.GetCurSel();
}

void CListTypes::OnOK() 
{
	m_selection = m_lTypeCtrl.GetCurSel();
	
	CDialog::OnOK();
}
