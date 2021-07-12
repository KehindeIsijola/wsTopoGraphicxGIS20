// PassWord.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PassWord.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPassWord dialog


CPassWord::CPassWord(CWnd* pParent /*=NULL*/)
	: CDialog(CPassWord::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPassWord)
	m_Names = _T("");
	m_PassWord = _T("");
	m_EditVerify = _T("");
	//}}AFX_DATA_INIT
}


void CPassWord::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPassWord)
	DDX_Control(pDX, IDC_EDIT_NAMES, m_NamesCtrl);
	DDX_Control(pDX, IDC_EDIT_PW, m_PassWordCtrl);
	DDX_Control(pDX, IDC_STATIC_CPW, m_StaVerifyCtrl);
	DDX_Control(pDX, IDC_EDIT_VERIFYPW, m_EditVerifyCtrl);
	DDX_Control(pDX, IDC_STATIC_PW, m_StaPwCtrl);
	DDX_Control(pDX, IDC_STATIC_NAME, m_StaNamesCtrl);
	DDX_Text(pDX, IDC_EDIT_NAMES, m_Names);
	DDV_MaxChars(pDX, m_Names, 40);
	DDX_Text(pDX, IDC_EDIT_PW, m_PassWord);
	DDV_MaxChars(pDX, m_PassWord, 40);
	DDX_Text(pDX, IDC_EDIT_VERIFYPW, m_EditVerify);
	DDV_MaxChars(pDX, m_EditVerify, 40);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPassWord, CDialog)
	//{{AFX_MSG_MAP(CPassWord)
	ON_EN_CHANGE(IDC_EDIT_NAMES, OnChangeEditNames)
	ON_EN_CHANGE(IDC_EDIT_PW, OnChangeEditPw)
	ON_EN_CHANGE(IDC_EDIT_VERIFYPW, OnChangeEditVerifypw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPassWord message handlers

void CPassWord::OnChangeEditNames() 
{
	UpdateData();	
}

void CPassWord::OnChangeEditPw() 
{
	UpdateData();	
	if(m_PassWord.GetLength())
	{
		m_EditVerifyCtrl.EnableWindow();
		m_StaVerifyCtrl.EnableWindow();
	}
}

void CPassWord::OnChangeEditVerifypw() 
{
	UpdateData();	
}

BOOL CPassWord::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString s;
	s.LoadString(IDS_PROTECTION);
	SetWindowText(s);
	s.LoadString(IDS_ENTER_NAME);
	m_StaNamesCtrl.SetWindowText(s);
	s.LoadString(IDS_ENTER_PW);
	m_StaPwCtrl.SetWindowText(s);
	s.LoadString(IDS_VERIFYPW);
	m_StaVerifyCtrl.SetWindowText(s);

	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

