
#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "mainfrm.h"
#include "LegendView.h"
#include "Resource.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
#define WM_USER_TREELAYERITEM (WM_USER + 64)
#define IDC_MYTREE 14322

/////////////////////////////////////////////////////////////////////////////
// CLegendView
__PROJECTMEMBER::~__PROJECTMEMBER()
{
	delete m_pCustomData;
	m_pCustomData = NULL;

}
__PROJECTLEAD::~__PROJECTLEAD()
{
	delete m_pCustomData;
	m_pCustomData = NULL;


	delete[] m_projMembers;
	m_projMembers = NULL;

}
__PROJECT::~__PROJECT()
{
	delete m_pCustomData;

	//Loop through the project leads and delete the custom data
	delete m_projLead;
	m_projLead = NULL;

	m_pCustomData = NULL;

}

CLegendView::CLegendView()
{
	m_hRoot = NULL;
	m_bDragging = FALSE;
	m_pimagelist = NULL;
	m_addFields = TRUE;

}

CLegendView::~CLegendView()
{
	delete m_wndLegendTreeView;
	delete 	m_pimagelist;
}

BEGIN_MESSAGE_MAP(CLegendView, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
	ON_MESSAGE(WM_USER_TREELAYERITEM, &CLegendView::OnAddTreLayerItem)
	ON_NOTIFY_REFLECT(TVN_ENDLABELEDIT, OnEndLabelEdit)
	ON_NOTIFY_REFLECT(TVN_BEGINDRAG, OnBeginDrag)
	ON_NOTIFY_REFLECT(TVN_BEGINRDRAG, OnBeginDrag)
	ON_NOTIFY_REFLECT(LVN_ITEMCHANGED, OnItemChanged)
	ON_NOTIFY_REFLECT(LVN_ITEMCHANGED, OnItemExpanding)
	//	ON_NOTIFY(NM_CLICK, )
	ON_WM_MOUSEMOVE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_ZOOM_LAYER, &CLegendView::OnZoomLayer)
	ON_COMMAND(ID_LEGOP_SAVELAYER_STYLE, &CLegendView::OnLegopSavelayerStyle)
	ON_COMMAND(ID_LEGOP_LOADLAYERSTYLE, &CLegendView::OnLegopLoadlayerstyle)
	ON_COMMAND(ID_LEGOP_OPENFILELOCATION, &CLegendView::OnLegopOpenfilelocation)
	ON_COMMAND(ID_MAPOBJECT_REMLAYER, &CLegendView::OnMapobjectRemlayer)
	ON_COMMAND(ID_LEGOP_PROPERTIES, &CLegendView::OnLegopProperties)

	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
//	ON_MESSAGE(TVN_SELECTION_CHANGED, OnTreeSelectionChanged)
//	ON_MESSAGE(TVN_ITEM_CHECK_TOGGLE, OnTreeItemChecked)
//	ON_COMMAND(IDM_BOLDITEM, OnBolditem)
//	ON_COMMAND(IDM_NORMALITEM, OnNormalItem)
//	ON_COMMAND(IDM_INSERT_AFTER, OnInsertAfter)
//	ON_COMMAND(IDM_INSERT_BEFORE, OnInsertBefore)
//	ON_COMMAND(IDM_COLOR, OnChangeColor)
//	ON_COMMAND(IDM_DELETE, OnDelete)
//	ON_COMMAND(IDM_ADDCHECKBOX, OnAddChkBox)
//	ON_COMMAND(IDM_REMOVECHKBOX, OnRemoveChkBox)
//	ON_COMMAND(IDM_DISABLE, OnDisable)
//	ON_COMMAND(IDM_ENABLE, OnEnable)
//	ON_WM_INITMENUPOPUP()
	ON_NOTIFY_REFLECT(NM_CLICK, OnClickTree1)
	ON_COMMAND(ID_LEGENDOPERATION_HIDELAYER, &CLegendView::OnLegendoperationHidelayer)
	ON_COMMAND(ID_LEGENDOPERATION_SHOWLAYER, &CLegendView::OnLegendoperationShowlayer)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWorkspaceBar message handlers
HCURSOR CLegendView::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

