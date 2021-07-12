// AsbuiltDetails.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "AsbuiltDetails.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAsbuiltDetails dialog


CAsbuiltDetails::CAsbuiltDetails(CWnd* pParent /*=NULL*/)
	: CDialog(CAsbuiltDetails::IDD, pParent)
{
	m_AsBuiltType = _T("Centre Line Traverse");
	//{{AFX_DATA_INIT(CAsbuiltDetails)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CAsbuiltDetails::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAsbuiltDetails)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAsbuiltDetails, CDialog)
	//{{AFX_MSG_MAP(CAsbuiltDetails)
	ON_BN_CLICKED(IDC_CHECK_CLINE, OnCheckCline)
	ON_BN_CLICKED(IDC_CHECK_CSP, OnCheckCsp)
	ON_BN_CLICKED(IDC_CHECK_LP, OnCheckLp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAsbuiltDetails message handlers

CString CAsbuiltDetails::GetType()
{
	return m_AsBuiltType;
}

int CAsbuiltDetails::GetNo()
{
	return m_AsBuiltNo;
}

void CAsbuiltDetails::OnCheckCline() 
{
	m_AsBuiltType = _T("Centre Line Traverse");
	
}

void CAsbuiltDetails::OnCheckCsp() 
{
	m_AsBuiltType = _T("Cross Sectional Profiling");
	
}

void CAsbuiltDetails::OnCheckLp() 
{
	m_AsBuiltType = _T("Longitudinal Profiling");	
}

BOOL CAsbuiltDetails::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_AsBuiltNo = 2;
	CheckDlgButton(IDC_CHECK_CLINE, TRUE);
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
