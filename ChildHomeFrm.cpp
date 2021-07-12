
// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "HomeieDoc.h"
#include "HomeieVw.h"
#include "MainFrm.h"

#include "ChildHomeFrm.h"
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define AFX_IDW_TOOLBAR1 AFX_IDW_TOOLBAR + 1;
// CChildFrame

IMPLEMENT_DYNCREATE(CChildHomeFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CChildHomeFrame, CMDIChildWndEx)
	ON_WM_CREATE()
// Home Site
	ON_CBN_SELENDOK(AFX_IDW_TOOLBAR + 1, &CChildHomeFrame::OnNewAddress)
	ON_COMMAND_RANGE(0xe00, 0xfff, &CChildHomeFrame::OnFavorite)
	ON_COMMAND(IDOK, &CChildHomeFrame::OnNewAddressEnter)
	ON_NOTIFY(LVN_KEYDOWN, ID_ADDRESS_COMBO, &CChildHomeFrame::OnKeyDownCombo)
	ON_NOTIFY(CBN_DROPDOWN, ID_FONT_DROPDOWN, &CChildHomeFrame::OnDropDown)
	ON_COMMAND(ID_FAVORITES_DROPDOWN, &CChildHomeFrame::OnCommandDropDown)
	ON_COMMAND(ID_FONT_DROPDOWN, &CChildHomeFrame::DoNothing)
	ON_COMMAND(ID_ADDRESS_COMBO, &CChildHomeFrame::OnAddressButton)
	ON_COMMAND(ID_FAVORITES_DROPDOWN, &CChildHomeFrame::OnFavoritesDropdown)
END_MESSAGE_MAP()

// CChildFrame construction/destruction

CChildHomeFrame::CChildHomeFrame()
{
	// TODO: add member initialization code here
}

CChildHomeFrame::~CChildHomeFrame()
{
}


BOOL CChildHomeFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying the CREATESTRUCT cs
	if( !CMDIChildWndEx::PreCreateWindow(cs) )
		return FALSE;

	return TRUE;
}

// CChildFrame diagnostics

#ifdef _DEBUG
void CChildHomeFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CChildHomeFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}
#endif //_DEBUG

// CChildFrame message handlers
BOOL CChildHomeFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,			// TODO: adjust the number of rows, columns
		CSize(10, 10),	// TODO: adjust the minimum pane size
		pContext);
}

int CChildHomeFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	/*
		CImageList img;
		CString str;
		if (!m_wndHomeReBar.Create(this))
		{
			TRACE0("Failed to create rebar\n");
			return -1;      // fail to create
		}

		if (!m_wndHomeToolBar.CreateEx(this))
		{
			TRACE0("Failed to create toolbar\n");
			return -1;      // fail to create
		}
		// set up toolbar properties
		m_wndHomeToolBar.GetToolBarCtrl().SetButtonWidth(50, 150);
		m_wndHomeToolBar.GetToolBarCtrl().SetExtendedStyle(TBSTYLE_EX_DRAWDDARROWS);

		img.Create(IDB_HOTTOOLBAR, 22, 0, RGB(255, 0, 255));
		m_wndHomeToolBar.GetToolBarCtrl().SetHotImageList(&img);
		img.Detach();
		img.Create(IDB_COLDTOOLBAR, 22, 0, RGB(255, 0, 255));
		m_wndHomeToolBar.GetToolBarCtrl().SetImageList(&img);
		img.Detach();
		m_wndHomeToolBar.ModifyStyle(0, TBSTYLE_FLAT | TBSTYLE_TRANSPARENT);
		m_wndHomeToolBar.SetButtons(NULL, 9);

		// set up each toolbar button
		m_wndHomeToolBar.SetButtonInfo(0, ID_GO_BACK, TBSTYLE_BUTTON, 0);
		str.LoadString(IDS_BACK);
		m_wndHomeToolBar.SetButtonText(0, str);
		m_wndHomeToolBar.SetButtonInfo(1, ID_GO_FORWARD, TBSTYLE_BUTTON, 1);
		str.LoadString(IDS_FORWARD);
		m_wndHomeToolBar.SetButtonText(1, str);
		m_wndHomeToolBar.SetButtonInfo(2, ID_VIEW_STOP, TBSTYLE_BUTTON, 2);
		str.LoadString(IDS_STOP);
		m_wndHomeToolBar.SetButtonText(2, str);
		m_wndHomeToolBar.SetButtonInfo(3, ID_VIEW_REFRESH, TBSTYLE_BUTTON, 3);
		str.LoadString(IDS_REFRESH);
		m_wndHomeToolBar.SetButtonText(3, str);
		m_wndHomeToolBar.SetButtonInfo(4, ID_GO_START_PAGE, TBSTYLE_BUTTON, 4);
		str.LoadString(IDS_HOME);
		m_wndHomeToolBar.SetButtonText(4, str);
		m_wndHomeToolBar.SetButtonInfo(5, ID_GO_SEARCH_THE_WEB, TBSTYLE_BUTTON, 5);
		str.LoadString(IDS_SEARCH);
		m_wndHomeToolBar.SetButtonText(5, str);
		m_wndHomeToolBar.SetButtonInfo(6, ID_FAVORITES_DROPDOWN, TBSTYLE_BUTTON | TBSTYLE_DROPDOWN, 6);
		str.LoadString(IDS_FAVORITES);
		m_wndHomeToolBar.SetButtonText(6, str);
		m_wndHomeToolBar.SetButtonInfo(7, ID_FILE_PRINT, TBSTYLE_BUTTON, 7);
		str.LoadString(IDS_PRINT);
		m_wndHomeToolBar.SetButtonText(7, str);
		m_wndHomeToolBar.SetButtonInfo(8, ID_FONT_DROPDOWN, TBSTYLE_BUTTON | TBSTYLE_DROPDOWN, 8);
		str.LoadString(IDS_FONT);
		m_wndHomeToolBar.SetButtonText(8, str);

		CRect rectToolBar;
		// set up toolbar button sizes
		m_wndHomeToolBar.GetItemRect(0, &rectToolBar);
		m_wndHomeToolBar.SetSizes(rectToolBar.Size(), CSize(30,20));

		// create a combo box for the address bar
		if (!m_wndAddress.Create(CBS_DROPDOWN | WS_CHILD, CRect(0, 0, 200, 120), this, AFX_IDW_TOOLBAR + 1))
		{
			TRACE0("Failed to create combobox\n");
			return -1;      // fail to create
		}

		// create the animation control
		m_wndAnimate.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), this, AFX_IDW_TOOLBAR + 2);
		m_wndAnimate.Open(IDR_HOMEAVI);

		// add the toolbar, animation, and address bar to the rebar
		m_wndHomeReBar.AddBar(&m_wndHomeToolBar,NULL, NULL, RBBS_GRIPPERALWAYS|RBBS_FIXEDBMP|RBBS_USECHEVRON);
		m_wndHomeReBar.AddBar(&m_wndAnimate, NULL, NULL, RBBS_FIXEDSIZE | RBBS_FIXEDBMP);
		str.LoadString(IDS_ADDRESS);
		m_wndHomeReBar.AddBar(&m_wndAddress, str, NULL, RBBS_FIXEDBMP | RBBS_BREAK);

		// set up min/max sizes and ideal sizes for pieces of the rebar
		REBARBANDINFO rbbi;

		rbbi.cbSize = sizeof(rbbi);
		rbbi.fMask = RBBIM_CHILDSIZE | RBBIM_IDEALSIZE | RBBIM_SIZE;
		rbbi.cxMinChild = rectToolBar.Width();
		rbbi.cyMinChild = rectToolBar.Height();
		rbbi.cx = rbbi.cxIdeal = rectToolBar.Width() * 9;
		m_wndHomeReBar.GetReBarCtrl().SetBandInfo(0, &rbbi);
		rbbi.cxMinChild = 0;

		CRect rectAddress;

		rbbi.fMask = RBBIM_CHILDSIZE | RBBIM_IDEALSIZE;
		m_wndAddress.GetEditCtrl()->GetWindowRect(&rectAddress);
		rbbi.cyMinChild = rectAddress.Height() + 10;
		rbbi.cxIdeal = 200;
		m_wndHomeReBar.GetReBarCtrl().SetBandInfo(2, &rbbi);

		m_wndHomeToolBar.SetBarStyle(m_wndHomeToolBar.GetBarStyle() |
			CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_FIXED);

	EnableDocking(CBRS_ALIGN_ANY);
// create a combo box for the address bar
if (!m_wndAddress.Create(CBS_DROPDOWN | WS_CHILD, CRect(0, 0, 200, 120), this, AFX_IDW_TOOLBAR + 1))
{
	TRACE0("Failed to create combobox\n");
	return -1;      // fail to create
}

	
*/
// create the animation control
m_wndAnimate.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), this, AFX_IDW_TOOLBAR + 2);
m_wndAnimate.Open(IDR_HOMEAVI);