int CLegendView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// Create view:
	const DWORD Styles = WS_CHILD | WS_VISIBLE | TVS_HASLINES | TVS_HASBUTTONS | TVS_EDITLABELS | TVS_CHECKBOXES | TVS_LINESATROOT | TVS_TRACKSELECT | TVS_SINGLEEXPAND | LVS_SHOWSELALWAYS;
	if (!m_wndLegendTreeView.Create(Styles, rectDummy, this, IDC_MYTREE))
	{
		TRACE0("Failed to create file list\n");
		return -1;      // fail to create
	}
	m_wndLegendTreeView.SetExtendedStyle(0, LVS_EX_ONECLICKACTIVATE | LVS_EX_AUTOCHECKSELECT);


	// Load view images:
	m_LegendViewImages.Create(IDB_FILE_VIEW, 16, 0, RGB(255, 0, 255));
	m_LegendImages.Create(16, 16, ILC_COLOR4, 0, 1);
	m_Stateimagelist.Create(IDB_BITMAP_STATEBM, 16, 0, RGB(255, 0, 255));
//	m_wndLegendTreeView.SetImageList(&m_LegendImages, TVSIL_NORMAL);
	m_wndLegendTreeView.SetImageList(&m_LegendViewImages, TVSIL_NORMAL);

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_EXPLORER);
	m_wndToolBar.LoadToolBar(IDR_EXPLORER, 0, 0, TRUE /* Is locked */);

	OnChangeVisualStyle();

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));

	m_wndToolBar.SetOwner(this);

	// All commands will be routed via this control , not via the parent frame:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	return 0;
}

void CLegendView::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

