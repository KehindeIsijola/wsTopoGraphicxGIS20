#include "StdAfx.h"
#include "OneInput.h"

IMPLEMENT_DYNAMIC(COneInput, CDialogEx)

BEGIN_MESSAGE_MAP(COneInput, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_1INP, &COneInput::OnChangeEdit1inp)
END_MESSAGE_MAP()


COneInput::COneInput(CWnd* pParent /*=NULL*/)
	: CDialogEx(COneInput::IDD, pParent)
	, m_OneInput(_T(""))
{

}

COneInput::~COneInput()
{
}


void COneInput::DoDataExchange(CDataExchange* pDX)
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_1INP, m_editOneInput);
	DDX_Control(pDX, IDC_STATIC_1INP, m_itemName);
	DDX_Text(pDX, IDC_EDIT_1INP, m_OneInput);
}


BOOL COneInput::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void COneInput::OnChangeEdit1inp()
{
	UpdateData();
	// TODO:  Add your control notification handler code here
}
