// listDoc.cpp : implementation of the CClistDoc class
//

#include "stdafx.h"

#include "TpSymbols.h"
#include "tpms\tpms.h"
#include "TopoGraphicxGIS.h"
#include "listDoc.h"
#include "listViews.h"
#include "UserDefines.h"
#include "MainFrm.h"

#include "tpms\CellState.h"
#include "tpms\PropertyDetailer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
static LOGFONT lfIni;
extern "C" {
	//input specifications
	int m_InputCombination;
	int m_AzimuthCheckCount;
	int m_NumberOfAngleZeros;
	int m_NumberOfAzimuthZeros;
	int m_NumberOfDistanceZeros;
    UNITS	m_LinearUnit;
    double m_CombinedCurvatureFactor;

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

// listdataobj: implementation of the CListDataObj class.
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CListDataObj, CObject, 1)

CListDataObj::CListDataObj()
    : CObject()
	, FixedRows(1)
	, PointCount(0)
	, TotalRows(0)
	, NumberOfColumns(0)
	, PlotCount(0)
	, BlockCount(0)
	, nPoints(0)// number of traverse points
	, HeaderRows(1)
	, endRowOfTraverse(0)
	, OPOne(_T(""))
	, OPTwo(_T(""))
	, CPOne(_T(""))
	, CPTwo(_T(""))
	, BlockString(_T(""))
	, Ceasting1(0.0)
	, Cnorthing1(0.0)
	, Ceasting2(0.0)
	, Cnorthing2(0.0)
	, ListType(traversing)
	, ListName(_T("Traverse"))
	, SurveyorName(_T(""))
	, SurveyOffice(_T(""))
{
}
CListDataObj::CListDataObj(const CListDataObj* a)
{
	if (a)
	{
		TotalRows = a->TotalRows;
		HeaderRows = a->HeaderRows;
		FixedRows = a->FixedRows;
		PointCount = a->PointCount;
		NumberOfColumns = a->NumberOfColumns;
		PlotCount = a->PlotCount;
		BlockCount = a->BlockCount;
		nPoints = a->nPoints;// number of traverse points
		endRowOfTraverse = a->endRowOfTraverse;
		OPOne = a->OPOne;
		OPTwo = a->OPTwo;
		CPOne = a->CPOne;
		CPTwo = a->CPTwo;
		BlockString = a->BlockString;
		Ceasting1 = a->Ceasting1;
		Cnorthing1 = a->Cnorthing1;
		Ceasting2 = a->Ceasting2;
		Cnorthing2 = a->Cnorthing2;
		ListType = a->ListType;
		ListName = a->ListName;
		SurveyorName = a->SurveyorName;
		SurveyOffice = a->SurveyOffice;
	}
}

CListDataObj::~CListDataObj()
{
	for (int i = 0; i < GridTexts.GetSize(); i++)
	{
			delete GridTexts[i];
	}
	GridTexts.RemoveAll();

}

void CListDataObj::Serialize(CArchive& ar)
{

     	WORD w;
		if (ar.IsStoring())
		{
			CMDIFrameWnd *pFrame =
				(CMDIFrameWnd*)AfxGetApp()->m_pMainWnd;
			// Get the active MDI child window.
			//CMDIChildWnd *pChild =
				//(CMDIChildWnd *)pFrame->GetActiveFrame();
			CMDIChildWnd *pChild = pFrame->MDIGetActive();
			// Get the active view attached to the active MDI child
			// window.
			CListViews *pView = (CListViews *)pChild->GetActiveView();
			pView->UpdateList();

			ar << TotalRows;
			ar << HeaderRows;
			ar << FixedRows;
			w = (WORD)nCommonPoints;
			ar << w;
			w = (WORD)ListType;
			ar << w;
			w = (WORD)PointCount;
			ar << w;
			w = (WORD)nPoints;
			ar << w;
			ar << NumberOfColumns;
			ar << BlockCount;
			ar << PlotCount;
			ar << OPOne;
			ar << OPTwo;
			ar << CPOne;
			ar << CPTwo;
			ar << BlockString;
			ar << Ceasting1;
			ar << Cnorthing1;
			ar << Ceasting2;
			ar << Cnorthing2;
			ar << ListName;
			//	ar << ObjEditLock;
			//	ar << endRowOfTraverse;
		}
		else
		{
			ar >> TotalRows;
			ar >> HeaderRows;
			ar >> FixedRows;
			ar >> w;
			nCommonPoints = w;
			ar >> w;
			ListType = (LISTTYPES)w;
			ar >> w;
			PointCount = w;
			ar >> w;
			nPoints = w;
			ar >> NumberOfColumns;
			ar >> BlockCount;
			ar >> PlotCount;
			ar >> OPOne;
			ar >> OPTwo;
			ar >> CPOne;
			ar >> CPTwo;
			ar >> BlockString;
			ar >> Ceasting1;
			ar >> Cnorthing1;
			ar >> Ceasting2;
			ar >> Cnorthing2;
			ar >> ListName;

//			int nVersion = ar.GetObjectSchema();
//			switch (nVersion)
//			{
//			case 0:
//				break;
//			case 1:
				// read in current version of 
				// this object 
				//		ar >> ObjEditLock;
				//		ar >> endRowOfTraverse;
//				break;
//			default:
				// report unknown version of  
				// this object 
//				break;
//			}
		}
		ColumnWidth.Serialize(ar);
		GridTexts.Serialize(ar);
        m_Parameters.Serialize(ar);
	}