int CLegendView::ChangeImageColor(int nImage, COLORREF color)
{

	CBitmap bitmap;// = new CBitmap();
	IMAGEINFO imInfo;
	m_LegendViewImages.GetImageInfo(nImage, &imInfo);
	CBitmap *SourceBm = bitmap.FromHandle(imInfo.hbmImage);

	// Changes the black pixel of CBitmap SourceBm into color
	// returns pointer to resulting bitmap
	BITMAP Bitmap;// = NULL;
	CBitmap newBitmap;// = new CBitmap();
	SourceBm->GetBitmap(&Bitmap);
	SetBitMapColor(*SourceBm, color, RGB(225, 225, 225));
/*
	if (pBitmap)
	{
		UINT nPlanes = pBitmap->bmPlanes;
		UINT nBitCount = pBitmap->bmWidthBytes;
		int Size = pBitmap->bmHeight * pBitmap->bmWidth;
		long* m_pwBmpBits = new long[Size - 1];
		long* pwBmpBits = (long*)pBitmap->bmBits;

		COLORREF Black = RGB(0, 0, 0);
		for (int i = 0; i < Size; i++)
		{
			if (pwBmpBits[i] == Black)
			{
				m_pwBmpBits[i] = color;

			}
			else
			{
				m_pwBmpBits[i] = pwBmpBits[i];
			}
		}

		newBitmap->CreateBitmap(pBitmap->bmWidth, pBitmap->bmHeight, nPlanes, nBitCount, m_pwBmpBits);
		m_LegendImages.Add(newBitmap, RGB(0, 0, 0));
		m_LegendImages.Add(SourceBm, RGB(0, 0, 0));

	}
	*/
	m_LegendImages.Add(&newBitmap, RGB(0, 0, 0));
	m_LegendImages.Add(SourceBm, RGB(0, 0, 0));

	return m_LegendImages.GetImageCount() - 1;
	
}
void CLegendView::SetBitMapColor(CBitmap& bmp, COLORREF color, COLORREF excludeColor)
{
	CClientDC dc(this);

	//Get bitmap size and height
	BITMAP bm;
	bmp.GetBitmap(&bm);

//	WORD biBits = 32 * bm.bmPlanes;
	WORD biBits = 16 * bm.bmPlanes;

	//Get the info about the bitmap
	BITMAPINFO bi;
	ZeroMemory(&bi, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biHeight = bm.bmHeight;
	bi.bmiHeader.biWidth = bm.bmWidth;
	bi.bmiHeader.biPlanes = bm.bmPlanes;
	bi.bmiHeader.biBitCount = biBits;

	//Get the size of the bitmap in number of bytes.Pass 5th param as NULL.So 
	//that it will give  you the size
	GetDIBits(dc, bmp, 0, bm.bmHeight, NULL, &bi, DIB_RGB_COLORS);

	//Next create the array of bytes to get the color values
	//NOTE: lower bottom of the bitmap is origin to take the bytes.i.e, the lower bottom
	//line is first parsed,then the line above the lower bottom etc.,
	int nbBytes = bi.bmiHeader.biSizeImage;
	LPBYTE pBits = new BYTE[nbBytes];

	//Get the color values from the bitmap
	GetDIBits(dc, bmp, 0, bm.bmHeight, pBits, &bi, DIB_RGB_COLORS);

	int byteCtr = 0;

	//if (bi.bmiHeader.biBitCount == 32)
	if (bi.bmiHeader.biBitCount == 16)
	{
	//if biBitCount = 32 then each pixel is represented by 32 bits.That is 4 bytes.
	//Highbyte is not used.RGB is in reversed order i.e, 2,1,0 and not 0,1,2
	for (; byteCtr < nbBytes / 4; byteCtr++)
	{
		BYTE red = pBits[byteCtr * 4 + 2];
		BYTE green = pBits[byteCtr * 4 + 1];
		BYTE blue = pBits[byteCtr * 4 + 0];

		COLORREF col = RGB(red, green, blue);

		if (col != excludeColor)
		{
			pBits[byteCtr * 4 + 2] = GetRValue(color);
			pBits[byteCtr * 4 + 1] = GetGValue(color);
			pBits[byteCtr * 4 + 0] = GetBValue(color);
		}
	}
	//Set the newly set color array to the bitmap
	SetDIBits(dc, bmp, 0, bm.bmHeight, pBits, &bi, DIB_RGB_COLORS);
	delete[] pBits;
	pBits = NULL;
	//SaveBitmap( dc.GetSafeHdc(),bmp,"D:\\chk.bmp");
    }
}

LRESULT CLegendView::OnAddTreLayerItem(WPARAM wParam, LPARAM lParam)
{
	_map = (CDMap*)lParam;
	IShapefilePtr _sf = nullptr;
	_sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
	m_addFields = (bool)wParam;
	m_wndLegendTreeView.DeleteAllItems();
	m_hRoot = NULL;
	long r = _map->GetNumLayers();
	for (long layerHandle = 0; layerHandle < _map->GetNumLayers(); layerHandle++)
	{

		_sf = _map->get_Shapefile(layerHandle);
		FillLegendView(_sf, layerHandle);
	}
	if (m_wndLegendTreeView.GetCount() == 1)
	{
		m_wndLegendTreeView.Select(m_hRoot, 0);
		m_wndLegendTreeView.SetCheck(m_hRoot);
	}

	AdjustLayout();
	LRESULT lResult = 0;
	return lResult;
}

void CLegendView::InitializeTree()
{
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	TVINSERTSTRUCT tvInsert;
	tvInsert.hParent = NULL;
	tvInsert.hInsertAfter = TVI_ROOT;
	tvInsert.item.mask = TVIF_IMAGE | TVIF_TEXT | TVIF_SELECTEDIMAGE | TVIF_HANDLE | TVIF_STATE | TVIF_CHILDREN;
	tvInsert.item.pszText = _T("Data Layers ");
	tvInsert.item.stateMask = TVIS_SELECTED | TVIS_STATEIMAGEMASK;
	tvInsert.item.iImage = 0;
	tvInsert.item.iSelectedImage = 1;
	tvInsert.item.cChildren = 1;
	m_hRoot = pWndTree->InsertItem(&tvInsert);
	pWndTree->Expand(m_hRoot, TVE_EXPAND);
	m_wndLegendTreeView.SetBkColor(RGB(255, 255, 255));

}
	
void CLegendView::FillLegendView(IShapefilePtr sf, int layerHandle)
{
	if (!m_hRoot)
		InitializeTree();

	if (sf == nullptr)
		return;
	HTREEITEM hRoot = NULL;
	HTREEITEM hSrc = NULL;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	OLE_COLOR color = sf->DefaultDrawingOptions->FillColor;
	CString fn = CString(sf->Filename);
	if (!fn.IsEmpty())
	{
	int n = fn.ReverseFind('\\') + 1;
	fn = fn.Right(fn.GetLength() - n);

	}
	else
	{
		fn.Format(_T("Unnamed Layer%d"),  layerHandle);
	}


	TVINSERTSTRUCT tvInsert;
	int nImage = 0;
	tvInsert.hParent = m_hRoot;
	tvInsert.hInsertAfter = TVI_LAST;
	tvInsert.item.stateMask = TVIS_SELECTED | TVIS_STATEIMAGEMASK | TVIS_OVERLAYMASK;
	tvInsert.item.mask = TVIF_IMAGE | TVIF_TEXT | TVIF_SELECTEDIMAGE | TVIF_HANDLE | TVIF_STATE | TVIF_CHILDREN;
	tvInsert.item.cChildren = 1;
	tvInsert.item.pszText = fn.GetBuffer();
	switch (sf->ShapefileType)
	{
	case _MapWinGIS::ShpfileType::SHP_POLYGON:
	case _MapWinGIS::ShpfileType::SHP_POLYGONM:
	case _MapWinGIS::ShpfileType::SHP_POLYGONZ:
	{
		nImage = 6;// ChangeImageColor(6, color);
	//	tvInsert.item.iImage = nImage;
	//	tvInsert.item.iSelectedImage = nImage + 1;
		break;
	}
	case _MapWinGIS::ShpfileType::SHP_POLYLINE:
	case _MapWinGIS::ShpfileType::SHP_POLYLINEM:
	case _MapWinGIS::ShpfileType::SHP_POLYLINEZ:
	{
		nImage = 4;// ChangeImageColor(4, color);
	//	tvInsert.item.iImage = nImage;
	//	tvInsert.item.iSelectedImage = nImage + 1;
		break;
	}
	case _MapWinGIS::ShpfileType::SHP_POINT:
	case _MapWinGIS::ShpfileType::SHP_POINTZ:
	case _MapWinGIS::ShpfileType::SHP_POINTM:
	{
		nImage = 8;// ChangeImageColor(8, color);
	//	tvInsert.item.iImage = nImage;
	//	tvInsert.item.iSelectedImage = nImage + 1;
		break;
	}
	case _MapWinGIS::ShpfileType::SHP_MULTIPOINT:
	case _MapWinGIS::ShpfileType::SHP_MULTIPOINTM:
	case _MapWinGIS::ShpfileType::SHP_MULTIPOINTZ:
	{
		;
		break;
	}
	case _MapWinGIS::ShpfileType::SHP_MULTIPATCH:
		break;
	case _MapWinGIS::ShpfileType::SHP_NULLSHAPE:
		break;
	default:
		break;
	}
	tvInsert.item.iImage = nImage;
	tvInsert.item.iSelectedImage = nImage + 1;
	hRoot = pWndTree->InsertItem(&tvInsert);
	pWndTree->Expand(hRoot, TVE_EXPAND);
	pWndTree->SetItemData(hRoot, (DWORD_PTR)layerHandle);
	pWndTree->SelectItem(hRoot);
	if (m_addFields)
	{
		for (int i = 0; i < sf->NumFields; i++)
		{
			TVINSERTSTRUCT tvInsert;
			tvInsert.hParent = hRoot;
			tvInsert.hInsertAfter = TVI_LAST;
			tvInsert.item.mask =  TVIF_TEXT;
			tvInsert.item.pszText = sf->Field[i]->Name;
			tvInsert.item.stateMask = TVIS_SELECTED;
			hSrc = pWndTree->InsertItem(&tvInsert);
		}
		pWndTree->Expand(hSrc, TVE_EXPAND);
	}
	if(m_hRoot)
		pWndTree->Expand(m_hRoot, TVE_EXPAND);

}

void CLegendView::CheckSiblings(BOOL bCheck, HTREEITEM hItem)
{
	// check or uncheck the child items recursively
	// also expand the item if checking its children
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	HTREEITEM hNextItem;
	if (bCheck)
		pWndTree->Expand(hItem, TVE_EXPAND);

	hNextItem = pWndTree->GetChildItem(hItem);
	while (hNextItem)
	{
		pWndTree->SetCheck(hNextItem, bCheck);
		if (pWndTree->ItemHasChildren(hNextItem))
			CheckSiblings(bCheck, hNextItem);
		hNextItem = pWndTree->GetNextItem(hNextItem, TVGN_NEXT);
	}
}

void CLegendView::OnClickTree1(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint    point;
	UINT      uFlags = 0;
	HTREEITEM hItem;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	GetCursorPos(&point);
	pWndTree->ScreenToClient(&point);
	hItem = pWndTree->HitTest(point, &uFlags);
	BOOL bCheck = false;
	if (hItem)
	{
		// There is an item under the cursor.
		// See what exactly was under the cursor:
		switch (uFlags)
		{
		case TVHT_ONITEMSTATEICON://working
			if (hItem && pWndTree->ItemHasChildren(hItem) && pWndTree->GetCheck(hItem))
				bCheck = FALSE;
			else if (hItem && pWndTree->ItemHasChildren(hItem) && !pWndTree->GetCheck(hItem))
				bCheck = TRUE;
			CheckSiblings(bCheck, hItem);

			break;

			// ...and so on
		}
	}

	*pResult = 0;
}
long CLegendView::GetSelectedLayer()
    {
// Expand the selected item and make it visible, if possible.
	HTREEITEM hParent;
	if ((hParent = m_wndLegendTreeView.GetSelectedItem()) == NULL)
	{
			MessageBox(L"No Selected Layer to draw into; Hint:Select a legend layer and try again", L"Error", MB_OK);
			return -1;
	}
     DWORD_PTR  pDWord = m_wndLegendTreeView.GetItemData(hParent);
     if (m_wndLegendTreeView.ItemHasChildren(hParent))
     {
		 m_wndLegendTreeView.Expand(hParent, TVE_EXPAND);
		 m_wndLegendTreeView.EnsureVisible(hParent);
    }    
    return long(pDWord);
}

void CLegendView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CTreeCtrl* pWndTree = (CTreeCtrl*) &m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	if (pWnd != pWndTree)
	{
		CDockablePane::OnContextMenu(pWnd, point);
		return;
	}

	if (point != CPoint(-1, -1))
	{
		// Select clicked item:
		CPoint ptTree = point;
		pWndTree->ScreenToClient(&ptTree);

		UINT flags = 0;
		HTREEITEM hTreeItem = pWndTree->HitTest(ptTree, &flags);
		if (hTreeItem != NULL)
		{
			pWndTree->SelectItem(hTreeItem);
		}
	}
	CMenu menu;
	menu.LoadMenu(IDR_MENU_LEGEND_POPUP);
	pWndTree->SetFocus();
	theApp.GetContextMenuManager()->TrackPopupMenu(menu.m_hMenu, point.x, point.y, this/*, TRUE*/);
}

