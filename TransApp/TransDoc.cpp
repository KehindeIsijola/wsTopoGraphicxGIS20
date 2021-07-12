// TransDoc1.cpp : implementation file
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "TransApp.h"
#endif
//#include "..\TpSymbols.h"
#include "TransDoc.h"
#include "..\Tpms\tpms.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// travobj.cpp: implementation of the CTravObj class.
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CTransObj, CObject, 0)

CTransObj::CTransObj()
{
}

CTransObj::~CTransObj()
{
}

void CTransObj::Serialize(CArchive& ar)
{
	WORD w;
	int i;
	if (ar.IsStoring())
	{
		w = (WORD)nPoints;
		ar << w;
		w = (WORD)nCommonPoints;
		ar << w;
		i = (int)TransType;
		ar << i;

	}
	else
	{
		ar >> w;
		nPoints = w;
		ar >> w;
		nCommonPoints = w;
		ar >> i;
		TransType = (TRANSTYPES)i;
	}
	ColumnWidth.Serialize(ar);// display table columns
	Parameters.Serialize(ar);
	GridTexts.Serialize(ar);//CString GridText;
}

/////////////////////////////////////////////////////////////////////////////
// CTransDoc

IMPLEMENT_DYNCREATE(CTransDoc, COleDocument)

CTransDoc::CTransDoc()
{
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTransApp*)AfxGetApp())->m_Legal? TRUE : FALSE;
	m_demPredictive = predictive;
	m_Ellipsoid = _T("");
	m_FirstPropertyIndex = 0;
}

BOOL CTransDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;
	m_transArray.Add(NULL);
	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	m_nCurrentTrans = 1;

	return TRUE;
}

CTransDoc::~CTransDoc()
{
	m_transArray.RemoveAll();
	m_HFArray.RemoveAll();

}


BEGIN_MESSAGE_MAP(CTransDoc, COleDocument)
	//{{AFX_MSG_MAP(CTransDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	ON_COMMAND(ID_SETTINGS_REFERENCEELLIPSOID, OnSettingsReferenceellipsoid)
	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, OnProjectDetails)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTransDoc diagnostics

#ifdef _DEBUG
void CTransDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CTransDoc::Dump(CDumpContext& dc) const
{
	COleDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTransDoc serialization

void CTransDoc::Serialize(CArchive& ar)
{
	DWORD wTemp;
//	int i;
	
	if (ar.IsStoring())
	{
	ar << m_nCurrentTrans;// write no of elements in table
	ar << m_EditLock;
	ar << m_ViewLock;
	ar << m_PrintLock;
	//ellipsoidal constants
	ar << m_Ellipsoid;
	ar <<	m_MajorAxis;
	ar << m_Flattening;
	wTemp = (WORD)m_demPredictive;
	ar << wTemp;
	ar << m_FirstPropertyIndex;

	}
	else
	{
	ar >> m_nCurrentTrans;// read no of elements in table
	ar >> m_EditLock;
	ar >> m_ViewLock;
	ar >> m_PrintLock;
	//ellipsoidal constants
	ar >> m_Ellipsoid;
	ar >> m_MajorAxis;
	ar >> m_Flattening;
	ar >> wTemp;
	m_demPredictive = (DATAENTRYMODE)wTemp;
	ar >> m_FirstPropertyIndex;


	}
	m_transArray.Serialize(ar);
	m_HFArray.Serialize(ar);// serialize header/footer info
	// Calling the base class COleServerDoc enables serialization
	//  of the container document's COleClientItem objects.
	COleDocument::Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CTransDoc commands
void CTransDoc::OnProjectDetails() 
{
	m_pd.ProjectDetails(m_HFArray);
	SetModifiedFlag();
}

void CTransDoc::OnSettingsReferenceellipsoid() 
{
	CRefEllipsoid refell;
	if(refell.DoModal() == IDOK)
	{
		m_Ellipsoid = refell.GetName();
		m_MajorAxis = refell.GetSemiMajorAxis();
		m_Flattening = refell.GetFlattening();

	}
	
}