// DocAccess.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "DocAccess.h"
#include "password.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDocAccess dialog


CDocAccess::CDocAccess(CWnd* pParent /*=NULL*/)
	: CDialog(CDocAccess::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDocAccess)
	m_DocLock = FALSE;
	m_DocOpen = FALSE;
	m_DocPLock = FALSE;
	//}}AFX_DATA_INIT
	m_OpenToAll = TRUE;
}


void CDocAccess::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDocAccess)
	DDX_Control(pDX, IDC_CHECK_PLOCK, m_DocPLockCtrl);
	DDX_Control(pDX, IDC_CHECK_OLOCK, m_DocOpenCtrl);
	DDX_Control(pDX, IDC_CHECK_DOCLOCK, m_DocLockCtrl);
	DDX_Control(pDX, IDC_BUTTON_DELNAME, m_DelNameCtrl);
	DDX_Control(pDX, IDC_BUTTON_CHGADMIN, m_AddAdminCtrl);
	DDX_Control(pDX, IDC_BUTTON_ADDNAME, m_AddNameCtrl);
	DDX_Check(pDX, IDC_CHECK_DOCLOCK, m_DocLock);
	DDX_Check(pDX, IDC_CHECK_OLOCK, m_DocOpen);
	DDX_Check(pDX, IDC_CHECK_PLOCK, m_DocPLock);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDocAccess, CDialog)
	//{{AFX_MSG_MAP(CDocAccess)
	ON_BN_CLICKED(IDC_BUTTON_ADDNAME, OnButtonAddname)
	ON_BN_CLICKED(IDC_BUTTON_CHGADMIN, OnButtonChgadmin)
	ON_BN_CLICKED(IDC_BUTTON_DELNAME, OnButtonDelname)
	ON_BN_CLICKED(IDC_CHECK_DOCLOCK, OnCheckDoclock)
	ON_BN_CLICKED(IDC_CHECK_OLOCK, OnCheckOlock)
	ON_BN_CLICKED(IDC_CHECK_PLOCK, OnCheckPlock)
	ON_BN_CLICKED(IDC_RADIO_NAMES, OnRadioNames)
	ON_BN_CLICKED(IDC_RADIO_OPEN, OnRadioOpen)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDocAccess message handlers

void CDocAccess::OnButtonAddname() 
{
	CPassWord pw;
	CString sa = _T(""); 
	if(pw.DoModal() == IDOK)
	{
		sa +=pw.m_Names+pw.m_PassWord; 
		m_names.Add(sa);
	}
	
}

void CDocAccess::OnButtonChgadmin() 
{
	CPassWord pw;
	CString sa = _T(""); 
//	pw.SetWindow(IDS_ENTER_PW);

	if(m_names.GetSize() == 0)// get admin and set OpenToAll
	{
		if(pw.DoModal() == IDOK)
		{
		sa +=pw.m_Names+pw.m_PassWord; 
			if(pw.m_PassWord == pw.m_EditVerify)
				m_names.Add(sa);
			else
				AfxMessageBox(IDS_PW_ERROR);
		}
	sa.LoadString(IDS_ENTERADMIN+(m_names.GetSize() > 0));
	m_AddAdminCtrl.SetWindowText(sa);
		return;
	}
	else if(m_names[0].IsEmpty())// warn,get admin and set OpenToAll
	{
		if(pw.DoModal() == IDOK)
		{
		sa +=pw.m_Names+pw.m_PassWord; 
			if(pw.m_PassWord == pw.m_EditVerify)
				m_names[0] = sa;
			else
				AfxMessageBox(IDS_PW_ERROR);
		}
//		return;
	}
	else// confirm admin and set OpenToAll 
	{
		if(pw.DoModal() == IDOK)
		{
			if(pw.m_PassWord == pw.m_EditVerify)
			{
				ConfirmPassWord();
				m_names[0] = m_name;
			}
		else
			AfxMessageBox(IDS_PW_ERROR);
		}
	}
	sa.LoadString(IDS_ENTERADMIN+(m_names.GetSize() > 0));
	m_AddAdminCtrl.SetWindowText(sa);
	OnRadioOpen();
		return;
	}
	

void CDocAccess::OnButtonDelname() 
{
	
	CPassWord pw;
	CStringArray sa; 
	if(pw.DoModal() == IDOK)
	{
	for(int i = 0; i < m_names.GetSize(); i++)
		if(m_names[i].Find(pw.m_Names))
		{
			;
		}
		else
			sa.Add(m_names[i]);
		m_names.Copy(sa);
	}
	// TODO: Add your control notification handler code here
	
}

void CDocAccess::OnCheckDoclock() 
{
	// TODO: Add your control notification handler code here
	
}

void CDocAccess::OnCheckOlock() 
{
	// TODO: Add your control notification handler code here
	
}

void CDocAccess::OnCheckPlock() 
{
	// TODO: Add your control notification handler code here
	
}

void CDocAccess::OnRadioNames() 
{
	CString s;
	m_OpenToAll = m_names.GetSize() > 0;
	CheckDlgButton(IDC_RADIO_OPEN, !m_OpenToAll);
	CheckDlgButton(IDC_RADIO_NAMES, m_OpenToAll);
	m_DelNameCtrl.EnableWindow(m_OpenToAll);
	s.LoadString(IDS_ENTERADMIN+m_OpenToAll);
	m_AddAdminCtrl.SetWindowText(s);
	m_AddNameCtrl.EnableWindow(m_OpenToAll);
	
}

void CDocAccess::OnRadioOpen() 
{
	CString s;
	m_OpenToAll = m_names.GetSize() > 0;
	CheckDlgButton(IDC_RADIO_OPEN, !m_OpenToAll);
	CheckDlgButton(IDC_RADIO_NAMES, m_OpenToAll);
	m_DelNameCtrl.EnableWindow(m_OpenToAll);
	s.LoadString(IDS_ENTERADMIN+m_OpenToAll);
	m_AddAdminCtrl.SetWindowText(s);
	m_AddNameCtrl.EnableWindow(m_OpenToAll);
	
}

void CDocAccess::SetNames(CStringArray &sArray)
{
	m_names.Copy(sArray); 
}

BOOL CDocAccess::OnInitDialog() 
{
	CString s;
	CDialog::OnInitDialog();
	s.LoadString(IDS_PROTECTION);
	SetWindowText(s);

	m_OpenToAll = m_names.GetSize() > 0;
	s.LoadString(IDS_ENTERADMIN+m_OpenToAll);
	m_AddAdminCtrl.SetWindowText(s);
	CheckDlgButton(IDC_RADIO_NAMES, m_OpenToAll);
	CheckDlgButton(IDC_RADIO_OPEN, !m_OpenToAll);
	m_DelNameCtrl.EnableWindow(m_OpenToAll);
	m_AddNameCtrl.EnableWindow(m_OpenToAll);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDocAccess::ConfirmPassWord()
{
	CPassWord pw;
	m_name = _T(""); 
	if(pw.DoModal() == IDOK)
		if(pw.m_PassWord == pw.m_EditVerify)
			m_name +=pw.m_Names+pw.m_PassWord;
		else
			AfxMessageBox(IDS_PW_ERROR);

}

void CDocAccess::OnButtonHelp() 
{
	::HtmlHelp(NULL, 	
		_T("Help\\TopoGraphicxGIS.chm::/afx_topoplan_docaccess.htm"),
		HH_DISPLAY_TOPIC,
		0);
	
}
