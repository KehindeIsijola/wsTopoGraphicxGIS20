// LoopProperty.cpp : implementation file
//

#include "stdafx.h"
#include "..\tpms\resource.h"
#include "Resource.h"
#include "LoopProperty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "..\UserDefines.h"

/////////////////////////////////////////////////////////////////////////////
// CLoopProperty dialog


CLoopProperty::CLoopProperty(CWnd* pParent /*=NULL*/)
	: CDialog(CLoopProperty::IDD, pParent)
{
	
	Create(IDD, pParent);
	m_pParent = pParent;

	//{{AFX_DATA_INIT(CLoopProperty)
	m_AzimEPS = _T("0");
	m_AzimError = _T("0");
	m_CPOne = _T("");
	m_CPTwo = _T("");
	m_BlockString = _T("");
	m_CurrentLoop = 0;
	m_nLoop = 0;
	m_LinearError = 0;
	m_nStations = 0;
	m_SPOne = _T("");
	m_SPTwo = _T("");
	m_xError = _T("");
	m_yError = _T("");
	//}}AFX_DATA_INIT
}


void CLoopProperty::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLoopProperty)
	DDX_Control(pDX, IDC_X_ERROR, m_xErrorCtrl);
	DDX_Control(pDX, IDC_Y_ERROR, m_yErrorCtrl);
	DDX_Control(pDX, IDC_STARTING_POINT2, m_SPTwoCtrl);
	DDX_Control(pDX, IDC_STARTING_POINT1, m_SPOneCtrl);
	DDX_Control(pDX, IDC_NSTATIONS, m_nStationsCtrl);
	DDX_Control(pDX, IDC_LINE_ERROR, m_LinearErrorCtrl);
	DDX_Control(pDX, IDC_EDIT_LOOPS, m_nLoopCtrl);
	DDX_Control(pDX, IDC_EDIT_CURLOOP, m_CurrentLoopCtrl);
	DDX_Control(pDX, IDC_EDIT_BLOCKSTRINGS, m_BlockStringCtrl);
	DDX_Control(pDX, IDC_CLOSE_POINT2, m_CPTwoCtrl);
	DDX_Control(pDX, IDC_CLOSE_POINT1, m_CPOneCtrl);
	DDX_Control(pDX, IDC_AZIMUTH_ERROR, m_AzimErrorCtrl);
	DDX_Control(pDX, IDC_AZIMERROR_PS, m_AzimEPSCtrl);
	DDX_Text(pDX, IDC_AZIMERROR_PS, m_AzimEPS);
	DDX_Text(pDX, IDC_AZIMUTH_ERROR, m_AzimError);
	DDX_Text(pDX, IDC_CLOSE_POINT1, m_CPOne);
	DDX_Text(pDX, IDC_CLOSE_POINT2, m_CPTwo);
	DDX_Text(pDX, IDC_EDIT_BLOCKSTRINGS, m_BlockString);
	DDX_Text(pDX, IDC_EDIT_CURLOOP, m_CurrentLoop);
	DDX_Text(pDX, IDC_EDIT_LOOPS, m_nLoop);
	DDX_Text(pDX, IDC_LINE_ERROR, m_LinearError);
	DDX_Text(pDX, IDC_NSTATIONS, m_nStations);
	DDX_Text(pDX, IDC_STARTING_POINT1, m_SPOne);
	DDX_Text(pDX, IDC_STARTING_POINT2, m_SPTwo);
	DDX_Text(pDX, IDC_X_ERROR, m_xError);
	DDX_Text(pDX, IDC_Y_ERROR, m_yError);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CLoopProperty, CDialog)
	//{{AFX_MSG_MAP(CLoopProperty)
	ON_COMMAND(ID_CONTEXT_HELP, OnContextHelp)
	ON_EN_UPDATE(IDC_EDIT_CURLOOP, OnUpdateEditCloop)
	ON_EN_UPDATE(IDC_EDIT_BLOCKSTRINGS, OnUpdateEditBlockstring)
	ON_EN_UPDATE(IDC_CLOSE_POINT2, OnUpdateClosingPoint2)
	ON_EN_UPDATE(IDC_CLOSE_POINT1, OnUpdateClosingPoint1)
	ON_EN_UPDATE(IDC_AZIMUTH_ERROR, OnUpdateAzimuthError)
	ON_EN_UPDATE(IDC_AZIMERROR_PS, OnUpdateAzierrorPs)
	ON_EN_UPDATE(IDC_EDIT_LOOPS, OnUpdateEditLoop)
	ON_EN_UPDATE(IDC_LINE_ERROR, OnUpdateLinearError)
	ON_EN_UPDATE(IDC_NSTATIONS, OnUpdateNumberStations)
	ON_EN_UPDATE(IDC_STARTING_POINT1, OnUpdateStartingPoint1)
	ON_EN_UPDATE(IDC_STARTING_POINT2, OnUpdateStartingPoint2)
	ON_EN_UPDATE(IDC_X_ERROR, OnUpdateXerror)
	ON_EN_UPDATE(IDC_Y_ERROR, OnUpdateYerror)
	ON_WM_HELPINFO()
	ON_WM_RBUTTONDOWN()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BUTTON_TP, OnButtonTp)
	ON_WM_SHOWWINDOW()
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLoopProperty message handlers