void CLegendView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndLegendTreeView.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + cyTlb + 1, rectClient.Width() - 2, rectClient.Height() - cyTlb - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}

void CLegendView::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	CRect rectTree;
	m_wndLegendTreeView.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}

void CLegendView::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);

	m_wndLegendTreeView.SetFocus();
}

void CLegendView::OnChangeVisualStyle ()
{
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_EXPLORER_24 : IDR_EXPLORER, 0, 0, TRUE /* Locked */);

	m_LegendViewImages.DeleteImageList();

	UINT uiBmpId = theApp.m_bHiColorIcons ? IDB_FILE_VIEW_24 : IDB_FILE_VIEW;

	CBitmap bmp;
	if (!bmp.LoadBitmap(uiBmpId))
	{
		TRACE(_T("Can't load bitmap: %x\n"), uiBmpId);
		ASSERT(FALSE);
		return;
	}

	BITMAP bmpObj;
	bmp.GetBitmap(&bmpObj);

	UINT nFlags = ILC_MASK;

	nFlags |= (theApp.m_bHiColorIcons) ? ILC_COLOR24 : ILC_COLOR4;

	m_LegendViewImages.Create(16, bmpObj.bmHeight, nFlags, 0, 0);
	m_LegendViewImages.Add(&bmp, RGB(255, 0, 255));

	m_wndLegendTreeView.SetImageList(&m_LegendViewImages, TVSIL_NORMAL);
}


