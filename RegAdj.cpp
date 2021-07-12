// RegAdj.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "RegAdj.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRegAdj dialog


CRegAdj::CRegAdj(CWnd* pParent /*=NULL*/)
	: CDialog(CRegAdj::IDD, pParent)
{
	m_RegType = 0;
	//{{AFX_DATA_INIT(CRegAdj)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CRegAdj::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegAdj)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRegAdj, CDialog)
	//{{AFX_MSG_MAP(CRegAdj)
	ON_BN_CLICKED(IDC_CHK_DECIDUOS, OnChkDeciduos)
	ON_BN_CLICKED(IDC_CHK_SAVANNAH, OnChkSavannah)
	ON_BN_CLICKED(IDC_CHK_SWAMP, OnChkSwamp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegAdj message handlers

void CRegAdj::OnChkDeciduos() 
{
	m_RegType = 1;	
	
}

void CRegAdj::OnChkSavannah() 
{
	m_RegType = 0;	
	
}

void CRegAdj::OnChkSwamp() 
{
	m_RegType = 2;	
}

int CRegAdj::GetRegType()
{
	return m_RegType;
}

BOOL CRegAdj::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CheckDlgButton(IDC_CHK_SAVANNAH,TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
