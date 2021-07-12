// ListTabs.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ListTabs.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#include "..\UserDefines.h"

/////////////////////////////////////////////////////////////////////////////
// CListTabs dialog


CListTabs::CListTabs(CWnd* pParent /*=NULL*/)
	: CDialog(CListTabs::IDD, pParent)
{
	m_pParent = pParent;
	Create(IDD,  pParent);
	m_index = 0;
	//{{AFX_DATA_INIT(CListTabs)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CListTabs::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CListTabs)
	DDX_Control(pDX, IDC_TAB_LIST, m_tabCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CListTabs, CDialog)
	//{{AFX_MSG_MAP(CListTabs)
	ON_NOTIFY(NM_CLICK, IDC_TAB_LIST, OnClickTab1)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListTabs message handlers

void CListTabs::OnClickTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	int i = m_tabCtrl.GetCurFocus( );
	m_index = i;
	m_pParent->SendMessage(WM_USER_SET_LISTING, ++i);
	*pResult = 0;
}

BOOL CListTabs::OnInitDialog() 
{
	CDialog::OnInitDialog();
	BringWindowToTop();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CListTabs::SetTitle(CWordArray& wArray, UINT sID, UINT newID)
{
	CString string;
	TCITEM pTCItem;
	int nItems = wArray.GetSize();
	m_tabCtrl.DeleteAllItems();
 
    pTCItem.mask = TCIF_TEXT || TCIF_IMAGE; 
    pTCItem.iImage = -1; 
	int l;;
	for(int i = 0; i < nItems; i++)
	{
	string.Format(sID+wArray[i]);
	l = string.GetLength();
	pTCItem.pszText = string.GetBuffer(l);
	m_tabCtrl.InsertItem(i, &pTCItem);
	}
	m_tabCtrl.SetCurSel(m_index);
	m_tabCtrl.SetCurFocus(m_index);

	string.Format(newID);
	l = string.GetLength();
	pTCItem.pszText = string.GetBuffer(l);
	m_tabCtrl.InsertItem(nItems, &pTCItem);
	m_tabCtrl.Invalidate();
	
}

void CListTabs::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	this->DestroyWindow();
	CDialog::PostNcDestroy();
}

void CListTabs::OnBnClickedButtonHelp()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s.Append(_T("::/afx_tablist.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
}
