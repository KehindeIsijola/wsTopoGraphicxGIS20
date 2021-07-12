// HeaderFooterSelectors.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "HeaderFooterSelectors.h"
#include "..\TpSymbols.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHeaderFooterSelectors dialog


CHeaderFooterSelectors::CHeaderFooterSelectors(CWnd* pParent /*=NULL*/)
	: CDialog(CHeaderFooterSelectors::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHeaderFooterSelectors)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

void CHeaderFooterSelectors::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHeaderFooterSelectors)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHeaderFooterSelectors, CDialog)
	//{{AFX_MSG_MAP(CHeaderFooterSelectors)
	//}}AFX_MSG_MAP
ON_CONTROL_RANGE( BN_CLICKED, IDC_SURVEY_ORDER, IDC_LOWER_LINE, OnButtonClicked)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHeaderFooterSelectors message handlers


void CHeaderFooterSelectors::OnButtonClicked( UINT nID )
{
    int nButton = nID - IDC_SURVEY_ORDER;
	// plus 1 to make index start from 1
    ASSERT( nButton >= 0 && nButton < HEADERITEMS );

	m_nHFItem = int(nButton);
}

BOOL CHeaderFooterSelectors::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	for(int i = 0; i < HEADERITEMS; i++)
	{
		str.LoadString(IDS_SURVEY_ORDER + i);
		((CButton*)GetDlgItem(IDC_SURVEY_ORDER + i))->SetWindowText(str);
	}
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
