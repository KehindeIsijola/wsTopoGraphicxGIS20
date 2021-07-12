// ProductValidation.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"       // main symbols
#include "TopoGraphicxGIS.h"
#include "ProductValidation.h"


// CProductValidation dialog

IMPLEMENT_DYNAMIC(CProductValidation, CDialog)

CProductValidation::CProductValidation(CWnd* pParent /*=NULL*/)
	: CDialog(CProductValidation::IDD, pParent)
	, m_UserName(_T(""))
	, m_AccessCode(_T(""))
	, m_Organisation(_T(""))
	, m_strWebAdd(_T("http://www.isurvey.com.ng"))
{

}

CProductValidation::~CProductValidation()
{
}

void CProductValidation::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_USERNAME, m_UserNameCtrl);
	DDX_Control(pDX, IDC_EDIT_ACCESSCODE, m_AccessCodeCtrl);
	DDX_Control(pDX, IDC_EDIT_COYNAME, m_OrganisationCtrl);
	DDX_Text(pDX, IDC_EDIT_USERNAME, m_UserName);
	DDX_Text(pDX, IDC_EDIT_ACCESSCODE, m_AccessCode);
	DDX_Text(pDX, IDC_EDIT_COYNAME, m_Organisation);
	DDX_Control(pDX, IDC_WEBADD, m_WebAdd);
}


BEGIN_MESSAGE_MAP(CProductValidation, CDialog)
	ON_EN_CHANGE(IDC_EDIT_USERNAME, &CProductValidation::OnEnChangeEditUsername)
	ON_EN_CHANGE(IDC_EDIT_ACCESSCODE, &CProductValidation::OnEnChangeEditAccesscode)
	ON_EN_CHANGE(IDC_EDIT_COYNAME, &CProductValidation::OnEnChangeEditCoyname)
	ON_BN_CLICKED(IDC_WEBADD, &CProductValidation::OnBnClickedWebadd)
END_MESSAGE_MAP()


// CProductValidation message handlers

void CProductValidation::OnEnChangeEditUsername()
{
	UpdateData();
}

void CProductValidation::OnEnChangeEditAccesscode()
{
	UpdateData();
}

void CProductValidation::OnEnChangeEditCoyname()
{
	UpdateData();
}

BOOL CProductValidation::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_WebAdd.SetWindowText(_T("http://www.isurvey.com.ng"));

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CProductValidation::OnBnClickedWebadd()
{
	HINSTANCE result = ShellExecute(NULL, _T("open"), _T("http://www.isurvey.com.ng"), NULL, NULL, SW_SHOWNORMAL);
	
	// TODO: Add your control notification handler code here
}