/*
CListDataObj* CListDataObj::operator=(CListDataObj* a)
{
	if (a) 
	{
		TotalRows = a->TotalRows;
		HeaderRows = a->HeaderRows;
		FixedRows = a->FixedRows;
		PointCount = a->PointCount;
		NumberOfColumns = a->NumberOfColumns;
		PlotCount = a->PlotCount;
		BlockCount = a->BlockCount;
		nPoints = a->nPoints;// number of traverse points
		endRowOfTraverse = a->endRowOfTraverse;
		OPOne = a->OPOne;
		OPTwo = a->OPTwo;
		CPOne = a->CPOne;
		CPTwo = a->CPTwo;
		BlockString = a->BlockString;
		Ceasting1 = a->Ceasting1;
		Cnorthing1 = a->Cnorthing1;
		Ceasting2 = a->Ceasting2;
		Cnorthing2 = a->Cnorthing2;
		ListType = a->ListType;
		ListName = a->ListName;
		SurveyorName = a->SurveyorName;
		SurveyOffice = a->SurveyOffice;
	}
	return this;// Assignment operator returns left side.
}
*/
/////////////////////////////////////////////////////////////////////////////
// CClistDoc

//IMPLEMENT_DYNCREATE(CListDoc, COleDocument, 1)
IMPLEMENT_SERIAL(CListDoc, COleDocument, 1)

BEGIN_MESSAGE_MAP(CListDoc, COleDocument)
	//{{AFX_MSG_MAP(CClistDoc)
//	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, OnProjectDetails)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Enable default OLE container implementation
//	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, COleDocument::OnUpdatePasteMenu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE_LINK, &COleDocument::OnUpdatePasteLinkMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_CONVERT, &COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_OLE_EDIT_LINKS, &COleDocument::OnEditLinks)
	ON_UPDATE_COMMAND_UI(ID_OLE_VERB_FIRST, &COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_FILE_SEND_MAIL, &COleDocument::OnFileSendMail)
	ON_UPDATE_COMMAND_UI(ID_FILE_SEND_MAIL, &COleDocument::OnUpdateFileSendMail)

	ON_COMMAND(ID_SETTINGS_REFERENCEELLIPSOID, &CListDoc::OnSettingsReferenceellipsoid)
	ON_COMMAND(ID_SETTINGS_PROJECT_DETAILS, &CListDoc::OnProjectDetails)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CClistDoc construction/destruction

CListDoc::CListDoc()
{
	// Use OLE compound files
	EnableCompoundFile();

	// TODO: add one-time construction code here
	m_LtmScaleFactor = .9996;

	m_LtmFalseEasting = 0.0;

	m_LtmFalseNorthing = 0.0;
	m_LtmCentralMeridian = 0.0;

	m_UtmScaleFactor = 0.0;

	m_UtmFalseEasting = 0.0;

	m_UtmFalseNorthing = 0.0;

	m_UtmCentralMeridian = 0.0;

	m_MajorAxis = 0.0;

	m_Flattening = 0.0;

	m_FirstPropertyIndex = 0;
	m_MeanRadius = 0.0;
	m_HeightOfInstrument = 0.0;
	m_TheodoliteConstantC = 0.0;
	m_TheodoliteConstantK = 100.0;
	m_EditLock = FALSE;
	m_ViewLock = FALSE;
	m_PrintLock = !((CTopoGraphicxGISApp*)AfxGetApp())->m_Legal? TRUE : FALSE;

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
	m_demPredictive = predictive;
}

CListDoc::~CListDoc()
{
	m_ListArray.RemoveAll();
	m_HFArray.RemoveAll();
}

BOOL CListDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;
	m_ListArray.Add(NULL);
//	m_NumberOfList = 1;
	m_demPredictive = predictive;
	m_PlotNotation = arabic;//numeric
	m_BlockNotation = roman;// symbolic
	
	m_HFArray.SetSize(29, 1);
	for(int i = 0; i < 29; i++)
		m_HFArray.SetAt(i, _T(""));

	m_nH1Items = 0;
	m_nH2Items = 0;
	m_nF1Items = 0;
	m_nF2Items = 0;
//	OnSettingsReferenceellipsoid();
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CClistDoc serialization

