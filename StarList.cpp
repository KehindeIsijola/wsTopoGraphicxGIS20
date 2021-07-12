// StarList.cpp : implementation file
//

#include "stdafx.h"
#include "StarList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStarList dialog


CStarList::CStarList(CWnd* pParent /*=NULL*/)
	: CDialog(CStarList::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStarList)
	m_StarList = _T("");
	//}}AFX_DATA_INIT
}


void CStarList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStarList)
	DDX_Control(pDX, IDC_COMBO_STARLIST, m_StarListCtrl);
	DDX_CBString(pDX, IDC_COMBO_STARLIST, m_StarList);
	DDV_MaxChars(pDX, m_StarList, 20);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStarList, CDialog)
	//{{AFX_MSG_MAP(CStarList)
	ON_CBN_SELCHANGE(IDC_COMBO_STARLIST, OnSelchangeComboStarlist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStarList message handlers

void CStarList::OnSelchangeComboStarlist() 
{
	// TODO: Add your control notification handler code here
	
}

BOOL CStarList::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_nStars = m_Stars.GetSize();

	for(int i = 0; i < m_nStars; i++)
		m_StarListCtrl.AddString(m_Stars[i]);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
