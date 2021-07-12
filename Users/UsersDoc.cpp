// UsersDoc.cpp : implementation of the CUsersDoc class
//

#include "stdafx.h"
#include "Users.h"
#include "MainFrm.h"

#include "UsersDoc.h"
#include "CntrItem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CUsersDoc

IMPLEMENT_DYNCREATE(CUsersDoc, CRichEditDoc)

BEGIN_MESSAGE_MAP(CUsersDoc, CRichEditDoc)
	// Enable default OLE container implementation
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_LINKS, CRichEditDoc::OnUpdateEditLinksMenu)
	ON_COMMAND(ID_OLE_EDIT_LINKS, CRichEditDoc::OnEditLinks)
	ON_UPDATE_COMMAND_UI_RANGE(ID_OLE_VERB_FIRST, ID_OLE_VERB_LAST, CRichEditDoc::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
	ON_COMMAND(ID_FILE_SAVETOSERVER, &CUsersDoc::OnFileSavetoserver)
END_MESSAGE_MAP()


// CUsersDoc construction/destruction

CUsersDoc::CUsersDoc()
{
	// TODO: add one-time construction code here

}

CUsersDoc::~CUsersDoc()
{
}

BOOL CUsersDoc::OnNewDocument()
{
	if (!CRichEditDoc::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}
CRichEditCntrItem* CUsersDoc::CreateClientItem(REOBJECT* preo) const
{
	return new CUsersCntrItem(preo, const_cast<CUsersDoc*>(this));
}




// CUsersDoc serialization

void CUsersDoc::Serialize(CArchive& ar)
{

	// Calling the base class CRichEditDoc enables serialization
	//  of the container document's COleClientItem objects.
	// TODO: set CRichEditDoc::m_bRTF = FALSE if you are serializing as text
	CRichEditDoc::Serialize(ar);
}

BOOL CUsersDoc::UpLoadFile(CString sFileName)
{
	CString sTemp;
	BOOL bRet = FALSE;
	CInternetSession session;
	CFtpConnection* pConn = NULL;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();

	try
	{
		pConn = session.GetFtpConnection(_T("ftp.isurvey.com.ng"),_T("isurveyc"),_T("55aJUnan2"),INTERNET_INVALID_PORT_NUMBER,TRUE);
		sTemp = sFileName.Right(sFileName.GetLength() - sFileName.ReverseFind('\\') - 1);
		bRet = pConn->PutFile(sFileName,_T("./wwwroot/assets/core/doc/") + sTemp);
	}
	catch(CException* pException)
	{
		pException->GetErrorMessage(sTemp.GetBuffer(255),255);
		sTemp.ReleaseBuffer();
		pException->Delete();
		pFrame->SetMessageText(sTemp);
	}

	if(pConn)
	{
		pConn->Close();
		delete pConn;
	}

	return bRet;
}
	
// CUsersDoc diagnostics

#ifdef _DEBUG
void CUsersDoc::AssertValid() const
{
	CRichEditDoc::AssertValid();
}

void CUsersDoc::Dump(CDumpContext& dc) const
{
	CRichEditDoc::Dump(dc);
}
#endif //_DEBUG


// CUsersDoc commands

void CUsersDoc::OnFileSavetoserver()
{
	CString filename = GetPathName();
	if(!filename.IsEmpty())
		UpLoadFile(filename);
	// TODO: Add your command handler code here
}

