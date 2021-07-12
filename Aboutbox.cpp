// aboutbox.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "resource.h"
#include "aboutbox.h"
#include <dos.h>
#include <direct.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

int m_index = 0;
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
//	ON_LBN_SELCHANGE(IDC_LIST_PRODS, OnSelchangeListProds)
//	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
//	ON_BN_CLICKED(IDC_BUTTON_INSTAL_INFO, OnButtonClick)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_HOMEADD, &CAboutDlg::OnBnClickedHomeadd)
END_MESSAGE_MAP()

CAboutDlg::CAboutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAboutDlg::IDD, pParent)
	, m_strHomeAdd(_T("http://www.isurvey.com.ng"))
{
	//{{AFX_DATA_INIT(CAboutDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
CDialog::DoDataExchange(pDX);
//{{AFX_DATA_MAP(CAboutDlg)
// NOTE: the ClassWizard will add DDX and DDV calls here
DDX_Control(pDX, IDC_LIST_PRODS, m_ProductList);
//}}AFX_DATA_MAP
DDX_Control(pDX, IDC_HOMEADD, m_HomeAdd);
    }

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg message handlers

BOOL CAboutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here

	// initialize the icon controls
	m_icon.SubclassDlgItem(IDC_BIGICON, this);
	m_icon.SizeToContent();
	m_picon.SubclassDlgItem(IDC_BUTTON_PICON, this);
	m_picon.SizeToContent();

	m_HomeAdd.SetWindowText(_T("http://www.isurvey.com.ng"));

	// fill available memory
	CString str, strFmt;
	CString strLegal = _T("");
	int ret = strFmt.LoadString(IDS_PHYSICAL_MEM);

	LPMEMORYSTATUSEX MemStat = NULL;
	MemStat->dwLength = sizeof(MEMORYSTATUS);	GlobalMemoryStatusEx(MemStat);
	wsprintf(str.GetBuffer(80), strFmt, MemStat->ullTotalPhys / 1024L);
	str.ReleaseBuffer();
	SetDlgItemText(IDC_PHYSICAL_MEM, str);
	ret;
	// fill disk free information
	struct _diskfree_t diskfree;
	if (_getdiskfree(_getdrive(), &diskfree) == 0)
	{
		ret = strFmt.LoadString(IDS_DISK_SPACE);
		wsprintf(str.GetBuffer(80), strFmt,
			(DWORD)diskfree.avail_clusters *
			(DWORD)diskfree.sectors_per_cluster *
			(DWORD)diskfree.bytes_per_sector / (DWORD)1024L);
		str.ReleaseBuffer();
	}
	else
		ret = str.LoadString(IDS_DISK_SPACE_UNAVAIL);
	SetDlgItemText(IDC_DISK_SPACE, str);

	ret = str.LoadString(IDS_LICENSED_TO);
	SetDlgItemText(IDC_STATIC_LICENTO, str);
	CTopoGraphicxGISApp* pTopoPlan =  (CTopoGraphicxGISApp*)AfxGetApp();

	strLegal = pTopoPlan->m_Legal ? _T("Registered Copy") : _T("Free Version for Evaluation");

	str.Format(IDS_USER_AND_ADD,pTopoPlan->m_RegisteredOwner, 
		pTopoPlan->m_RegisteredCompany, pTopoPlan->m_Usage);
	SetDlgItemText(IDC_STATIC_USER, str);

	str.Format(IDS_PRODESCRIPTION, pTopoPlan->m_ProductId, strLegal, 
		pTopoPlan->m_InstalledDate);
	SetDlgItemText(IDC_STATIC_PRODESC, str);

	ret = str.LoadString(IDS_PRODUCT_DETAILS);
	SetDlgItemText(IDC_STATIC_DHEADER, str);

	ret = str.LoadString(IDS_TOPOGRAPHICS_DTL + m_index);
	SetDlgItemText(IDC_STATIC_DETAILS, str);

	ret = str.LoadString(IDS_COPYRIGHT_NOTICE);
	SetDlgItemText(IDC_COPYRIGHT_NOTICE, str);

	for(int i = 0; i < m_ProductStrings.GetSize(); i++)
		m_ProductList.AddString(m_ProductStrings[i]);


	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CAboutDlg::OnSelchangeListProds() 
{
	// TODO: Add your control notification handler code here
	m_index = m_ProductList.GetCurSel();
	CString str;
	LPDRAWITEMSTRUCT lpDrawItemStruct = new DRAWITEMSTRUCT;
	RECT rect;
	lpDrawItemStruct->CtlID = IDC_BUTTON_PICON;
	lpDrawItemStruct->CtlType = ODT_BUTTON;
	lpDrawItemStruct->hDC = (m_picon.GetDC())->m_hDC;
	lpDrawItemStruct->itemAction = ODA_DRAWENTIRE;
	lpDrawItemStruct->hwndItem = m_picon.m_hWnd;
	m_picon.GetWindowRect(&rect);
	lpDrawItemStruct->rcItem = rect;
	m_picon.SendMessage(WM_DRAWITEM, NULL, (LPARAM)lpDrawItemStruct);
	int ret = str.LoadString(IDS_TOPOGRAPHICS_DTL + m_index);
	SetDlgItemText(IDC_STATIC_DETAILS, str);
	delete lpDrawItemStruct;

	
}

void CAboutDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	HKEY hKey1;
	CString str(_T("SOFTWARE\\Microsoft\\Shared Tools\\MSInfo"));
	LONG res = RegOpenKeyEx(HKEY_LOCAL_MACHINE,str,0L,KEY_ALL_ACCESS,&hKey1);
	if (res == ERROR_SUCCESS)
	{
		DWORD bufsize = _MAX_PATH;
		char msinfo[_MAX_PATH];
		str="Path";
		res = RegQueryValueEx(hKey1,str,0L,0,(LPBYTE)msinfo,(LPDWORD)&bufsize);
		RegCloseKey(hKey1);
		if (res == ERROR_SUCCESS) WinExec(msinfo, SW_SHOW);
//		if (res == ERROR_SUCCESS) CreateProcess(msinfo, SW_SHOW);
	}
}

void CAboutDlg::OnBnClickedHomeadd()
{
//	UpdateData();
	HINSTANCE result = ShellExecute(NULL, _T("open"), m_strHomeAdd, NULL, NULL, SW_SHOWNORMAL);

	// TODO: Add your control notification handler code here
}

/////////////////////////////////////////////////////////////////////////////
// CSplashWnd dialog

BEGIN_MESSAGE_MAP(CSplashWnd, CDialog)
	//{{AFX_MSG_MAP(CSplashWnd)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CSplashWnd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSplashWnd)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BOOL CSplashWnd::Create(CWnd* pParent)
{
	//{{AFX_DATA_INIT(CSplashWnd)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	if (!CDialog::Create(CSplashWnd::IDD, pParent))
	{
		TRACE0("Warning: creation of CSplashWnd dialog failed\n");
		return FALSE;
	}

	return TRUE;
}

BOOL CSplashWnd::OnInitDialog()
{
	CDialog::OnInitDialog();
	CenterWindow();

	// initialize the big icon control
	m_icon.SubclassDlgItem(IDC_BIGICON, this);
	m_icon.SizeToContent();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

/////////////////////////////////////////////////////////////////////////////
// CSplashWnd message handlers

/////////////////////////////////////////////////////////////////////////////
// CBigIcon

BEGIN_MESSAGE_MAP(CBigIcon, CButton)
	//{{AFX_MSG_MAP(CBigIcon)
	ON_WM_DRAWITEM()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBigIcon message handlers

#define CY_SHADOW   4
#define CX_SHADOW   4

void CBigIcon::SizeToContent()
{
	// get system icon size
	int cxIcon = ::GetSystemMetrics(SM_CXICON);
	int cyIcon = ::GetSystemMetrics(SM_CYICON);

	// a big icon should be twice the size of an icon + shadows
	SetWindowPos(NULL, 0, 0, cxIcon*2 + CX_SHADOW + 4, cyIcon*2 + CY_SHADOW + 4,
		SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOZORDER);
}

void CBigIcon::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	ASSERT(pDC != NULL);

	CRect rect;
	GetClientRect(rect);
	int cxClient = rect.Width();
	int cyClient = rect.Height();

	// load icon
	HICON hicon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
//	HICON hicon = AfxGetApp()->LoadIcon(IDB_BITMAP2);
	if (hicon == NULL)
		return;

	// draw icon into off-screen bitmap
	int cxIcon = ::GetSystemMetrics(SM_CXICON);
	int cyIcon = ::GetSystemMetrics(SM_CYICON);

	CBitmap bitmap;
	if (!bitmap.CreateCompatibleBitmap(pDC, cxIcon, cyIcon))
		return;
	CDC dcMem;
	if (!dcMem.CreateCompatibleDC(pDC))
		return;
	CBitmap* pBitmapOld = dcMem.SelectObject(&bitmap);
	if (pBitmapOld == NULL)
		return;

	// blt the bits already on the window onto the off-screen bitmap
	dcMem.StretchBlt(0, 0, cxIcon, cyIcon, pDC,
		2, 2, cxClient-CX_SHADOW-4, cyClient-CY_SHADOW-4, SRCCOPY);

	// draw the icon on the background
	dcMem.DrawIcon(0, 0, hicon);

	// draw border around icon
	CPen pen;
	pen.CreateStockObject(BLACK_PEN);
	CPen* pPenOld = pDC->SelectObject(&pen);
	pDC->Rectangle(0, 0, cxClient-CX_SHADOW, cyClient-CY_SHADOW);
	if (pPenOld)
		pDC->SelectObject(pPenOld);

	// draw shadows around icon
	CBrush br;
	br.CreateStockObject(DKGRAY_BRUSH);
	rect.SetRect(cxClient-CX_SHADOW, CY_SHADOW, cxClient, cyClient);
	pDC->FillRect(rect, &br);
	rect.SetRect(CX_SHADOW, cyClient-CY_SHADOW, cxClient, cyClient);
	pDC->FillRect(rect, &br);

	// draw the icon contents
	pDC->StretchBlt(2, 2, cxClient-CX_SHADOW-4, cyClient-CY_SHADOW-4,
		&dcMem, 0, 0, cxIcon, cyIcon, SRCCOPY);
}

