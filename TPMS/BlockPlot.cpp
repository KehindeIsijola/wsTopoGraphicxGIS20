// BlockPlot.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "BlockPlot.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE

static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBlockPlot dialog


CBlockPlot::CBlockPlot(CWnd* pParent /*=NULL*/)
	: CDialog(CBlockPlot::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBlockPlot)
	m_EditBlock = _T("");
	m_EdliPlot = _T("");
	//}}AFX_DATA_INIT
}


void CBlockPlot::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBlockPlot)
	DDX_Control(pDX, IDC_STATIC_PLOT, m_StaPlotCtrl);
	DDX_Control(pDX, IDC_STATIC_BLOCK, m_StaBlockCtrl);
	DDX_Control(pDX, IDC_EDIT_PLOT, m_EditPlotCtrl);
	DDX_Control(pDX, IDC_EDIT_BLOCK, m_EditBlockCtrl);
	DDX_Text(pDX, IDC_EDIT_BLOCK, m_EditBlock);
	DDX_Text(pDX, IDC_EDIT_PLOT, m_EdliPlot);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBlockPlot, CDialog)
	//{{AFX_MSG_MAP(CBlockPlot)
	ON_EN_CHANGE(IDC_EDIT_BLOCK, OnChangeEditBlock)
	ON_EN_CHANGE(IDC_EDIT_PLOT, OnChangeEditPlot)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBlockPlot message handlers

void CBlockPlot::OnChangeEditBlock() 
{
	UpdateData();	
	// TODO: Add your control notification handler code here
	
}

void CBlockPlot::OnChangeEditPlot() 
{
	UpdateData();	// TODO: Add your control notification handler code here
	
}

BOOL CBlockPlot::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	str.LoadString(IDS_ROW_RECOMPUTE);
	SetWindowText(str);

	str.LoadString(IDS_ROW);
	m_StaBlockCtrl.SetWindowText(str);
	str.LoadString(IDS_COLUMN);
	m_StaPlotCtrl.SetWindowText(str);
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
