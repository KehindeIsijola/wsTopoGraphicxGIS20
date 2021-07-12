// AstroDoc.cpp : implementation of the CAstroDoc class
//

#include "stdafx.h"
#include "..\TpSymbols.h"
#include "..\TopoGraphicxGIS.h"
#include "AstroDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CAstroObj, CObject, 0)

CAstroObj::CAstroObj()
{
}

CAstroObj::~CAstroObj()
{
}

void CAstroObj::Serialize(CArchive& ar)
{
//	WORD w;
	DWORD wTemp;
//	int i;
	
	if (ar.IsStoring())
	{
	wTemp = (DWORD)AstroType;
	ar << wTemp;
	ar << nCols;
	ar << nRows;
	ar << nFCols;
	ar << nFRows;
	ar << ldateRow;
//	ar << GridText;
	}
	else
	{
	ar >> wTemp;
	AstroType = (ASTROTYPES)wTemp;
	ar >> nCols;
	ar >> nRows;
	ar >> nFCols;
	ar >> nFRows;
	ar >> ldateRow;
//	ar >> GridText;
	}
	ObjDirection.Serialize(ar);
	readingFace.Serialize(ar);
	ObjQuad.Serialize(ar);
	SDtoHor.Serialize(ar);
	SDtoAlt.Serialize(ar);
	AltArray.Serialize(ar);
	UTArray.Serialize(ar);
	ColumnWidth.Serialize(ar);// display table columns
	GridTexts.Serialize(ar);//CString GridText;
}

IMPLEMENT_DYNCREATE(CAstroDoc, COleDocument)

BEGIN_MESSAGE_MAP(CAstroDoc, COleDocument)
	//{{AFX_MSG_MAP(CAstroDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDommyDoc construction/destruction

CAstroDoc::CAstroDoc()
{
	// TODO: add one-time construction code here
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;

}

CAstroDoc::~CAstroDoc()
{
	
}

BOOL CAstroDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;
	CAstroObj* pAstroObj = NULL;
	m_astroArray.Add(pAstroObj);

	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CAstroDoc serialization

void CAstroDoc::Serialize(CArchive& ar)
{
	DWORD wTemp;
	
	if (ar.IsStoring())
	{
	wTemp = (WORD)m_demPredictive;
	ar << wTemp;
	wTemp = m_CurrentAstro;
	ar << wTemp;
	wTemp = m_AstroCount;
	ar << wTemp;
	ar << m_EditLock;
	ar << m_ViewLock;
	ar << m_PrintLock;

	}
	else
	{
	ar >> wTemp;
	m_demPredictive = (DATAENTRYMODE)wTemp;
	ar >> wTemp;
	m_CurrentAstro = wTemp;
	ar >> wTemp;
	m_AstroCount = wTemp;
	ar >> m_EditLock;
	ar >> m_ViewLock;
	ar >> m_PrintLock;
	}
	m_astroArray.Serialize(ar);
	m_ColsToPrint.Serialize(ar);// printing columns
	m_HFArray.Serialize(ar);// serialize header/footer info
}

/////////////////////////////////////////////////////////////////////////////
// CAstroDoc diagnostics

#ifdef _DEBUG
void CAstroDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CAstroDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CAstroDoc commands