BOOL CLegendView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	LPNMHDR lpnmh = (LPNMHDR)lParam;
	TVHITTESTINFO ht = { 0 };
	if ((lpnmh->code == NM_CLICK) && (lpnmh->idFrom == IDC_MYTREE))
	{
		CPoint pt;
		::GetCursorPos(&pt);
	
		//Cursor position is in screen coordiantes.Convert it to the client
		//Systen
		ScreenToClient(&pt);
		UINT flags = TVHT_ONITEMSTATEICON | TVHT_ONITEMBUTTON | TVHT_ONITEMICON;
		HTREEITEM hItem = pWndTree->HitTest(pt, &flags);
		if (hItem)
		{
			pWndTree->SetCheck(hItem, !pWndTree->GetCheck(hItem));
			CheckSiblings(!pWndTree->GetCheck(hItem), hItem);

		}
//		if (TVHT_ONITEMSTATEICON | TVHT_ONITEMBUTTON | TVHT_ONITEMICON	/*& ht.flags*/)
//		{
			;// _map->put_LayerVisible(GetSelectedLayer(), pWndTree->GetCheck(hItem));
//		}
	}

	return CDockablePane::OnNotify(wParam, lParam, pResult);
}

void CLegendView::OnDestroy()
{
//	if(m_LegendViewImages)
//	    delete m_LegendViewImages;
}

BOOL CLegendView::IsChildNodeOf(HTREEITEM hitemChild, HTREEITEM hitemSuspectedParent)
{
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	do
	{
		if (hitemChild == hitemSuspectedParent)
			break;
	} while ((hitemChild = pWndTree->GetParentItem(hitemChild)) != NULL);

	return (hitemChild != NULL);
}

