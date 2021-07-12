// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
#include "OutputView.h"
#include "tpms\tpms.h"
#include "tpms\IntDataEntry.h"
#include "UserDefines.h"

int lbID = 1;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COutputBar

COutputViewBar::COutputViewBar()
{
	m_CurrentRow = 0;
}

COutputViewBar::~COutputViewBar()
{
}

BEGIN_MESSAGE_MAP(COutputViewBar, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
	ON_WM_LBUTTONDBLCLK()
	ON_MESSAGE(WM_USER_GOTOROW, OnGotoRow) 
	ON_MESSAGE(WM_USER_COPYOUTWIN, OnCopyOutwin) 
	ON_MESSAGE(WM_USER_OUTWINCLEAR, OnClearOutWin) 
END_MESSAGE_MAP()

int COutputViewBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	//CRect rectClient(0, 0, lpCreateStruct->cx, lpCreateStruct->cy);
	CRect rectClient(0, 0, 0, 0);

	// Create output pane:
	const DWORD dwStyle = LBS_NOTIFY | SBS_HORZ | LBS_EXTENDEDSEL | LBS_WANTKEYBOARDINPUT | LBS_USETABSTOPS | LBS_NOINTEGRALHEIGHT | WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL;

	if (!m_wndOutput.Create(dwStyle, rectClient, this, lbID))
	{
		TRACE0("Failed to create output window\n");
		return -1;      // fail to create
	}

	UpdateFonts();
	//	);

	// Fill view context(dummy code, don't seek here something magic :-)):
	CStringArray sa;
	sa.Add(_T("The program has started successfully."));
	sa.Add(_T("Enjoy using it!"));
	FillOutputWindow(&sa);
	return 0;
}

void COutputViewBar::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	CRect rc;
	GetClientRect(rc);

	m_wndOutput.SetWindowPos(NULL, rc.left + 1, rc.top + 1, rc.Width() - 2, rc.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER );

	AdjusrHorzScroll(m_wndOutput);
}

void COutputViewBar::AdjusrHorzScroll(CListBox& wndListBox)
{
	CClientDC dc(this);
	CFont* pOldFont = dc.SelectObject(&afxGlobalData.fontRegular);

	int cxExtentMax = 0;

	for (int i = 0; i < wndListBox.GetCount(); i ++)
	{
		CString strItem;
		wndListBox.GetText(i, strItem);

		cxExtentMax = max(cxExtentMax, dc.GetTextExtent(strItem).cx);
	}

	wndListBox.SetHorizontalExtent(cxExtentMax);
	dc.SelectObject(pOldFont);
}

void COutputViewBar::FillOutputWindow(CStringArray* sa)
{
	int nSize = sa->GetCount();
	for(int i = 0; i < nSize; i++)
		m_wndOutput.AddString(sa->GetAt(i));
}
void COutputViewBar::AddToOutputWindow(CString str)
    {
        	m_wndOutput.AddString(str);
			m_wndOutput.UpdateWindow();
    }

/////////////////////////////////////////////////////////////////////////////
// COutputList1

COutputList::COutputList()
{
}

COutputList::~COutputList()
{
}

BEGIN_MESSAGE_MAP(COutputList, CListBox)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_COMMAND(ID_OUTPUT_GOTO_ERROR, OnOutputGotoError)
	ON_COMMAND(ID_VIEW_OUTPUT, OnViewOutput)
	ON_WM_WINDOWPOSCHANGING()
	ON_CONTROL_REFLECT(LBN_DBLCLK, &COutputList::OnLbnDblclk)
	ON_WM_LBUTTONDBLCLK()
	ON_COMMAND(ID_POPUP_GOTOROW, &COutputList::OnPopupGotorow)
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// COutputList message handlers

void COutputList::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CMenu menu;
	menu.LoadMenu(IDR_POPUP_OUTPUT);

	CMenu* pSumMenu = menu.GetSubMenu(0);

	if (AfxGetMainWnd()->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
	{
		CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

		if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
			return;

		((CMDIFrameWndEx*)AfxGetMainWnd())->OnShowPopupMenu(pPopupMenu);
		UpdateDialogControls(this, FALSE);
	}

	SetFocus();
}

void COutputList::OnEditCopy()
{
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_COPYOUTWIN, 0, 0); 

}

