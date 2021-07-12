// TableWidths.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "resource.hm"
#include "TableWidths.h"
#include "..\TopoGraphicxGIS.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTableWidths dialog
static DWORD helpArray[] = {
	IDC_SLIDER1, HIDC_SLIDER1,
	IDC_SLIDER2, HIDC_SLIDER2,
	IDC_SLIDER3, HIDC_SLIDER3,
	IDC_SLIDER4, HIDC_SLIDER4,
	IDC_SLIDER5, HIDC_SLIDER5,
	IDC_SLIDER6, HIDC_SLIDER6,
	IDC_SLIDER7, HIDC_SLIDER7,
	IDC_SLIDER8, HIDC_SLIDER8,
	IDC_SLIDER9, HIDC_SLIDER9,
	IDC_SLIDER10, HIDC_SLIDER10,
	IDC_SLIDER11, HIDC_SLIDER11,
	IDC_SLIDER12, HIDC_SLIDER12,
	IDC_SLIDER13, HIDC_SLIDER13,
	IDC_SLIDER14, HIDC_SLIDER14,
	IDC_SLIDER15, HIDC_SLIDER15,
							0,0
							};


CTableWidths::CTableWidths(CStringArray& strArray, CWordArray& dwArray, CWnd* pParent)   // standard constructor
	: CDialog(CTableWidths::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTableWidths)
	m_sld1 = 0;
	m_sld10 = 0;
	m_sld11 = 0;
	m_sld12 = 0;
	m_sld13 = 0;
	m_sld14 = 0;
	m_sld15 = 0;
	m_sld2 = 0;
	m_sld3 = 0;
	m_sld4 = 0;
	m_sld5 = 0;
	m_sld6 = 0;
	m_sld8 = 0;
	m_sld9 = 0;
	//}}AFX_DATA_INIT
	m_SldCaption.SetSize(15);// slider captions
	m_SldWidths.SetSize(15);// slider widths
	int nArray = strArray.GetSize();// actual number of sliders

	for(int i = 0; i < 15; i++)
	{
		if(i < nArray)
		{
		m_SldCaption.SetAt(i, strArray.ElementAt(i));
		m_SldWidths.SetAt(i, dwArray.ElementAt(i));
		}
		else
		{
			m_SldWidths.SetAt(i, 0);
			m_SldCaption.SetAt(i, _T(""));
		}

	}
}


void CTableWidths::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTableWidths)
	DDX_Control(pDX, IDC_SLIDER9, m_sld9Ctrl);
	DDX_Control(pDX, IDC_SLIDER8, m_sld8Ctrl);
	DDX_Control(pDX, IDC_SLIDER7, m_sld7Ctrl);
	DDX_Control(pDX, IDC_SLIDER6, m_sld6Ctrl);
	DDX_Control(pDX, IDC_SLIDER5, m_sld5Ctrl);
	DDX_Control(pDX, IDC_SLIDER4, m_sld4Ctrl);
	DDX_Control(pDX, IDC_SLIDER3, m_sld3Ctrl);
	DDX_Control(pDX, IDC_SLIDER2, m_sld2Ctrl);
	DDX_Control(pDX, IDC_SLIDER15, m_sld15Ctrl);
	DDX_Control(pDX, IDC_SLIDER14, m_sld14Ctrl);
	DDX_Control(pDX, IDC_SLIDER13, m_sld13Ctrl);
	DDX_Control(pDX, IDC_SLIDER12, m_sld12Ctrl);
	DDX_Control(pDX, IDC_SLIDER11, m_sld11Ctrl);
	DDX_Control(pDX, IDC_SLIDER10, m_sld10Ctrl);
	DDX_Control(pDX, IDC_SLIDER1, m_sld1Ctrl);
	DDX_Slider(pDX, IDC_SLIDER1, m_sld1);
	DDX_Slider(pDX, IDC_SLIDER10, m_sld10);
	DDX_Slider(pDX, IDC_SLIDER11, m_sld11);
	DDX_Slider(pDX, IDC_SLIDER12, m_sld12);
	DDX_Slider(pDX, IDC_SLIDER13, m_sld13);
	DDX_Slider(pDX, IDC_SLIDER14, m_sld14);
	DDX_Slider(pDX, IDC_SLIDER15, m_sld15);
	DDX_Slider(pDX, IDC_SLIDER2, m_sld2);
	DDX_Slider(pDX, IDC_SLIDER3, m_sld3);
	DDX_Slider(pDX, IDC_SLIDER4, m_sld4);
	DDX_Slider(pDX, IDC_SLIDER5, m_sld5);
	DDX_Slider(pDX, IDC_SLIDER6, m_sld6);
	DDX_Slider(pDX, IDC_SLIDER8, m_sld8);
	DDX_Slider(pDX, IDC_SLIDER9, m_sld9);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTableWidths, CDialog)
	//{{AFX_MSG_MAP(CTableWidths)
	ON_WM_HELPINFO()
	ON_WM_CONTEXTMENU()
	//}}AFX_MSG_MAP
	ON_NOTIFY_RANGE(NM_RELEASEDCAPTURE, IDC_SLIDER1, IDC_SLIDER15, OnThumbTrack)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTableWidths message handlers

void CTableWidths::OnThumbTrack( UINT nID, NMHDR * pNotifyStruct, LRESULT * result )
{
    int nButton = nID - IDC_SLIDER1;
    ASSERT( nButton >= 0 && nButton < 15 );
	m_SldWidths[nButton] = ((CSliderCtrl*)GetDlgItem(nID))->GetPos();
}

BOOL CTableWidths::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
// set pos, range, and captions
    int nButton;// = nID - IDC_SLIDER1;
	int range;
	for(UINT nID = IDC_SLIDER1; nID <= IDC_SLIDER15; nID++)
	{    
		nButton = nID - IDC_SLIDER1;
		range = m_SldCaption[nButton].GetLength()*400;
		((CSliderCtrl*)GetDlgItem(nID))->SetRange(0 ,range,1);
		((CSliderCtrl*)GetDlgItem(nID))->SetPos(m_SldWidths[nButton]);
		((CSliderCtrl*)GetDlgItem(IDC_STATIC_1 + nButton))->SetWindowText(m_SldCaption[nButton]);

		if(m_SldCaption[nButton] == _T(""))
				((CSliderCtrl*)GetDlgItem(nID))->ShowWindow(SW_HIDE);
	}
	CString str;
	str.Format(IDS_SET_COLUMNS);
	CDialog::SetWindowText(str);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CTableWidths::OnHelpInfo(HELPINFO* pHelpInfo) 
{
	// TODO: Add your message handler code here and/or call default
	
if (pHelpInfo->iContextType == HELPINFO_WINDOW)
	{
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
		s.Append(_T("::/FormWidth.txt"));

		return ::HtmlHelp((HWND)pHelpInfo->hItemHandle, s,
		HH_TP_HELP_WM_HELP,(DWORD)(LPVOID)helpArray) 
		!= NULL;
	}
	return 0;
}

void CTableWidths::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/FormWidth.txt"));
	::HtmlHelp(	pWnd->GetSafeHwnd(), s, HH_TP_HELP_CONTEXTMENU,
	(DWORD)(LPVOID)helpArray);
	
}