void CLoopProperty::OnContextHelp() 
{
	OnButtonTp();	
}

void CLoopProperty::OnUpdateEditCloop() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateEditBlockstring() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateClosingPoint2() 
{
	UpdateData();// update m_CPTwo
	int c, l;
	l = m_CPTwo.GetLength() - 2;
	c = m_CPTwo.Find('\r', l);
	if(c != -1)
	{
		m_pParent->SendMessage(WM_USER_GET_COORDS2);
		return;// it is a carriage return
	}
	
}

void CLoopProperty::OnUpdateClosingPoint1() 
{
	int c, l;
	UpdateData();//update m_CPOne
	l = m_CPOne.GetLength() - 2;
	c = m_CPOne.Find('\r', l);
	if(c != -1)
	{
		m_pParent->SendMessage(WM_USER_GET_COORDS1);
		return;//it is a carriage return
	}
	
}

void CLoopProperty::OnUpdateAzimuthError() 
{
	UpdateData();	
	
	
}

void CLoopProperty::OnUpdateAzierrorPs() 
{
	UpdateData();	
	
	
}

void CLoopProperty::OnUpdateEditLoop() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateLinearError() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateNumberStations() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateStartingPoint1() 
{
	UpdateData();// update m_SPOne
	
}

void CLoopProperty::OnUpdateStartingPoint2() 
{
	UpdateData();// update m_SPTwo
	
}

void CLoopProperty::OnUpdateXerror() 
{
	UpdateData();	
	
}

void CLoopProperty::OnUpdateYerror() 
{
	UpdateData();	
	
}

BOOL CLoopProperty::OnHelpInfo(HELPINFO* pHelpInfo) 
{
	return CDialog::OnHelpInfo(pHelpInfo);
}


void CLoopProperty::OnRButtonDown(UINT nFlags, CPoint point) 
{
	
	CDialog::OnRButtonDown(nFlags, point);
}

BOOL CLoopProperty::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	int i = m_ToolTips.Create(this);
	m_ToolTips.AddTool(&m_BlockStringCtrl, ID_CHANGE_BLOCK_TITLE); 
	m_ToolTips.AddTool(&m_CurrentLoopCtrl, IDS_CURRENT_LOOP);
	m_ToolTips.AddTool(&m_nStationsCtrl, IDS_NUMBER_STATIONS);
	m_ToolTips.AddTool(&m_yErrorCtrl, IDS_ERROR_NORTHING);
	m_ToolTips.AddTool(&m_xErrorCtrl, IDS_ERROR_EASTING);
	m_ToolTips.AddTool(&m_LinearErrorCtrl, IDS_ERROR_LINEAR);
	m_ToolTips.AddTool(&m_AzimErrorCtrl, IDS_DISPLAY_T_AZER);
	m_ToolTips.AddTool(&m_AzimEPSCtrl, IDS_DISPLAY_PS_AZER);
	m_ToolTips.AddTool(&m_nLoopCtrl, IDS_SHOW_LOOP);
	m_ToolTips.AddTool(&m_SPTwoCtrl, IDS_START_ISTATION);
	m_ToolTips.AddTool(&m_SPOneCtrl, IDS_START_BSTATION);
	m_ToolTips.AddTool(&m_CPTwoCtrl, IDS_INPUT_LISTATION);
	m_ToolTips.AddTool(&m_CPOneCtrl, IDS_INPUT_LASTATION);
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLoopProperty::OnLButtonDown(UINT nFlags, CPoint point) 
{
	UpdateData(0);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CLoopProperty::OnButtonTp() 
{
		CString s = AfxGetApp()->m_pszHelpFilePath;
		s += "::/afx_traverse.htm";
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
	
}

void CLoopProperty::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	UpdateData(0);

}

void CLoopProperty::OnCancelMode() 
{
	DestroyWindow();
	
}

void CLoopProperty::OnOK() 
{
	CDialog::ShowWindow(SW_MINIMIZE);
	m_pParent->SendMessage(WM_USER_TRAVPROPS);
	
	return;//CDialog::OnOK();
}

void CLoopProperty::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
//	CDialog::PostNcDestroy();
}



void CLoopProperty::UpdateCtrl()
{
	UpdateData(FALSE);
}
