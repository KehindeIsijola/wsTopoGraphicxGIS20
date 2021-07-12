// ListProperty.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ListProperty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListProperty dialog


CListProperty::CListProperty(CWnd* pParent /*=NULL*/)
	: CDialog(CListProperty::IDD, pParent)
{
	//{{AFX_DATA_INIT(CListProperty)
	m_ListBlock = _T("");
	m_Address = _T("");
	m_CurrentList = _T("");
	m_CoyName = _T("");
	m_nList = _T("");
	m_nPoints = _T("");
	//}}AFX_DATA_INIT
}


void CListProperty::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CListProperty)
	DDX_Control(pDX, IDC_STATIC_NOPTS, m_nPointsCtrl);
	DDX_Control(pDX, IDC_STATIC_NLIST, m_nListCtrl);
	DDX_Control(pDX, IDC_STATIC_NAME, m_CoyNameCtrl);
	DDX_Control(pDX, IDC_STATIC_CLIST, m_CurrentListCtrl);
	DDX_Control(pDX, IDC_STATIC_ADD, m_CoyAddressCtrl);
	DDX_Control(pDX, IDC_EDIT_BLOCKSTRING, m_ListBlockCtrl);
	DDX_Text(pDX, IDC_EDIT_BLOCKSTRING, m_ListBlock);
	DDX_Text(pDX, IDC_STATIC_ADD, m_Address);
	DDX_Text(pDX, IDC_STATIC_CLIST, m_CurrentList);
	DDX_Text(pDX, IDC_STATIC_NAME, m_CoyName);
	DDX_Text(pDX, IDC_STATIC_NLIST, m_nList);
	DDX_Text(pDX, IDC_STATIC_NOPTS, m_nPoints);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CListProperty, CDialog)
	//{{AFX_MSG_MAP(CListProperty)
	ON_EN_CHANGE(IDC_EDIT_BLOCKSTRING, OnChangeEditBlockstring)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListProperty message handlers

void CListProperty::OnChangeEditBlockstring() 
{
	UpdateData();	
	
}

BOOL CListProperty::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	int i = m_ToolTips.Create(this);
	m_ToolTips.EnableToolTips();
	m_ToolTips.AddTool(&m_nPointsCtrl, _T("Number of Points in Table"));
	m_ToolTips.AddTool(&m_CoyAddressCtrl, _T("The Company Address"));
	m_ToolTips.AddTool(&m_nListCtrl, _T("Number of Listing in Table"));
	m_ToolTips.AddTool(&m_CoyNameCtrl, _T("The Company Name"));
	m_ToolTips.AddTool(&m_CurrentListCtrl, _T("Current Coordinate Listing"));
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CListProperty::UpdateProperty()
{
	UpdateData(0);
}
