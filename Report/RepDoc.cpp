// RepDoc.cpp : implementation file
//

#include "stdafx.h"
#include "..\TopoGraphicxGIS.h"
#include "Report.h"
#include "RepDoc.h"
#include "CntrItem.h"


// CRepDoc

IMPLEMENT_DYNCREATE(CRepDoc, COleDocument)

CRepDoc::CRepDoc()
: m_SaveAsText(FALSE)
, m_SaveAsEncripted(FALSE)
{
	// Use OLE compound files
	EnableCompoundFile();
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;
}

BOOL CRepDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;
	return TRUE;
}

CRepDoc::~CRepDoc()
{
}


BEGIN_MESSAGE_MAP(CRepDoc, COleDocument)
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
END_MESSAGE_MAP()


// CRepDoc diagnostics

#ifdef _DEBUG
void CRepDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CRepDoc::Dump(CDumpContext& dc) const
{
	COleDocument::Dump(dc);
}
#endif //_DEBUG


// CRepDoc serialization

void CRepDoc::Serialize(CArchive& ar)
{
// CEditView's edit control handles all serialisation
	((CEditView*)m_viewList.GetHead())->SerializeRaw(ar);	// Calling the base class COleDocument enables serialization
	//  of the container document's COleClientItem objects.
	if (ar.IsStoring())
	{
	ar << m_EditLock << m_ViewLock << m_PrintLock;
	ar << m_SaveAsEncripted << m_SaveAsText;
	}
	else
	{
	ar >> m_EditLock >> m_ViewLock >> m_PrintLock;
	ar >> m_SaveAsEncripted >> m_SaveAsText;
	}
	COleDocument::Serialize(ar);
}
void CRepDoc::DeleteContents()
{
	COleDocument::DeleteContents();
	if (m_viewList.IsEmpty())
		return;
	CEditView* pView = (CEditView*)m_viewList.GetHead();
	ASSERT_KINDOF(CEditView, pView);
	pView->DeleteContents();
}



// CRepDoc commands