void CLegendView::OnEndLabelEdit(LPNMHDR pnmhdr, LRESULT *pLResult)
{
//	TV_DISPINFO     *ptvinfo;
//	NMHDDISPINFO    *ptvinfo;
	TVITEM *ptvItem;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	ptvItem = (TVITEM*)pnmhdr;
	if (ptvItem->pszText != NULL)
	{
		ptvItem->mask = TVIF_TEXT;
		pWndTree->SetItem(ptvItem);
	}
	*pLResult = TRUE;
}
void CLegendView::OnItemExpanding(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMTREEVIEW* pNMTreeView = (NMTREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	//If the click is on the checkbox then dont allow expand/collpase
	if (!m_bAllowExpand)
	{
		*pResult = 1;

	//	CUSTNMHDR chdr;
	//	chdr.m_hdr.hwndFrom = m_hWnd;
	//	chdr.m_hdr.idFrom = ::GetDlgCtrlID(m_hWnd);
	//	chdr.m_hdr.code = TVN_STATEICON_CLICKED;
	//	chdr.m_hItem = pNMTreeView->itemNew.hItem;
	//	chdr.m_data = (PCUSTOMITEMDATA)GetItemData(pNMTreeView->itemNew.hItem);
	//	SendMessage(TVN_STATEICON_CLICKED, (WPARAM)&chdr, (LPARAM)chdr.m_hdr.idFrom);
		return;
	}

	//Get the item data
//	PCUSTOMITEMDATA pData = (PCUSTOMITEMDATA)GetItemData(pNMTreeView->itemNew.hItem);

	//Similarly if the item is disabled dont allow expand
//	if (!pData->m_bEnable && pNMTreeView->action == TVE_EXPAND)
//	{
//		*pResult = 1;
//		return;
//	}

	bool bItemExpanded = false;
	if (pNMTreeView->action == TVE_EXPAND)
		bItemExpanded = true;


	//Set image based on expand/collpase state
//	pWndTree->SetExpandImage(pNMTreeView->itemNew.hItem, bItemExpanded);
	*pResult = 0;
}

void CLegendView::OnMouseMove(UINT nFlags, CPoint point)
{
	HTREEITEM           hitem;
	UINT                flags = 0;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	m_pimagelist = m_wndLegendTreeView.CreateDragImage(pWndTree->HitTest(point, &flags));

	if (m_bDragging)
	{
		ASSERT(m_LegendViewImages != NULL);
		m_pimagelist->DragMove(point);
		if (((hitem = pWndTree->HitTest(point, &flags)) != NULL) && (TVHT_ONITEM & flags))
		{
			m_pimagelist->DragLeave(this);
			pWndTree->SelectDropTarget(hitem);
			m_hitemDrop = hitem;
			m_pimagelist->DragEnter(this, point);
		}
	}
	CWnd::OnMouseMove(nFlags, point);
//	CTreeCtrl::OnMouseMove(nFlags, point);
}

BOOL CLegendView::TransferItem(HTREEITEM hitemDrag, HTREEITEM hitemDrop)
{
	TV_INSERTSTRUCT     tvstruct;
	TCHAR               sztBuffer[50];
	HTREEITEM           hNewItem, hFirstChild;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	// avoid an infinite recursion situation
	tvstruct.item.hItem = hitemDrag;
	tvstruct.item.cchTextMax = 49;
	tvstruct.item.pszText = sztBuffer;
	tvstruct.item.mask = TVIF_CHILDREN | TVIF_HANDLE | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_TEXT;
	pWndTree->GetItem(&tvstruct.item);  // get information of the dragged element
	tvstruct.hParent = hitemDrop;
	tvstruct.hInsertAfter = TVI_SORT;
	tvstruct.item.mask = TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_TEXT;
	hNewItem = pWndTree->InsertItem(&tvstruct);

	while ((hFirstChild = pWndTree->GetChildItem(hitemDrag)) != NULL)
	{
		TransferItem(hFirstChild, hNewItem);  // recursively transfer all the items
		pWndTree->DeleteItem(hFirstChild);        // delete the first child and all its children
	}
	return TRUE;
}
/*
void CLegendView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your specialized code here and/or call the base class
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	UINT                flags;
	TVHITTESTINFO ht = { 0 };
	HTREEITEM hItem = pWndTree->HitTest(point, &flags);

	if (TVHT_ONITEMSTATEICON & flags)
	{
		_map->put_LayerVisible(GetSelectedLayer(), pWndTree->GetCheck(hItem));
	}

	CWnd::OnLButtonDown(nFlags, point);
}
*/
void CLegendView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	TVHITTESTINFO tvHitInfo;
	tvHitInfo.pt = point;

	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	UINT  flags = 0;
	HTREEITEM hClickedItem = pWndTree->HitTest(point, &flags);

	m_bAllowExpand = true;

	//Handling the click on the check box. 
	//If the click is ON the item icon find out whethere it is ON the check box
	//or on the image
	if (hClickedItem)
	{
		{
			if (flags & TVHT_ONITEMICON)
			{
				CPoint pt = point;

				//Convert the point from client to screen coordinate
				ClientToScreen(&pt);

				//Get the full rect area
				CRect fullRect;
				pWndTree->GetItemRect(hClickedItem, &fullRect, FALSE);
				//Convert the rect into screen ordinates
				ClientToScreen(&fullRect);

				//Get the rect area of the label
				CRect labelRect;
				pWndTree->GetItemRect(hClickedItem, &labelRect, TRUE);

				//Convert the rect into screen ordinates
				ClientToScreen(&labelRect);

				//Get the rect of the image
				CRect imgRect;
				imgRect.left = fullRect.left;
				imgRect.top = fullRect.top;
				imgRect.right = imgRect.left + (labelRect.left - fullRect.left);
				imgRect.bottom = fullRect.bottom;

				//ImgRect contains both the check box image and image of the button
				//We want to know whether the check box is clicked or not. So get
				//the left half of the ImgRect which is nothing but the check box rect.
				int imgW, imgH;
				ImageList_GetIconSize(m_LegendImages.GetSafeHandle(), &imgW, &imgH);
				imgRect.right -= imgW / 2;

				//Now check the click point is there in this rect. If so the click is on the
				//check box of the item
				if (imgRect.PtInRect(pt))
				{
					m_bAllowExpand = false;
			//		CUSTNMHDR chdr;
			//		chdr.m_hdr.hwndFrom = m_hWnd;
			//		chdr.m_hdr.idFrom = ::GetDlgCtrlID(m_hWnd);
			//		chdr.m_hdr.code = TVN_STATEICON_CLICKED;
			//		chdr.m_hItem = hClickedItem;
			//		chdr.m_data = (PCUSTOMITEMDATA)GetItemData(hClickedItem);
			//		SendMessage(TVN_STATEICON_CLICKED, (WPARAM)&chdr, (LPARAM)chdr.m_hdr.idFrom);
					return;
				}
			}
		}
	}


	//If the click is not on the item and not on the item button means enable the
	//banding
	/*
	if (!(tvHitInfo.flags & TVHT_ONITEM) && !(tvHitInfo.flags & TVHT_ONITEMBUTTON))
	{
		if (GetEditControl())
		{
			CTreeCtrl::OnLButtonDown(nFlags, point);
			return;
		}

		//if there is no selected item then ON the banding
		m_bIsBandingON = true;

		//Store the starting point
		m_startPt = m_endPt = point;

		//Remove the selection
		int i = 0;
		for (; i < m_vecSelectedItems.size(); i++)
		{
			HTREEITEM hItem = m_vecSelectedItems[i];
			pWndTree->SetItemState(m_vecSelectedItems[i], ~TVIS_SELECTED, TVIS_SELECTED);
		}

		//This is important.If you dont select the NULL item, the GetSelectedItem will
		//always return the previous selected item.For example,select item1.Click the mouse
		//button somewhere on the tree and not on any of the tree item. So in previous loop
		//we have removed the selection flag of item1 [ highlighting of the items goes].
		//Now again click on item1.But the tree gives the item1 as selected [eventhough it is
		//not highlighted ]item1 and because of this we are not able to select item1.So make
		//forcefully that no item is selected by calling SelectItem(NULL ).Now it works.Great!!!!
		SelectItem(NULL);

		//Send the notification to the parent dialog about the selected items.
		//Collect the selected items. May be parent may seek this data.
	//	CollectSelectedItems();
	//	GetParent()->SendMessage(TVN_SELECTION_CHANGED, (WPARAM)(&m_vecSelectedItems), NULL);
		SetCapture();
		return;
	}
	*/

	//(no need to) Capture the mouse
	//SetCapture();
	pWndTree->Invalidate();
	CWnd::OnLButtonDown(nFlags, point);

}

