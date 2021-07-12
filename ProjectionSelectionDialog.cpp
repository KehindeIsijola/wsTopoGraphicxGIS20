// ProjectionSelectionDialog.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ProjectionSelectionDialog.h"
#include "afxdialogex.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;


// CProjectionSelectionDialog dialog

IMPLEMENT_DYNAMIC(CProjectionSelectionDialog, CDialogEx)

CProjectionSelectionDialog::CProjectionSelectionDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_PROJECTION_SELECTION, pParent)
	, m_strCoordSystem(_T(""))
{

}

CProjectionSelectionDialog::~CProjectionSelectionDialog()
{
}

void CProjectionSelectionDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_COORD_SYSTEMS, m_editCoordSystem);
	DDX_Text(pDX, IDC_EDIT_COORD_SYSTEMS, m_strCoordSystem);
	DDX_Control(pDX, IDC_TREE_PROJSEL, m_treeProjectionCtrl);
	DDX_Control(pDX, IDC_MAP_CSD, m_mapcs);
	DDX_Control(pDX, IDC_EDIT_CSD, m_editcs_ctrl);
}


BEGIN_MESSAGE_MAP(CProjectionSelectionDialog, CDialogEx)
END_MESSAGE_MAP()


// CProjectionSelectionDialog message handlers


BOOL CProjectionSelectionDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


BOOL CProjectionSelectionDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	return CDialogEx::OnNotify(wParam, lParam, pResult);
}

//.cpp file code:


bool CProjectionSelectionDialog::Initialize()
{
	String ^path = Path::GetDirectoryName(Environment::CurrentDirectory/*Application->ExecutablePath)*/ + R"(\Projections\)");
	if (!Directory::Exists(path))
	{
		MessageBox::Show("EPSG Reference folder isn't found: " + path + Environment::NewLine + "Application is closing...");
		return false;
	}

	array<String^> ^files = Directory::GetFiles(path, "*.db3");
	if (files->Length != 1)
	{
		MessageBox::Show("A single EPSG database is expected. " + files->Length.ToString() + " databases are found." + Environment::NewLine + "Path : " + path + Environment::NewLine + "Application is closing...");
		return false;
	}
	else
	{
		//projectionTreeView1->Initialize(files[0], nullptr);
		int gcsCount, pcsCount;
		//projectionTreeView1.RefreshList(gcsCount, pcsCount);
		//UpdateStatusBar(gcsCount, pcsCount);
	}

	//m_mapcs::LoadStateFromExeName(Application->ExecutablePath);
	return true;
}
