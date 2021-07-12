// TopoPaddoc.cpp : implementation of the CTopoPadDoc class
//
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
#include "TopoGraphicxGISDoc.h"
#include "TopoPaddoc.h"
#include "TopoPaditem.h"
#include "linkitem.h"
#include "ContourConrecDoc.h"
#include "ContourDoc.h"
#include "TopoGraphicxGISView.h"
#include "3DContourDoc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTopoPadDoc

IMPLEMENT_DYNCREATE(CTopoPadDoc, COleServerDoc)

BEGIN_MESSAGE_MAP(CTopoPadDoc, COleServerDoc)
	//{{AFX_MSG_MAP(CTopoPadDoc)
	ON_COMMAND(ID_VIEW_UPDATENOW, &CTopoPadDoc::OnViewUpdatenow)
	ON_COMMAND(ID_CANCEL_INPLACE, &CTopoPadDoc::OnCancelInplace)
	ON_COMMAND(ID_2DCONTOUR, &CTopoPadDoc::On2dcontour)
	ON_COMMAND(ID_3DCONTOUR, &CTopoPadDoc::On3dcontour)
	ON_COMMAND(ID_PLOT_CSV, &CTopoPadDoc::OnCSVPlot)
	ON_COMMAND(ID_CHECK_SURFACE, &CTopoPadDoc::OnCheckSurface)
	ON_UPDATE_COMMAND_UI(ID_CHECK_SURFACE, &CTopoPadDoc::OnUpdateCheckSurface)
	ON_COMMAND(ID_DATA_PLOT, &CTopoPadDoc::OnDataPlot)
	ON_UPDATE_COMMAND_UI(ID_DATA_PLOT, &CTopoPadDoc::OnUpdateDataPlot)
	// Enable default OLE container implementation
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, COleDocument::OnUpdatePasteMenu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE_LINK, COleDocument::OnUpdatePasteLinkMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_CONVERT, COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_OLE_EDIT_CONVERT, COleDocument::OnEditConvert)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_LINKS, COleDocument::OnUpdateEditLinksMenu)
	ON_COMMAND(ID_OLE_EDIT_LINKS, COleDocument::OnEditLinks)
	ON_UPDATE_COMMAND_UI_RANGE(ID_OLE_VERB_FIRST, ID_OLE_VERB_LAST, COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
	/**/
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTopoPadDoc delegation to CEditView

CTopoPadDoc::CTopoPadDoc()
{
	m_IsOpen = FALSE;
	m_NDPR = 3;
}

CTopoPadDoc::~CTopoPadDoc()
{
}

void CTopoPadDoc::DeleteContents()
{
	COleServerDoc::DeleteContents();
	if (m_viewList.IsEmpty())
		return;
	CEditView* pView = (CEditView*)m_viewList.GetHead();
	ASSERT_KINDOF(CEditView, pView);
	pView->DeleteContents();
}

void CTopoPadDoc::Serialize(CArchive& ar)
{
//	Serialize(ar);

	CEditView* pView = (CEditView*)m_viewList.GetHead();
	ASSERT_KINDOF(CEditView, pView);

	if (ar.IsStoring())
	{
		pView->GetEditCtrl().GetWindowText(m_strText);
		ar << m_strText;
	}
	else
	{
		if(!m_IsOpen)ar >> m_strText;
		pView->GetEditCtrl().SetWindowText(m_strText);

	}

	int n = 0, curPos = 0;
	m_NDPR = 0;
label:
	int len = pView->GetEditCtrl().LineLength(pView->GetEditCtrl().LineIndex(n));
	CString strText;
	pView->GetEditCtrl().GetLine(n, strText.GetBuffer(len));
	curPos = 0;
	strText.ReleaseBuffer(len);

	CString resToken = strText.Tokenize(_T("% #,"), curPos);
	if (resToken.Find(_T(";;")) == 0)//comment line
	{
		n++;
		goto label;
	}

	while (resToken != _T(""))
	{
		m_NDPR++;
		resToken = strText.Tokenize(_T("% #,"), curPos);
	};

}

COleServerItem* CTopoPadDoc::OnGetEmbeddedItem()
{
	CEmbeddedItem* pItem = new CEmbeddedItem(this);
	ASSERT_VALID(pItem);
	return pItem;
}

COleServerItem* CTopoPadDoc::OnGetLinkedItem(LPCTSTR lpszItemName)
{
	CPadLinkItem *pItem =
		(CPadLinkItem*)COleServerDoc::OnGetLinkedItem(lpszItemName);
	if (pItem == NULL)
		pItem = new CPadLinkItem(this, lpszItemName);

	ASSERT_VALID(pItem);
	return pItem;
}

/////////////////////////////////////////////////////////////////////////////

void CTopoPadDoc::OnViewUpdatenow()
{
	UpdateAllItems(NULL);
}

// Note: both the server and the container should have a keyboard method
//  of deactivating an active in-place item.

void CTopoPadDoc::OnCancelInplace()
{
	if (IsInPlaceActive())
		OnDeactivateUI(FALSE);
}

void CTopoPadDoc::SetSelection(int nBeg, int nEnd)
{
	CEditView* pView = (CEditView*)m_viewList.GetHead();
	ASSERT_KINDOF(CEditView, pView);
	pView->GetEditCtrl().SetSel(nBeg, nEnd);
}

/////////////////////////////////////////////////////////////////////////////
// CTopoTopoPadDoc commands

void CTopoPadDoc::OnCSVPlot()
{
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());
	CTopoGraphicxGISDoc* pDoc = static_cast<CTopoGraphicxGISDoc*>(pApp->m_pTopoTemplate->CreateNewDocument());
	pDoc->Init(GetPathName());
	CFrameWnd* pFrame = pApp->m_pTopoTemplate->CreateNewFrame(pDoc, NULL);
	pApp->m_pTopoTemplate->InitialUpdateFrame(pFrame, pDoc);

}