// set up Favorites menu
	TCHAR           sz[MAX_PATH];
	TCHAR           szPath[MAX_PATH];
	HKEY            hKey;
	DWORD           dwSize;
//	CMenu*          pMenu;
	LONG		lRet;

	m_pMenu = new CMenu();
	// first get rid of bogus submenu items.
	m_pMenu->LoadMenu(IDR_FAVORITES_POPUP);

//	pMenu = GetMenu()->GetSubMenu(3);
	while(m_pMenu->DeleteMenu(0, MF_BYPOSITION));

	// find out from the registry where the favorites are located.
	if(RegOpenKeyEx(HKEY_CURRENT_USER, _T("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\User Shell Folders"), 0, KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS)
	{
		TRACE0("Favorites folder not found\n");
		return 0;
	}

	// Guarantee NULL-termination
	sz[sizeof(sz)-1] = '\0';
	dwSize = sizeof(sz);
	lRet = RegQueryValueEx(hKey, _T("Favorites"), NULL, NULL, (LPBYTE)sz, &dwSize);
	RegCloseKey(hKey);
	if (lRet != ERROR_SUCCESS || sz[sizeof(sz)-1] != '\0')
	{
		TRACE0("Favorites folder not found\n");
		return 0;
	}

	ExpandEnvironmentStrings(sz, szPath, sizeof(szPath));
	BuildFavoritesMenu(szPath, 0, m_pMenu);
/*
//	return 0;
	CMFCRibbonCategory* pCategory = ((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetCategory(7);
	CMFCRibbonPanel* pPanel1 = pCategory->AddPanel(_T("Internet2"));

	std::auto_ptr<CMFCRibbonButton> apBtn2(new CMFCRibbonButton(ID_FAVORITES_BUTTON, _T("Favorites"), 1, 1));
	apBtn2->SetMenu(pMenu->m_hMenu);
	apBtn2->SetAlwaysLargeImage();
	pPanel1->Add(apBtn2.release());

	pPanel1->AddSeparator();

	std::auto_ptr<CMFCRibbonButton> apBtn3(new CMFCRibbonButton(ID_GO_BUTTON, _T("Go"), 2, 2));
	apBtn3->SetMenu(IDR_POPUP, TRUE);
	apBtn3->SetAlwaysLargeImage();
//	apBtn3->RemoveSubItem(0);
	pPanel1->Add(apBtn3.release());

	pPanel1->AddSeparator();

	std::auto_ptr<CMFCRibbonButton> apBtn4(new CMFCRibbonButton(ID_FAVORITES_DROPDOWN, _T("Favorites"), 3, 3));
	apBtn4->SetAlwaysLargeImage();
	//	apBtn3->RemoveSubItem(0);
	pPanel1->Add(apBtn4.release());

	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.Invalidate(false);
	*/
	return 0;
	}