void CLegendView::OnButtonUp()
{
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	if (m_bDragging)
	{
		ASSERT(m_pimagelist != NULL);
		m_pimagelist->DragLeave(this);
		m_pimagelist->EndDrag();
		delete m_pimagelist;
		m_pimagelist = NULL;

		if (m_hitemDrag != m_hitemDrop && !IsChildNodeOf(m_hitemDrop, m_hitemDrag) &&
			pWndTree->GetParentItem(m_hitemDrag) != m_hitemDrop)
		{
			TransferItem(m_hitemDrag, m_hitemDrop);
			pWndTree->DeleteItem(m_hitemDrag);
		}
		else
			MessageBeep(0);

		ReleaseCapture();
		m_bDragging = FALSE;
		pWndTree->SelectDropTarget(NULL);
	}
}

void CLegendView::OnLButtonUp(UINT nFlags, CPoint point)
{
	OnButtonUp();
	CWnd::OnLButtonUp(nFlags, point);
}

void CLegendView::OnRButtonUp(UINT nFlags, CPoint point)
{
	OnButtonUp();
	CWnd::OnRButtonUp(nFlags, point);
}

void CLegendView::OnItemChanged(LPNMHDR pnmhdr, LRESULT *pLResult)
{

}

void CLegendView::OnBeginDrag(LPNMHDR pnmhdr, LRESULT *pLResult)
{
	CPoint      ptAction;
	UINT        nFlags = 0;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);

	GetCursorPos(&ptAction);
	ScreenToClient(&ptAction);
	ASSERT(!m_bDragging);
	m_bDragging = TRUE;
	m_hitemDrag = pWndTree->HitTest(ptAction, &nFlags);
	m_hitemDrop = NULL;

	ASSERT(m_pimagelist == NULL);
	m_pimagelist = pWndTree->CreateDragImage(m_hitemDrag);  // get the image list for dragging
	m_pimagelist->DragShowNolock(TRUE);
	m_pimagelist->SetDragCursorImage(0, CPoint(0, 0));
	m_pimagelist->BeginDrag(0, CPoint(0, 0));
	m_pimagelist->DragMove(ptAction);
	m_pimagelist->DragEnter(this, ptAction);
	SetCapture();
}