BOOL CBigIcon::OnEraseBkgnd(CDC*)
{
	return TRUE;    // we don't do any erasing...
}

/////////////////////////////////////////////////////////////////////////////
// CProdIcon

BEGIN_MESSAGE_MAP(CProdIcon, CButton)
	//{{AFX_MSG_MAP(CBigIcon)
	ON_WM_DRAWITEM()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProdIcon message handlers

void CProdIcon::SizeToContent()
{
	// get system icon size
	int cxIcon = ::GetSystemMetrics(SM_CXICON);
	int cyIcon = ::GetSystemMetrics(SM_CYICON);

	// a big icon should be twice the size of an icon + shadows
	SetWindowPos(NULL, 0, 0, cxIcon*2 + CX_SHADOW + 4, cyIcon*2 + CY_SHADOW + 4,
		SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOZORDER);
}

void CProdIcon::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	ASSERT(pDC != NULL);

	CRect rect;
	GetClientRect(rect);
	int cxClient = rect.Width();
	int cyClient = rect.Height();

	// load icon
//	HICON hicon = AfxGetApp()->LoadIcon(IDI_MAINFRAME + m_index);
	HICON hicon = AfxGetApp()->LoadIcon(IDI_MAINFRAME);
	if (hicon == NULL)
		return;

	// draw icon into off-screen bitmap
	int cxIcon = ::GetSystemMetrics(SM_CXICON);
	int cyIcon = ::GetSystemMetrics(SM_CYICON);

	CBitmap bitmap;
	if (!bitmap.CreateCompatibleBitmap(pDC, cxIcon, cyIcon))
		return;
	CDC dcMem;
	if (!dcMem.CreateCompatibleDC(pDC))
		return;
	CBitmap* pBitmapOld = dcMem.SelectObject(&bitmap);
	if (pBitmapOld == NULL)
		return;

	// blt the bits already on the window onto the off-screen bitmap
	dcMem.StretchBlt(0, 0, cxIcon, cyIcon, pDC,
		2, 2, cxClient-CX_SHADOW-4, cyClient-CY_SHADOW-4, SRCCOPY);

	// draw the icon on the background
	dcMem.DrawIcon(0, 0, hicon);

	// draw border around icon
	CPen pen;
	pen.CreateStockObject(BLACK_PEN);
	CPen* pPenOld = pDC->SelectObject(&pen);
	pDC->Rectangle(0, 0, cxClient-CX_SHADOW, cyClient-CY_SHADOW);
	if (pPenOld)
		pDC->SelectObject(pPenOld);

	// draw shadows around icon
	CBrush br;
	br.CreateStockObject(DKGRAY_BRUSH);
	rect.SetRect(cxClient-CX_SHADOW, CY_SHADOW, cxClient, cyClient);
	pDC->FillRect(rect, &br);
	rect.SetRect(CX_SHADOW, cyClient-CY_SHADOW, cxClient, cyClient);
	pDC->FillRect(rect, &br);

	// draw the icon contents
	pDC->StretchBlt(2, 2, cxClient-CX_SHADOW-4, cyClient-CY_SHADOW-4,
		&dcMem, 0, 0, cxIcon, cyIcon, SRCCOPY);
}

BOOL CProdIcon::OnEraseBkgnd(CDC*)
{
	return TRUE;    // we don't do any erasing...
}