int CChildHomeFrame::BuildFavoritesMenu(LPCTSTR pszPath, int nStartPos, CMenu* pMenu)
{
	CString         strPath(pszPath);
	CString         strPath2;
	CString         str;
	WIN32_FIND_DATA wfd;
	HANDLE          h;
	int             nPos = 0;
	int             nEndPos = 0;
	int             nNewEndPos = 0;
	int             nLastDir = 0;
	TCHAR           buf[INTERNET_MAX_PATH_LENGTH];
	CStringArray    astrFavorites;
	CStringArray    astrDirs;
	CMenu*          pSubMenu;

	// make sure there's a trailing backslash
	if(strPath[strPath.GetLength() - 1] != _T('\\'))
		strPath += _T('\\');
	strPath2 = strPath;
	strPath += "*.*";

	// now scan the directory, first for .URL files and then for subdirectories
	// that may also contain .URL files
	h = FindFirstFile(strPath, &wfd);
	if(h != INVALID_HANDLE_VALUE)
	{
		nEndPos = nStartPos;
		do
		{
			if((wfd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM))==0)
			{
				str = wfd.cFileName;
				if(str.Right(4) == _T(".url"))
				{
					// an .URL file is formatted just like an .INI file, so we can
					// use GetPrivateProfileString() to get the information we want
					DWORD dwSize;
					dwSize = ::GetPrivateProfileString(_T("InternetShortcut"), _T("URL"),
									   _T(""), buf, INTERNET_MAX_PATH_LENGTH,
									   strPath2 + str);
					if (dwSize < INTERNET_MAX_PATH_LENGTH &&
					    buf[dwSize] == '\0')
					{
						str = str.Left(str.GetLength() - 4);

						// scan through the array and perform an insertion sort
						// to make sure the menu ends up in alphabetic order
						for(nPos = nStartPos ; nPos < nEndPos ; ++nPos)
						{
							if(str.CompareNoCase(astrFavorites[nPos]) < 0)
								break;
						}
						astrFavorites.InsertAt(nPos, str);
						m_astrFavoriteURLs.InsertAt(nPos, buf);
						++nEndPos;
					}
				}
			}
		} while(FindNextFile(h, &wfd));
		FindClose(h);
		// Now add these items to the menu
		for(nPos = nStartPos ; nPos < nEndPos ; ++nPos)
		{
			pMenu->AppendMenu(MF_STRING | MF_ENABLED, 0xe00 + nPos, astrFavorites[nPos]);
		}


		// now that we've got all the .URL files, check the subdirectories for more
		nLastDir = 0;
		h = FindFirstFile(strPath, &wfd);
		ASSERT(h != INVALID_HANDLE_VALUE);
		do
		{
			if(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			{
				// ignore the current and parent directory entries
				if(lstrcmp(wfd.cFileName, _T(".")) == 0 || lstrcmp(wfd.cFileName, _T("..")) == 0)
					continue;

				for(nPos = 0 ; nPos < nLastDir ; ++nPos)
				{
					if(astrDirs[nPos].CompareNoCase(wfd.cFileName) > 0)
						break;
				}
				pSubMenu = new CMenu;
				pSubMenu->CreatePopupMenu();

				// call this function recursively.
				nNewEndPos = BuildFavoritesMenu(strPath2 + wfd.cFileName, nEndPos, pSubMenu);
				if(nNewEndPos != nEndPos)
				{
					// only intert a submenu if there are in fact .URL files in the subdirectory
					nEndPos = nNewEndPos;
					pMenu->InsertMenu(nPos, MF_BYPOSITION | MF_POPUP | MF_STRING, (UINT_PTR)pSubMenu->m_hMenu, wfd.cFileName);
					pSubMenu->Detach();
					astrDirs.InsertAt(nPos, wfd.cFileName);
	//	MessageBox(astrDirs[nPos]);
				++nLastDir;
				}
				delete pSubMenu;
			}
		} while(FindNextFile(h, &wfd));
		FindClose(h);
	}
	return nEndPos;
}

void CChildHomeFrame::OnFavorite(UINT nID)
{
	((CHomeieView*)GetActiveView())->Navigate2(m_astrFavoriteURLs[nID-0xe00], 0, NULL);
}

void CChildHomeFrame::SetAddress(LPCTSTR lpszUrl)
{
	// This is called when the browser has completely loaded the new location,
	// so make sure the text in the address bar is up to date and stop the
	// animation.
	CString str;

	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_BUTTON, ar);
	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
		if (pCombo != NULL)
		{
			pCombo->SetEditText(lpszUrl);
		}
	}
	m_wndAnimate.Stop();
	m_wndAnimate.Seek(0);
}

void CChildHomeFrame::StartAnimation()
{
	// Start the animation.  This is called when the browser begins to
	// navigate to a new location
#pragma warning(disable : 4245)
	m_wndAnimate.Play(0, -1, -1);
#pragma warning(default : 4245)
}

void CChildHomeFrame::OnNewAddress()
{
	// gets called when an item in the Address combo box is selected
	// just navigate to the newly selected location.
	CString str;

	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_BUTTON, ar);
	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
		if (pCombo != NULL)
		{
			str = pCombo->GetItem(pCombo->GetCurSel());
		}
	}
	((CHomeieView*)GetActiveView())->Navigate2(str, 0, NULL);
}

void CChildHomeFrame::OnNewAddressEnter()
{
	// gets called when an item is entered manually into the edit box portion
	// of the Address combo box.
	// navigate to the newly selected location and also add this address to the
	// list of addresses in the combo box.
	CString str;
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;

	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_COMBO, ar);

	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
		if (pCombo != NULL)
		{
			str = pCombo->GetEditText();
			pCombo->AddItem(str);
		}
	}
	((CHomeieView*)GetActiveView())->Navigate2(str, 0, NULL);

}

