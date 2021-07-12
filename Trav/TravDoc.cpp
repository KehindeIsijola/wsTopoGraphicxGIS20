// TravDoc.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "..\TopoGraphicxGIS.h"
#include "..\TpSymbols.h"
#include "..\tpms\CellState.h"
#include "..\tpms\tpms.h"
#include "..\tpms\PropertyDetailer.h"
//#include "TravObj.h"
#include "TravDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
static LOGFONT lfIni;
extern "C" {
//input specifications
int m_InputCombination;
int m_AzimuthCheckCount;
int m_NumberOfAngleZeros;
int m_NumberOfAzimuthZeros;
int m_NumberOfDistanceZeros;

//UNITS	m_LinearUnit;
//int m_PrimaryGrid;
//double m_CombinedCurvatureFactor;

//output specifications
int	m_AngularDecimalPlaces;
int	m_CoordinatesDecimalPlaces;
int	m_CoordinatesOrder;
int	m_DistanceDecimalPlaces;

LPCSTR pDateFormat;
CTime m_CommDate;// commissioning date
CTime m_StartDate;// survey commencment date
CTime m_ComplDate;// completion date
CTime m_ProcDate;// processing date
CTime m_DelDate;// delivery date
}


// TravDoc.cpp : implementation file
/////////////////////////////////////////////////////////////////////////////
// CTravDoc

IMPLEMENT_DYNCREATE(CTravDoc, COleDocument)

CTravDoc::CTravDoc()
{
	COLORREF m_bpValues = RGB(255, 255, 255);//white
	COLORREF m_fpValues = RGB(0, 0, 1);// black
	COLORREF m_ffValues = RGB(255, 0, 0);// red
	COLORREF m_bfValues = RGB(255, 255, 255);// white
	COLORREF m_faValues = RGB(0, 0, 1);// black
	COLORREF m_baValues = RGB(255, 255, 255);// white;

	pDateFormat = "%#c";
	//fonts
	m_TravFont = lfIni;
	m_HeaderFont = lfIni;
	m_AnnotFont = lfIni;
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;
	m_demPredictive = predictive;
	m_FirstPropertyIndex = 0;
	// output specs
//	m_pTravObj = NULL;
	
}

BOOL CTravDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;
	m_travArray.Add(NULL);
	
	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	m_nH1Items = 0;
	m_nH2Items = 0;
	m_nF1Items = 0;
	m_nF2Items = 0;
	OnSettingsReferenceellipsoid();
	return TRUE;
}

CTravDoc::~CTravDoc()
{
	m_travArray.RemoveAll();
	m_HFArray.RemoveAll();
}


BEGIN_MESSAGE_MAP(CTravDoc, COleDocument)
	//{{AFX_MSG_MAP(CTravDoc)
	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, OnProjectDetails)
	ON_COMMAND(ID_SETTINGS_REFERENCEELLIPSOID, OnSettingsReferenceellipsoid)
	//}}AFX_MSG_MAP
	// Enable default OLE container implementation
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, COleDocument::OnUpdatePasteMenu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE_LINK, COleDocument::OnUpdatePasteLinkMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_CONVERT, COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_OLE_EDIT_LINKS, COleDocument::OnEditLinks)
	ON_UPDATE_COMMAND_UI(ID_OLE_VERB_FIRST, COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_FILE_SEND_MAIL, OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, OnUpdateFileSendMail)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTravDoc diagnostics

