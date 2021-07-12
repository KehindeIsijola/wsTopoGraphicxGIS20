// PrintingColumns.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "resource.hm"
#include "tpms.h"
#include "PrintingColumns.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static DWORD helpArray[] = {
	IDC_COLTOPRINT1, HIDC_COLTOPRINT1,
	IDC_COLTOPRINT10, HIDC_COLTOPRINT10,
	IDC_COLTOPRINT11, HIDC_COLTOPRINT11,
	IDC_COLTOPRINT12, HIDC_COLTOPRINT12,
	IDC_COLTOPRINT13, HIDC_COLTOPRINT13,
	IDC_COLTOPRINT14, HIDC_COLTOPRINT14,
	IDC_COLTOPRINT15, HIDC_COLTOPRINT15,
	IDC_COLTOPRINT2, HIDC_COLTOPRINT2,
	IDC_COLTOPRINT3, HIDC_COLTOPRINT3,
	IDC_COLTOPRINT4, HIDC_COLTOPRINT4,
	IDC_COLTOPRINT5, HIDC_COLTOPRINT5,
	IDC_COLTOPRINT6, HIDC_COLTOPRINT6,
	IDC_COLTOPRINT7, HIDC_COLTOPRINT7,
	IDC_COLTOPRINT8, HIDC_COLTOPRINT8,
	IDC_COLTOPRINT9, HIDC_COLTOPRINT9,
	0,0
							};

/////////////////////////////////////////////////////////////////////////////
// CPrintingColumns dialog


CPrintingColumns::CPrintingColumns(CStringArray& Captions, CWordArray& ColSel, CWnd* pParent /*=NULL*/)
	: CDialog(CPrintingColumns::IDD, pParent)
{
//	RowsPerPage = 40;
	//{{AFX_DATA_INIT(CPrintingColumns)
	m_RowsPerPage = _T("");
	m_EditGap = 0;
	m_EditLeft = 0;
	m_EditTop = 0;
	//}}AFX_DATA_INIT
	m_Captions.SetSize(15);// slider captions
	m_colsels.SetSize(15);// check state
	m_nCols = Captions.GetSize();// actual number of columns

	for(int i = 0; i < 15; i++)
	{
		if(i < m_nCols)
		{
		m_Captions[i] = Captions[i];
		m_colsels[i] = ColSel[i] == 0 ? FALSE : TRUE;
		}
		else
		{
			m_colsels[i] = FALSE;
			m_Captions[i] = _T("");
		}

	}
}


void CPrintingColumns::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPrintingColumns)
	DDX_Control(pDX, IDC_STATIC_TOP, m_StaTop);
	DDX_Control(pDX, IDC_STATIC_PF, m_StaPrintingFormatCtrl);
	DDX_Control(pDX, IDC_STATIC_NCHARS, m_StaNchars);
	DDX_Control(pDX, IDC_STATIC_LEFT, m_StaLeft);
	DDX_Control(pDX, IDC_STATIC_GAP, m_StaGap);
	DDX_Control(pDX, IDC_EDIT_LEFT, m_EditLeftCtrl);
	DDX_Control(pDX, IDC_EDIT_GAP, m_EditGapCtrl);
	DDX_Control(pDX, IDC_EDIT_RPP, m_EditRowsPerPageCtrl);
	DDX_Control(pDX, IDC_STATIC_RPP, m_StaRowsPerPage);
	DDX_Text(pDX, IDC_EDIT_RPP, m_RowsPerPage);
	DDX_Text(pDX, IDC_EDIT_GAP, m_EditGap);
	DDV_MinMaxInt(pDX, m_EditGap, 1, 10);
	DDX_Text(pDX, IDC_EDIT_LEFT, m_EditLeft);
	DDV_MinMaxInt(pDX, m_EditLeft, 1, 40);
	DDX_Text(pDX, IDC_EDIT_TOP, m_EditTop);
	DDV_MinMaxInt(pDX, m_EditTop, 1, 40);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPrintingColumns, CDialog)
	//{{AFX_MSG_MAP(CPrintingColumns)
	ON_WM_CONTEXTMENU()
	ON_WM_HELPINFO()
	ON_EN_CHANGE(IDC_EDIT_RPP, OnChangeEditRpp)
	ON_EN_CHANGE(IDC_EDIT_GAP, OnChangeEditGap)
	ON_EN_CHANGE(IDC_EDIT_LEFT, OnChangeEditLeft)
	ON_EN_CHANGE(IDC_EDIT_TOP, OnChangeEditTop)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonPhelp)
	//}}AFX_MSG_MAP
