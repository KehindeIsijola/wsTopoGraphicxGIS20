// AngleFormats.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "datalog.h"


// CDataLog dialog

IMPLEMENT_DYNCREATE(CDataLog, CDialog)

CDataLog::CDataLog()
	: CDialog(CDataLog::IDD)
	,xpref(_T("x="))
	,ypref(_T("y="))
	,zpref(_T("z="))
	,ptpref(_T("ptid="))
	,del(_T(","))
{

}

CDataLog::~CDataLog()
{
}

void CDataLog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_DEL, m_comboBox);
	DDX_Control(pDX, IDC_EDIT_XPREF, xprefCtrl);
	DDX_Control(pDX, IDC_EDIT_YPREF, yprefCtrl);
	DDX_Control(pDX, IDC_EDIT_ZPREF, zprefCtrl);
	DDX_Control(pDX, IDC_EDIT_PTPREF, ptprefCtrl);
	DDX_Text(pDX, IDC_EDIT_XPREF, xpref);
	DDX_Text(pDX, IDC_EDIT_YPREF, ypref);
	DDX_Text(pDX, IDC_EDIT_ZPREF, zpref);
	DDX_Text(pDX, IDC_EDIT_PTPREF, ptpref);
}


BEGIN_MESSAGE_MAP(CDataLog, CDialog)
ON_EN_CHANGE(IDC_EDIT_XPREF, &CDataLog::OnEnChangeEditXpref)
ON_EN_CHANGE(IDC_EDIT_YPREF, &CDataLog::OnEnChangeEditYpref)
ON_EN_CHANGE(IDC_EDIT_ZPREF, &CDataLog::OnEnChangeEditZpref)
ON_EN_CHANGE(IDC_EDIT_PTPREF, &CDataLog::OnEnChangeEditPtpref)
ON_CBN_SELCHANGE(IDC_COMBO_DEL, &CDataLog::OnCbnSelchangeComboDel)
ON_BN_CLICKED(IDC_BUTTON1, &CDataLog::OnBnClickedButton1)
END_MESSAGE_MAP()


// CDataLog message handlers

BOOL CDataLog::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_comboBox.SetCurSel(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CDataLog::OnEnChangeEditXpref()
{
	UpdateData();
}

void CDataLog::OnEnChangeEditYpref()
{
	UpdateData();
}

void CDataLog::OnEnChangeEditZpref()
{
	UpdateData();
}

void CDataLog::OnEnChangeEditPtpref()
{
	UpdateData();
}

void CDataLog::OnCbnSelchangeComboDel()
{
	int sel = m_comboBox.GetCurSel();
	switch(sel)
	{
	case 0:
		del = _T(" ");// space as delimiter
		break;
	case 1:
		del = _T(",");// coma(,) as delimiter
		break;
	case 2:
		del = _T(".");// dot(period) as delimiter
		break;
	case 3:
		del = _T("@");// atsign(@) as delimiter
		break;
	case 4:
		del = _T("$");// dollar as delimiter
		break;
	case 5:
		del = _T("*");// star(*) as delimiter
		break;
	case 6:
		del = _T("%");// percent as delimiter
		break;
	case 7:
		del = _T("-");// dash as delimiter
		break;
	case 8:
		del = _T("_");// underscore as delimiter
		break;
	case 9:
		del = _T("#");// hatch as delimiter
		break;
	case 10:
		del = _T("<");// lessthan as delimiter
		break;
	case 11:
		del = _T(">");// greaterthan as delimiter
		break;
	}
	// TODO: Add your control notification handler code here
}

void CDataLog::OnBnClickedButton1()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_datalog.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC, 0);
}
