// AlineAdjust.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "AlineAdjust.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAlineAdjust dialog


CAlineAdjust::CAlineAdjust(CWnd* pParent /*=NULL*/)
	: CDialog(CAlineAdjust::IDD, pParent)
{
	m_Distribute = FALSE;
	//{{AFX_DATA_INIT(CAlineAdjust)
	m_Misclosure = _T("");
	//}}AFX_DATA_INIT
}


void CAlineAdjust::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAlineAdjust)
	DDX_Control(pDX, IDC_STATIC_AM, m_AmCtrl);
	DDX_Control(pDX, IDC_STATIC_MISCLOSE, m_MisclosureCtrl);
	DDX_Text(pDX, IDC_STATIC_MISCLOSE, m_Misclosure);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAlineAdjust, CDialog)
	//{{AFX_MSG_MAP(CAlineAdjust)
	ON_BN_CLICKED(IDC_RADIO_DISTRIBUTE, OnRadioDistribute)
	ON_BN_CLICKED(IDC_RADIO_LASTLEG, OnRadioLastleg)
	//}}AFX_MSG_MAP
	ON_UPDATE_COMMAND_UI(ID_PROCESS_GROWEXTERNALTABLE, OnUpdateProcessGrowexternaltable)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAlineAdjust message handlers


void CAlineAdjust::OnRadioDistribute() 
{
	m_Distribute = TRUE;
	
}

void CAlineAdjust::OnRadioLastleg() 
{
	m_Distribute = FALSE;
	
}

BOOL CAlineAdjust::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CString str;
	str.Format(IDS_ALIGN_MENU2);
	GetDlgItem(IDC_RADIO_LASTLEG)->SetWindowText(str);
	str.Format(IDS_ALIGN_MENU1);
	GetDlgItem(IDC_RADIO_DISTRIBUTE)->SetWindowText(str);
	CheckDlgButton(IDC_RADIO_LASTLEG, !m_Distribute);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CAlineAdjust::SetText(CString str)
{
	m_Misclosure = str;
	UpdateData(FALSE);
}

void CAlineAdjust::OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
