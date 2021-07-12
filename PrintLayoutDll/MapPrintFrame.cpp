// MapPrintFrame.cpp : implementation file
//

#include "pch.h"
#include "framework.h"

#include "..\MainFrm.h"
#include "MapPrintFrame.h"
#include "MapPrintdoc.h"
#include "MapPrintView.h"
#include "RibbonListButton.h"
#include <memory>

static int g_nSelectedObjectGroupIndex = 0;
static int g_nMaxLineWeight = 20;

//#define ID_FORMAT_CONTEXT_TAB 1

static const CMapPrintFrame::XStyle c_Styles[] =
{
	{RGB(64,  64,  64), RGB(0,   0,   0)},
	{RGB(85, 140, 205), RGB(61,  97, 140)},
	{RGB(207,  86,  82), RGB(143,  61,  59)},
	{RGB(168, 203,  96), RGB(116, 141,  66)},
	{RGB(145, 113, 184), RGB(97,  77, 121)},
	{RGB(77, 179, 206), RGB(56, 129, 149)},
	{RGB(249, 151,  70), RGB(212, 107,  22)},
	{RGB(0,   0,   0), (COLORREF)-1},
	{RGB(78, 128, 188), (COLORREF)-1},
	{RGB(191,  79,  76), (COLORREF)-1},
	{RGB(154, 186,  88), (COLORREF)-1},
	{RGB(127,  99, 161), (COLORREF)-1},
	{RGB(74, 171, 197), (COLORREF)-1},
	{RGB(246, 149,  69), (COLORREF)-1},
	{(COLORREF)-1, RGB(0,   0,   0)},
	{(COLORREF)-1, RGB(78, 128, 188)},
	{(COLORREF)-1, RGB(191,  79,  76)},
	{(COLORREF)-1, RGB(154, 186,  88)},
	{(COLORREF)-1, RGB(127,  99, 161)},
	{(COLORREF)-1, RGB(74, 171, 197)},
	{(COLORREF)-1, RGB(246, 149,  69)},
};

// CMapPrintFrame

IMPLEMENT_DYNCREATE(CMapPrintFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CMapPrintFrame, CMDIChildWndEx)
	ON_WM_CREATE()
	ON_COMMAND(ID_FILE_PRINT, &CMapPrintFrame::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CMapPrintFrame::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CMapPrintFrame::OnFilePrintPreview)
	ON_REGISTERED_MESSAGE(AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM, OnHighlightRibbonListItem)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, &CMapPrintFrame::OnUpdateFilePrintPreview)
	ON_WM_SETTINGCHANGE()
END_MESSAGE_MAP()

CMapPrintFrame::CMapPrintFrame()
{

}

CMapPrintFrame::~CMapPrintFrame()
{
}

BOOL CMapPrintFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/, CCreateContext* pContext)
{
	return m_wndSplitter.Create(this,
		2, 2,       // TODO: adjust the number of rows, columns
		CSize(10, 10),  // TODO: adjust the minimum pane size
		pContext);
}

// CMapPrintFrame construction/destruction


int CMapPrintFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

//	BOOL bNameValid;

	CreateDocumentColors();

	AddContextTab_Format();


//	CString strTitlePane1;
//	CString strTitlePane2;
//	bNameValid = strTitlePane1.LoadString(IDS_STATUS_PANE1);
//	ASSERT(bNameValid);
//	bNameValid = strTitlePane2.LoadString(IDS_STATUS_PANE2);
//	ASSERT(bNameValid);
	//m_wndStatusBar.AddElement(new CMFCRibbonStatusBarPane(ID_STATUSBAR_PANE1, strTitlePane1, TRUE), strTitlePane1);
	//m_wndStatusBar.AddExtendedElement(new CMFCRibbonStatusBarPane(ID_STATUSBAR_PANE2, strTitlePane2, TRUE), strTitlePane2);

	// enable Visual Studio 2005 style docking window behavior
//	CDockingManager::SetDockingMode(DT_SMART);
	// enable Visual Studio 2005 style docking window auto-hide behavior
//	EnableAutoHidePanes(CBRS_ALIGN_ANY);

	// Load menu item image (not placed on any standard toolbars):
//	CMFCToolBar::AddToolBarForImageCollection(IDR_MENU_IMAGES, theApp.m_bHiColorIcons ? IDB_MENU_IMAGES_24 : 0);

	return 0;
}


// CMapPrintFrame diagnostics

