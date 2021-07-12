// MoveTableItems.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "MoveTableItems.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMoveTableItems dialog


CMoveTableItems::CMoveTableItems(CWnd* pParent /*=NULL*/)
	: CDialog(CMoveTableItems::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMoveTableItems)
	m_RowFro = 0;
	m_RowEnd = 0;
	m_MoveRowTo = 0;
	//}}AFX_DATA_INIT
}


void CMoveTableItems::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMoveTableItems)
	DDX_Control(pDX, IDC_STATIC_REND, m_staERow);
	DDX_Control(pDX, IDC_EDIT_ROW_END, m_RowEndCtrl);
	DDX_Control(pDX, IDC_STATIC_TROW, m_staTRow);
	DDX_Control(pDX, IDC_STATIC_FROW, m_staFRow);
	DDX_Control(pDX, IDC_EDIT_ROW_TO, m_RowToCtrl);
	DDX_Control(pDX, IDC_EDIT_ROW_FRO, m_RowFroCtrl);
	DDX_Text(pDX, IDC_EDIT_ROW_FRO, m_RowFro);
	DDV_MinMaxLong(pDX, m_RowFro, 0, 999999);
	DDX_Text(pDX, IDC_EDIT_ROW_END, m_RowEnd);
	DDV_MinMaxLong(pDX, m_RowEnd, 0, 99999);
	DDX_Text(pDX, IDC_EDIT_ROW_TO, m_MoveRowTo);
	DDV_MinMaxLong(pDX, m_MoveRowTo, 0, 99999);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMoveTableItems, CDialog)
	//{{AFX_MSG_MAP(CMoveTableItems)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	ON_EN_CHANGE(IDC_EDIT_ROW_END, OnChangeEditRowEnd)
	ON_EN_CHANGE(IDC_EDIT_ROW_FRO, OnChangeEditRowFro)
	ON_EN_CHANGE(IDC_EDIT_ROW_TO, OnChangeEditRowTo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMoveTableItems message handlers

BOOL CMoveTableItems::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CString str;
	
	str.LoadString(IDS_STARROW);
	m_staFRow.SetWindowText(str);
	str.LoadString(IDS_TOROW);//to row
	m_staTRow.SetWindowText(str);
	str.LoadString(IDS_ENDROW);//end row
	m_staERow.SetWindowText(str);
	
	str.LoadString(IDS_FROM);
	GetDlgItem (IDC_STATIC_FROM)->SetWindowText(str);
	str.LoadString(IDS_TO);
	GetDlgItem(IDC_STATIC_TO)->SetWindowText(str);
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMoveTableItems::OnButtonHelp() 
{
	::HtmlHelp(NULL, 	
		_T("Help\\TopoGraphicxGIS.chm::/afx_movingrows.htm"),
		HH_DISPLAY_TOPIC,
		0);
	
}

void CMoveTableItems::OnChangeEditRowEnd() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CMoveTableItems::OnChangeEditRowFro() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}

void CMoveTableItems::OnChangeEditRowTo() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}
