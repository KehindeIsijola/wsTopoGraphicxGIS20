// CorDialog.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "CorDialog.h"
#include "afxdialogex.h"
#include "tpms\tpms.h"


// CCorDialog dialog

IMPLEMENT_DYNAMIC(CCorDialog, CDialogEx)

CCorDialog::CCorDialog(CWnd* pParent /*=NULL*/)
	: CDialogEx(CCorDialog::IDD, pParent)
	, m_cvNEdit(_T(""))
	, m_cvEEdit(_T(""))
	, m_nvNEdit(_T(""))
	, m_nvEEdit(_T(""))
	, m_dNEdit(0)
	, m_dEEdit(0)
	, m_PIDEdit(_T("PointID"))
{

}

CCorDialog::~CCorDialog()
{
}

void CCorDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT5, m_cvNEditCtrl);
	DDX_Control(pDX, IDC_EDIT6, m_cvEEditCtrl);
	DDX_Control(pDX, IDC_EDIT7, m_nvNEditCtrl);
	DDX_Control(pDX, IDC_EDIT8, m_nvEEditCtrl);
	DDX_Control(pDX, IDC_EDIT9, m_dNEditCtrl);
	DDX_Control(pDX, IDC_EDIT10, m_dEEditCtrl);
	DDX_Control(pDX, IDC_EDIT1, m_PIDEditCtrl);

	DDX_Text(pDX, IDC_EDIT5, m_cvNEdit);
	DDX_Text(pDX, IDC_EDIT6, m_cvEEdit);
	DDX_Text(pDX, IDC_EDIT7, m_nvNEdit);
	DDX_Text(pDX, IDC_EDIT8, m_nvEEdit);
	DDX_Text(pDX, IDC_EDIT9, m_dNEdit);
	DDX_Text(pDX, IDC_EDIT10, m_dEEdit);
	DDX_Text(pDX, IDC_EDIT1, m_PIDEdit);
}


BEGIN_MESSAGE_MAP(CCorDialog, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT5, &CCorDialog::OnEnChangeEdit5)
	ON_EN_CHANGE(IDC_EDIT6, &CCorDialog::OnEnChangeEdit6)
	ON_EN_CHANGE(IDC_EDIT7, &CCorDialog::OnEnChangeEdit7)
	ON_EN_CHANGE(IDC_EDIT8, &CCorDialog::OnEnChangeEdit8)
	ON_EN_CHANGE(IDC_EDIT9, &CCorDialog::OnEnChangeEdit9)
	ON_EN_CHANGE(IDC_EDIT10, &CCorDialog::OnEnChangeEdit10)
	ON_EN_CHANGE(IDC_EDIT1, &CCorDialog::OnEnChangeEdit1)
END_MESSAGE_MAP()


// CCorDialog message handlers


void CCorDialog::OnEnChangeEdit5()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();
	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit6()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit7()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();
	m_dNEdit =  s2d(m_nvNEdit) - s2d(m_cvNEdit);
	UpdateData(0);
	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit8()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();
	m_dEEdit = s2d(m_nvEEdit) - s2d(m_cvEEdit);
	UpdateData(0);

	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit9()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit10()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CCorDialog::OnEnChangeEdit1()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData();

	// TODO:  Add your control notification handler code here
}