#ifdef _DEBUG
void CMapPrintFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CMapPrintFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}
#endif //_DEBUG


// CMapPrintFrame message handlers



void CMapPrintFrame::OnFilePrint()
{
	if (((CMainFrame*)AfxGetMainWnd())->IsPrintPreview())
	{
		PostMessage(WM_COMMAND, AFX_ID_PREVIEW_PRINT);
	}
}

void CMapPrintFrame::OnFilePrintPreview()
{
	if (((CMainFrame*)AfxGetMainWnd())->IsPrintPreview())
	{
		PostMessage(WM_COMMAND, AFX_ID_PREVIEW_CLOSE);  // force Print Preview mode closed
	}
}

void CMapPrintFrame::OnUpdateFilePrintPreview(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(((CMainFrame*)AfxGetMainWnd())->IsPrintPreview());
}

void CMapPrintFrame::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CMDIChildWndEx::OnSettingChange(uFlags, lpszSection);
//	m_wndOutput.UpdateFonts();
}
void CMapPrintFrame::CreateDocumentColors()
{
	typedef struct
	{
		COLORREF color;
		TCHAR* szName;
	}
	ColorTableEntry;

	int i = 0;
	int nNumColours = 0;

	static ColorTableEntry colorsMain[] =
	{
		{ RGB(255, 255, 255), _T("White, Background 1") },
		{ RGB(0, 0, 0), _T("Black, Text 1") },
		{ RGB(238, 236, 225), _T("Tan, Background 2") },
		{ RGB(31, 73, 125), _T("Dark Blue, Text 2") },
		{ RGB(79, 129, 189), _T("Blue, Accent 1") },
		{ RGB(192, 80, 77), _T("Red, Accent 2") },
		{ RGB(155, 187, 89), _T("Olive Green, Accent 3") },
		{ RGB(128, 100, 162), _T("Purple, Accent 4") },
		{ RGB(75, 172, 198), _T("Aqua, Accent 5") },
		{ RGB(245, 150, 70), _T("Orange, Accent 6") }
	};

	static ColorTableEntry colorsAdditional[] =
	{
		{ RGB(242, 242, 242), _T("White, Background 1, Darker 5%") },
		{ RGB(127, 127, 127), _T("Black, Text 1, Lighter 50%") },
		{ RGB(214, 212, 202), _T("Tan, Background 2, Darker 10%") },
		{ RGB(210, 218, 229), _T("Dark Blue, Text 2, Lighter 80%") },
		{ RGB(217, 228, 240), _T("Blue, Accent 1, Lighter 80%") },
		{ RGB(244, 219, 218), _T("Red, Accent 2, Lighter 80%") },
		{ RGB(234, 241, 221), _T("Olive Green, Accent 3, Lighter 80%")},
		{ RGB(229, 223, 235), _T("Purple, Accent 4, Lighter 80%") },
		{ RGB(216, 237, 242), _T("Aqua, Accent 5, Lighter 80%") },
		{ RGB(255, 234, 218), _T("Orange, Accent 6, Lighter 80%") },
		{ RGB(215, 215, 215), _T("White, Background 1, Darker 15%") },
		{ RGB(89, 89, 89), _T("Black, Text 1, Lighter 35%") },
		{ RGB(177, 176, 167), _T("Tan, Background 2, Darker 25%") },
		{ RGB(161, 180, 201), _T("Dark Blue, Text 2, Lighter 60%") },
		{ RGB(179, 202, 226), _T("Blue, Accent 1, Lighter 60%") },
		{ RGB(233, 184, 182), _T("Red, Accent 2, Lighter 60%") },
		{ RGB(213, 226, 188), _T("Olive Green, Accent 3, Lighter 60%")},
		{ RGB(203, 191, 215), _T("Purple, Accent 4, Lighter 60%") },
		{ RGB(176, 220, 231), _T("Aqua, Accent 5, Lighter 60%") },
		{ RGB(255, 212, 181), _T("Orange, Accent 6, Lighter 60%") },
		{ RGB(190, 190, 190), _T("White, Background 1, Darker 25%") },
		{ RGB(65, 65, 65), _T("Black, Text 1, Lighter 25%") },
		{ RGB(118, 117, 112), _T("Tan, Background 2, Darker 35%") },
		{ RGB(115, 143, 175), _T("Dark Blue, Text 2, Lighter 40%") },
		{ RGB(143, 177, 213), _T("Blue, Accent 1, Lighter 40%") },
		{ RGB(222, 149, 147), _T("Red, Accent 2, Lighter 40%") },
		{ RGB(192, 213, 155), _T("Olive Green, Accent 3, Lighter 40%")},
		{ RGB(177, 160, 197), _T("Purple, Accent 4, Lighter 40%") },
		{ RGB(137, 203, 218), _T("Aqua, Accent 5, Lighter 40%") },
		{ RGB(255, 191, 145), _T("Orange, Accent 6, Lighter 40%") },
		{ RGB(163, 163, 163), _T("White, Background 1, Darker 35%") },
		{ RGB(42, 42, 42), _T("Black, Text 1, Lighter 15%") },
		{ RGB(61, 61, 59), _T("Tan, Background 2, Darker 50%") },
		{ RGB(20, 57, 92), _T("Dark Blue, Text 2, Darker 25%") },
		{ RGB(54, 96, 139), _T("Blue, Accent 1, Darker 25%") },
		{ RGB(149, 63, 60), _T("Red, Accent 2, Darker 25%") },
		{ RGB(114, 139, 71), _T("Olive Green, Accent 3, Darker 25%") },
		{ RGB(97, 76, 119), _T("Purple, Accent 4, Darker 25%") },
		{ RGB(41, 128, 146), _T("Aqua, Accent 5, Darker 25%") },
		{ RGB(190, 112, 59), _T("Orange, Accent 6, Darker 25%") },
		{ RGB(126, 126, 126), _T("White, Background 1, Darker 50%") },
		{ RGB(20, 20, 20), _T("Black, Text 1, Lighter 5%") },
		{ RGB(29, 29, 28), _T("Tan, Background 2, Darker 90%") },
		{ RGB(17, 40, 64), _T("Dark Blue, Text 2, Darker 50%") },
		{ RGB(38, 66, 94), _T("Blue, Accent 1, Darker 50%") },
		{ RGB(100, 44, 43), _T("Red, Accent 2, Darker 50%") },
		{ RGB(77, 93, 49), _T("Olive Green, Accent 3, Darker 50%") },
		{ RGB(67, 53, 81), _T("Purple, Accent 4, Darker 50%") },
		{ RGB(31, 86, 99), _T("Aqua, Accent 5, Darker 50%") },
		{ RGB(126, 77, 42), _T("Orange, Accent 6, Darker 50%") },
	};

	static ColorTableEntry colorsStandard[] =
	{
		{ RGB(200, 15, 18), _T("Dark Red") },
		{ RGB(255, 20, 24), _T("Red") },
		{ RGB(255, 191, 40), _T("Orange") },
		{ RGB(255, 255, 49), _T("Yellow") },
		{ RGB(138, 207, 87), _T("Light Green") },
		{ RGB(0, 175, 84), _T("Green") },
		{ RGB(0, 174, 238), _T("Light Blue") },
		{ RGB(0, 111, 189), _T("Blue") },
		{ RGB(0, 36, 95), _T("Black") },
		{ RGB(114, 50, 157), _T("Purple") },
	};

	m_lstMainColors.RemoveAll();
	nNumColours = sizeof(colorsMain) / sizeof(ColorTableEntry);

	for (i = 0; i < nNumColours; i++)
	{
		m_lstMainColors.AddTail(colorsMain[i].color);
		CMFCRibbonColorButton::SetColorName(colorsMain[i].color, colorsMain[i].szName);
	};

	m_lstAdditionalColors.RemoveAll();
	nNumColours = sizeof(colorsAdditional) / sizeof(ColorTableEntry);

	for (i = 0; i < nNumColours; i++)
	{
		m_lstAdditionalColors.AddTail(colorsAdditional[i].color);
		CMFCRibbonColorButton::SetColorName(colorsAdditional[i].color, colorsAdditional[i].szName);
	};

	m_lstStandardColors.RemoveAll();
	nNumColours = sizeof(colorsStandard) / sizeof(ColorTableEntry);

	for (i = 0; i < nNumColours; i++)
	{
		m_lstStandardColors.AddTail(colorsStandard[i].color);
		CMFCRibbonColorButton::SetColorName(colorsStandard[i].color, colorsStandard[i].szName);
	};
}

