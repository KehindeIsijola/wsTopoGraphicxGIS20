// RegisterDoc.cpp : implementation of the CRegisterDoc class
//

#include "stdafx.h"
#include "Register.h"

#include "RegisterSet.h"
//#include "RegisterDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CRegisterDoc

IMPLEMENT_DYNCREATE(CRegisterDoc, CDocument)

BEGIN_MESSAGE_MAP(CRegisterDoc, CDocument)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
END_MESSAGE_MAP()


// CRegisterDoc construction/destruction

CRegisterDoc::CRegisterDoc()
: m_DSN(_T(""))
{
	// TODO: add one-time construction code here

}

CRegisterDoc::~CRegisterDoc()
{
}

BOOL CRegisterDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	m_Bookmarks.m_lVal = -1;
	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CRegisterDoc serialization

void CRegisterDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
	ar << m_DSN;//data source name string
	}
	else
	{
	ar >> m_DSN;
	}
}


// CRegisterDoc diagnostics

#ifdef _DEBUG
void CRegisterDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CRegisterDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CRegisterDoc commands

CDatabase* CRegisterDoc::GetDatabase(void)
{
	try
	{
		if (!m_database.IsOpen())
			m_database.OpenEx(NULL);
	}
	catch(CDBException* e)
	{
		AfxMessageBox(e->m_strError);
	}
	
	return &m_database;
}
