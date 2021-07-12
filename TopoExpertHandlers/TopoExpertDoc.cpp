
// TopoExpertDoc.cpp : implementation of the CTopoExpertDoc class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TopoExpert.h"
#endif

#include "TopoExpertDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CTopoExpertDoc

IMPLEMENT_DYNCREATE(CTopoExpertDoc, CDocument)

BEGIN_MESSAGE_MAP(CTopoExpertDoc, CDocument)
	ON_COMMAND(ID_FILE_SEND_MAIL, &CTopoExpertDoc::OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, &CTopoExpertDoc::OnUpdateFileSendMail)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CTopoExpertDoc, CDocument)
END_DISPATCH_MAP()

// Note: we add support for IID_ITopoExpert to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .IDL file.

// {D97EF8EB-D029-44EC-BC67-1938CDE3F5C5}
static const IID IID_ITopoExpert =
{ 0xD97EF8EB, 0xD029, 0x44EC, { 0xBC, 0x67, 0x19, 0x38, 0xCD, 0xE3, 0xF5, 0xC5 } };

BEGIN_INTERFACE_MAP(CTopoExpertDoc, CDocument)
	INTERFACE_PART(CTopoExpertDoc, IID_ITopoExpert, Dispatch)
END_INTERFACE_MAP()


// CTopoExpertDoc construction/destruction

CTopoExpertDoc::CTopoExpertDoc()
{
	// TODO: add one-time construction code here

	EnableAutomation();

	AfxOleLockApp();
}

CTopoExpertDoc::~CTopoExpertDoc()
{
	AfxOleUnlockApp();
}

BOOL CTopoExpertDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}




// CTopoExpertDoc serialization

void CTopoExpertDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

#ifdef SHARED_HANDLERS

// Support for thumbnails
void CTopoExpertDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// Modify this code to draw the document's data
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// Support for Search Handlers
void CTopoExpertDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// Set search contents from document's data. 
	// The content parts should be separated by ";"

	// For example:  strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CTopoExpertDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = NULL;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != NULL)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CTopoExpertDoc diagnostics

#ifdef _DEBUG
void CTopoExpertDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTopoExpertDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTopoExpertDoc commands
