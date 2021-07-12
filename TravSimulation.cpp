// TravSimulation.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "TravSimulation.h"

#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

// CTravSimulation dialog

IMPLEMENT_DYNAMIC(CTravSimulation, CDialog)

CTravSimulation::CTravSimulation(CWnd* pParent /*=NULL*/)
	: CDialog(CTravSimulation::IDD, pParent)
	, m_yeps(0)
	, m_xeps(0)
	, m_aeps(0)
{

}

CTravSimulation::~CTravSimulation()
{
}

void CTravSimulation::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_YPS, m_yepsCtrl);
	DDX_Control(pDX, IDC_EDIT_XPS, m_xepsCtrl);
	DDX_Control(pDX, IDC_EDIT_AEPS, m_aepsCtrl);
	DDX_Text(pDX, IDC_EDIT_YPS, m_yeps);
	DDX_Text(pDX, IDC_EDIT_XPS, m_xeps);
	DDX_Text(pDX, IDC_EDIT_AEPS, m_aeps);
}


BEGIN_MESSAGE_MAP(CTravSimulation, CDialog)
	ON_EN_CHANGE(IDC_EDIT_YPS, &CTravSimulation::OnEnChangeEditYps)
	ON_EN_CHANGE(IDC_EDIT_XPS, &CTravSimulation::OnEnChangeEditXps)
	ON_EN_CHANGE(IDC_EDIT_AEPS, &CTravSimulation::OnEnChangeEditAeps)
END_MESSAGE_MAP()


// CTravSimulation message handlers

void CTravSimulation::OnEnChangeEditYps()
{
	UpdateData();
	// TODO:  Add your control notification handler code here
}

void CTravSimulation::OnEnChangeEditXps()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}

void CTravSimulation::OnEnChangeEditAeps()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}
