// ADDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ADDlg.h"
#include "afxdialogex.h"


// CADDlg dialog

IMPLEMENT_DYNAMIC(CADDlg, CDialogEx)

CADDlg::CADDlg(CStringArray& sa, CWnd* pParent /*=NULL*/)
	: CDialogEx(CADDlg::IDD, pParent)
	, m_AttData(_T(""))
	, m_iAttData(0)
	, m_WindowTitle(_T(""))
{
	m_sa.Copy(sa);
	
}

CADDlg::~CADDlg()
{
}

void CADDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ADDLG, m_adListCtrl);
	DDX_Control(pDX, IDC_EDIT_ADDLG, m_AttDataCtrl);
}


BEGIN_MESSAGE_MAP(CADDlg, CDialogEx)
	ON_LBN_SELCHANGE(IDC_LIST_ADDLG, &CADDlg::OnLbnSelchangeList1)
	ON_EN_CHANGE(IDC_EDIT_ADDLG, &CADDlg::OnEnChangeEdit1)
END_MESSAGE_MAP()


// CADDlg message handlers


void CADDlg::SetData(CStringArray& sa)
{
}


void CADDlg::OnLbnSelchangeList1()
{
	// TODO: Add your control notification handler code here
	m_adListCtrl.GetText((m_iAttData = m_adListCtrl.GetCurSel()), m_AttData);
	SetDlgItemText(IDC_EDIT_ADDLG, m_AttData);
}


void CADDlg::OnEnChangeEdit1()
{
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


BOOL CADDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
//	m_adListCtrl.GetText(0, m_WindowTitle);
	SetWindowText(m_sa[0]);
	for(int i=1; i < m_sa.GetCount(); i++)
	{
		m_adListCtrl.AddString(m_sa[i]);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}



