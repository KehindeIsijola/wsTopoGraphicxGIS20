// GeoReferenceDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "GeoReferenceDlg.h"
#include "tpms\tpms.h"
#include "afxdialogex.h"
#include <msclr\event.h>

using namespace GeoReference;

// CGeoReferenceDlg dialog

IMPLEMENT_DYNAMIC(CGeoReferenceDlg, CWinFormsDialog<UserControl2>)

CGeoReferenceDlg::CGeoReferenceDlg(CWnd* pParent /*=NULL*/)
	:CWinFormsDialog<UserControl2>(CGeoReferenceDlg::IDD, pParent)
{

}

CGeoReferenceDlg::~CGeoReferenceDlg()
{
}

void CGeoReferenceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_ManagedControl(pDX, IDC_CTRL2, m_ctrl2);
}


BEGIN_MESSAGE_MAP(CGeoReferenceDlg, CWinFormsDialog<UserControl2>)
	ON_BN_CLICKED(IDOK, &CGeoReferenceDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CGeoReferenceDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CGeoReferenceDlg message handlers
BOOL CGeoReferenceDlg::OnInitDialog()
	{
	CWinFormsDialog<UserControl2>::OnInitDialog();
	// Hook up a method on the MFC side to a handler on the control1 side
	GetControl()->btnOk->Click += MAKE_DELEGATE( System::EventHandler, OnClick );

	GetControl()->btnCancel->Click += MAKE_DELEGATE( System::EventHandler, OnCancel);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
	}

void CGeoReferenceDlg::OnClick(System::Object^ sender, System::EventArgs^ e)
{
     OnBnClickedOk();
}
void CGeoReferenceDlg::OnCancel(System::Object^ sender, System::EventArgs^ e)
{
     OnBnClickedCancel();
}
void CGeoReferenceDlg::OnBnClickedOk()
	{        

		CWinFormsDialog::OnOK();
	}
void CGeoReferenceDlg::OnBnClickedCancel()
	{
	CWinFormsDialog::OnCancel();
    }