COLORREF CMapPrintFrame::GetColorFromColorButton(int nButtonID)
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;

	m_wndRibbonBar.GetElementsByID(nButtonID, arButtons);

	if (arButtons.GetSize() == 0)
	{
		return(COLORREF)-1;
	}

	CMFCRibbonColorButton* pColorButton = (CMFCRibbonColorButton*)arButtons.GetAt(0);

	COLORREF clr = pColorButton->GetColor();
	clr = pColorButton->GetHighlightedColor();
	if (clr == (COLORREF)-1)
	{
		clr = pColorButton->GetAutomaticColor();
	}

	return clr;
}

int CMapPrintFrame::GetWeightFromLineWeight(int nButtonID)
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;

	m_wndRibbonBar.GetElementsByID(nButtonID, arButtons);

	if (arButtons.GetSize() == 0)
	{
		return -1;
	}

	int weight = -1;
	CMFCRibbonGallery* pBtn = DYNAMIC_DOWNCAST(CMFCRibbonGallery, arButtons.GetAt(0));
	if (pBtn != NULL && pBtn->GetSelectedItem() != -1)
	{
		weight = pBtn->GetSelectedItem() + 1;
	}

	return weight;
}

BOOL CMapPrintFrame::GetStyleFromStyles(XStyle& style)
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;

	m_wndRibbonBar.GetElementsByID(ID_OBJECT_STYLES, arButtons);

	if (arButtons.GetSize() == 0)
	{
		return FALSE;
	}

	BOOL bRes = FALSE;

	CMFCRibbonGallery* pBtn = DYNAMIC_DOWNCAST(CMFCRibbonGallery, arButtons.GetAt(0));
	if (pBtn != NULL && pBtn->GetSelectedItem() != -1)
	{
		style = c_Styles[pBtn->GetSelectedItem()];
		bRes = TRUE;
	}

	return bRes;
}