void COutputList::OnEditClear()
{
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_OUTWINCLEAR, 0, 0); 
	
}

void COutputList::OnOutputGotoError()
{
	// TODO: Add your command handler code here
}

void COutputList::OnViewOutput()
{
	CDockablePane* pParentBar = DYNAMIC_DOWNCAST(CDockablePane, GetOwner());
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());

	if (pMainFrame != NULL && pParentBar != NULL)
	{
		pMainFrame->SetFocus();
		pMainFrame->ShowPane(pParentBar, FALSE, FALSE, FALSE);
		pMainFrame->RecalcLayout();

	}
}

void COutputList::OnLbnDblclk()
{
	m_bDblClkOnItem = FALSE; 
}
void COutputList::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

		m_bDblClkOnItem = FALSE; 
        CListBox::OnLButtonDblClk(nFlags, point); 
        if (!m_bDblClkOnItem) 
            if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
                if (CWnd* pParent = GetParent()) 
                    pParent->SendMessage( WM_LBUTTONDBLCLK);
}

void COutputViewBar::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	CRect rectTree;
	m_wndOutput.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}

void COutputViewBar::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);
	m_wndOutput.SetFocus();
}

void COutputViewBar::UpdateFonts()
{
	m_wndOutput.SetFont(&afxGlobalData.fontRegular);
}

void COutputViewBar::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CDockablePane::OnLButtonDblClk(nFlags, point);
	CString sn, s; 
	m_wndOutput.GetText(m_wndOutput.GetCurSel( ), s);
	int n; 
	if(( n = s.Find(_T("row"))) == -1)
		return;
	n+=3;
	while (s[n] != ':')
	{
		sn+=s[n];
		n++;
	}
	m_CurrentRow = s2i(sn);

	// TODO: Add your message handler code here and/or call default
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());

	if (pMainFrame != NULL )
	{
			EData* ed = new EData;
			ed->DInteger.high = 0;
			ed->DInteger.low = 0;
			ed->DInteger.res = 40;
			COPYDATASTRUCT cds;
			cds.cbData = sizeof(int);
			cds.dwData = (ULONG_PTR)ed;// filling output window
			cds.lpData = &m_CurrentRow;
			LPARAM lParam = (LONG)&cds;
			WPARAM wParam = (WPARAM)this->m_hWnd;
			pMainFrame->SendMessage(WM_COPYDATA, wParam, lParam);
			delete ed;
	}

}


LRESULT COutputViewBar::OnGotoRow(WPARAM wParam, LPARAM lParam)
{
	

	// TODO: Add your message handler code here and/or call default
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());
	m_CurrentRow = int(wParam);
	if (pMainFrame != NULL )
	{
		EData* ed = new EData;
		ed->DInteger.high = 0;
		ed->DInteger.low = 0;
		ed->DInteger.res = 40;
		COPYDATASTRUCT cds;
		cds.cbData = sizeof(int);
		cds.dwData = (ULONG_PTR)ed;// navigate to row
		cds.lpData = &m_CurrentRow;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (WPARAM)this->m_hWnd;
		pMainFrame->SendMessage(WM_COPYDATA, wParam, lParam);
		delete ed;
	}
	return 0;
}
LRESULT COutputViewBar::OnCopyOutwin(WPARAM wParam, LPARAM lParam)
{
		CString s, str;
		for(int i = 0; i < m_wndOutput.GetCount(); i++)
		{
			m_wndOutput.GetText(i, s);
			str+=s;
		}
		GetClipData(str);
		return 0;

}
LRESULT COutputViewBar::OnClearOutWin(WPARAM wParam, LPARAM lParam)
{
		for (int i = 0; i < m_wndOutput.GetCount(); i++)
		{
			m_wndOutput.DeleteString(i);
		}

		return 0;
}

void COutputList::OnPopupGotorow()
{
	// TODO: Add your command handler code here
	CIntDataEntry ide;
	ide.SetWindowText(_T("Row Data Entry"));
	ide.m_DataHeader.SetWindowText(_T("Enter Row"));
	if(ide.DoModal() == IDOK)
	{
		WPARAM wParam = ide.m_intData;
        if ((GetStyle() & LBS_NOTIFY) == LBS_NOTIFY) 
           if (CWnd* pParent = GetParent()) 
               pParent->SendMessage(WM_USER_GOTOROW, wParam, 0); 
	}
}
