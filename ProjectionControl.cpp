// ProjectionControl.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ProjectionControl.h"
#include "tpms\tpms.h"
#include "afxdialogex.h"
#include <msclr\event.h>

using namespace myProjectionViewer;


// CProjectionControl dialog

IMPLEMENT_DYNAMIC(CProjectionControl, CWinFormsDialog<UserControl1>)


CProjectionControl::CProjectionControl(CWnd* pParent /*=NULL*/)
	:CWinFormsDialog<UserControl1>(CProjectionControl::IDD, pParent)
{
}

CProjectionControl::~CProjectionControl()
{
}

void CProjectionControl::DoDataExchange(CDataExchange* pDX)
{
//	CWinFormsDialog<UserControl1>::DoDataExchange(pDX);
	CDialog::DoDataExchange(pDX);
	DDX_ManagedControl(pDX, IDC_CTRL1, m_ctrl1);
}

BEGIN_MESSAGE_MAP(CProjectionControl, CWinFormsDialog<UserControl1>)
	ON_BN_CLICKED(IDOK, &CProjectionControl::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CProjectionControl::OnBnClickedCancel)
END_MESSAGE_MAP()


// CProjectionControl message handlers


void CProjectionControl::OnBnClickedOk()
	{        

        m_epsgCode = GetControl()->epsgCode;
        m_WKT = CString(GetControl()->strWKT);
        Name = CString(GetControl()->strName);
        ProjectionName = CString(GetControl()->ProjectionName);
        IsLocal = GetControl()->IsLocal;

		CWinFormsDialog::OnOK();
	}


void CProjectionControl::OnBnClickedCancel()
	{
	CWinFormsDialog::OnCancel();
	// TODO: Add your control notification handler code here
	}

void CProjectionControl::OnClick(System::Object^ sender, System::EventArgs^ e)
{
     OnBnClickedOk();
}
void CProjectionControl::OnCancel(System::Object^ sender, System::EventArgs^ e)
{
     OnBnClickedCancel();
}

BOOL CProjectionControl::OnInitDialog()
	{
	CWinFormsDialog<UserControl1>::OnInitDialog();
	// Hook up a method on the MFC side to a handler on the control1 side
	GetControl()->btnOk->Click += MAKE_DELEGATE( System::EventHandler, OnClick );

	GetControl()->btnCancel->Click += MAKE_DELEGATE( System::EventHandler, OnCancel);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
	}