void CChildHomeFrame::DoNothing()
{
	// translate the current ribbon combox item rectangle into screen coordinates
	// so that we'll know where to pop up the menu
	CRect rect;
	GetWindowRect(&rect);
	// this function handles the dropdown menus from the toolbar
	// translate the current toolbar item rectangle into screen coordinates
	// so that we'll know where to pop up the menu
	rect.top = rect.bottom;
	//	::ClientToScreen(ar[0]->, &rect.TopLeft());
	ClientToScreen(&rect);
	// this is here only so that the toolbar buttons for the dropdown menus
	// will have a callback, and thus will not be disabled.
	CMenu menu;
	CMenu* pPopup;

	// the font popup is stored in a resource
	menu.LoadMenu(IDR_FONT_POPUP);
	pPopup = menu.GetSubMenu(0);
	pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, rect.left, rect.top + 1, AfxGetMainWnd());
}

void CChildHomeFrame::OnCommandDropDown()
{

	// translate the current ribbon combox item rectangle into screen coordinates
	// so that we'll know where to pop up the menu
	CRect rect;
	GetWindowRect(&rect);
	// this function handles the dropdown menus from the toolbar
	// translate the current toolbar item rectangle into screen coordinates
	// so that we'll know where to pop up the menu
	rect.top = rect.bottom;
	//	::ClientToScreen(ar[0]->, &rect.TopLeft());
	ClientToScreen(&rect);
		//	CMenu* pPopup;

			// for the favorties popup, just steal the menu from the main window
		//	pPopup = GetMenu()->GetSubMenu(3);
		m_pMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, rect.left, rect.top + 1, AfxGetMainWnd());

}

void CChildHomeFrame::OnDropDown(NMHDR* pNotifyStruct, LRESULT* pResult)
{

	NMCOMBOBOXEX* pComboBox = (NMCOMBOBOXEX*)pNotifyStruct;
	CRect rect;

	// translate the current ribbon combox item rectangle into screen coordinates
	// so that we'll know where to pop up the menu
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(pComboBox->hdr.idFrom, ar);
	if (ar.GetSize() >= 1)
	{
		CRect rect = ar[0]->GetRect();
	}

		// this function handles the dropdown menus from the toolbar
		// translate the current toolbar item rectangle into screen coordinates
		// so that we'll know where to pop up the menu
		rect.top = rect.bottom;
	//	::ClientToScreen(ar[0]->, &rect.TopLeft());
		ClientToScreen(&rect);

		if (pComboBox->hdr.idFrom == ID_FONT_DROPDOWN)
		{
			CMenu menu;
			CMenu* pPopup;

			// the font popup is stored in a resource
			menu.LoadMenu(IDR_FONT_POPUP);
			pPopup = menu.GetSubMenu(0);
			pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, rect.left, rect.top + 1, AfxGetMainWnd());
		}
		else if (pComboBox->hdr.idFrom == ID_FAVORITES_DROPDOWN)
		{
		//	CMenu* pPopup;

			// for the favorties popup, just steal the menu from the main window
		//	pPopup = GetMenu()->GetSubMenu(3);
			m_pMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, rect.left, rect.top + 1, AfxGetMainWnd());
		}
		*pResult = TBDDRET_DEFAULT;
}
void CChildHomeFrame::OnKeyDownCombo(NMHDR* pNotifyStruct, LRESULT* result)
{
	LV_KEYDOWN* pLVKeyDown = (LV_KEYDOWN*)pNotifyStruct;
	if (pLVKeyDown->wVKey == VK_RETURN)
		OnNewAddressEnter();
}

void CChildHomeFrame::OnSelectItem(int nItem)
{
	// gets called when an item in the Address combo box is selected
	// just navigate to the newly selected location.
	CString str;

	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_BUTTON, ar);
	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
		if (pCombo != NULL)
		{
			str = pCombo->GetItem(nItem);
		}
	}
	((CHomeieView*)GetActiveView())->Navigate2(str, 0, NULL);
}

void CChildHomeFrame::OnAddressButton()
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_COMBO, ar);
	CString str;
	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
		if (pCombo != NULL)
		{
			str = pCombo->GetEditText();
		}
	}
	((CHomeieView*)GetActiveView())->Navigate2(str, 0, NULL);
	// TODO: Add your command handler code here
}

void CChildHomeFrame::OnAutoRepeat()
{
	CString str;

	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	((CMainFrame*)theApp.GetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_ADDRESS_BUTTON, ar);
	if (ar.GetSize() >= 1)
	{
		CMFCRibbonComboBox* pCombo = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, ar[0]);
	//	if (pCombo != NULL)
	//	{
	//		str = pCombo->GetItem(nItem);
	//	}
	}
	((CHomeieView*)GetActiveView())->Navigate2(str, 0, NULL);

}


void CChildHomeFrame::OnFavoritesDropdown()
{
	// TODO: Add your command handler code here
}
