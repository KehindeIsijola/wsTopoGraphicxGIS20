// TopoEditDoc.cpp : implementation of the CTopoEditDoc class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"

#include "TopoEditDoc.h"
#include "TopoGraphicxGISDoc.h"
#include "ContourConrecDoc.h"
#include "ContourDoc.h"
#include "TopoGraphicxGISView.h"

#include "3DContourDoc.h"
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WM_USER_DATAPLOT (WM_USER + 62)

/////////////////////////////////////////////////////////////////////////////
// CTopoEditDoc

IMPLEMENT_DYNCREATE(CTopoEditDoc, CDocument)

BEGIN_MESSAGE_MAP(CTopoEditDoc, CDocument)
	//{{AFX_MSG_MAP(CTopoEditDoc)
	ON_COMMAND(ID_2DCONTOUR, &CTopoEditDoc::On2dcontour)
	ON_COMMAND(ID_3DCONTOUR, &CTopoEditDoc::On3dcontour)
	ON_COMMAND(ID_PLOT_CSV, &CTopoEditDoc::OnCSVPlot)
	ON_COMMAND(ID_CHECK_SURFACE, &CTopoEditDoc::OnCheckSurface)
	ON_UPDATE_COMMAND_UI(ID_CHECK_SURFACE, &CTopoEditDoc::OnUpdateCheckSurface)
    ON_COMMAND(ID_DATA_PLOT, &CTopoEditDoc::OnDataPlot)
    ON_UPDATE_COMMAND_UI(ID_DATA_PLOT, &CTopoEditDoc::OnUpdateDataPlot)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTopoEditDoc construction/destruction

CTopoEditDoc::CTopoEditDoc()
{
	// TODO: add one-time construction code here
	m_UseKriggingMethod = false;
    //m_pDrawingViewIsAvailable = false;

}

CTopoEditDoc::~CTopoEditDoc()
{
}

/*
BOOL CTopoEditDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

BOOL CTopoEditDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	// TODO: Add your specialized creation code here

	return TRUE;
}

*/

/////////////////////////////////////////////////////////////////////////////
// CTopoEditDoc serialization

void CTopoEditDoc::Serialize(CArchive& ar)
{
	// CEditView contains an edit control which handles all serialization
	((CEditView*)m_viewList.GetHead())->SerializeRaw(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CTopoEditDoc diagnostics

#ifdef _DEBUG
void CTopoEditDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTopoEditDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTopoEditDoc commands

void CTopoEditDoc::OnCSVPlot()
{
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());
	CTopoGraphicxGISDoc* pDoc = static_cast<CTopoGraphicxGISDoc*>(pApp->m_pTopoTemplate->CreateNewDocument());
	pDoc->Init(GetPathName());
	CFrameWnd* pFrame = pApp->m_pTopoTemplate->CreateNewFrame(pDoc, NULL);
	pApp->m_pTopoTemplate->InitialUpdateFrame(pFrame, pDoc);

}

void CTopoEditDoc::On2dcontour() 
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


void CTopoEditDoc::On3dcontour() 
{
	// TODO: Add your command handler code here
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());

	C3DContourDoc* pDoc = static_cast<C3DContourDoc*>(pApp->m_p3DContourTemplate->CreateNewDocument());
	pDoc->Init(GetPathName());
	CFrameWnd* pFrame = pApp->m_p3DContourTemplate->CreateNewFrame(pDoc, NULL);
	pApp->m_p3DContourTemplate->InitialUpdateFrame(pFrame, pDoc);
}

//CString CTopoEditDoc::GetFilePath()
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

void CTopoEditDoc::OnCheckSurface()
{
	m_UseKriggingMethod = !m_UseKriggingMethod;
	// TODO: Add your command handler code here
}


void CTopoEditDoc::OnUpdateCheckSurface(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_UseKriggingMethod);
	// TODO: Add your command update UI handler code here
}
void CTopoEditDoc::OnDataPlot()
    {
    CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
    CMDIChildWnd *pChild = pFrame->MDIGetActive(); 
    // Get the active view attached to the active MDI child window.
    CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
	 //pDoc->Init(GetPathName());

    if(pView)// Send Message if Drawing
    {       
		int NoofDataPerRow = 6;
            pView->SendMessage(WM_USER_DATAPLOT, (WPARAM)NoofDataPerRow, (LPARAM)0);
    }

    // TODO: Add your command handler code here
    }


void CTopoEditDoc::OnUpdateDataPlot(CCmdUI *pCmdUI)
    {
     CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
    CMDIChildWnd *pChild = pFrame->MDIGetActive(); 

    // Get the active view attached to the active MDI child window.
    CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();

    pCmdUI->Enable(pView != NULL);
    // TODO: Add your command update UI handler code here
    }
