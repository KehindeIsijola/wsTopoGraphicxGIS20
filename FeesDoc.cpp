// feesDoc.cpp : implementation of the CFeesDoc class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "feesDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// travobj.cpp: implementation of the CTravObj class.
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CFeesObj, CObject, 0)

CFeesObj::CFeesObj()
{
}

CFeesObj::~CFeesObj()
{
}

void CFeesObj::Serialize(CArchive& ar)
{
	WORD w;
	if (ar.IsStoring())
	{
		w = (WORD)FeesType;
		ar << w;
		w = (WORD)nPoints;
		ar << w;
		ar << FeesItem;
		ar << nCols;
		ar << nRows;

	}
	else
	{
		ar >> w;
		FeesType = (FEESTYPES)w;
		ar >> w;
		nPoints = w;
		ar >> FeesItem;
		ar >> nCols;
		ar >> nRows;
	}
	ColumnWidth.Serialize(ar);// serialize column width
	GridTexts.Serialize(ar);
}
/////////////////////////////////////////////////////////////////////////////
// CFeesDoc

IMPLEMENT_DYNCREATE(CFeesDoc, COleDocument)

BEGIN_MESSAGE_MAP(CFeesDoc, COleDocument)
	//{{AFX_MSG_MAP(CFeesDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDommyDoc construction/destruction

CFeesDoc::CFeesDoc()
{
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;
	// TODO: add one-time construction code here

}

CFeesDoc::~CFeesDoc()
{
	m_feesArray.RemoveAll();
	m_HFArray.RemoveAll();

}

BOOL CFeesDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;

	m_CurrentFees = 0;

	m_feesArray.Add(NULL);
	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CFeesDoc serialization

void CFeesDoc::Serialize(CArchive& ar)
{
	DWORD wTemp;
	
	if (ar.IsStoring())
	{
	wTemp = (WORD)m_demPredictive;
	ar << wTemp;
	wTemp = m_CurrentFees;
	ar << wTemp;
	wTemp = m_FeesCount;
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
	m_CurrentFees = wTemp;
	ar >> wTemp;
	m_FeesCount = wTemp;
	ar >> m_EditLock;
	ar >> m_ViewLock;
	ar >> m_PrintLock;

	}
	m_feesArray.Serialize(ar);
	m_ColsToPrint.Serialize(ar);// printing columns redundant
	m_HFArray.Serialize(ar);// serialize header/footer info
	// Calling the base class COleServerDoc enables serialization
	//  of the container document's COleClientItem objects.
	COleDocument::Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CFeesDoc diagnostics

#ifdef _DEBUG
void CFeesDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CFeesDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CFeesDoc commands