void CTopoPadDoc::OnDataPlot()
{// plot data comprising x, y, z data from the editor
	CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
	CMDIChildWnd *pChild = pFrame->MDIGetActive();
	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
	//pDoc->Init(GetPathName());

	if (pView)// Send Message if Drawing
	{
		pView->SendMessage(WM_USER_DATAPLOT, (WPARAM)m_NDPR, (LPARAM)0);
	}

}


void CTopoPadDoc::OnUpdateDataPlot(CCmdUI *pCmdUI)
{
	CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
	CMDIChildWnd *pChild = pFrame->MDIGetActive();

	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();

	pCmdUI->Enable(pView != NULL);
	// TODO: Add your command update UI handler code here
}

void CTopoPadDoc::On2dcontour()
{
	// TODO: Add your command handler code here
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());

	if (m_UseKriggingMethod)
	{

		CContourDoc* pDoc = static_cast<CContourDoc*>(pApp->m_pContourTemplate->CreateNewDocument());
		pDoc->Init(GetPathName());
		CFrameWnd* pFrame = pApp->m_pContourTemplate->CreateNewFrame(pDoc, NULL);
		pApp->m_pContourTemplate->InitialUpdateFrame(pFrame, pDoc);
	}
	else
	{
		CContourConrecDoc* pDoc = static_cast<CContourConrecDoc*>(pApp->m_pContourConrecTemplate->CreateNewDocument());
		pDoc->Init(GetPathName());
		CFrameWnd* pFrame = pApp->m_pContourConrecTemplate->CreateNewFrame(pDoc, NULL);
		pApp->m_pContourConrecTemplate->InitialUpdateFrame(pFrame, pDoc);

	}
}


void CTopoPadDoc::On3dcontour()
{
	// TODO: Add your command handler code here
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());

	C3DContourDoc* pDoc = static_cast<C3DContourDoc*>(pApp->m_p3DContourTemplate->CreateNewDocument());
	pDoc->Init(GetPathName());
	CFrameWnd* pFrame = pApp->m_p3DContourTemplate->CreateNewFrame(pDoc, NULL);
	pApp->m_p3DContourTemplate->InitialUpdateFrame(pFrame, pDoc);
}

//CString CTopoPadDoc::GetFilePath()
//{
	// open a file
	// get file dialog to open the data file
//	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER /*| OFN_CREATEPROMPT | OFN_NOCHANGEDIR*/;
//
//	CFileDialog  myFileDlg(TRUE, _T("txt"), _T("xyzOutput.txt"), dwFlags, _T("CSV Files (*.csv)|*.csv|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
//	myFileDlg.m_ofn.lpstrTitle = _T("Opening Contour Data File");
//
//	myFileDlg.DoModal();
//	return myFileDlg.GetPathName();
//
//}

void CTopoPadDoc::OnCheckSurface()
{
	m_UseKriggingMethod = !m_UseKriggingMethod;
	// TODO: Add your command handler code here
}


void CTopoPadDoc::OnUpdateCheckSurface(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_UseKriggingMethod);
	// TODO: Add your command update UI handler code here
}

BOOL CTopoPadDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
//	if (!CDocument::OnOpenDocument(lpszPathName))
//		return FALSE;

	CStdioFile f;
	CString strLine;
	m_strText = _T("");
	if(f.Open(lpszPathName, CFile::modeRead /*| CFile::typeUnicode*/ | CFile::shareDenyNone | CFile::typeText))
	{
	   while(f.ReadString(strLine))
	   {
	      m_strText.Append(strLine);
		  m_strText.Append(_T("\r\n"));
	   }

	}
	// TODO: Add your specialized creation code here
	m_IsOpen = TRUE;
	CArchive ar(&f, CArchive::load);
	ar.m_pDocument = this;
	// Serialize the document to the archive. 
	if (ar.m_pDocument != NULL)
		Serialize(ar);


	return TRUE;
}

