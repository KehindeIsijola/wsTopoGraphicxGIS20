// Toolbars.cpp : implementation file
//

#include "stdafx.h"
#include "Toolbars.h"
#include "Resource.hm"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "..\UserDefines.h"
tiArray CToolbars::m_toolsinfo;

/////////////////////////////////////////////////////////////////////////////
// CToolbars property page

IMPLEMENT_DYNCREATE(CToolbars, CPropertyPage)

CToolbars::CToolbars(): CPropertyPage(CToolbars::IDD)
{

	m_psp.dwFlags &= ~PSP_HASHELP;

	//{{AFX_DATA_INIT(CToolbars)
	m_showsToolTips = FALSE;
	m_useLargeButtons = FALSE;
	//}}AFX_DATA_INIT
}


CToolbars::~CToolbars()
{
}

void CToolbars::DoDataExchange(CDataExchange* pDX)
{
	int iInfo;
	int iItem;

	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CToolbars)
	DDX_Control(pDX, IDC_LIST_TOOLBARS, m_toolspageCtrl);
//	DDX_Check(pDX, IDC_CHK_TOOLTIPS, m_showsToolTips);
//	DDX_Check(pDX, IDC_CHK_LARGEBUTTONS, m_useLargeButtons);
	//}}AFX_DATA_MAP

//	if(m_toolspageCtrl.GetCount() > 0)
//	{
		for(iItem = 0; iItem < m_toolspageCtrl.GetCount(); iItem++)
		{
			iInfo = m_toolspageCtrl.GetItemData(iItem);
			if( pDX->m_bSaveAndValidate )
			{
			m_toolsinfo[iInfo].m_checked = m_toolspageCtrl.GetCheck(iItem);
			}
			else
			{
			m_toolspageCtrl.SetCheck(iItem, m_toolsinfo[iInfo].m_checked);
			}
		}
//	}
}


BEGIN_MESSAGE_MAP(CToolbars, CPropertyPage)
	//{{AFX_MSG_MAP(CToolbars)
	ON_LBN_SELCHANGE(IDC_LIST_TOOLBARS, OnSelchangeListToolbars)
	ON_WM_CONTEXTMENU()
	ON_WM_HELPINFO()
	ON_LBN_SELCANCEL(IDC_LIST_TOOLBARS, OnSelcancelListToolbars)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CToolbars message handlers

void CToolbars::OnSelchangeListToolbars() 
{
	int index = m_toolspageCtrl.GetCaretIndex();
	m_toolsinfo[index].m_checked = !m_toolsinfo[index].m_checked;
	m_toolspageCtrl.SetCheck(index, m_toolsinfo[index].m_checked);


	CMDIFrameWnd* frame = STATIC_DOWNCAST(CMDIFrameWnd, AfxGetMainWnd());
	if(frame != NULL)
	{
	UINT tID = m_toolsinfo[index].m_toolID;
	frame->SendMessage(WM_USER_CHANGE_TOOL_VIEW, tID, m_toolsinfo[index].m_checked);
	}
}

BOOL CToolbars::OnInitDialog() 
{
	int iInfo;
	int iItem;

	CPropertyPage::OnInitDialog();

   for( iInfo = 0; iInfo < m_toolsinfo.GetSize(); iInfo++ )
   {
	  iItem = m_toolspageCtrl.AddString( m_toolsinfo[iInfo].m_strName );
	  m_toolspageCtrl.SetItemData( iItem, iInfo );
   }

   m_CurSel = m_toolspageCtrl.GetCurSel();
   UpdateData( FALSE );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static DWORD rgmapCHID[] =
{
	IDC_BTN_HELP, HIDC_BTN_HELP,
	IDC_LIST_TOOLBARS, HIDC_LIST_TOOLBARS,

};

void CToolbars::OnContextMenu(CWnd* pWnd, CPoint point) 
{

   ::HtmlHelp( HWND( *pWnd ), AfxGetApp()->m_pszHelpFilePath, HELP_CONTEXTMENU,
	  DWORD( LPVOID( rgmapCHID ) ) );
	
}

BOOL CToolbars::OnHelpInfo(HELPINFO* pHelpInfo) 
{
  return( ::HtmlHelp( HWND( pHelpInfo->hItemHandle ),  AfxGetApp()->m_pszHelpFilePath, HELP_WM_HELP, 
	  DWORD( LPVOID(	  rgmapCHID ) ) ) != NULL);
}


void CToolbars::OnSelcancelListToolbars() 
{
	int index = m_toolspageCtrl.GetCaretIndex();
	m_toolsinfo[index].m_checked = FALSE;
	m_toolspageCtrl.SetCheck(index, m_toolsinfo[index].m_checked);

	CMDIFrameWnd* frame = STATIC_DOWNCAST(CMDIFrameWnd, AfxGetMainWnd());
	if(frame != NULL)
	{
	UINT tID = m_toolsinfo[index].m_toolID;
	frame->SendMessage(WM_USER_CHANGE_TOOL_VIEW, tID, m_toolsinfo[index].m_checked);
	}
}


