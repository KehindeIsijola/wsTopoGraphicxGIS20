// ColsToPrint.cpp : implementation file
//

#include "stdafx.h"
#include "..\Tpms\HeaderFooterSelectors.h"
#include "ColsToPrint.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColsToPrint dialog


CColsToPrint::CColsToPrint(CWnd* pParent /*=NULL*/)
	: CDialog(CColsToPrint::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColsToPrint)
	m_numCols = 12;
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CColsToPrint::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColsToPrint)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColsToPrint, CDialog)
	//{{AFX_MSG_MAP(CColsToPrint)
	ON_BN_CLICKED(IDC_BUTTON_FP1, OnButtonFp1)
	ON_BN_CLICKED(IDC_BUTTON_FTALL, OnButtonFtall)
	ON_BN_CLICKED(IDC_BUTTON_HDALL, OnButtonHdall)
	ON_BN_CLICKED(IDC_BUTTON_HP1, OnButtonHp1)
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColsToPrint message handlers
void CColsToPrint::OnButtonClicked( UINT nID )
{
    int nButton = nID - IDC_CHECK_ID;
    ASSERT( nButton >= 0 && nButton < m_numCols );
	m_colsels[nButton] = !m_colsels[nButton]; 
}

void CColsToPrint::OnButtonFp1() 
{
	CHeaderFooterSelectors	fs;
	if(fs.DoModal() == IDOK)
	{
		m_nfooter1 = fs.m_nsels;
		m_nheader1 = fs.m_pHFsels;
	}
	
}

void CColsToPrint::OnButtonFtall() 
{
	CHeaderFooterSelectors	fs;
	if(fs.DoModal() == IDOK)
	{
		m_nfooter1 = fs.m_nsels;
		m_nheader1 = fs.m_pHFsels;
	//	m_footer1 = fs.m_pHFsels;
	}
	
}

void CColsToPrint::OnButtonHdall() 
{
	CHeaderFooterSelectors	hs;

	if(hs.DoModal() == IDOK)
	{
		m_nheader2 = hs.m_nsels;
		m_nheader2 = hs.m_pHFsels;
	}
	
}

void CColsToPrint::OnButtonHp1() 
{
	CHeaderFooterSelectors	hs;

	if(hs.DoModal() == IDOK)
	{
		m_nheader1 = hs.m_nsels;
		m_nheader1= hs.m_pHFsels;
	}
	
}

void CColsToPrint::SetCols(int numCols)
{
	m_numCols = numCols;
}

BOOL CColsToPrint::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	for(int i = 0; i < m_numCols; i++)
	{
	m_colsels[i] = TRUE;
	CheckDlgButton(i + IDC_CHECK_ID,TRUE);
	}
	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CColsToPrint::SetCaption(int id, CString Caption)
{
	//int nButton;// = nID - IDC_SLIDER_FROMA;
	//for(UINT nID = IDC_SLIDER_FROMA; nID <= IDC_SLIDER_SERIALNUMBER; nID++)
	//{    nButton = nID - IDC_SLIDER_FROMA;
	//	((CSliderCtrl*)GetDlgItem(nID))->SetPos(m_SldWidths[nButton]);
	//}
	SetDlgItemText( id + IDC_CHECK_ID, Caption );
}	