void CLegendView::OnZoomLayer()
{
	_map->ZoomToLayer(GetSelectedLayer());
}


void CLegendView::OnLegopSavelayerStyle()
{
	// TODO: Add your command handler code here
}


void CLegendView::OnLegopLoadlayerstyle()
{
	// TODO: Add your command handler code here
}


void CLegendView::OnLegopOpenfilelocation()
{
	// TODO: Add your command handler code here
}


void CLegendView::OnMapobjectRemlayer()
{
	HTREEITEM hItem;
	long layerHandle;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	//Check if there is an item selected in the treeview
	if ((hItem = (pWndTree->GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		if ((layerHandle = GetSelectedLayer()) != 0)
		{
			//Remove the selected shapefile layer from the map
			_map->RemoveLayer(layerHandle);
		}
		//Remove the selected layer ITEM from the treeview
		pWndTree->DeleteItem(hItem);
	}
}


void CLegendView::OnLegopProperties()
{
	// TODO: Add your command handler code here
}


void CLegendView::OnLegendoperationHidelayer()
{
	HTREEITEM hItem;
	long layerHandle;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	//Check if there is an item selected in the treeview
	if ((hItem = (pWndTree->GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		if ((layerHandle = GetSelectedLayer()) != 0)
		{
			//Remove the selected shapefile layer from the map
			_map->put_LayerVisible(layerHandle, FALSE);
		}
	}
	CMenu menu;
	menu.LoadMenu(IDR_MENU_LEGEND_POPUP);
	menu.ModifyMenu(ID_LEGENDOPERATION_HIDELAYER, MF_BYCOMMAND, ID_LEGENDOPERATION_SHOWLAYER, _T("Show Layer"));
}

void CLegendView::OnLegendoperationShowlayer()
{
	HTREEITEM hItem;
	long layerHandle;
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndLegendTreeView;
	ASSERT_VALID(pWndTree);
	//Check if there is an item selected in the treeview
	if ((hItem = (pWndTree->GetSelectedItem())) != NULL)
	{
		//Get the layer handle for the selected treeview item
		if ((layerHandle = GetSelectedLayer()) != 0)
		{
			//Remove the selected shapefile layer from the map
			_map->put_LayerVisible(layerHandle, TRUE);
		}
	}
	CMenu menu;
	menu.LoadMenu(IDR_MENU_LEGEND_POPUP);
	menu.ModifyMenu(ID_LEGENDOPERATION_SHOWLAYER, MF_BYCOMMAND, ID_LEGENDOPERATION_HIDELAYER, _T("Hide Layer"));

}