ON_CONTROL_RANGE( BN_CLICKED, IDC_COLTOPRINT1, IDC_COLTOPRINT15, OnButtonClicked)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPrintingColumns message handlers
void CPrintingColumns::OnButtonClicked( UINT nID )
{
    int nButton = nID - IDC_COLTOPRINT1;
    ASSERT( nButton >= 0 && nButton < m_nCols );
	m_colsels[nButton] = !m_colsels[nButton]; 
}


BOOL CPrintingColumns::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
// set captions
    int nButton;
	for(UINT nID = IDC_COLTOPRINT1; nID <= IDC_COLTOPRINT15; nID++)
	{    
		nButton = nID - IDC_COLTOPRINT1;
		((CButton*)GetDlgItem(nID))->SetWindowText(m_Captions[nButton]);
		CheckDlgButton(nID, m_colsels[nButton]);
		if(m_Captions[nButton] == _T(""))
				((CButton*)GetDlgItem(nID))->ShowWindow(SW_HIDE);
	}

	CString str;
	str.LoadString(IDS_ROWSPERPAGE);
	m_StaRowsPerPage.SetWindowText(str);
	str.LoadString(IDS_FROMLEFT);
	m_StaLeft.SetWindowText(str);
	str.LoadString(IDS_FROMTOP);
	m_StaTop.SetWindowText(str);
	str.LoadString(IDS_PRINTING_FORMAT);
	m_StaPrintingFormatCtrl.SetWindowText(str);
	str.LoadString(IDS_NUMBEROFCHARS);
	m_StaNchars.SetWindowText(str);
	str.LoadString(IDS_BETWEENCOLS);
	m_StaGap.SetWindowText(str);
	m_RowsPerPage.Format(_T("%d"),RowsPerPage);
	m_EditTop = Top;
	m_EditLeft = Left;
	m_EditGap = Gap;
	RowsToPrint = RowsPerPage;
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPrintingColumns::OnContextMenu(CWnd* pWnd, CPoint point) 
{
			CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/FormPrint.txt";
	::HtmlHelp(	pWnd->GetSafeHwnd(), s,	HH_TP_HELP_CONTEXTMENU,	(DWORD)(LPVOID)helpArray);
	
}

BOOL CPrintingColumns::OnHelpInfo(HELPINFO* pHelpInfo) 
{
if (pHelpInfo->iContextType == HELPINFO_WINDOW)
	{
			CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/FormPrint.txt";

	return ::HtmlHelp((HWND)pHelpInfo->hItemHandle, s,	HH_TP_HELP_WM_HELP,	(DWORD)(LPVOID)helpArray) 
		!= NULL;
}
	
	return CDialog::OnHelpInfo(pHelpInfo);
}

void CPrintingColumns::OnChangeEditRpp() 
{
	
	UpdateData();
	RowsPerPage = s2i(m_RowsPerPage);
	// TODO: Add your control notification handler code here
	
}

void CPrintingColumns::OnChangeEditGap() 
{
	UpdateData();
	Gap = m_EditGap;
	// TODO: Add your control notification handler code here
	
}

void CPrintingColumns::OnChangeEditLeft() 
{
	UpdateData();
	Left = m_EditLeft;
	// TODO: Add your control notification handler code here
	
}

void CPrintingColumns::OnChangeEditTop() 
{
	UpdateData();
	Top = m_EditTop;
	// TODO: Add your control notification handler code here
	
}

void CPrintingColumns::OnButtonPhelp() 
{
//	CString s = (CString)(GetParentOwner()->m_pWnd->helpLocation) + "/hid_settings_selectprintcols.htm";
//	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);

			CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/hid_settings_selectprintcols.htm";
	::HtmlHelp(	NULL, s,	HH_TP_HELP_CONTEXTMENU,	(DWORD)(LPVOID)helpArray);
	
}
