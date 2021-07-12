// InsPreview.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TopoGraphicxGIS.h"
#include "InsPreview.h"

#pragma warning(disable : 6031) /* Ignore warnings for types macro redefinition */

// CInsPreview dialog

IMPLEMENT_DYNAMIC(CInsPreview, CDialog)
CInsPreview::CInsPreview(CWnd* pParent /*=NULL*/)
	: CDialog(CInsPreview::IDD, pParent)
	, m_Insert(_T(""))
	, m_nInsert(0)
{
}

CInsPreview::~CInsPreview()
{
}

void CInsPreview::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_INSERT, m_InsertCrtl);
	DDX_Control(pDX, IDC_INSERTION_LIST, m_InsListCtrl);
	DDX_Text(pDX, IDC_EDIT_INSERT, m_Insert);
}


BEGIN_MESSAGE_MAP(CInsPreview, CDialog)
	ON_EN_CHANGE(IDC_EDIT_INSERT, OnEnChangeEditInsert)
	ON_LBN_SELCHANGE(IDC_INSERTION_LIST, OnLbnSelchangeInsertionList)
	ON_BN_CLICKED(IDC_BUTTON1, &CInsPreview::OnBnClickedButton1)
END_MESSAGE_MAP()


// CInsPreview message handlers

void CInsPreview::OnEnChangeEditInsert()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

void CInsPreview::OnLbnSelchangeInsertionList()
{
	CString s;
	s.LoadString(IDS_INSERTION0 + m_InsListCtrl.GetCurSel());
	m_Insert = s.Right(s.GetLength() - s.Find(':') - 1);
	UpdateData(FALSE);
	
	// TODO: Add your control notification handler code here
}

BOOL CInsPreview::OnInitDialog()
{
	CDialog::OnInitDialog();
	CString s;
	s.LoadString(IDS_INS_PREVIEW);
	CDialog::SetWindowText(s);
	for(UINT i = IDS_INSERTION0; i <= IDS_INSERTION_END; i++)
	{
		s.LoadString(i);
		m_InsListCtrl.AddString(s.Left(s.Find(':')));
	}

	s.LoadString(IDS_INSERTION0);
	m_Insert = s.Right(s.GetLength() - s.Find(':')- 1);
	m_InsListCtrl.SetCurSel(0);
	UpdateData(FALSE);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CInsPreview::OnBnClickedButton1()
{
	CString s;
	s.LoadString(IDS_INSERTION0 + m_InsListCtrl.GetCurSel());
	m_Insert = s.Right(s.GetLength() - s.Find(':') - 1);
	UpdateData(FALSE);
}
