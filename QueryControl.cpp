// QueryControl.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "QueryControl.h"
#include "afxdialogex.h"


// CQueryControl dialog

IMPLEMENT_DYNAMIC(CQueryControl, CDialogEx)

CQueryControl::CQueryControl(CWnd* pParent /*=NULL*/)
	: CDialogEx(CQueryControl::IDD, pParent)
	, m_minValue(_T(""))
	, m_maxValue(_T(""))
	, m_FielterText(_T(""))
{

}

CQueryControl::~CQueryControl()
{
}

void CQueryControl::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_FIRLDNAMES, m_FieldListCtrl);
	DDX_Control(pDX, IDC_LIST_UNIQUEVALUES, m_ValuesListCtrl);
	DDX_Control(pDX, IDC_EDIT1, m_minEditCtrl);
	DDX_Control(pDX, IDC_EDIT2, m_maxEditCtrl);
	DDX_Text(pDX, IDC_EDIT1, m_minValue);
	DDX_Text(pDX, IDC_EDIT2, m_maxValue);
	DDX_Text(pDX, IDC_RTX_FILTERTEXT, m_FielterText);
	DDX_Control(pDX, IDC_RTX_FILTERTEXT, m_FielterTextCtrl);
}


BEGIN_MESSAGE_MAP(CQueryControl, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_EQUALS, &CQueryControl::OnBnClickedBtnEquals)
	ON_BN_CLICKED(IDC_BTN_NOTEQUAL, &CQueryControl::OnBnClickedBtnNotequal)
	ON_BN_CLICKED(IDC_BTN_GREATERTHAN, &CQueryControl::OnBnClickedBtnGreaterthan)
	ON_BN_CLICKED(IDC_BTN_LESSTHAN, &CQueryControl::OnBnClickedBtnLessthan)
	ON_BN_CLICKED(IDC_BTN_LESSTHANOREQUAL, &CQueryControl::OnBnClickedBtnLessthanorequal)
	ON_BN_CLICKED(IDC_BTN_GREATERTHANOREQUAL, &CQueryControl::OnBnClickedBtnGreaterthanorequal)
	ON_BN_CLICKED(IDC_BTN_ISNOTNULL, &CQueryControl::OnBnClickedBtnIsnotnull)
	ON_BN_CLICKED(IDC_BTN_ISNULL, &CQueryControl::OnBnClickedBtnIsnull)
	ON_BN_CLICKED(IDC_BTN_ASTERIX, &CQueryControl::OnBnClickedBtnAsterix)
	ON_BN_CLICKED(IDC_BTN_PARENTHESIS, &CQueryControl::OnBnClickedBtnParenthesis)
	ON_BN_CLICKED(IDC_BTN_LIKE, &CQueryControl::OnBnClickedBtnLike)
	ON_BN_CLICKED(IDC_BTN_AND, &CQueryControl::OnBnClickedBtnAnd)
	ON_BN_CLICKED(IDC_BTN_OR, &CQueryControl::OnBnClickedBtnOr)
	ON_BN_CLICKED(IDC_BTN_NOT, &CQueryControl::OnBnClickedBtnNot)
	ON_BN_CLICKED(IDC_BTN_GETUNIQUEVALUES, &CQueryControl::OnBnClickedBtnGetuniquevalues)
	ON_EN_CHANGE(IDC_RTX_FILTERTEXT, &CQueryControl::OnEnChangeRtxFiltertext)
	ON_EN_CHANGE(IDC_EDIT1, &CQueryControl::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &CQueryControl::OnEnChangeEdit2)
END_MESSAGE_MAP()


// CQueryControl message handlers


void CQueryControl::OnBnClickedBtnEquals()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnNotequal()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnGreaterthan()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnLessthan()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnLessthanorequal()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnGreaterthanorequal()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnIsnotnull()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnIsnull()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnAsterix()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnParenthesis()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnLike()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnAnd()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnOr()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnNot()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnBnClickedBtnGetuniquevalues()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryControl::OnEnChangeRtxFiltertext()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CQueryControl::OnEnChangeEdit1()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CQueryControl::OnEnChangeEdit2()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


BOOL CQueryControl::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	// Set the event mask so that the parent gets notified when the text 
// of the rich edit control changes. 
	m_FielterTextCtrl.SetEventMask(m_FielterTextCtrl.GetEventMask() | ENM_CHANGE);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
void CQueryControl::ComposeQuery()
{
	m_FielterText = _T("SELECT * FROM ") + m_Attributes + m_WHERE;
	UpdateData(0);
}
