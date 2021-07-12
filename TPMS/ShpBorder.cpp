// ShpBorder.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "ShpBorder.h"
#include "afxdialogex.h"


// CShpBorder dialog

IMPLEMENT_DYNAMIC(CShpBorder, CDialogEx)

CShpBorder::CShpBorder(CWnd* pParent /*=NULL*/)
	: CDialogEx(CShpBorder::IDD, pParent)
	, m_tGap(0)
	, m_bGap(0)
	, m_lGap(0)
	, m_rGap(0)
	,m_SetBorder(false)
{

}

CShpBorder::~CShpBorder()
{
}

void CShpBorder::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_BGTOP, m_CtrlTop);
	DDX_Control(pDX, IDC_EDIT_BGBOTTOM, m_CtrlBottom);
	DDX_Control(pDX, IDC_EDIT_BGRIGHT, m_CtrlRight);
	DDX_Control(pDX, IDC_EDIT_BGLEFT, m_CtrlLeft);
	DDX_Control(pDX, IDC_CHECK1, m_CtrlSetBorder);
	DDX_Control(pDX, IDC_SPIN_TOP, m_spinTop);
	DDX_Control(pDX, IDC_SPIN_BOTTOM, m_spinBottom);
	DDX_Control(pDX, IDC_SPIN_RIGHT, m_spinRight);
	DDX_Control(pDX, IDC_SPIN_LEFT, m_spinLeft);
	DDX_Text(pDX, IDC_EDIT_BGTOP, m_tGap);
	DDX_Text(pDX, IDC_EDIT_BGBOTTOM, m_bGap);
	DDX_Text(pDX, IDC_EDIT_BGRIGHT, m_rGap);
	DDX_Text(pDX, IDC_EDIT_BGLEFT, m_lGap);
}


BEGIN_MESSAGE_MAP(CShpBorder, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_BGTOP, &CShpBorder::OnEnChangeEditTop)
	ON_EN_CHANGE(IDC_EDIT_BGBOTTOM, &CShpBorder::OnEnChangeEditBottom)
	ON_EN_CHANGE(IDC_EDIT_BGRIGHT, &CShpBorder::OnEnChangeEditRight)
	ON_EN_CHANGE(IDC_EDIT_BGLEFT, &CShpBorder::OnEnChangeEditLeft)
	ON_BN_CLICKED(IDC_CHECK1, &CShpBorder::OnBnClickedCheck1)
END_MESSAGE_MAP()


// CShpBorder message handlers


void CShpBorder::OnEnChangeEditTop()
{
	UpdateData(false);
	// TODO:  Add your control notification handler code here
}


void CShpBorder::OnEnChangeEditBottom()
{
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


void CShpBorder::OnEnChangeEditRight()
{
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


void CShpBorder::OnEnChangeEditLeft()
{
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


BOOL CShpBorder::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_spinTop.SetRange(0, 3000);
	m_spinBottom.SetRange(0, 3000);
	m_spinRight.SetRange(0, 3000);
	m_spinLeft.SetRange(0, 3000);

	m_CtrlSetBorder.SetCheck(m_SetBorder);
	m_CtrlTop.EnableWindow(m_SetBorder);
	m_CtrlBottom.EnableWindow(m_SetBorder);
	m_CtrlRight.EnableWindow(m_SetBorder);
	m_CtrlLeft.EnableWindow(m_SetBorder);

	m_spinTop.SetBuddy(m_CtrlTop.GetWindow(IDC_EDIT_BGTOP));
	m_spinBottom.SetBuddy(m_CtrlBottom.GetWindow(IDC_EDIT_BGBOTTOM));
	m_spinRight.SetBuddy(m_CtrlRight.GetWindow(IDC_EDIT_BGRIGHT));
	m_spinLeft.SetBuddy(m_CtrlLeft.GetWindow(IDC_EDIT_BGLEFT));
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CShpBorder::OnBnClickedCheck1()
{
	// TODO: Add your control notification handler code here
	m_SetBorder = (bool)m_CtrlSetBorder.GetCheck();
	m_CtrlTop.EnableWindow(m_SetBorder);
	m_CtrlBottom.EnableWindow(m_SetBorder);
	m_CtrlRight.EnableWindow(m_SetBorder);
	m_CtrlLeft.EnableWindow(m_SetBorder);
	if(!m_SetBorder)
	{
		m_tGap = 0;
		m_bGap = 0;
		m_lGap = 0;
		m_rGap = 0;
	}
}
