// ExternalTools.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ExternalTools.h"
#include "afxdialogex.h"


// CExternalTools dialog

IMPLEMENT_DYNAMIC(CExternalTools, CDialogEx)

CExternalTools::CExternalTools(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_EXTTOOLS, pParent)
	, m_editArgs(_T(""))
	, m_editTitle(_T(""))
	, m_editFile(_T(""))
	, m_editFolder(_T(""))
	, m_CVLMenu(_T(""))
	, m_bchkClose(FALSE)
{
	m_RegEntries = _T("");
	m_RegEntriesFolder = _T("");
}

CExternalTools::~CExternalTools()
{
}

void CExternalTools::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ARGS, m_editArgsCtrl);
	DDX_Text(pDX, IDC_EDIT_ARGS, m_editArgs);
	DDX_Control(pDX, IDC_EDIT_TITLE, m_editTitleCtrl);
	DDX_Text(pDX, IDC_EDIT_TITLE, m_editTitle);
	DDX_Control(pDX, IDC_MFCEDITBROWSEFL, m_editFileCtrl);
	DDX_Text(pDX, IDC_MFCEDITBROWSEFL, m_editFile);
	DDX_Control(pDX, IDC_MFCEDITBROWSEFOL, m_editFolderCtrl);
	DDX_Text(pDX, IDC_MFCEDITBROWSEFOL, m_editFolder);
	DDX_Control(pDX, IDC_MFCVSLISTBOX_MENU, m_CVLMenuCtrl);
	DDX_Text(pDX, IDC_MFCVSLISTBOX_MENU, m_CVLMenu);
	DDX_Control(pDX, IDC_CHK_CLOSE, m_chkCloseCtrl);
	DDX_Check(pDX, IDC_CHK_CLOSE, m_bchkClose);
}


BEGIN_MESSAGE_MAP(CExternalTools, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADD, &CExternalTools::OnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CExternalTools::OnClickedBtnDelete)
	ON_BN_CLICKED(IDOK, &CExternalTools::OnBnClickedOk)
END_MESSAGE_MAP()


// CExternalTools message handlers



void CExternalTools::OnClickedBtnDelete()
{
	//int nSel = m_CVLMenuCtrl.GetSelItem();
	m_CVLMenuCtrl.RemoveItem(m_CVLMenuCtrl.GetSelItem());

}
void CExternalTools::OnClickedBtnAdd()
{
	int nSel = m_CVLMenuCtrl.GetSelItem();
	if (m_editFolder.IsEmpty())
		return;
	if (m_editFile.IsEmpty())
		return;
	if (m_editTitle.IsEmpty())
		return;

	if (nSel == m_CVLMenuCtrl.GetCount()) // New item
	{
		nSel = m_CVLMenuCtrl.AddItem(m_editFile);
		m_CVLMenuCtrl.SelectItem(nSel);
	}
	m_RegFolder[nSel] = m_editFolder;
	m_strTitles[nSel] = m_editTitle;

}

void CExternalTools::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	m_RegEntries = _T("");
	m_RegEntriesFolder = _T("");
	m_editTitle = _T("");

	int i = 0;
	for (i = 0; i < m_CVLMenuCtrl.GetCount(); i++)
	{
		m_RegEntries += m_CVLMenuCtrl.GetItemText(i) + _T(",");
	}

	for (i = 0; i < m_RegFolder.GetCount(); i++)
	{
		m_RegEntriesFolder += m_RegFolder[i] + _T(",");
	}

	for (i = 0; i < m_strTitles.GetCount(); i++)
	{
		m_editTitle += m_strTitles[i] + _T(",");
	}

	theApp.WriteString(_T("ExternalTools"), m_RegEntries);
	theApp.WriteString(_T("ExternalToolsFolder"), m_RegEntriesFolder);
	theApp.WriteString(_T("ExternalToolsTitles"), m_editTitle);

	CDialogEx::OnOK();
}


BOOL CExternalTools::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_RegEntries = theApp.GetString(_T("ExternalTools"));
	m_RegEntriesFolder = theApp.GetString(_T("ExternalToolsFolder"));
	m_editTitle = theApp.GetString(_T("ExternalToolsTitles"));
	int curPos = 0;

	CString resToken = m_RegEntries.Tokenize(_T(", "), curPos);
	m_editTitle = resToken;
	while (resToken != _T(""))
	{
		m_CVLMenuCtrl.AddItem(resToken);
		resToken = m_RegEntries.Tokenize(_T(" "), curPos);
	};
	curPos = 0;
	resToken = m_RegEntriesFolder.Tokenize(_T(", "), curPos);
	m_editFolder = resToken;
	while (resToken != _T(""))
	{
		m_RegFolder.Add(resToken);
		resToken = m_RegEntriesFolder.Tokenize(_T("% #"), curPos);
	};
	curPos = 0;
	resToken = m_editTitle.Tokenize(_T(", "), curPos);
	while (resToken != _T(""))
	{
		m_strTitles.Add(resToken);
		resToken = m_editTitle.Tokenize(_T("% #"), curPos);
	};
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}