#ifdef _DEBUG
void CTravDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CTravDoc::Dump(CDumpContext& dc) const
{
	COleDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTravDoc serialization

void CTravDoc::Serialize(CArchive& ar)
{
	WORD wTemp;
//	int i;
	if (ar.IsStoring())
	{

	//input specifications
	ar << m_NumberOfAngleZeros;
	ar << m_NumberOfAzimuthZeros;
	ar << m_NumberOfDistanceZeros;
	ar << m_EditLock;
	ar << m_ViewLock;
	ar << m_PrintLock;
	wTemp = (WORD)m_LinearUnit;
	ar << wTemp;
// grid conversion factors
	ar << m_PrimaryGrid;
	ar << m_Ellipsoid;
	ar << m_MajorAxis;
	ar << m_Flattening;
	ar << m_UtmName;
	ar << m_UtmCentralMeridian;
	ar << m_UtmFalseNorthing;
	ar << m_UtmFalseEasting;
	ar << m_UtmScaleFactor;
	ar << m_LtmName;
	ar << m_LtmCentralMeridian;
	ar << m_LtmFalseNorthing;
	ar << m_LtmFalseEasting;
	ar << m_LtmScaleFactor;

	//output specifications
	ar << m_AngularDecimalPlaces;
	ar << m_CoordinatesDecimalPlaces;
	ar << m_CoordinatesOrder;
	ar << m_DistanceDecimalPlaces;
	wTemp = (WORD)m_demPredictive;
	ar << wTemp;
	ar << m_CombinedCurvatureFactor;
	ar.Write(&m_TravFont, sizeof(LOGFONT));
	ar.Write(&m_AnnotFont, sizeof(LOGFONT));
	ar.Write(&m_HeaderFont, sizeof(LOGFONT));
// dates
	ar << m_ComplDate;// completion
	ar << m_CommDate;// commissioning
	ar << m_StartDate;// commencement
	ar << m_ProcDate;// processing
	ar << m_DelDate;// delivery
	}
	else
	{
		//input specifications
	ar >> m_NumberOfAngleZeros;
	ar >> m_NumberOfAzimuthZeros;
	ar >> m_NumberOfDistanceZeros;
	ar >> wTemp;
	ar >> m_EditLock;
	ar >> m_ViewLock;
	ar >> m_PrintLock;
	m_LinearUnit = (UNITS)wTemp;
// grid conversion factors
	ar >> m_PrimaryGrid;
	ar >> m_Ellipsoid;
	ar >> m_MajorAxis;
	ar >> m_Flattening;
	ar >> m_UtmName;
	ar >> m_UtmCentralMeridian;
	ar >> m_UtmFalseNorthing;
	ar >> m_UtmFalseEasting;
	ar >> m_UtmScaleFactor;
	ar >> m_LtmName;
	ar >> m_LtmCentralMeridian;
	ar >> m_LtmFalseNorthing;
	ar >> m_LtmFalseEasting;
	ar >> m_LtmScaleFactor;

	//output specifications
	ar >> m_AngularDecimalPlaces;
	ar >> m_CoordinatesDecimalPlaces;
	ar >> m_CoordinatesOrder;
	ar >> m_DistanceDecimalPlaces;
	ar >> wTemp;
	m_demPredictive = (DATAENTRYMODE)wTemp;
	ar >> m_CombinedCurvatureFactor;
	ar.Read(&m_TravFont, sizeof(LOGFONT));
	ar.Read(&m_AnnotFont, sizeof(LOGFONT));
	ar.Read(&m_HeaderFont, sizeof(LOGFONT));
// dates
	ar >> m_ComplDate;// completion
	ar >> m_CommDate;// commissioning
	ar >> m_StartDate;// commencement
	ar >> m_ProcDate;// processing
	ar >> m_DelDate;// delivery

	}
	m_CaptionArray.Serialize(ar);//display columns settings
	m_travArray.Serialize(ar);
	m_HFArray.Serialize(ar);

	// Calling the base class COleServerDoc enables serialization
	//  of the container document's COleClientItem objects.
	COleDocument::Serialize(ar);
}


/////////////////////////////////////////////////////////////////////////////
// CTravDoc commands
void CTravDoc::OnSettingsReferenceellipsoid() 
{
	CRefEllipsoid refell;
	if(refell.DoModal() == IDOK)
	{
		m_Ellipsoid = refell.GetName();
		m_MajorAxis = refell.GetSemiMajorAxis();
		m_Flattening = refell.GetFlattening();

	}
	
}

void CTravDoc::OnProjectDetails() 
{
	m_pd.ProjectDetails(m_HFArray);
	SetModifiedFlag();
}
