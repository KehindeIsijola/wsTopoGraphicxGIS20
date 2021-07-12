// SysData.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "..\TopoGraphicxGIS.h"
#include "SysData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSysData property page

IMPLEMENT_DYNCREATE(CSysData, CPropertyPage)

CSysData::CSysData() : CPropertyPage(CSysData::IDD)
{
	m_AnnPageNo = _T("");
	m_AnnDocName = _T("");
	m_AnnLowerLine = _T("");
	m_AnnUpperLine = _T("");
	//{{AFX_DATA_INIT(CSysData)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CSysData::~CSysData()
{
}

void CSysData::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSysData)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSysData, CPropertyPage)
	//{{AFX_MSG_MAP(CSysData)
	ON_BN_CLICKED(IDC_ANN_PAGENO, OnButtonPageNo)
	ON_BN_CLICKED(IDC_ANN_DOCUMENT, OnButtonDocName)
	ON_BN_CLICKED(IDC_ANN_ULINE, OnButtonULine)
	ON_BN_CLICKED(IDC_ANN_LLINE, OnButtonLLine)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CSysData::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSysData message handlers
void CSysData::OnButtonULine() 
{
	m_AnnUpperLine = m_AnnUpperLine == "" ?  _T("UpperLine") : _T("");
}

void CSysData::OnButtonLLine() 
{
	m_AnnLowerLine = m_AnnLowerLine == "" ?  _T("LowerLine") : _T("");
}

void CSysData::OnButtonPageNo() 
{
	m_AnnPageNo = m_AnnPageNo == "" ?  _T("PageNo") : _T("");
}

void CSysData::OnButtonDocName() 
{
	m_AnnDocName = m_AnnDocName == "" ?  _T("DocName") : _T("");
}

BOOL CSysData::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	CheckDlgButton(IDC_ANN_PAGENO, m_AnnPageNo != _T(""));
	CheckDlgButton(IDC_ANN_DOCUMENT, m_AnnDocName != _T(""));
	CheckDlgButton(IDC_ANN_ULINE, m_AnnUpperLine != _T(""));
	CheckDlgButton(IDC_ANN_LLINE, m_AnnLowerLine != _T(""));
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CSysData::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_afx_project_details.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
	// TODO: Add your control notification handler code here
}
