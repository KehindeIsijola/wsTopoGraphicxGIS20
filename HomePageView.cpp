#include "stdafx.h"
#include "HomePageView.h"


IMPLEMENT_DYNCREATE(CHomePageView, CHtmlView)

BEGIN_MESSAGE_MAP(CHomePageView, CHtmlView)
	//{{AFX_MSG_MAP(HomePageView)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HomePageView construction/destruction

CHomePageView::CHomePageView()
{
	// TODO: add construction code here

}

CHomePageView::~CHomePageView()
{
}

BOOL CHomePageView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CHtmlView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CHomePageView drawing

void CHomePageView::OnDraw(CDC* /*pDC*/)
{
//	CHomePageDoc* pDoc = GetDocument();
//	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CHomePageView diagnostics

#ifdef _DEBUG
void CHomePageView::AssertValid() const
{
	CHtmlView::AssertValid();
}

void CHomePageView::Dump(CDumpContext& dc) const
{
	CHtmlView::Dump(dc);
}

//CHomePageDoc* CHomePageView::GetDocument() // non-debug version is inline
//{
//	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CHomePageDoc)));
//	return (CHomePageDoc*)m_pDocument;
//}
#endif //_DEBUG

/*
/////////////////////////////////////////////////////////////////////////////
// HomePageView message handlers
// these are all simple one-liners to do simple controlling of the browser
void HomePageView::OnGoBack()
{
	CHomePageDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CHistoryObj* pHistoryObj = pDoc->GoBack();
	if (pHistoryObj != NULL)
	{
		Navigate2(pHistoryObj->GetURL(), 0, NULL);
	}
}

void HomePageView::OnGoForward()
{
	//	GoForward();
	CHomePageDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CHistoryObj* pHistoryObj = pDoc->GoForward();
	if (pHistoryObj != NULL)
	{
		Navigate2(pHistoryObj->GetURL(), 0, NULL);
	}
}

void HomePageView::OnGoSearchTheWeb()
{
	GoSearch();
}

void HomePageView::OnGoStartPage()
{
	GoHome();
}

void HomePageView::OnViewStop()
{
	Stop();
}

void HomePageView::OnViewRefresh()
{
	Refresh();
}
*/

// This demonstrates how we can use the Navigate2() function to load local files
// including local HTML pages, GIFs, AIFF files, etc.
void CHomePageView::OnFileOpen()
{
	BOOL bValidString;
	CString str = _T("HTML Files|*.htm;*.html|Text Files|*.txt|GIF Files|*.gif|JPEG Files|*.jpg;*.jpeg|AU Files|*.au|AIFF Files|*.aif;*.aiff|XBM Files|*.xbm|All Files|*.*||");

	//bValidString = str.LoadString(IDS_FILETYPES);

	CFileDialog fileDlg(TRUE, NULL, NULL, OFN_HIDEREADONLY, str);

	if (fileDlg.DoModal() == IDOK)
		Navigate2(fileDlg.GetPathName(), 0, NULL);
}

/*
void HomePageView::OnUpdateGoForward(CCmdUI* pCmdUI)
{
	CHomePageDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pCmdUI->Enable(pDoc->IsFrwdAvailable());
}

void HomePageView::OnUpdateGoBack(CCmdUI* pCmdUI)
{
	CHomePageDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pCmdUI->Enable(pDoc->IsBackAvailable());
}

void HomePageView::OnDocumentComplete(LPCTSTR lpszURL)
{
	// make sure the main frame has the new URL.  This call also stops the animation
	((CMainFrame*)GetParentFrame())->SetAddress(lpszURL);

	CHomePageDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->AddURLToHistory(GetLocationName(), lpszURL);
	((CMainFrame*)GetParentFrame())->SetProgress(0, -1);

	CHtmlView::OnDocumentComplete(lpszURL);
}

void HomePageView::OnTitleChange(LPCTSTR lpszText)
{
	// this will change the main frame's title bar
	if (m_pDocument != NULL)
		m_pDocument->SetTitle(lpszText);
}

void HomePageView::OnBeforeNavigate2(LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName, CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel)
{
	// start the animation so that is plays while the new page is being loaded
	((CMainFrame*)GetParentFrame())->StartAnimation();
}

void HomePageView::OnInitialUpdate()
{
	GoHome();
}

void HomePageView::OnProgressChange(long nProgress, long nProgressMax)
{
	((CMainFrame*)GetParentFrame())->SetProgress(nProgress, nProgressMax);

	CHtmlView::OnProgressChange(nProgress, nProgressMax);
}

void HomePageView::OnDestroy()
{
	CHtmlView::OnDestroy();
	CView::OnDestroy();		// Fixes CHtmlView bug
}

*/

void CHomePageView::DoDataExchange(CDataExchange* pDX)
{
	// TODO: Add your specialized code here and/or call the base class

	CHtmlView::DoDataExchange(pDX);
}


//HRESULT CHomePageView::accDoDefaultAction(VARIANT varChild)
//{
//	// TODO: Add your specialized code here and/or call the base class
//
//	return CHtmlView::accDoDefaultAction(varChild);
//}
void CHomePageView::Refresh(void)
{
	CTempBuffer<TCHAR, MAX_PATH> strBuffer(MAX_PATH);
	strBuffer[0] = _T('\0');
	DWORD length = GetCurrentDirectory(MAX_PATH, strBuffer);

	if (length > MAX_PATH)
	{
		// We need to reallocate the string => MAX_PATH wasn't space enough.
		strBuffer.Reallocate(length);
		strBuffer[0] = _T('\0');
		GetCurrentDirectory(length, strBuffer);
	}

	m_strCurrDir = strBuffer;
	UpdateData(FALSE);

	CString strTable;
	strTable = _T("<TABLE border=1 cols=4 width=100%>\n")
		_T("<THEAD><TR><TD width=20>&nbsp;</TD><TD>File Name</TD><TD>Size</TD><TD>Modified</TD></TR></THEAD>");


	// recreate the filelist table
	CComPtr<IHTMLElement> spfileList;
	GetElementInterface(_T("fileList"), IID_IHTMLElement, (void **)&spfileList);

	if (spfileList == NULL)
		return;

	CString strFilter = m_strCurrDir + _T("\\*.*");
	WIN32_FIND_DATA finddata;
	HANDLE hFind = FindFirstFile(strFilter, &finddata);
	if (hFind == INVALID_HANDLE_VALUE)
		return;
	CWaitCursor cur;
	CString str, strDate;

	do
	{

		CTime t(finddata.ftLastWriteTime);
		strDate = t.Format(_T("%A, %B %d, %Y"));

		str.Format(_T("<TR><TD width=20><IMG src=%s.gif></TD><TD><SPAN class=%s>%s</SPAN></TD><TD>%lu</TD><TD>%s</TD></TR>"),
			((finddata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? _T("folder") : _T("file")),
			((finddata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? _T("folder") : _T("file")),
			finddata.cFileName, finddata.nFileSizeLow, (LPCTSTR)strDate);
		strTable += str;
	} while (FindNextFile(hFind, &finddata));
	strTable += _T("</TABLE>");
	FindClose(hFind);
	CComBSTR bstrTable = strTable;
	spfileList->put_innerHTML(bstrTable);
}
