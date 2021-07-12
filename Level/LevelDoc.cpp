// transDoc.cpp : implementation of the CLevelDoc class
//

#include "stdafx.h"
#include "LevelDoc.h"
#include "..\TopoGraphicxGIS.h"
#include "..\TpSymbols.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_SERIAL(CLevelsObj, CObject, 0)

CLevelsObj::CLevelsObj()
{
}

CLevelsObj::~CLevelsObj()
{
}

void CLevelsObj::Serialize(CArchive& ar)
{
	WORD w;
	if (ar.IsStoring())
	{
		w = (WORD)LevelType;
		ar << w;
		w = (WORD)PointCount;
		ar << w;
	//	ar << m_FirstPropertyIndex;

	}
	else
	{
		ar >> w;
		LevelType = (LEVELTYPES)w;
		ar >> w;
		PointCount = w;
	//	ar >> m_FirstPropertyIndex;
}
	ColumnWidth.Serialize(ar);
	GridTexts.Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CLevelDoc

IMPLEMENT_DYNCREATE(CLevelDoc, CDocument)

BEGIN_MESSAGE_MAP(CLevelDoc, CDocument)
	//{{AFX_MSG_MAP(CLevelDoc)
	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, OnProjectDetails)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDommyDoc construction/destruction

CLevelDoc::CLevelDoc()
{
	// TODO: add one-time construction code here
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;
	m_FirstPropertyIndex = 0;

}

CLevelDoc::~CLevelDoc()
{
	m_levelArray.RemoveAll();
	m_HFArray.RemoveAll();

}

BOOL CLevelDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	m_CurrentLevel = 1;
	m_demPredictive = predictive;
	m_levelArray.Add(NULL);

	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CLevelDoc serialization

void CLevelDoc::Serialize(CArchive& ar)
{
	DWORD wTemp;
	
	if (ar.IsStoring())
	{
	wTemp = (WORD)m_demPredictive;
	ar << wTemp;
	wTemp = m_CurrentLevel;
	ar << wTemp;
	ar << m_EditLock;
	ar << m_ViewLock;
	ar << m_PrintLock;
	ar << m_FirstPropertyIndex;

	}
	else
	{
	ar >> wTemp;
	m_demPredictive = (DATAENTRYMODE)wTemp;
	ar >> wTemp;
	m_CurrentLevel = wTemp;
	ar >> m_EditLock;
	ar >> m_ViewLock;
	ar >> m_PrintLock;
	ar >> m_FirstPropertyIndex;
	}
	m_levelArray.Serialize(ar);
	m_ColsToPrint.Serialize(ar);// printing columns
	m_HFArray.Serialize(ar);// serialize header/footer info
	// Calling the base class COleServerDoc enables serialization
	//  of the container document's COleClientItem objects.
	CDocument::Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CLevelDoc diagnostics

#ifdef _DEBUG
void CLevelDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CLevelDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CLevelDoc commands
void CLevelDoc::OnProjectDetails() 
{
	m_pd.ProjectDetails(m_HFArray);
	SetModifiedFlag();
}