void CListDoc::Serialize(CArchive& ar)
{
	
	WORD wTemp, wBn, wPn;
	if (ar.IsStoring())
	{
// grid conversion factors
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
	ar << m_EditLock;// forbid editing
	ar << m_ViewLock;// password
	ar << m_PrintLock;// forbid printing
//	ar << m_FirstPropertyIndex;
	// 3-D tachy
	ar << m_HeightOfInstrument;
		wTemp = (WORD)m_demPredictive;
	ar << wTemp;
		wPn = (WORD)m_PlotNotation;
		wBn = (WORD)m_BlockNotation;
	ar << wPn << wBn;
	ar.Write(&m_ListFont, sizeof(LOGFONT));
	ar.Write(&m_AnnotFont, sizeof(LOGFONT));
	ar.Write(&m_HeaderFont, sizeof(LOGFONT));

	//input specifications
	ar << m_NumberOfAngleZeros;
	ar << m_NumberOfAzimuthZeros;
	ar << m_NumberOfDistanceZeros;
	wTemp = (WORD)m_LinearUnit;
	ar << wTemp;
	// grid conversion factors
	ar << m_PrimaryGrid;
	ar << m_Ellipsoid;
	ar << m_MajorAxis;
	ar << m_Flattening;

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
		// document protection
		ar >> m_EditLock;
		ar >> m_ViewLock;
		ar >> m_PrintLock;
		// grid conversion factors
		//	ar >> m_FirstPropertyIndex;
		// 3-D tachy
		ar >> m_HeightOfInstrument;
		ar >> wTemp;
		m_demPredictive = (DATAENTRYMODE)wTemp;
		ar >> wPn >> wBn;
		m_PlotNotation = (NUMTYPES)wPn;
		m_BlockNotation = (NUMTYPES)wBn;
		ar.Read(&m_ListFont, sizeof(LOGFONT));
		ar.Read(&m_AnnotFont, sizeof(LOGFONT));
		ar.Read(&m_HeaderFont, sizeof(LOGFONT));

		// grid conversion factors
		//	ar >> m_FirstPropertyIndex;
		// 3-D tachy
		//input specifications
			ar >> m_NumberOfAngleZeros;
			ar >> m_NumberOfAzimuthZeros;
			ar >> m_NumberOfDistanceZeros;
			ar >> wTemp;
			m_LinearUnit = (UNITS)wTemp;
			// grid conversion factors
			ar >> m_PrimaryGrid;
			ar >> m_Ellipsoid;
			ar >> m_MajorAxis;
			ar >> m_Flattening;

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

		//		int nVersion = ar.GetObjectSchema();
							//		switch (nVersion)
							//		{
							//		case 0:
							// read in previous version of  
							// this object 
							//			break;
							//		case 1:
							//		{
							// read in current version of 
							// this object 
							//			break;
//		}
//		default:
			// report unknown version of  
			// this object 
			 //   CString st =_T("Unknown version");
			//	MessageBox(st, GetPathName(), MB_YESNO | MB_ICONQUESTION) == IDYES);
//			break;
//		}

	}
	m_CaptionArray.Serialize(ar);
	m_ListArray.Serialize(ar);
	m_HFArray.Serialize(ar);// project details
	// Calling the base class COleServerDoc enables serialization
	//  of the container document's COleClientItem objects.
	COleDocument::Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CClistDoc diagnostics

#ifdef _DEBUG
void CListDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CListDoc::Dump(CDumpContext& dc) const
{
	COleDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CClistDoc commands
void CListDoc::OnProjectDetails()
{
	m_pd.ProjectDetails(m_HFArray);
	SetModifiedFlag();
}

void CListDoc::OnSettingsReferenceellipsoid()
{
	CRefEllipsoid refell;
	if (refell.DoModal() == IDOK)
	{
		m_Ellipsoid = refell.GetName();
		m_MajorAxis = refell.GetSemiMajorAxis();
		m_Flattening = refell.GetFlattening();

        CMainFrame *pWnd = (CMainFrame*)theApp.GetMainWnd();
        CString Value;    
		m_Ellipsoid = refell.GetName();
		m_MajorAxis = refell.GetSemiMajorAxis();
		m_Flattening = refell.GetFlattening();

        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)m_Ellipsoid.GetBuffer(), (LPARAM)(int)PropertyIndexer::nEllipsoid);
  	    Value.Format(_T("%f"), m_MajorAxis);
        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)Value.GetBuffer(), (LPARAM)(int)PropertyIndexer::nMajorAxis);
  	    Value.Format(_T("%f"), m_Flattening);
        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)(LPCTSTR)Value.GetBuffer(), (LPARAM)(int)PropertyIndexer::nFlattening);
		m_Ellipsoid.ReleaseBuffer();
		Value.ReleaseBuffer();
	}

}

