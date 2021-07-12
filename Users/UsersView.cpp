// UsersView.cpp : implementation of the CUsersView class
//

#include "stdafx.h"
#include "Users.h"

#include "Resource.h"
#include "UsersDoc.h"
#include "CntrItem.h"
#include "UserEntry.h"
#include "UsersView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CUsersView

IMPLEMENT_DYNCREATE(CUsersView, CRichEditView)

BEGIN_MESSAGE_MAP(CUsersView, CRichEditView)
	ON_WM_DESTROY()
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CRichEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CRichEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CRichEditView::OnFilePrintPreview)
	ON_CONTROL_REFLECT(EN_UPDATE, OnEnUpdate)
	ON_CONTROL_REFLECT(EN_CHANGE, OnEnChange)
	ON_WM_COPYDATA()
	ON_COMMAND(ID_VIEW_DATAENTRYBOX, OnViewDataentrybox)
END_MESSAGE_MAP()

// CUsersView construction/destruction

CUsersView::CUsersView()
: m_pUserEntry(NULL)
{
	// TODO: add construction code here

}

CUsersView::~CUsersView()
{
	//m_pUserEntry->
}

BOOL CUsersView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CRichEditView::PreCreateWindow(cs);
}

void CUsersView::OnInitialUpdate()
{
	CRichEditView::OnInitialUpdate();
// The pointer to my rich edit control.

GetRichEditCtrl().SetEventMask(GetRichEditCtrl().GetEventMask() |
    ENM_CHANGE | ENM_KEYEVENTS);
	// Set the printing margins (720 twips = 1/2 inch)
	SetMargins(CRect(720, 720, 720, 720));
	if(!m_pUserEntry)
	{
	m_pUserEntry = new CUserEntry(this);
	if(!m_pUserEntry->IsWindowVisible())
		m_pUserEntry->ShowWindow(SW_SHOW);
	}
}


// CUsersView printing

BOOL CUsersView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}


void CUsersView::OnDestroy()
{
	// Deactivate the item on destruction; this is important
	// when a splitter view is being used
   COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
   if (pActiveItem != NULL && pActiveItem->GetActiveView() == this)
   {
      pActiveItem->Deactivate();
      ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
   }
   CRichEditView::OnDestroy();
}



// CUsersView diagnostics

#ifdef _DEBUG
void CUsersView::AssertValid() const
{
	CRichEditView::AssertValid();
}

void CUsersView::Dump(CDumpContext& dc) const
{
	CRichEditView::Dump(dc);
}

CUsersDoc* CUsersView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CUsersDoc)));
	return (CUsersDoc*)m_pDocument;
}
#endif //_DEBUG


// CUsersView message handlers

void CUsersView::OnEnUpdate()
{

}

void CUsersView::OnEnChange()
{
}

BOOL CUsersView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class

	return CRichEditView::OnNotify(wParam, lParam, pResult);
}

BOOL CUsersView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: Add your message handler code here and/or call default

	LPCTSTR userData = (LPCTSTR)m_pUserEntry->m_newEntry;
	GetRichEditCtrl().SetSel(0, 0);// cancel all selections
	// put data at current position of cursor
	
	GetRichEditCtrl().ReplaceSel(userData);
	GetRichEditCtrl().UpdateWindow();
	GetDocument()->SetModifiedFlag();
	UploadByRecord(m_pUserEntry->m_userRecords);
    return 0;
//	return CRichEditView::OnCopyData(pWnd, pCopyDataStruct);
}

void CUsersView::OnViewDataentrybox()
{
	if(!m_pUserEntry->IsWindowVisible())
		m_pUserEntry->ShowWindow(SW_SHOW);	
}
int  CUsersView::UploadByRecord(CStringArray& dataRecord)
{

	CString pstrServer = _T("ftp.isurvey.com.ng"), userName = _T("isurveyc"), password = _T("55aJUnan2");
	CString FileName  =_T("TopoRegUsers.txt"), strRecord;
	CString strFilePath = _T("./wwwroot/assets/core/doc/") + FileName;
	DWORD dwAccess = GENERIC_WRITE, dwFlags = FTP_TRANSFER_TYPE_ASCII, dwContent=1;
	CFtpConnection *pConn = NULL;
	CInternetSession m_iSession;
	pConn = m_iSession.GetFtpConnection(pstrServer, userName, password,INTERNET_INVALID_PORT_NUMBER,TRUE);
	char* filebuf;
	if(pConn == NULL)
		return 0;
	try
	{
		CInternetFile* iFile = pConn->OpenFile(strFilePath, dwAccess, dwFlags, dwContent);
		for(int i = 0; i < dataRecord.GetSize(); i++)
		{
			strRecord = dataRecord[i];
			filebuf = strRecord.GetBuffer();
			iFile->Write(filebuf, 260 );
		}
	}
	catch (CInternetException * pEx)
	{
      TCHAR sz[1024];
	  CString strError;
      pEx->GetErrorMessage(sz, 1024);
	  strError.Format("%s %s","ERROR!", sz);
      AfxMessageBox(strError);
      pEx->Delete();
   }
	strRecord.ReleaseBuffer( );
	pConn->Close();
	m_iSession.Close();	
	return 1;
}