void CMapPrintFrame::ActivateRibbonContextCategory(UINT uiCategoryID)
{
	if (m_wndRibbonBar.GetHideFlags() == 0)
	{
		m_wndRibbonBar.ActivateContextCategory(uiCategoryID);
	}
}

void CMapPrintFrame::UpdateContextTab(CMapPrintView* pCurrView)
{
	bool bEnable = pCurrView->m_selection.GetCount() > 0;
	SetRibbonContextCategory(bEnable ? ID_FORMAT_CONTEXT_TAB : 0);

	if (bEnable)
	{
		UpdateContextTabFromObject(pCurrView->m_selection);
	}
}

void CMapPrintFrame::SetRibbonContextCategory(UINT uiCategoryID)
{
	if (uiCategoryID != 0)
	{
		CMFCRibbonCategory* pActivaTab = ((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.GetActiveCategory();
		if (pActivaTab != NULL && pActivaTab->GetContextID() == uiCategoryID)
		{
			return;
		}
	}

	BOOL bRecalc = ((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.HideAllContextCategories();

	if (uiCategoryID != 0)
	{
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.ShowContextCategories(uiCategoryID);
		bRecalc = TRUE;
	}

	if (bRecalc)
	{
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.RecalcLayout();
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.RedrawWindow();

		SendMessage(WM_NCPAINT, 0, 0);
	}
}

void CMapPrintFrame::UpdateContextTabFromObject(CDrawObjList& list)
{
	int count = (int)list.GetCount();
	if (count == 0)
	{
		return;
	}

	COLORREF clrFill = (COLORREF)-1;
	COLORREF clrLine = (COLORREF)-1;
	int nLineWeight = -1;
	if (count == 1)
	{
		CDrawObj* pObj = list.GetHead();
		if (pObj->CanChangeFillColor() && pObj->IsEnableFill())
		{
			clrFill = pObj->GetFillColor();
		}
		if (pObj->CanChangeLineColor() && pObj->IsEnableLine())
		{
			clrLine = pObj->GetLineColor();
		}
		if (pObj->CanChangeLineWeight() && pObj->IsEnableLine())
		{
			nLineWeight = pObj->GetLineWeight() - 1;
		}
	}

	{
		CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_OBJECT_FILLCOLOR, arButtons);

		if (arButtons.GetSize() > 0)
		{
			for (int i = 0; i < arButtons.GetSize(); i++)
			{
				CMFCRibbonColorButton* pButton = DYNAMIC_DOWNCAST(CMFCRibbonColorButton, arButtons[i]);
				pButton->SetColor(clrFill);
			}
		}
	}

	{
		CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_OBJECT_LINECOLOR, arButtons);

		if (arButtons.GetSize() > 0)
		{
			for (int i = 0; i < arButtons.GetSize(); i++)
			{
				CMFCRibbonColorButton* pButton = DYNAMIC_DOWNCAST(CMFCRibbonColorButton, arButtons[i]);
				pButton->SetColor(clrLine);
			}
		}
	}

	{
		CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;
		((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.GetElementsByID(ID_OBJECT_LINEWEIGHT, arButtons);

		if (arButtons.GetSize() > 0)
		{
			for (int i = 0; i < arButtons.GetSize(); i++)
			{
				CRibbonListButton* pButton = DYNAMIC_DOWNCAST(CRibbonListButton, arButtons[i]);
				pButton->SelectItem(nLineWeight);
			}
		}
	}

	((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.RedrawWindow();
}

void CMapPrintFrame::AddContextTab_Format()
{
	// Load panel images:
	m_PanelImages.SetImageSize(CSize(16, 16));
	m_PanelImages.Load(IDB_RIBBON_ICONS);

	CMFCRibbonCategory* pCategory = ((CMainFrame*)AfxGetMainWnd())->m_wndRibbonBar.AddContextCategory(_T("Format"), _T("Drawing tools"), ID_FORMAT_CONTEXT_TAB, AFX_CategoryColor_Orange, IDB_RIBBON_FORMATSMALL, IDB_RIBBON_FORMATLARGE);
	pCategory->SetKeys(_T("jd"));

	// Create "Styles" panel
	CMFCRibbonPanel* pPanelStyles = pCategory->AddPanel(_T("Styles\nzs"), m_PanelImages.ExtractIcon(8));

	CMFCRibbonGallery* pBtnStyles = new CMFCRibbonGallery(ID_OBJECT_STYLES, _T("Styles\nk"), 0, 0, IDB_STYLES, 40);
	pBtnStyles->SetIconsInRow(7);
	pBtnStyles->EnableMenuResize(TRUE, TRUE);
	pPanelStyles->Add(pBtnStyles);

	std::auto_ptr<CMFCRibbonColorButton> apBtnFillColor(new CMFCRibbonColorButton(ID_OBJECT_FILLCOLOR, _T("Fill Color\nsf"), FALSE, 1, -1));
	apBtnFillColor->SetDefaultCommand(FALSE);
	apBtnFillColor->EnableAutomaticButton(_T("&Automatic"), RGB(128, 128, 128));
	apBtnFillColor->EnableOtherButton(_T("&More Fill Colors..."), _T("More Fill Colors"));
	apBtnFillColor->SetColumns(10);
	apBtnFillColor->SetColorBoxSize(CSize(17, 17));
	apBtnFillColor->AddColorsGroup(_T("Theme Colors"), m_lstMainColors);
	apBtnFillColor->AddColorsGroup(_T(""), m_lstAdditionalColors, TRUE);
	apBtnFillColor->AddColorsGroup(_T("Standard Colors"), m_lstStandardColors);
	apBtnFillColor->AddSubItem(new CMFCRibbonButton(ID_OBJECT_NOFILL, _T("&No Fill\nn"), 2));
	apBtnFillColor->SetColor((COLORREF)-1);
	pPanelStyles->Add(apBtnFillColor.release());

	std::auto_ptr<CMFCRibbonColorButton> apBtnLineColor(new CMFCRibbonColorButton(ID_OBJECT_LINECOLOR, _T("Line Color\nso"), FALSE, 3, -1));
	apBtnLineColor->SetDefaultCommand(FALSE);
	apBtnLineColor->EnableAutomaticButton(_T("&Automatic"), RGB(0, 0, 0));
	apBtnLineColor->EnableOtherButton(_T("&More Line Colors..."), _T("More Line Colors"));
	apBtnLineColor->SetColumns(10);
	apBtnLineColor->SetColorBoxSize(CSize(17, 17));
	apBtnLineColor->AddColorsGroup(_T("Theme Colors"), m_lstMainColors);
	apBtnLineColor->AddColorsGroup(_T(""), m_lstAdditionalColors, TRUE);
	apBtnLineColor->AddColorsGroup(_T("Standard Colors"), m_lstStandardColors);
	apBtnLineColor->AddSubItem(new CMFCRibbonButton(ID_OBJECT_NOLINE, _T("&No Line\nn"), 2));
	apBtnLineColor->SetColor((COLORREF)-1);
	pPanelStyles->Add(apBtnLineColor.release());

	CStringArray sa;
	sa.Add(_T("1 pt"));
	sa.Add(_T("2 pt"));
	sa.Add(_T("3 pt"));
	sa.Add(_T("4 pt"));
	sa.Add(_T("5 pt"));
	sa.Add(_T("6 pt"));
	sa.Add(_T("7 pt"));

	std::auto_ptr<CRibbonListButton> apBtnLineWeight(new CRibbonListButton(ID_OBJECT_LINEWEIGHT, _T("Line Weight\nsw"), 4, -1, IDB_LINEWEIGHT, 96, sa));
	apBtnLineWeight->AddSubItem(new CMFCRibbonButton(ID_OBJECT_LINEWEIGHT_MORE, _T("More &Lines..."), 5, -1));
	apBtnLineWeight->EnableMenuResize(TRUE, TRUE); // Vertical only
	pPanelStyles->Add(apBtnLineWeight.release());

#ifdef ENABLE_RIBBON_LAUNCH_BUTTON
	pPanelStyles->EnableLaunchButton(ID_OBJECT_PROPERTIES, 6, _T("fa"));
#endif // ENABLE_RIBBON_LAUNCH_BUTTON

	// Create "Arrange" panel
	CMFCRibbonPanel* pPanelArrange = pCategory->AddPanel(_T("Arrange\nzj"), m_PanelImages.ExtractIcon(3));

	pPanelArrange->Add(new CMFCRibbonButton(ID_OBJECT_MOVETOFRONT, _T("Move to Front\nmf"), 7, 1));
	pPanelArrange->Add(new CMFCRibbonButton(ID_OBJECT_MOVEFORWARD, _T("Move Forward\nmw"), 9, 3));
	pPanelArrange->Add(new CMFCRibbonButton(ID_OBJECT_MOVEBACK, _T("Move Backward\nmd"), 10, 4));
	pPanelArrange->Add(new CMFCRibbonButton(ID_OBJECT_MOVETOBACK, _T("Move to Back\nmb"), 8, 2));
}

LRESULT CMapPrintFrame::OnHighlightRibbonListItem(WPARAM wp, LPARAM lp)
{
	int nIndex = (int)wp;

	CMFCRibbonBaseElement* pElem = (CMFCRibbonBaseElement*)lp;
	ASSERT_VALID(pElem);

	const UINT uiCommand = pElem->GetID();

	CFrameWnd* pFrame = GetActiveFrame();
	if (pFrame == NULL)
	{
		return 0;
	}

	CMapPrintDoc* pDoc = (CMapPrintDoc*)pFrame->GetActiveDocument();
	if (pDoc == NULL)
	{
		return 0;
	}

	ASSERT_VALID(pDoc);

	CMapPrintView* pView = DYNAMIC_DOWNCAST(CMapPrintView, pFrame->GetActiveView());
	if (pView == NULL)
	{
		return 0;
	}

	if (uiCommand != ID_VIEW_PAPERCOLOR)
	{
		if (nIndex != -1)
		{
			pView->StorePreviewState();
		}
		else
		{
			pView->RestorePreviewState();
		}
	}

	switch (uiCommand)
	{
	case ID_VIEW_PAPERCOLOR:
	case ID_OBJECT_FILLCOLOR:
	case ID_OBJECT_LINECOLOR:
	{
		COLORREF color = ((CMFCRibbonColorButton*)pElem)->GetHighlightedColor();

		if (uiCommand == ID_VIEW_PAPERCOLOR)
		{
			pDoc->SetPreviewColor(color);
		}
		else if (nIndex != -1)
		{
			if (uiCommand == ID_OBJECT_FILLCOLOR)
			{
				pView->PreviewFillColor(color);
			}
			else
			{
				pView->PreviewLineColor(color);
			}
		}

		CMFCPopupMenu::UpdateAllShadows();
	}
	break;

	case ID_OBJECT_LINEWEIGHT:
		if (nIndex != -1)
		{
			pView->PreviewLineWeight(nIndex + 1);
			CMFCPopupMenu::UpdateAllShadows();
		}
		break;

	case ID_OBJECT_STYLES:
		if (nIndex != -1)
		{
			pView->PreviewStyle(c_Styles[nIndex].clrFill, c_Styles[nIndex].clrLine);
			CMFCPopupMenu::UpdateAllShadows();
		}
		break;
	}

	return 0;
}


// CMapPrintFrame message handlers
