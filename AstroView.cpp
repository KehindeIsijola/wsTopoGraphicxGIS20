// AstroView.cpp : implementation file
//

#include "stdafx.h"
//#include "Resource.h"
#include "resource.hm"
#include "TopoGraphicxGIS.h"
#include "TpSymbols.h"
#include "AstroDoc.h"
#include "AstroView.h"
#include "SunPosition.h"
#include "StarDirection.h"
#include "AStroTypes.h"
#include "AltitudeCorrections.h"
#include <cmath>
#include "tpms\tpms.h"
#include "tpms\ListTabs.h"
#include "tpms\DatePicker.h"
#include "tpms\TimePicker.h"
#include "tpms\Utmzoning.h"
#include "tpms\PrintingColumns.h"
#include "tpms\TableWidths.h"
#include "tpms\Calculator.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#include "UserDefines.h"
/////////////////////////////////////////////////////////////////////////////
// CAstroView
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */

//int CPrintingColumns::RowsPerPage;

static UINT WM_FINDREPLACE = ::RegisterWindowMessage(FINDMSGSTRING);
IMPLEMENT_DYNCREATE(CAstroView, CFormView)

CAstroView::CAstroView()
	: CFormView(CAstroView::IDD)
{
	//{{AFX_DATA_INIT(CAstroView)
	m_StaticAstroTitle = _T("");
	//}}AFX_DATA_INIT
	m_nStarNumber = -1;
	m_PrimeVerticalDeviation = 0.0;
	m_ilatitude = 0.0;
	m_AltObj = 0.0;
	m_cAltObj = 0.0;
	m_oAltObj = 0.0;
	m_Curvature = 0.0;
	m_Refraction = 0.0;
	m_pAstroObj = NULL;
	m_pListTabs = NULL;
	m_bNormal = FALSE;
	m_bPredictive = TRUE;
	m_computing = FALSE;
	m_nCurrentAstro = 1;
	m_FixedRows = 1;
	m_FixedCols = 1;
}

CAstroView::~CAstroView()
{
	if(m_pListTabs)
		m_pListTabs->DestroyWindow();

	int n;
	if(m_pAstroObj->GridTexts.GetSize())
	{
		for (n = 0; n < m_pAstroObj->GridTexts.GetSize(); n++)
			delete m_pAstroObj->GridTexts[n];
		m_pAstroObj->GridTexts.RemoveAll();
	}

	if(m_pDoc->m_astroArray.GetSize())
	{
		for (n = 0; n < m_pDoc->m_astroArray.GetSize(); n++)
			delete m_pDoc->m_astroArray[n];
		m_pDoc->m_astroArray.RemoveAll();
	}

}

void CAstroView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAstroView)
	DDX_Control(pDX, IDC_ASTROGRID, m_astro);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAstroView, CFormView)
	//{{AFX_MSG_MAP(CAstroView)
	ON_COMMAND(ID_ASTRONOMY_STAR_ASTROFIX, OnAstronomyStarPositioning)
	ON_COMMAND(ID_ASTRONOMY_STAR_AZIMUTHOFRO, OnAstronomyStarAzimuthofro)
	ON_COMMAND(ID_ASTRONOMY_STAR_ALMANACS, OnAstronomyStarAlmanacs)
	ON_COMMAND(ID_ASTRONOMY_SOLAR_AZIMUTHOFRO, OnAstronomySolarAzimuthofro)
	ON_COMMAND(ID_ASTRONOMY_SOLAR_ALMANACS, OnAstronomySolarAlmanacs)
	ON_COMMAND(ID_ASTRONOMY_AUTOGENERATE, OnAstronomyAutoGenerate)
	ON_COMMAND(ID_ASTRONOMY_STAR_IDENTIFICATION, OnAstronomyStarIdentification)
	ON_COMMAND(ID_EDIT_CLEARS, OnEditClears)
	ON_COMMAND(ID_EDIT_ADDROW, OnEditAddRow)
	ON_COMMAND(ID_EDIT_ADDCOL, OnEditAddCol)
	ON_COMMAND(ID_EDIT_NEW, OnEditNew)
	ON_COMMAND(ID_EDIT_NEXT, OnEditNext)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_PREVIOUS, OnEditPrevious)
	ON_COMMAND(ID_SETTINGS_GRID, OnSettingsGrid)
	ON_COMMAND(ID_SETTINGS_SUNQUADRANT, OnSettingsSunquadrant)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnSettingsDatainputmodeNormal)
	ON_COMMAND(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnSettingsDatainputmodePredictive)
	ON_COMMAND(ID_SETTINGS_DISPLAYTABLECOLUMN, OnSettingsDisplaytablecolumn)
	ON_COMMAND(ID_SETTINGS_SELECTCOLUMNS, OnSettingsSelectcolumns)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnToolsCalculator)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_SOLAR_ALMANACS, OnUpdateAstronomySolarAlmanacs)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_SOLAR_AZIMUTHOFRO, OnUpdateAstronomySolarAzimuthofro)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_STAR_ALMANACS, OnUpdateAstronomyStarAlmanacs)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_STAR_AZIMUTHOFRO, OnUpdateAstronomyStarAzimuthofro)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_STAR_ASTROFIX, OnUpdateAstronomyStarPositioning)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_STAR_IDENTIFICATION, OnUpdateAstronomyStarIdentification)
	ON_UPDATE_COMMAND_UI(ID_ASTRONOMY_AUTOGENERATE, OnUpdateAstronomyAutoGenerate)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEARS, OnUpdateEditClears)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ADDROW, OnUpdateEditAddRow)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ADDCOL, OnUpdateEditAddCol)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEW, OnUpdateEditNew)
	ON_UPDATE_COMMAND_UI(ID_EDIT_NEXT, OnUpdateEditNext)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PREVIOUS, OnUpdateEditPrevious)
	ON_COMMAND(ID_HELP_ASTROHELP, OnHelpAstrohelp)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_NORMAL, OnUpdateSettingsDatainputmodeNormal)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_DATAINPUTMODE_PREDICTIVE, OnUpdateSettingsDatainputmodePredictive)
	ON_UPDATE_COMMAND_UI(ID_SETTINGS_SUNQUADRANT, OnUpdateSettingsSunquadrant)
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_REGISTERED_MESSAGE( WM_FINDREPLACE, OnFindReplace )
	ON_MESSAGE(WM_USER_SET_LISTING, OnSetListing) 
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CFormView::OnFilePrintPreview)
	ON_COMMAND(ID_ADDTOREPORT, OnAddtoreport)
	ON_UPDATE_COMMAND_UI(ID_ADDTOREPORT, OnUpdateAddtoreport)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAstroView diagnostics

#ifdef _DEBUG
void CAstroView::AssertValid() const
{
	CFormView::AssertValid();
}

void CAstroView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CAstroView message handlers

BEGIN_EVENTSINK_MAP(CAstroView, CFormView)
    //{{AFX_EVENTSINK_MAP(CAstroView)
	ON_EVENT(CAstroView, IDC_ASTROGRID, -603 /* KeyPress */, OnKeyPressAstrogrid, VTS_PI2)
	ON_EVENT(CAstroView, IDC_ASTROGRID, 71 /* EnterCell */, OnEnterCellAstrogrid, VTS_NONE)
	ON_EVENT(CAstroView, IDC_ASTROGRID, 72 /* LeaveCell */, OnLeaveCellAstrogrid, VTS_NONE)
	ON_EVENT(CAstroView, IDC_ASTROGRID, -601 /* DblClick */, OnDblClickAstrogrid, VTS_NONE)
	ON_EVENT(CAstroView, IDC_ASTROGRID, -606 /* MouseMove */, OnMouseMoveAstrogrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	ON_EVENT(CAstroView, IDC_ASTROGRID, -605 /* MouseDown */, OnMouseDownAstrogrid, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CAstroView::OnKeyPressAstrogrid(short FAR* KeyAscii) 
{
	//	switch (nChar)
	//	{
	//		;
	//	}
	long r = m_astro.GetRow(), c = m_astro.GetCol();
	switch(m_pAstroObj->AstroType)
	{
		case sunro:
		switch(r)
		{
		case 3:
		if(c == 0)
			if(m_textString.IsEmpty())
				m_textString = m_astro.GetText()+_T(":");// colect the text for starter
			break;
		case 2:
			break;
		default:
		if(c == 0)
			return;// column 0 is for headers
		}
	case sunalmanac:
		switch(r)
		{
		case 2:
			break;
		default:
		if(c == 0)
			return;// column 0 is for headers
		}
	case staralmanac:
		switch(r)
		{
		case 3:
			break;
		default:
		if(c == 0)
			return;// column 0 is for headers
		}
	case starro:
		break;
	default:
		;
	}	
	int nChar = *KeyAscii;
	m_TP.KeyPress(m_astro, m_textString, nChar);
	
}

void CAstroView::OnEnterCellAstrogrid() 
{
		// enter predictive mode!
	m_textString.Empty();
	if(m_pDoc->m_demPredictive == predictive)
		m_astro.SetText(m_TP.PredictWord(m_astro, 0));
	
}

void CAstroView::OnLeaveCellAstrogrid() 
{
	long c = m_cCol = m_astro.GetCol();
	long rw = m_cRow = m_astro.GetRow();
	float second;
	switch(m_pAstroObj->AstroType)
	{
	case staralmanac:
		switch(rw)
		{
		case 0:
		case 1:// page number
			break;
		case 2:// object name
			if(m_astro.GetText().IsEmpty())
				Star();
			break;
		case 3:// point name and coordinates
//			if( c == 3 || c == 4)
			Projection(rw);//easting or northing
				break;
		case 4:
		case 5:
			break;
		case 6:
			rw++;
			m_cRow++;
		case 7:// date
			m_daterow = 7;
			if(c == 1 || c == 2 || c == 3)
				GetDate(m_cRow);
			break;
		case 8:// time
			break;
		case 9:// fro time
			if(c == 1 || c == 2 || c == 3)
			{
			GetTime(9L);
		    m_UT = (m_hour + m_minute / 60.0 + m_second / 3600.0);
			}
	break;
		case 10:// to time
			if(c == 1 || c == 2 || c == 3)
			{
			GetTime(10L);
			m_finalUT = (m_hour + m_minute / 60.0 + m_second / 3600.0);
			if(m_UT > m_finalUT)
				m_astro.SetTextMatrix(10L, 3L, _T(" "));
			}
			break;
		case 11:// time steps
			if(c == 1 )
			{
			second = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
		    m_timeStep = float(second / 3600.0);
			}
			break;
		case 12:
		rw++;
		m_cRow++;
		default:
			if(!m_computing)
				return;
			if(c == 0)
			{
			m_UT = TimeToHours(m_astro.GetTextMatrix(rw, 0L), m_day);
			Star();
			AddRow();
			}
		}
		break;
	case sunalmanac:
		switch(rw)
		{
		case 0:// page number
			break;
		case 1:// station
			rw++;
		case 2:// point name and coordinates
			Projection(rw);//easting or northing
			break;
		case 3:
			rw++;
		case 4:
			if(c == 1 || c == 2 || c == 3)
				GetDate(4L);
			break;
		case 5:// time
			rw++;
		case 6:// fro time
			if(c == 1 || c == 2 || c == 3)
			{
			GetTime(6L);
		    m_UT = (m_hour + m_minute / 60.0 + m_second / 3600.0);
			}
		case 7:// to time
			if(c == 1 || c == 2 || c == 3)
			{
			GetTime(7L);
			m_finalUT = (m_hour + m_minute / 60.0 + m_second / 3600.0);
			if(m_UT > m_finalUT)
				m_astro.SetTextMatrix(10L, 3L, _T(" "));
			}
			break;
		case 8:// time steps
			if(c == 1 )
			{
			second = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
		    m_timeStep = float(second / 3600.0);
			}
			break;
		case 9:
		rw++;
		m_cRow++;
		default:
			if(!m_computing)
				return;
		if(c == 0 && !m_astro.GetTextMatrix(rw, 0L).IsEmpty())
			{
			m_UT = TimeToHours(m_astro.GetTextMatrix(rw, 0L), m_day);
			Sun(4L, m_cRow);
			AddRow();
			}
			break;
		}
	break;
	case sunro:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://station
			rw++;
		case 2:// coordinates
			Projection(rw);//easting or northing
			break;
		case 3:// Reference Object
			break;
		case 4:// Dates
			rw++;
			m_cRow++;
		case 5:// Date entries
			m_daterow = 5;
			if(c == 1 || c == 2 || c == 3)
				GetDate(5L);
			break;
		case 6:// Observation series
			break;
		case 7:// UTs
			if(!m_astro.GetText().IsEmpty())
			{
				m_daterow = 5;
				GetDate(m_daterow);
				m_UT = TimeToHours(m_astro.GetText(), m_day);
				Sun();
			}
			break;
		case 8:// Pressure
		case 9:// Temperature
		case 10:// Observed Altitude
		case 11:// Parallax
		case 12:// Refraction
		case 13:// SemiDiameter
		case 14:// Corrected Altitude
		case 15:// Right Ascension
			break;
		case 16:// Declination 
			if(!m_astro.GetTextMatrix(7L, m_cCol).IsEmpty())
			{
				GetDate(m_daterow);
				Sun();
			}
		case 17:// Azimuth of Sun
		case 18:// Horizontal Reading To Sun
			// Set Sun's Quadrant and all
			if(!m_astro.GetText().IsEmpty())
			{
			if(!m_pAstroObj->ObjQuad[m_cCol - 1])
			SunPosition();
			}
			break;
		case 19:// Horizontal Reading To RO
		case 20:// Azimuth of RO
			AzimRO(17L, m_SD);
			break;
		case 21:// mean Azimuth
//			meanAzimuth(20L);
		case 22:// convergence
//			Convergence(21L);
		case 23:
			break;
		}
		break;
	case positioning:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://obj
			if(m_astro.GetText().IsEmpty())
				Star();
			break;
		case 2://station
			break;
		case 3:// coordinates
			Projection(rw);//easting or northing
			break;
		case 4:// Reference Object
			break;
		case 5:// date header
			break;
		case 6:// date entries
			m_daterow = 6;
			if(c == 1 || c == 2 || c == 3)
				GetDate(6L);
			break;
		case 7:// UT observation series
			if(!m_astro.GetText().IsEmpty())
			{
				m_UT = TimeToHours(m_astro.GetText(), m_day);
				Star();
			}
			break;
		case 8:// Temperature
		case 9:// Pressure
		case 10:// Observed Altitude
		case 11:// Curvature of Path
		case 12:// Refraction
		case 13:// Corrected Altitude
		case 14:// Computed Altitude
			break;
		case 15:// Mean UT
			if(!m_astro.GetText().IsEmpty())
			{
				m_UT = TimeToHours(m_astro.GetText(), m_day);
				Star();
			}
			break;
		case 16:// Declination
		case 17:// Right Ascension
		case 18:// Hour Angle
		case 19:// Azimuth of Star
		//	AzimObj(17L,15L,3L,10L,11L);
			break;
		case 20:// Horizontal Reading To Star
		case 21:// Horizontal Reading To RO
		case 22:// Azimuth of RO
			AzimRO(19L);
			break;
		}
		PosLine();
		break;
	case starro:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://obj
			if(m_astro.GetText().IsEmpty())
				Star();
			break;
		case 2://station
			break;
		case 3:// coordinates
			Projection(rw);//easting or northing
			break;
		case 4:// Reference Object
			break;
		case 5:// date header
			break;
		case 6:// date entries
			m_daterow = 6;
			if(c == 1 || c == 2 || c == 3)
			GetDate(6L);
			break;
		case 7:// UT observation series
			if(!m_astro.GetText().IsEmpty())
			{
				m_UT = TimeToHours(m_astro.GetText(), m_day);
//				Star();
			}
			break;
		case 8:// Temperature
		case 9:// Pressure
		case 10:// Observed Altitude
		case 11:// Curvature of Path
		case 12:// Refraction
		case 13:// Corrected Altitude
		case 14:// Computed Altitude
			break;
		case 15:// Mean UT
			if(!m_astro.GetText().IsEmpty())
			{
				m_UT = TimeToHours(m_astro.GetText(), m_day);
//				Star();
			}
			break;
		case 16:// Declination
		case 17:// Right Ascension
		case 18:// Hour Angle
		case 19:// Azimuth of Star
//			AzimObj(17L,15L,3L,10L,11L);
			break;
		case 20:// Horizontal Reading To Star
		case 21:// Horizontal Reading To RO
		case 22:// Azimuth of RO
			AzimRO(19L);
			break;
		}
		break;
	}
	GetCellStates();
//	ClipRows();
}

void CAstroView::OnEditClears() 
{
	m_GridText.Empty();
	InitGrid();
}
void CAstroView::OnEditAddRow() 
{
	AddRow();
	m_astro.SetRow(m_pAstroObj->nRows);
	m_pAstroObj->nRows++;
}
void CAstroView::OnEditAddCol() 
{
	AddCol();
}

void CAstroView::OnAstronomyStarPositioning() 
{
	UpdateAstro();
	m_pAstroObj = NULL;//new CAstroObj();
//	m_AstroType = positioning;
	SetValues();
	
}

void CAstroView::OnAstronomyStarAzimuthofro() 
{
	UpdateAstro();
	m_pAstroObj = NULL;//new CAstroObj();
//	m_AstroType = starro;
	SetValues();
	
}

void CAstroView::OnAstronomyStarAlmanacs() 
{
	UpdateAstro();
	m_pAstroObj = NULL;
//	m_AstroType = staralmanac;
	SetValues();
	AddRow();
}

void CAstroView::OnAstronomySolarAzimuthofro() 
{
	UpdateAstro();
	m_pAstroObj = NULL;
//	m_AstroType = sunro;
	SetValues();//	InitGrid();
	
}

void CAstroView::OnAstronomyAutoGenerate() 
{
	float hour, minute, second;
	int nSteps;
//	long rw;
	switch(m_pAstroObj->AstroType)
	{
	case staralmanac:
		{
// coordinates
		m_latitude = m_dms.ator(m_astro.GetTextMatrix(3L, 1L));
		m_longitude = m_dms.ator(m_astro.GetTextMatrix(3L,2L));
// starting UT
		hour = float(s2d(m_astro.GetTextMatrix(9L, 1L)));
		minute = float(s2d(m_astro.GetTextMatrix(9L, 2L)));
		second = float(s2d(m_astro.GetTextMatrix(9L, 3L)));
		m_UT = (hour + minute / 60.0 + second / 3600.0);
// ending UT
		hour = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
		minute = float(s2d(m_astro.GetTextMatrix(10L, 2L)));
		second = float(s2d(m_astro.GetTextMatrix(10L, 3L)));
		m_finalUT = (hour + minute / 60.0 + second / 3600.0);
// time step in seconds			
		second = float(s2d(m_astro.GetTextMatrix(11L, 1L)));
		m_timeStep = float(second / 3600.0);
// computing
		nSteps = nrs();
		m_cRow = 13;
		for(int i = 0; i < nSteps; i++, m_UT+=m_timeStep)
			{
			m_astro.SetTextMatrix(m_cRow + i, 0L, TimeToHms(m_UT));
			Star();
			AddRow();
			ClipRows();
			}
		}
		break;
	case sunalmanac:
		{
// computing			
		m_latitude = m_dms.ator(m_astro.GetTextMatrix(2L, 1L));
		m_longitude = m_dms.ator(m_astro.GetTextMatrix(2L,2L));
// starting UT
		hour = float(s2d(m_astro.GetTextMatrix(6L, 1L)));
		minute = float(s2d(m_astro.GetTextMatrix(6L, 2L)));
		second = float(s2d(m_astro.GetTextMatrix(6L, 3L)));
		m_UT = (hour + minute / 60.0 + second / 3600.0);
// ending UT
		hour = float(s2d(m_astro.GetTextMatrix(7L, 1L)));
		minute = float(s2d(m_astro.GetTextMatrix(7L, 2L)));
		second = float(s2d(m_astro.GetTextMatrix(7L, 3L)));
		m_finalUT = (hour + minute / 60.0 + second / 3600.0);
// time step in seconds
		second = float(s2d(m_astro.GetTextMatrix(8L, 1L)));
		m_timeStep = float(second / 3600.0);
// computing
		nSteps = nrs();
		m_cRow = 10;
		for(int i = 0; i < nSteps; i++, m_UT+=m_timeStep)
			{
			m_astro.SetTextMatrix(m_cRow + i, 0L, TimeToHms(m_UT));
			Sun(4L, m_cRow);
			AddRow();
			ClipRows();
			}
		}
	break;
	}
	
}


void CAstroView::OnAstronomySolarAlmanacs() 
{
	UpdateAstro();
	m_pAstroObj = NULL;//new CAstroObj();
//	m_AstroType = sunalmanac;
	SetValues();//InitGrid();
	AddRow();
	
}

void CAstroView::OnEditCopy() 
{
	if (!OpenClipboard())
	{
		AfxMessageBox(IDS_CLIPBOARD_OPENFAIL);
		return;
	}

	if(!::EmptyClipboard())
	{
		AfxMessageBox(IDS_CLIPBOARD_EMPTYFAIL);
		::CloseClipboard();
		return;
	}

	// copy the current contents to the clipboard as text
	HGLOBAL hTextData = ::GetClipData(m_astro.GetText());
	if (hTextData == NULL ||
	#ifndef _UNICODE
		    ::SetClipboardData(CF_TEXT, hTextData) == NULL)
	#else
		    ::SetClipboardData(CF_UNICODETEXT, hTextData) == NULL)
	#endif
		{
			AfxMessageBox(IDS_CLIPBOARD_SETFAIL);
			::CloseClipboard();
			return;
		}
	if(!::CloseClipboard())
		AfxMessageBox(IDS_CLIPBOARD_CLOSEFAIL);

}

void CAstroView::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_astro.GetText().IsEmpty());
}

void CAstroView::OnEditCut() 
{
	OnEditCopy();
	m_astro.SetText(_T(""));
		
}

void CAstroView::OnUpdateEditCut(CCmdUI* pCmdUI)
{ 

	pCmdUI->Enable(m_astro.GetText().IsEmpty());
	
}
void CAstroView::OnUpdateEditPaste(CCmdUI* pCmdUI)
{ 
	pCmdUI->Enable(::IsClipboardFormatAvailable(CF_TEXT));
	
}


void CAstroView::OnEditNew() 
{
	UpdateAstro();
	m_nCurrentAstro++;
	m_pDoc->m_astroArray.Add(NULL);
	SetValues();
//	InitGrid();
	
}

void CAstroView::OnEditNext() 
{
	ClipRows();
	if(m_pDoc->m_astroArray.GetSize() > m_nCurrentAstro)
	{
	m_nCurrentAstro++;
	SetValues();
	m_astro.SetClip(m_GridText);
	}
	
}

void CAstroView::OnEditPaste() 
{
	
	CString str;
	PasteFromClipBoard(str);
	m_astro.SetText(str);
	
}

void CAstroView::OnEditPrevious() 
{
	ClipRows();
	if(m_nCurrentAstro > 1)
	{
	m_nCurrentAstro--;
	SetValues();
	m_astro.SetClip(m_GridText);
	}
	
}
void CAstroView::OnEditFind() 
{
 m_bFindDialogOnly = TRUE;
 m_lpszFindWhat = m_astro.GetText();
 m_lpszReplaceWith = NULL;
 DWORD dwFlags = FR_DOWN;

  if(!m_Find)
   {
	   m_Find = new CFindReplaceDialog;
       m_Find->Create(m_bFindDialogOnly, m_astro.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_Find->ShowWindow(SW_SHOW);
   
}

void CAstroView::OnUpdateEditFind(CCmdUI* pCmdUI) 
{


}
void CAstroView::OnEditFindAndReplace() 
{
 m_bFindDialogOnly = FALSE;
// m_lpszFindWhat = ;
 m_lpszReplaceWith = _T("");
 DWORD dwFlags = FR_DOWN;

  if(!m_FindReplace)
   {
	   m_FindReplace = new CFindReplaceDialog;
       m_FindReplace->Create(m_bFindDialogOnly, m_astro.GetText(), m_lpszReplaceWith, dwFlags, this);
   }
//	   m_FindReplace->ShowWindow(SW_SHOW);

}

void CAstroView::OnUpdateEditFindAndReplace(CCmdUI* pCmdUI) 
{

}

LRESULT CAstroView::OnFindReplace(WPARAM wParam, LPARAM lParam)
{
	if(m_bFindDialogOnly)
	{
		if(m_Find->IsTerminating())
		{
			m_Find = NULL;
			return 0;
		}
	}
	else
	{
		if(m_FindReplace->IsTerminating())
		{
			m_FindReplace = NULL;
			return 0;
		}
	}

//	m_bRedundant = TRUE;
	FindAndReplace(m_astro, m_bFindDialogOnly ? m_Find : m_FindReplace, m_rowFind, m_bFindDialogOnly);
//	m_bRedundant = FALSE;
	GetCellStates();
	return 0;
}

void CAstroView::OnUpdateAstronomySolarAlmanacs(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == sunalmanac);	
}

void CAstroView::OnUpdateAstronomySolarAzimuthofro(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == sunro);	
	
}

void CAstroView::OnUpdateAstronomyStarAlmanacs(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == staralmanac);	
	
}

void CAstroView::OnUpdateAstronomyStarAzimuthofro(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == starro);	
	
}

void CAstroView::OnUpdateAstronomyStarPositioning(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == positioning);	
	
}

void CAstroView::OnUpdateAstronomyAutoGenerate(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable((m_pAstroObj->AstroType == staralmanac || m_pAstroObj->AstroType == sunalmanac) && CanAutoGenerate());

}


void CAstroView::OnUpdateEditClears(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_GridText.IsEmpty());
}

void CAstroView::OnUpdateEditAddRow(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_pAstroObj->AstroType == staralmanac || m_AstroType == sunalmanac);
}

void CAstroView::OnUpdateEditAddCol(CCmdUI* pCmdUI) 
{
		pCmdUI->Enable(m_pAstroObj->AstroType == starro || m_pAstroObj->AstroType == sunro);
}



void CAstroView::OnUpdateEditNew(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_nCurrentAstro == m_pDoc->m_astroArray.GetSize());
	
}

void CAstroView::OnUpdateEditNext(CCmdUI* pCmdUI) 
{
		pCmdUI->Enable(m_nCurrentAstro < m_pDoc->m_astroArray.GetSize());
}

void CAstroView::OnUpdateEditPrevious(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_nCurrentAstro > 1);
	
}


void CAstroView::OnToolsCalculator() 
{
	CString s;
	Calculator(s, &m_astro);
}

void CAstroView::OnSettingsDatainputmodeNormal() 
{
	m_pDoc->m_demPredictive = normal;	
	m_bPredictive = FALSE;
	m_bNormal = TRUE;
	
}

void CAstroView::OnSettingsDatainputmodePredictive() 
{
	m_pDoc->m_demPredictive = predictive;
	m_bPredictive = TRUE;
	m_bNormal = FALSE;
	
}

void CAstroView::OnSettingsDisplaytablecolumn() 
{
	CStringArray CaptionArray;
	CDWordArray WidthArray;
	CString str;

	int nCols = m_astro.GetCols();
	CaptionArray.SetSize(nCols);
//	m_pDoc->m_ColumnWidth.SetSize(nCols);

	for(int i = 0; i < nCols; i++)
	{
		str = m_astro.GetTextMatrix(0L, i);
		m_pAstroObj->ColumnWidth[i] = str.IsEmpty() ? 800 : str.GetLength() * 100;
		CaptionArray[i] = m_astro.GetTextMatrix(6L, i);
	}

	CTableWidths tcw(CaptionArray, m_pAstroObj->ColumnWidth, this);

	if(tcw.DoModal() == IDOK)
	{
	m_astro.SetRedraw(1);
	for(int i = 0; i < nCols; i++)
		m_pAstroObj->ColumnWidth[i] = tcw.m_SldWidths[i];
	m_pDoc->SetModifiedFlag();
	SetTableColWidths();
	}
	
}

void CAstroView::OnSettingsSelectcolumns() 
{
	SelectColumn(m_astro, m_pAstroObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();
	
}

void CAstroView::OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bNormal);	
	
}

void CAstroView::OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bPredictive);	
	
}

void CAstroView::InitGrid()
{
	CString str;
	int i;

	m_astro.Clear();// for new astro
	m_astro.SetRows(m_pAstroObj->nRows);
	m_astro.SetCols(m_pAstroObj->nCols);
	m_astro.SetFixedRows(0);
	m_astro.SetFixedCols(0);
	m_astro.SetCellAlignment (9);
	m_astro.SetWordWrap (TRUE);
	
	if(m_GridText.IsEmpty())
	{
	switch(m_pAstroObj->AstroType)
	{
	case staralmanac:
	ProcessTableString(IDS_STARAL_HEAD1);
	AddRow();
	break;
	case sunalmanac:
	ProcessTableString(IDS_SUNAL_HEAD1);
	AddRow();
	break;
	case sunro:
	case sunastrofix:
	ProcessTableString(IDS_SUNRO_HEAD1);
	break;
	case starro:
	case positioning:
	ProcessTableString(IDS_STARRO_HEAD1);
	break;
	case identification:
	ProcessTableString(IDS_STARRO_HEAD1);
	break;
	}
	GetCellStates();
	}
	else
	{
		SetCellStates();
	}
	m_astro.SetFixedRows(m_FixedRows);
	m_astro.SetFixedCols(m_FixedCols);

	for(i = 0; i < m_astro.GetCols(); i++)
		m_pAstroObj->ColumnWidth.SetAtGrow(i,0);
	SetTableColWidths();

}

void CAstroView::UpdateAstro()
{
	m_pDoc->m_CurrentAstro = m_nCurrentAstro;
	m_pDoc->m_astroArray.SetAtGrow(m_nCurrentAstro-1, m_pAstroObj);
	m_pDoc->SetModifiedFlag();

}

void CAstroView::SetValues()
{
label :;
	if((m_pAstroObj = m_pDoc->m_astroArray[m_nCurrentAstro-1]) == NULL)
	{//	m_nCurrentAstro = m_pDoc->m_CurrentAstro;

		CAstroTypes lt;
		if(lt.DoModal() == IDOK)
		{
			m_pAstroObj = new CAstroObj();
			for(int i = 0; i < 5; i++)
			{
			m_pAstroObj->ObjQuad.SetAtGrow(i, FALSE);
			m_pAstroObj->readingFace.SetAtGrow(i, 0.0);
			m_pAstroObj->SDtoAlt.SetAtGrow(i, 0.0);
			m_pAstroObj->SDtoHor.SetAtGrow(i, 0.0);
			m_pAstroObj->ObjDirection.SetAtGrow(i, -1);
			m_pAstroObj->AltArray.SetAtGrow(i, _T(""));
			m_pAstroObj->UTArray.SetAtGrow(i, _T(""));
			}

		m_pAstroObj->AstroType = (ASTROTYPES)lt.m_selection;
		AstroTableParm(m_pAstroObj->AstroType);
		m_GridText = _T("");
		m_pDoc->m_astroArray.SetAtGrow(m_nCurrentAstro-1, m_pAstroObj);
		ListTabing();
		}
		else
		{
			if(m_nCurrentAstro > 1)
			{
			m_nCurrentAstro--;
			goto label;
			}
		}
	}
	else
	{
		m_GridText = _T("Not Blank");
		m_daterow = m_pAstroObj->ldateRow; 
	}
	TickMenu(m_pAstroObj->AstroType);
	InitGrid();

}

void CAstroView::SetTableColWidths()
{
	CStringArray CaptionArray;
	TableColumnWidths(m_astro, CaptionArray, m_pAstroObj->ColumnWidth);
	m_pDoc->SetModifiedFlag();

}

void CAstroView::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	m_pDoc = (CAstroDoc*)GetDocument();
	m_pWnd->MakeCategoryActive(7);
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	MenuPopUp(m_menuPopup);//popup menu


//	ListTabing();
	SetValues();

	int i = m_ToolTips.Create(this);
	m_ToolTips.EnableToolTips();
	m_ToolTips.AddTool(&m_astro, LPSTR_TEXTCALLBACK);
	m_ToolTips.SetDelayTime(100);
	m_ToolTips.SendMessage(TTM_SETDELAYTIME, TTDT_AUTOPOP, SHRT_MAX);

	
}

void CAstroView::OnAstronomyStarIdentification() 
{
	UpdateAstro();
	m_AstroType = identification;
	m_pAstroObj = NULL;
	SetValues();
	
}

void CAstroView::OnUpdateAstronomyStarIdentification(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_pAstroObj->AstroType == identification);	
	
}


void CAstroView::SunParms(double jc, float hours, float minutes, float seconds)
{
// computation of solar ephemeris
    double HH4,HHH3, H4, H5, H6, H7, H8, H9;
	double BA, BB, BBC, DBB, BE, BF, BG, BN, BH, HJ, HK;
	double HD, HE, HF, HG, HH, BK, BL, BP, BM, BQ, BU, BR, RA;
	double HL, HM, B1, B2, B3, B4, B5, B6, B7, B8, B9, B0;
    double HB, HC, BY, CA, BZ, CCC, BBZ;
    double TR = DEGREE_TO_RADIAN;
	HH4 = jc;//julian centuries	
	m_jc = HH4 * 36525.0;// julian days	
    HHH3 = 0.0;//41.18 + (year - 1980.0);// time correction
    m_jdTime = (hours + minutes / 60.0 + (seconds + HHH3) / 3600.0) / 24.0;
    H4 = HH4 + m_jdTime / 36525.0;
    H5 = 358.475 + 35999.05 * H4;
    HL = H5 / 360.0;
    HM = int(HL);
    H5 = (HL - HM) * 360.0;
    H6 = 63.0 + 22518.0 * H4;
    HL = H6 / 360.0;
    HM = int(HL);
    H6 = (HL-HM) * 360.0;
    H7 = 332.0 + 33718.0 * H4;
    HL=H7 / 360.0;
    HM = int(HL);
    H7 =(HL - HM) * 360.0;
    H8 = 222.0 + 32964.0 * H4;
    HL = H8 / 360.0;
    HM = int(HL);
    H8 = (HL - HM) * 360.0;
    H9 = 101.0 + 1934.0 * H4;
    HL = H9 / 360.0;
    HM = int(HL);
    H9 = (HL - HM) * 360.0;
    B1 = sin(H5 * TR);
    B2 = sin(2.0 * H5 * TR);
    B3 = sin(3.0 * H5 * TR);
    B4 = cos((261.0 + 445267.0 * H4) * TR);
    B5 = cos((90.0 + H6) * TR);
    B6 = cos((90.0+2.0 * H6) * TR);
    B7 = cos((258.0 + 2.0 * H6 - H5) * TR);
    B8 = cos((78.0 + 3.0 * H6 - H5) * TR);
    B9 = cos((51.0 + 3.0 * H6 - 2.0 * H5) * TR);
    B0 = cos((90.0 + H7) * TR);
    BA = cos((306.0 + H7 - H5) * TR);
    BB = cos((91.0 + H8) * TR);
    BBC= cos((270.0 + 2.0 * H8) * TR);
    DBB= cos((175.0 + H8 - H5) * TR);
    BE = cos((293.0 + 2.0 * H8 - H5) * TR);
    BF = cos((90.0 - H9) * TR);
    BG = cos((295.0 + 2.0 * H5) * TR);
    BN = cos(H9 * TR);
    BH = 279.690190 + 36000.76892 * H4;
    HJ = BH / 360.0;
    HK = int(HJ);
    BH = (HJ - HK) * 360.0;
    HD = (1.91945 - .00479 * H4) * B1 + .02 * B2 + 2.9E-04 * B3;
    HE = .00179 * B4;
    HF = 1.34E-03 * B5 + .00154 * B6 + .00069 * B7 + .00043 * B8 + .00028 * B9;
    HG = .00057 * B0 + .00049 * BA;
    HH = .002 * BB + .00076 * BBC + .00072 * DBB + .00045 * BE;
    BK =.00479 * BF + 3.5E-04 * BG;
    BL = BH + HD + HE + HF + HG + HH + BK;
    BP = sin(BL * TR);
    BM = cos(BL * TR);
    BQ = cos((23.45229 - .01301 * H4 + .00256 * BN) * TR);
    BU = sin((23.45229 - .01301 * H4 + .00256 * BN) * TR);
    BR = BP * BQ;
    RA = atan(BR / BM);
      if((BR >0.0) && (BM < 0.0))
		  RA+=PI;
      else if((BR < 0.0) && (BM < 0.0))
		  RA +=PI;
      else if((BR < 0.0) && (BM > 0.0))
		  RA +=2.0 * PI;
      double BV=BP*BU;

// HB is the Sun's declination in radian
      HB = asin(BV);
      HC = HB * 180.0 / PI;
      BY = m_jdTime * 24.0 * 15.0;
      CA = 99.6913 + 36000.76892 * H4 + .917 * BK - RA /TR;
      BZ = BY + CA;
//*  BBZ is the GHAsun
      HL = BZ / 360.0;
      HM = int(HL);
      BZ = (HL - HM) * 360.0;
 //     double CBB=cos(H5 * TR);
//* CC is the Sun's semi-diameter in decimal degree
      CCC=.26696+.00447 * cos(H5 * TR);
      BBZ = BZ * TR;// in radian
      CA= BZ - BY;// in degrees
      CA = CA / 15.0;// 15 degrees per hour
      if(CA < 0.0)
		  CA+=24.0;

	  m_GHAObj = BBZ;// GHAsun in radian
	  m_QE = CA;// Quantity E in hours
	  m_DECLObj = HB;// Sun's declination in radians
	  m_RAObj = RA;// right ascension in radian
      m_SD = CCC * TR; // semi diameter in radians

}

	double CAstroView::Quant(double Qu, double Q)
	{
		while(Qu >= Q)
		{
			Qu-=Q;
		}
		return Qu;
	}
void CAstroView::SunParms()
{
	/*
	We here give the necessary steps and formulae to calculate the sun's 
	horizontal coordinates(azimuth and altitude) for a given instant (hour minute second)
	and location (latitude and longitude). From this algorith, it is possible 
	to find the coordinates to the nearest 0.01 degree for a time interval of 200 years
	centred on the year 2000.
	This should be sufficient for most purposes. It is however, important that all quantities
	are calculated to a sufficient number of digits and given in correct units,i.e. 
	angles may be expressed in degrees, hours, radians, etc*/
	// NUMBER OF DAYS AND CENTURIES FROM EPOCH 2000.0
	// julian centuries from J2000.0
	m_jc =  DaysFrom2000J112hUT()/36525.0;// unitless
	//SIDEREAL TIME
	// sidereal time(in hours) for meridian of Greenwich, at midnight(00h)UT
	// for a given date
	double S0 = 6.6974+2400.0513*m_jc;// in hours
	// The sidereal time Sg of the Greenwich meridian for the Universal Time tUT is
    m_jdTime = (m_hour + m_minute / 60.0 + (m_second) / 3600.0) / 24.0;
	double Sg = S0 + 366.2422 / 365.2422 * m_jdTime;
	/* Local sidereal time S for the geographical longitude m_longitude
	here m_longitude must come-in in radian*/
	double S = Sg + m_longitude/PI*12;// in hours
	// SOLAR COORDINATES
	// Number of days d from J2000 or the given date
	double nDays = DaysFrom2000J112hUT() + m_jdTime/24.0;
	// Number Of Centuries from the reference time
	double nCenturies = nDays/36525.0;
	// Sun's Mean Longitude L0 and its Mean anomaly M0 
	double L0 = Quant(280.466 + 36000.770*nCenturies, 360.0);//in degree
	double M0 = Quant(357.529 + 35999.050*nCenturies, 360.0)*DEGREE_TO_RADIAN;// in radian
	//The sun's equation of centre C (which accounts for the eccentricity of Earth's orbit around the Sun)
	double C = (1.915 - 0.005*nCenturies)*sin(M0)+0.020*sin(2.0*M0);// in degrees
	// true ecliptical longitude of the Sun Ls by adding C to L0
	double Ls = (L0 + C)*DEGREE_TO_RADIAN;// in radian
	// in order to find the Sun's equatorial coordinates, right Ascension Rs
	// and declination Ds, we need to know the value of K, the obliquity of the ecliptic
	double K = (23.439 - 0.013 * nCenturies)*DEGREE_TO_RADIAN;// in radian
	// Sun's Right Ascension
	double Rs = atan(tan(Ls)*cos(K));// in radian
	//where it has to be remembered that Rs is in the same quadrant as Ls
	// Sun's Declination 
	double Ds = asin(sin(Rs)*sin(K));// in radian
	m_DECLObj = Ds;
	m_RAObj = Rs;
	// HORIZONTAL COORDINATES for a place at Lo, La
	// Hour Angle of object H(S in hours up to here)
	double H = S/24*2.0*PI - Rs;// in radian
	// The True altitude(angular elevation) h of the sun
	double h = asin(sin(m_latitude)*sin(Ds) + cos(m_latitude)*cos(Ds)*cos(H));
	m_AltObj = h;
	// The Azimuth A, measured from the North
	double A = atan( - sin(H) / (tan(Ds)*cos(m_latitude) - sin(m_latitude)*cos(H)) );
	// the correct quadrant is found by checking the signs of the numerator and denominator
	m_AzimObj = A;
    m_SD=.26696+.00447 * cos(M0);
    m_QE = 99.6913 + 36000.76892 * nCenturies + .917 * nCenturies - Rs*RADIAN_TO_DEGREE;
	/* References:
	Meeus, J., 1991,"Astronomical Algorithms",
	Williams-Bell, Richmond, VA
	*/
}
double CAstroView::DaysFrom2000J112hUT()
{
	/* return
	number of days from the reference time 2000 January 1, 12h UT(epochJ2000)
	*/
	int Y = m_year;
	int M = m_month;
	int D = m_day;
	return ( 367*Y - int((7.0/4.0)*(Y+int((M+9)/12)))+int(275*M/9)+D-730531.5);
}

double CAstroView::JulianCent(float time)
{
// return julian centuries of 36525.0 days with y,m,d,t (t=time in days)
// since 1900 Jan 0.5d
	  float y, m, d;//H0, H1; H2;
	  y = float(m_year);
	  m = float(m_month);
	  d = float(m_day);
// julian centuries
    m_dValue = (367.0 * y-int(7.0 * (y+int((m+9.0)/12.0))/4.0)+int(275.0*m/9.0)+d-694006.5+time) / 36525.0;
	return m_dValue;
}

int CAstroView::nrs()
{
      if(m_finalUT == 0.0)
		  return 0;
	  if(m_finalUT > 24.0)
		  m_finalUT = 24.0;

	  double UT = m_UT;
	  int nrc = 0;
      while( UT <= m_finalUT )
	  {
		  UT+=m_timeStep;
	      nrc++;
	  }

	  return nrc;
}


void CAstroView::AzimObj(long utr,long altr, long cr, long tempr, long prer, double sd)
{
//   computation of azimuth of object OB in whole circle bearing
//   given
//      1    DECL declination
//      2    GHA  greenwich hour angle
//      3    PHI  latitude of point
//      4    YLON longitude of point
//      5    UT  universal time of observation
//      6    ALT observed/computed altitude of OB for altitude method
//          observed altitude to be entered through the keyboard
//      7    QT hour angle of OB for hour angle method
//      8    OB is sun or star
//      9    option H for hour angle method
//                  A for altitude method
//  to give
//     AzimOB azimuth of OB in radian
//
	CString str = m_astro.GetTextMatrix(utr, m_cCol);
	double hours = s2d(str.Left(2));
	double minutes = s2d(str.Mid(4,2));
	double seconds = s2d(str.Right(str.GetLength() - 6));
	m_UT = seconds/3600.0 + minutes / 60.0 + hours;
    m_AltObj = m_alt.ator(m_astro.GetTextMatrix(altr,m_cCol));// altitude of object
    m_latitude = m_lat.ator(m_astro.GetTextMatrix(cr,1L));// latitude of object
    m_longitude = m_lon.ator(m_astro.GetTextMatrix(cr,2L));// longitude of object

		  if(sd != 0.0)
		  	m_AltObj+=m_pAstroObj->SDtoAlt[m_cCol - 1] * m_SD * PI / 180.0;
		  
    // Temperature (øC)'
    // Pressure (mmHg): P(mmHg)=P(mbar)ö1.331416'
    double CT, T = Temperature(m_astro.GetTextMatrix(tempr,m_cCol));
	double P = Pressure(m_astro.GetTextMatrix(prer,m_cCol));
    double  R0, F = (280.5 / (273.0 + T )) * (P / 754.5);
		if(m_PR == 1)// refraction only
		{
		CT=1.0/tan(m_AltObj);
	    R0 = (3.1373 + 55.0318 /(pow((1.0 + 0.0034 * pow(CT,2.0)),3.0))) * CT;
        m_AltObj-=(F * R0) / 206265.0;
		}
	else if(m_PR == 0)// parallax only
	{      
		m_AltObj+=8.8 * cos(m_AltObj) / 206265.0;
	}
	else if(m_PR == 2)// both corrections
	{      
		CT=1.0/tan(m_AltObj);
	    R0 = (3.1373 + 55.0318 /(pow((1.0 + 0.0034 * pow(CT,2.0)),3.0))) * CT;
        m_AltObj-=(F * R0) / 206265.0;
		m_AltObj+=8.8 * cos(m_AltObj) / 206265.0;
	}

// compute azimuth of the sun's centre at time of observation
      double Z = acos((sin(m_DECLObj) - sin(m_latitude) * sin(m_AltObj)) / (cos(m_latitude) * cos(m_AltObj)));

      if(m_UT <= 12.0)// object east 
	  {
      if(m_longitude < 0.0)
		m_AzimObj = PI + Z;
      else
        m_AzimObj = 2.0 * PI - Z;
	  }
      else if (m_UT > 12.0)// object west
	  {
      if(m_longitude < 0.0)
		m_AzimObj = PI - Z;
      else 
		m_AzimObj = Z;
	  }
}

void CAstroView::AzimRO(long ObjRow, double sd)
{
// computation of azimuth of RO
//  given
//     Semidiameter for SUN and zero for star
//     Azimuth of OB (='sun' or 'star')
//     Angular readings to OB and RO
//  to give
//     Azimuth of R.O.
	CString s1, s2, s3;
	double AzimObj, HorObj, HorRO;
	s1 = m_astro.GetTextMatrix(ObjRow, m_cCol);
	s2 = m_astro.GetTextMatrix(ObjRow+1, m_cCol);
	s3 = m_astro.GetTextMatrix(ObjRow+2, m_cCol);
	if(s1.IsEmpty() || s2.IsEmpty() || s3.IsEmpty())
		return;
	AzimObj = m_dms.ator(s1);
	HorObj = m_dms.ator(s2);
	HorRO = m_dms.ator(s3);

// m_SDtoHor determined with a dialogue box
	if(sd != 0.0)
           HorObj+=m_pAstroObj->SDtoHor[m_cCol - 1] * m_SD;// SD in radian
// angle between RO and Object
// if -ve, object leading
// if +ve, object trailing 
   double AzCor = HorObj - HorRO;
// compute azimuth of R.O in radian
    double AzimRO = AzimObj + AzCor;
      if(AzimRO < 0.0)
		  AzimRO+=2.0*PI;
	m_astro.SetTextMatrix(ObjRow+3, m_cCol, m_dms.rtodms(AzimRO));

}


double CAstroView::GST(double juliancenturies, double UT)
{
// Returns LST in hours
//Using Julian Centuries each of 36525 UT days 
// since 12h UT on January 0 1900
	double GST1, GST, LST, jc = juliancenturies;
    GST1=fmod(8640184.542*jc, 86400.0);
    GST=UT+18.64606556+(GST1+0.0929*jc*jc)/3600.0+12;
    LST=fmod(GST, 24.0) + m_longitude * RADIAN_TO_DEGREE/15.0;
	return LST;

}

BOOL CAstroView::IsDates(long dr)
{
	for(long i = 1; i < 4; i++)
		if((m_astro.GetTextMatrix(dr,i)).IsEmpty())
			return FALSE;
		return TRUE;

}

void CAstroView::OnDblClickAstrogrid() 
{
	long c = m_cCol = m_astro.GetCol();
	long rw = m_cRow = m_astro.GetRow();
	float hour, minute, second;
	CString str;

	switch(m_pAstroObj->AstroType)
	{
	case staralmanac:
		switch(rw)
		{
		case 0:// page number
		case 1:// DB click object to repeat
			Star();
			break;
		case 2:
			rw++;
			m_cRow++;
		case 3:// point name and coordinates
//			if( c == 3 || c == 4)
			Projection(rw);//easting or northing
			break;
		case 4:
		case 5:
			break;
		case 6:
		case 7:// date
			m_daterow = 7;
			dateClicked(rw);
			break;
		case 8:// time
			break;
		case 9:// fro time
			if(c == 1 || c == 2 || c == 3)
			{
			timeClicked(rw, 1L);
			hour = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
			minute = float(s2d(m_astro.GetTextMatrix(10L, 2L)));
			second = float(s2d(m_astro.GetTextMatrix(10L, 3L)));
		    m_UT = double(hour + minute / 60.0 + second / 3600.0);
			}
			break;
		case 10:// to time
			if(c == 1 || c == 2 || c == 3)
			{
			timeClicked(rw, 1L);
			hour = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
			minute = float(s2d(m_astro.GetTextMatrix(10L, 2L)));
			second = float(s2d(m_astro.GetTextMatrix(10L, 3L)));
		    m_finalUT = double(hour + minute / 60.0 + second / 3600.0);
			if(m_UT > m_finalUT)
				m_astro.SetTextMatrix(10L, 3L, _T(" "));
			}
			break;
		case 11:// time steps
			break;
		default:
			if(c == 0)
			{
			timeClicked(rw);
			m_UT = TimeToHours(m_astro.GetTextMatrix(rw, 0L), m_day);
			Star();// DB clicking to compute
			AddRow();
			}
		}
	break;
	case sunalmanac:
		switch(rw)
		{
		case 0:// page number
			break;
		case 1:// station
			rw++;
		case 2:// point name and coordinates
//			if( c == 3 || c == 4)
			Projection(rw);//easting or northing
			break;
		case 3:
			rw++;
		case 4:
			dateClicked(rw);
			break;
		case 5:// time
			rw--;
		case 6:// fro time
			if(c == 1 || c == 2 || c == 3)
			{
			timeClicked(rw, 1L);
			hour = float(s2d(m_astro.GetTextMatrix(10L, 1L)));
			minute = float(s2d(m_astro.GetTextMatrix(10L, 2L)));
			second = float(s2d(m_astro.GetTextMatrix(10L, 3L)));
		    m_UT = double(hour + minute / 60.0 + second / 3600.0);
			}
			break;
		case 7:// to time
			if(c == 1 || c == 2 || c == 3)
			{
			timeClicked(rw, 1L);
			hour = float(s2d(m_astro.GetTextMatrix(rw, 1L)));
			minute = float(s2d(m_astro.GetTextMatrix(rw, 2L)));
			second = float(s2d(m_astro.GetTextMatrix(rw, 3L)));
		    m_finalUT = double(hour + minute / 60.0 + second / 3600.0);
				if(m_UT > m_finalUT)
				m_astro.SetTextMatrix(10L, 3L, _T(" "));
		}
			break;
		case 8:// time steps
			break;
		default:
			if(c == 0)
			{
			timeClicked(rw);
			m_UT = TimeToHours(m_astro.GetTextMatrix(rw, 0L), m_day);
//			if(m_finalUT == 0.0 || m_UT < m_finalUT)
			Sun(4L, m_cRow);
			AddRow();
			}
		}
	break;
	case sunro:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://station
			break;
		case 2:// coordinates
//			if( c == 3 || c == 4)
			Projection(rw);//easting or northing
			break;
		case 3:// Reference Object
			break;
		case 4:// Dates
		case 5:// Date entries
		dateClicked(rw);
		break;
		case 6:// Observation series
			break;
		case 7:// UTs
		timeClicked(rw);
		m_UT = TimeToHours(m_astro.GetText(), m_day);
		Sun();
		break;
		case 8:// Pressure
		case 9:// Temperature
		case 10:// Observed Altitude
		case 11:// Parallax
		case 12:// Refraction
		case 13:// SemiDiameter
		case 14:// Corrected Altitude
		case 15:// Right Ascension
		case 16:// Declination
			if(!m_astro.GetTextMatrix(7L, m_cCol).IsEmpty())
				Sun();
		break;
		case 17:// Azimuth of Sun
//		AzimObj(7L, 13L, 2L, 9L, 8, m_SD);
		break;
		case 18:// Horizontal Reading To Sun
		case 19:// Horizontal Reading To RO
		case 20:// Azimuth of RO
		AzimRO(17L, m_SD);
		break;
		case 21:// mean Azimuth
			meanAzimuth(20L);
			break;
		case 22:// convergence
			Convergence(21L);
			break;
		case 23:
			break;
		}
		break;
	case starro:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://DB click object to compute
			Star();
			break;
		case 2://station
			break;
		case 3:// coordinates
			  Projection(rw);//easting or northing
			break;
		case 4:// Reference Object
			break;
		case 5:// date header
		case 6:// date entries
		m_daterow = 6;
		dateClicked(rw);
		break;
		case 7:// UT observation series
		timeClicked(rw);
		break;
		case 8:// Temperature
		case 9:// Pressure
		case 10:// Observed Altitude
		case 11:// Curvature of Path
		case 12:// Refraction
		case 13:// Corrected Altitude
		case 14:// Computed Altitude
			break;
		case 15:// Mean UT
		m_UT = TimeToHours(m_astro.GetText(), m_day);
		Star();
		break;
		case 16:// Declination
		case 17:// Right Ascension
		case 18:// Hour Angle
		case 19:// Azimuth of Star
//			AzimObj(17L,15L,3L,10L,11L);
			break;
		case 20:// Horizontal Reading To Star
		case 21:// Horizontal Reading To RO
		case 22:// Azimuth of RO
			AzimRO(21L,m_AzimObj);
			break;
		case 23:// mean Azimuth
			meanAzimuth(24L);
			break;
		case 24:// convergence
			Convergence(25L);
			break;
		case 25:
			break;
		}
		break;
	case positioning:
		switch(rw)
		{
		case 0://paging
			break;
		case 1://DB click object to compute
			Star();
			PosLine();
			break;
		case 2://station
			break;
		case 3:// coordinates
			Projection(rw);//easting or northing
			break;
		case 4:// Reference Object
			break;
		case 5:// date header
			break;
		case 6:// date entries
			m_daterow = 7;
			break;
		case 7:// UT observation series
			break;
		case 8:// Temperature
		case 9:// Pressure
		case 10:// Observed Altitude
		case 11:// Curvature of Path
		case 12:// Refraction
		case 13:// Corrected Altitude
		case 14:// Computed Altitude
			break;
		case 15:// Mean UT
			m_UT = TimeToHours(m_astro.GetText(), m_day);
			Star();
			PosLine();
			break;
		case 16:// Declination
		case 17:// Right Ascension
		case 18:// Hour Angle
		case 19:// Azimuth of Star
//			AzimObj(17L,51L,3L,10L,11L);
			break;
		case 20:// Horizontal Reading To Star
		case 21:// Horizontal Reading To RO
		case 22:// Azimuth of RO
			AzimRO(21L,m_AzimObj);
			break;
		}
		break;
	}
	ClipRows();
}

void CAstroView::SetProjectGrid()
{
	CString str;
#pragma warning(suppress: 6031)
	str.LoadString(IDS_GRID_SETTING);
	CPropertySheet pg(str);
	
	CLtmgrids ltm;
	CNtmgrid ntm;
	CUtmzoning utm;

	if(m_bGrid == 1)
		pg.AddPage(&utm);
	else if(m_bGrid == 2)
	{
	pg.AddPage(&ltm);
	pg.AddPage(&ntm);
	}
	else
	{
	pg.AddPage(&utm);
	pg.AddPage(&ltm);
	pg.AddPage(&ntm);
	}

	if (pg.DoModal () == IDOK)
	{
	if(m_bGrid == 1)
	{
		//utm
		m_sf = utm.GetSF();
		m_fe = utm.GetFE();
		m_fn = utm.GetFN();
		CDms ucm = utm.GetCM();
		m_cmd = ucm.degree * DEGREE_TO_RADIAN + ucm.minute * SECOND_TO_RADIAN;
		str = utm.GetZone();
	}
	else
	{
	//local grid
		if(ltm.m_local)
		{
		m_sf = ltm.GetSF();
		m_fe = ltm.GetFE();
		m_fn = ltm.GetFN();
		CDms cm = ltm.GetCM();
		m_cmd = cm.degree * DEGREE_TO_RADIAN + cm.minute * SECOND_TO_RADIAN;
		str = ltm.GetGrid();
		}
		else
		{
		m_sf = ntm.GetSF();
		m_fe = ntm.GetFE();
		m_fn = ntm.GetFN();
		CDms ncm = ntm.GetCM();
		m_cmd = ncm.degree * DEGREE_TO_RADIAN + ncm.minute * SECOND_TO_RADIAN;
		str = ntm.GetBelt();
		}
	}
	m_astro.SetTextMatrix(m_cRow, 5L, str);// grid zone or belt
	m_griding.SetpConstants(m_sf, m_cmd, m_fn, m_fe);
	}
	
}


void CAstroView::Sun(long daterow, long timerow)
{
	if(!IsDates(daterow))
	{
		m_message.Format(IDS_ASTRO_MSG1);
		m_msgCaption.Format(IDS_ASTRO_CAP1);
		MessageBox(m_message, m_msgCaption);
		return;
	}

	CString h, m, s, str = TimeToHms(m_UT );
	int i;

	str.TrimLeft();
	i = str.FindOneOf(_T("Hh"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		h = str.Left(i);
		str = str.Mid(i);
	}

	str.TrimLeft();
	i = str.FindOneOf(_T("Mm"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		m = str.Left(i);
		str = str.Mid(i);
	}

	str.TrimLeft();
	i = str.FindOneOf(_T("Ss"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		s = str.Left(i);
	}

	float hours, minutes, seconds;
	m_hour= hours = float(s2d(h));
	m_minute= minutes = float(s2d(m));
	m_second=seconds = float(s2d(s));
	SunParms();
//	SunParms(JulianCent(),hours,minutes,seconds);
//	RAtoAZ(m_jdTime, 2L);

	if(m_pAstroObj->AstroType == sunalmanac)
   {   // UT\tGHA\tDeclination\tRight Ascension\tAltitude\tAzimuth\tSemi-Diameter
	m_astro.SetTextMatrix(m_cRow, 1L, TimeToHms(m_QE));
	m_astro.SetTextMatrix(m_cRow, 3L, TimeToHms(m_RAObj * RADIAN_TO_DEGREE / 15.0));
	m_astro.SetTextMatrix(m_cRow, 2L, m_dms.rtodms(m_DECLObj));
	m_astro.SetTextMatrix(m_cRow, 4L, m_alt.rtodms(m_cAltObj));
	m_astro.SetTextMatrix(m_cRow, 5L, m_dms.rtodms(m_AzimObj));
 	m_astro.SetTextMatrix(m_cRow, 6L, TimeToHms(m_GHAObj*RADIAN_TO_DEGREE / 15.0));
//	m_astro.SetTextMatrix(m_cRow, 7L, TimeToHms(m_R));
 	m_astro.SetTextMatrix(m_cRow, 7L, m_dms.rtodms(m_SD));
  }
   else
   {
	m_astro.SetTextMatrix(15L, m_cCol, TimeToHms(m_RAObj * RADIAN_TO_DEGREE / 15.0));
	m_astro.SetTextMatrix(16L, m_cCol, m_dms.rtodms(m_DECLObj));
    m_astro.SetTextMatrix(17L, m_cCol, m_dms.rtodms(m_AzimObj));
    m_astro.SetTextMatrix(10L, m_cCol, m_alt.rtodms(m_cAltObj));
 	m_astro.SetTextMatrix(13L, m_cCol, m_dms.rtodms(m_SD));
   }

}

void CAstroView::Star()
 {
// 	double jc, da;
 	m_sp.m_utRow = 15;
 	m_sp.m_dateRow = m_daterow;
 	m_sp.m_coordRow = 3;
 	m_sp.m_presRow = 9;
 	m_sp.m_tempRow = 8;
	m_sp.m_CentralTime = m_cmd * DEGREE_TO_RADIAN / 15.0;
	m_sp.ObjDirection = m_pAstroObj->ObjDirection[m_cCol - 1];
 	m_sp.SetTable(&m_astro);
 	m_sp.SetData(m_pAstroObj->AltArray[m_cCol - 1], m_pAstroObj->UTArray[m_cCol - 1]);
 	if(m_sp.DoModal() == IDOK)
 	{
 		m_RAObj = m_sp.m_RAObj;
 		m_DECLObj = m_sp.m_DECLObj;
 		m_StarName = m_sp.m_StarName;
 		m_AzimObj = m_sp.m_AzimObj;
 		m_AltObj = m_sp.m_AltObj;
 		m_cAltObj = m_sp.m_cAltObj;
 		m_oAltObj = m_sp.m_oAltObj;
		m_Refraction = m_sp.m_Refraction;
		m_Curvature = m_sp.m_Curvature;
 		m_HourAngle = m_sp.m_HourAngle;
 		m_pAstroObj->AltArray[m_cCol - 1] = m_sp.m_Heights;
 		m_pAstroObj->UTArray[m_cCol - 1] = m_sp.m_UTs;
 		m_pAstroObj->ObjDirection[m_cCol - 1] = m_sp.ObjDirection;
		m_UT = m_sp.m_UT;
 		m_R = m_sp.m_R;
 	}
 
    if(m_pAstroObj->AstroType == staralmanac)
    {   // star name
    m_astro.SetTextMatrix(1L, 1L, m_StarName);
    m_astro.SetTextMatrix(m_cRow, 4L,m_dms.rtodms(m_cAltObj));
    m_astro.SetTextMatrix(m_cRow, 2L, m_dms.rtodms(m_DECLObj));
    m_astro.SetTextMatrix(m_cRow, 3L, TimeToHms(m_RAObj * RADIAN_TO_DEGREE / 15.0));
    m_astro.SetTextMatrix(m_cRow, 5L, m_dms.rtodms(m_AzimObj));
 	}
    else
    {
    // star name
    m_astro.SetTextMatrix(1L, m_cCol, m_StarName);
	m_astro.SetTextMatrix(10L, m_cCol, m_dms.rtodms(m_oAltObj));// StarData()
	m_astro.SetTextMatrix(11L, m_cCol, m_dms.rtodms(m_Curvature));// StarData()
	m_astro.SetTextMatrix(12L, m_cCol, m_dms.rtodms(m_Refraction));// StarData()
	m_astro.SetTextMatrix(13L, m_cCol, m_dms.rtodms(m_AltObj));// StarData()
    m_astro.SetTextMatrix(14L, m_cCol, m_dms.rtodms(m_cAltObj));// RAtoAz
    m_astro.SetTextMatrix(15L, m_cCol, TimeToHms(m_UT));
    m_astro.SetTextMatrix(16L, m_cCol, m_dms.rtodms(m_DECLObj));
    m_astro.SetTextMatrix(17L, m_cCol, TimeToHms(m_RAObj * RADIAN_TO_DEGREE / 15.0));
	m_astro.SetTextMatrix(18L, m_cCol, m_dms.rtodms(m_HourAngle));
    m_astro.SetTextMatrix(19L, m_cCol, m_dms.rtodms(m_AzimObj));
    }
 }

double CAstroView::sadays()
{
// Return the dates in ephemeris year

  GetDate(m_daterow);
  float days,year=365.0;
  int mon[] = {31,28,31,30,31,30,31,31,30,31,30,31};

     if(fmod(m_year,4.0) ==0)
	 {
		mon[2]=29;
		year=366.0;
	 }
      else if(fmod(m_year,100.0) == 0)
		  mon[2]=28;
      else if(fmod(m_year,400.0) == 0)
	  {
		mon[2]=29;
		year = 366.0;
	  }
      
//previous day +fraction of today from UT
      days = m_day - 1 + m_UT / 24.0;
      int nom=int(m_month) - 1;
      if(nom >0)
	      for(int n = 0; n < nom; n++)
			  days+= float(mon[n]);
      double ys = m_year + days/year;
// Adjust for ephemeris time in years
   double DelT = 41.8+(ys-1980);
   return ys+=DelT/31557600.0;
}

void CAstroView::PosLine()
{
    CString str;
	double A[30][3], At[3][30], Ata[3][3], Atf[3], pl[3], f[30];
	int m, n, i, l, j, k;
    double C[3],B[3];
	double D;
	int iter = 0;
    double TR = PI/180.0, az, oa, ca;

    long nCols = m_astro.GetCols();
	m_nObj = 0;
	for(long c = 1; c < nCols; c++)
		if(!m_astro.GetTextMatrix(1L, c).IsEmpty())
			m_nObj++;
	if(m_nObj < 3)
		return;

	do 
	  {

	for(i = 0; i < m_nObj; i++)
	{
      A[i][0] = 1.0;
	  if(az = m_dms.ator(m_astro.GetTextMatrix(21L, i)) == -1.0)
	  {
		str.Format(IDS_ANG_ERROR1);
		MessageBox(str);
		continue;
	  }
      A[i][1] = sin(az);
      A[i][2] = cos(az);
	  if(oa = m_dms.ator(m_astro.GetTextMatrix(15L, i)) == 1.0)
	  {// corrected obderved altitude
		str.Format(IDS_ANG_ERROR1);
		MessageBox(str);
		continue;
	  }

	  if(ca = m_dms.ator(m_astro.GetTextMatrix(16L, i)) == 1.0)
	  {// computed altitude
		str.Format(IDS_ANG_ERROR1);
		MessageBox(str);
		continue;
	  }
      f[i]= oa - ca;// misclosure vector in radian measure
	}

	for(n=0; n < 3; n++)
	  for(j = 0; j < m_nObj; j++)
		  At[n][j]= A[j][n];

	for(l = 0; l < 3; l++)
	  for(m = 0; m < 3; m++)
		  Ata[m][l]=0.0;
			for(n = 0; n < m_nObj; n++)
				Ata[m][l]+=At[m][n]* A[n][l];

	for(m = 0; m < 3; m++)
	{
	  Atf[m]=0.0;
		for(n = 0; n < m_nObj; n++)
			Atf[m]+=At[m][n]*f[n];
	}
//      MATINV((Ata,3);// start inverse
 Ata[0][0] = 1.0/Ata[0][0];
 for(i = 0; i < 2; i++)//2900 DO 2905 I=1,M
 {
      l = i + 1;
      for(j = 0; j < i; j++)//DO 2901 J=1,I
	  {
      B[j] = 0.0;
      C[j] = 0.0;
	  }
      for(j = 0; j < i; j++)//DO 2902 J=1,I
		  for(k = 0; k < i; k++)//DO 2902 K=1,I
			{
			B[j]-=Ata[k][j]*Ata[l][k];
			C[k]-=Ata[k][j]*Ata[j][l];
			}
      D =Ata[l][l];
      for(j = 0; j < i; j++)//DO 2903 J=1,I
		  D+=C[j]*Ata[l][j];
      D = 1.0/D;
      for(j = 0; j < i; j++)//DO 2904 J=1,I
	  {
      Ata[j][l]=C[j]*D;
      Ata[l][j]=B[j]*D;
      for(k = 0; k < i; k++)//DO 2904 K=1,I
			Ata[j][k]+=B[k]*C[j]*D;
	  }
 Ata[l][l] = D;
 }
// end of inverse
//    pMATM(Ata,Atf,pl,3,3,1);
    for(l = 0; l < 3; l++)//DO 1 L=1,K
	{
		pl[l]=0.0;
		for(n = 0; n < 3; n++)//DO 1 N=1,J
			pl[l]+=Ata[l][n]*Atf[n];
	}

    m_radius = pl[0] * RADIAN_TO_SECONDS;// radius of best fit in secs
    pl[1]/=cos(m_latitude);
    m_longitude += pl[1];
    m_latitude+=pl[2];
	iter++;
	} while(iter < 5);
//output

	  m_astro.SetTextMatrix(3L, 1L,m_lon.rtodms(m_longitude));
	  m_astro.SetTextMatrix(3L, 2l, m_lat.rtodms(m_latitude));
}



void CAstroView::Projection(long rw, long c)
{
	CString s1, s2, s3, s4, str,sutm, sntm;
	BOOL geoFlag, gridFlag, either, none;

	s1 = m_astro.GetTextMatrix(rw, 1);
	s2 = m_astro.GetTextMatrix(rw, 2);
	s3 = m_astro.GetTextMatrix(rw, 3);
	s4 = m_astro.GetTextMatrix(rw, 4);
	geoFlag = s1.IsEmpty() || s2.IsEmpty();// no latitude or northing
	gridFlag = s3.IsEmpty() || s4.IsEmpty();
	none = geoFlag && gridFlag;
	either = geoFlag || gridFlag;
	if(none)
		return;

	str.MakeUpper();
#pragma warning(suppress: 6031)
	sntm.LoadString(IDS_NTM);
#pragma warning(suppress: 6031)
	sutm.LoadString(IDS_UTM);
	sntm.MakeUpper();
	sutm.MakeUpper();

	m_bGrid = 1;
	if(str == sutm)
		m_bGrid = 1;
	else if(str == sntm)
		m_bGrid = 2;

	if(either)
	{
		SetProjectGrid();
		if(m_refelp.DoModal() == IDOK)
		{
			m_a = m_refelp.GetSemiMajorAxis();
			m_f = m_refelp.GetFlattening();
			m_griding.SeteConstants(m_a, m_f);
		}
	}

	if(gridFlag)
	{// come in to compute grid coordinates
	m_latitude = m_dms.ator(m_astro.GetTextMatrix(rw, 1L));
	m_longitude = m_dms.ator(m_astro.GetTextMatrix(rw,2L));
	m_griding.Setgeo(m_latitude, m_longitude);
	if(m_bGrid == 1)
	{
	m_griding.GeoToUtm();
	str.Format(_T("%12.3f"), m_griding.m_UtmNorthing);
	m_astro.SetTextMatrix(m_cRow, 3L, str);
	str.Format(_T("%12.3f"),m_griding.m_UtmEasting);
	m_astro.SetTextMatrix(m_cRow, 4L, str);
	}
	else
	{
	m_griding.GeoToLtm();
	str.Format(_T("%12.3f"), m_griding.m_LtmNorthing);
	m_astro.SetTextMatrix(m_cRow, 3L, str);
	str.Format(_T("%12.3f"),m_griding.m_LtmEasting);
	m_astro.SetTextMatrix(m_cRow, 4L, str);
	}

	}
	else if(geoFlag)
	{// come in to compute geographicals
	m_northing = s2d(m_astro.GetTextMatrix(rw, 3L));
	m_easting = s2d(m_astro.GetTextMatrix(rw,4L));
	if(m_bGrid == 1)
		{
			m_griding.SetUtmNE(m_northing, m_easting);
			m_griding.UtmToGeo();
		}
	else
		{
			m_griding.SetLtmNE(m_northing, m_easting);
			m_griding.LtmToGeo();
		}
	str = m_dms.rtodms(m_griding.m_latitude);
	m_astro.SetTextMatrix(rw, 1L, str);
	str = m_dms.rtodms(m_griding.m_longitude);
	m_astro.SetTextMatrix(rw, 2L, str);
	}

}

void CAstroView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
/*	GetDocExtent(pDC);
	m_PageHeight = pDC->GetDeviceCaps(VERTRES);
	m_PageWidth = pDC->GetDeviceCaps(HORZRES);
	m_NumRows = HEIGHT / m_PageHeight + (HEIGHT % m_PageHeight > 0);
	m_NumCols = WIDTH / m_PageWidth + (WIDTH % m_PageWidth > 0);
	pInfo->SetMinPage(1);
	pInfo->SetMaxPage(m_NumRows * m_NumCols);
*/
	BeginPrinting(pDC, pInfo, m_astro);
	CFormView::OnBeginPrinting(pDC, pInfo);
}


void CAstroView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	CFormView::OnPrepareDC(pDC, pInfo);
	if(pInfo == NULL)
		return;
	m_StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
	int CurRow = pInfo->m_nCurPage / m_NumCols + (pInfo->m_nCurPage % m_NumCols > 0);
	int CurCol = (pInfo->m_nCurPage - 1) % m_NumCols + 1;
	pDC->SetViewportOrg(-m_PageWidth * (CurCol - 1), -m_PageHeight * (CurRow - 1));
	
}

BOOL CAstroView::OnPreparePrinting(CPrintInfo* pInfo) 
{
	if (!CView::DoPreparePrinting(pInfo))
		return FALSE;
	

	return TRUE;
}

void CAstroView::GetDocExtent(CDC* pDC)
{
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	int charHeight = tm.tmHeight + tm.tmExternalLeading;
	WIDTH = 80 * tm.tmAveCharWidth;
	HEIGHT = (1 + m_nPointCount) * charHeight;
}



void CAstroView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
//	if(!m_pApp->m_Legal || m_pDoc->m_PrintLock)
//	{
//		AfxMessageBox(IDS_NOPRINT);
//		return;
//	}
	int nCols = m_astro.GetCols();
	for(int i = 0; i < nCols; i++)
		m_ColsToPrint[i] = m_pAstroObj->ColumnWidth[i + nCols + 1];
	TablePrint(m_astro,pDC,pInfo,m_ColsToPrint, m_pDoc, m_pDoc->m_HFArray, FALSE);
	CFormView::OnPrint(pDC, pInfo);
}

void CAstroView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	UNREFERENCED_PARAMETER(pInfo);
	pDC->SelectObject(m_oldfont);
	
	CFormView::OnEndPrinting(pDC, pInfo);
}

void CAstroView::timeClicked(long rw, long c)
{
	CTimePicker time;
	CString str;
	int h, m, s;
	if(time.DoModal() == IDOK)
	{
		h = time.GetHour();
		m = time.GetMinute();
		s = time.GetSecond();
		if(c == -1)
		{
			str.Format(_T("%2d %2d %2d"),h, m, s);
			m_astro.SetText(str);
		}
		else
		{
			str.Format(_T("%2d"),h);
			m_astro.SetTextMatrix(rw, c, str);
			str.Format(_T("%2d"),m);
			m_astro.SetTextMatrix(rw, c+1, str);
			str.Format(_T("%2d"),s);
			m_astro.SetTextMatrix(rw, c+2, str);
		}
	}

}

void CAstroView::dateClicked(long rw)
{
	CDatePicker date;
	LPCTSTR buffer;
	if(date.DoModal() == IDOK)
	{
		m_day = date.GetDay();
		buffer = i2s(m_day);
		m_astro.SetTextMatrix(rw, 1L, buffer);
		m_month = date.GetMonth();
		buffer = i2s(m_month);
		m_astro.SetTextMatrix(rw, 2L, buffer);
		m_year = date.GetYear();
		buffer = i2s(m_year);
		m_astro.SetTextMatrix(rw, 3L, buffer);
	}

}

void CAstroView::SunPosition()
{
	CString str;
#pragma warning(suppress: 6031)
	str.LoadString(IDS_CORSETTINGS);
	CSunPosition sp;
	CAltitudeCorrections ac;
	CPropertySheet Suns(str);
	Suns.AddPage(&sp);
	Suns.AddPage(&ac);

	if(Suns.DoModal() == IDOK)
	{
		m_pAstroObj->SDtoAlt.SetAtGrow(int(m_cCol - 1), sp.m_SDtoAlt);
		m_pAstroObj->SDtoHor.SetAtGrow(int(m_cCol - 1), sp.m_SDtoHor);
		m_pAstroObj->ObjQuad.SetAtGrow(int(m_cCol - 1), TRUE);
		m_pAstroObj->readingFace.SetAtGrow(int(m_cCol - 1), sp.m_Readingface);
		m_pDoc->m_astroArray.SetAtGrow(m_nCurrentAstro, m_pAstroObj);
		m_pDoc->SetModifiedFlag();
		m_PR = ac.m_PandR;
	}
}

void CAstroView::OnSettingsGrid() 
{
	SetProjectGrid();// TODO: Add your command handler code here
	
}



void CAstroView::OnSettingsSunquadrant() 
{
	SunPosition();
	
}

void CAstroView::OnUpdateSettingsSunquadrant(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	if(m_pAstroObj->AstroType == sunalmanac || m_pAstroObj->AstroType == sunro)
		pCmdUI->Enable();
	else
		pCmdUI->Enable(FALSE);
	
}

void CAstroView::AddCol()
{
	CString str;
	m_nCols = m_astro.GetCols();
	m_astro.SetCols(++m_nCols);
	if(m_pAstroObj->AstroType == starro)
	{
		str = m_astro.GetTextMatrix(9L, m_nCols - 2);
		str.Format(_T("%d"),s2i(str) + 1);
		str.TrimLeft();
		m_astro.SetTextMatrix(9L, m_nCols - 1, str);
	}
	else if(m_pAstroObj->AstroType == sunro)
	{
		str = m_astro.GetTextMatrix(6L, m_nCols - 2);
		str.Format(_T("%d"),s2i(str) + 1);
		str.TrimLeft();
		m_astro.SetTextMatrix(6L, m_nCols - 1, str);
	}
	m_pAstroObj->nCols = m_nCols;
	GetCellStates();
	UpdateAstro();
	
}
void CAstroView::AddRow()
{
	long row = m_astro.GetRows() - 1;
	m_computing = FALSE;// not to respond to OnLeaveCell msg
	m_astro.SetRow(row);
	m_astro.SetCol(0);
	m_TP.AddRow(m_astro);
	m_computing = TRUE;// can now respond to OnLeaveCell msg
	m_pAstroObj->nRows++;
	GetCellStates();
	UpdateAstro();
}

void CAstroView::ProcessTableString(UINT nStartID)
{
	CString str;
	int i, j, k = 0, index = 0;
	for(i = 0; i < m_pAstroObj->nRows; i++)
	{
		str.Format(nStartID + i);
		m_GridText += str;
		if(str.Find(_T("\r")) != -1)
			continue;

		for(j = 0; j < str.GetLength(); j++)
			if(str.GetAt(j) == '\t')
				k++;//number of embedded tabs

		for(j = k; j < m_pAstroObj->nCols - 1; j++)
				m_GridText+="\t";// balance tabs
		m_GridText+="\r";// end with new row
	}
	m_astro.SetRow(0);
	m_astro.SetCol(0);
	m_astro.SetRowSel(m_pAstroObj->nRows - 1);
	m_astro.SetColSel(m_pAstroObj->nCols - 1);
	m_astro.SetClip(m_GridText);
}

void CAstroView::ClipRows()
{
// This function must be called as response to Enter or 
// Leave Cell Events
	long r = m_astro.GetRow();
	long c = m_astro.GetCol();
	int index = r * m_astro.GetCols() + c;
	if(m_pAstroObj->GridTexts.GetSize() > index)
	{
		m_pCellState = m_pAstroObj->GridTexts[index];
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_astro.GetTextMatrix(r, c);
		// save updated state
		m_pAstroObj->GridTexts.SetAt(index, m_pCellState);
	}
	else
	{
		m_pCellState = new CCellState();
		m_pCellState->CellRow = r;
		m_pCellState->CellCol = c;
		m_pCellState->CellText = m_astro.GetTextMatrix(r, c);
		// add to array
		m_pAstroObj->GridTexts.Add(m_pCellState);
	}
	m_pDoc->m_astroArray.SetAtGrow(m_nCurrentAstro - 1, m_pAstroObj);
	m_pDoc->SetModifiedFlag();

}

BOOL CAstroView::OnToolTipNotify(UINT id, NMHDR *pTTTStruct, LRESULT *pResult)
{
	TOOLTIPTEXT* pTTT = (TOOLTIPTEXT*)pTTTStruct;

	UINT nID = pTTTStruct->idFrom;

	if((pTTT->uFlags & TTF_IDISHWND))
	{
	//	nID = ::GetDlgCtrlID((HWND)nID);
	//	if(nID)
	//	{
			pTTT->lpszText = (LPTSTR)GetPrompt();
			return (TRUE);
	//	}
	}
return (FALSE);
}


LPCTSTR CAstroView::GetPrompt()
{
	m_ttText.Empty();
	long rw = m_astro.GetMouseRow();
	long mc = m_astro.GetMouseCol();
	long cs = m_astro.GetCols();
	
	if(m_pAstroObj->AstroType == staralmanac && rw > 12L)
	{
		m_ttText+= m_astro.GetTextMatrix(12L, mc);
		if(mc != 0)
		{
		m_ttText+= _T("@");
		m_ttText+= m_astro.GetTextMatrix(12L, 0L);
		m_ttText+= _T(" ");
		m_ttText+= m_astro.GetTextMatrix(rw, 0L);
		}
		m_ttText+= _T(":");
		m_ttText+= m_astro.GetTextMatrix(rw, mc);
    return (m_ttText.GetBuffer(m_ttText.GetLength()));
	}
	else if(m_pAstroObj->AstroType == sunalmanac && rw > 9L)
	{
		m_ttText+= m_astro.GetTextMatrix(9L, mc);
		if(mc != 0)
		{
		m_ttText+= _T("@");
		m_ttText+= m_astro.GetTextMatrix(9L, 0L);
		m_ttText+= _T(" ");
		m_ttText+= m_astro.GetTextMatrix(rw, 0L);
		}
		m_ttText+= _T(":");
		m_ttText+= m_astro.GetTextMatrix(rw, mc);
    return (m_ttText.GetBuffer(m_ttText.GetLength()));
	}

	if(!m_astro.GetTextMatrix(rw, 0L).IsEmpty())
	{
		if(mc == 0)
		{
		m_ttText+= m_astro.GetTextMatrix(rw, 0L);
		m_ttText+= _T(" ");
		for(int mn = 1; !m_astro.GetTextMatrix(rw, mn).IsEmpty(); mn++)
		{
			if(mn == cs - 1)
				break;
			m_ttText+= _T(" ") + m_astro.GetTextMatrix(rw, mn);
		}
		}
		else
		{
		m_ttText+= m_astro.GetTextMatrix(rw, 0L);
		m_ttText+= _T(" ");
		m_ttText+= m_astro.GetTextMatrix(rw, mc);
		}
	}
	else
	{
		if(rw > 0)
		{
		if(mc == 0)
		{
		m_ttText+= m_astro.GetTextMatrix(rw - 1, 0L);
		m_ttText+= _T(" ");
		for(int mn = 1; !m_astro.GetTextMatrix(rw - 1, mn).IsEmpty(); mn++)
		{
			if(mn == cs - 1)
				break;
			m_ttText+= _T(" ") + m_astro.GetTextMatrix(rw - 1, mn);
		}
		}
		else
		{
		m_ttText+= m_astro.GetTextMatrix(rw - 1, 0L);
		m_ttText+= _T(" ");
		m_ttText+= m_astro.GetTextMatrix(rw - 1, mc);
		}
		}
	}
	
    return (m_ttText.GetBuffer(m_ttText.GetLength()));

}

void CAstroView::OnMouseMoveAstrogrid(short Button, short Shift, long x, long y) 
{
	m_ToolTips.Update();
	
}

BOOL CAstroView::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch(pMsg->message)
	{
	case WM_MOUSEMOVE:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
			m_ToolTips.RelayEvent(pMsg);
			break;
	}
	
	return CFormView::PreTranslateMessage(pMsg);
}

void CAstroView::Almanacs(ASTROTYPES at)
{
	switch(at)
	{
	case sunalmanac:
	break;
	case staralmanac:
	break;
	}
}

CString CAstroView::TimeToHms(double radian, BOOL Angular)
{
	// converts radians to deg min seconds
	Q60ToHms(radian, m_String, Angular);
	return m_String;

}

void CAstroView::RAtoAZ(double H3, long cr)
{
// Transforms RA system to azimuth system in radians
//   input parameters are
// m_RAObj = right ascention of object
// m_DECLObj = declination of object
// output parameters are
// m_AltObj = altititude of object
// m_AzimObj = azimuth of object from 
	if((m_astro.GetTextMatrix(cr,1L)).IsEmpty())
		return;// no latitude
	if((m_astro.GetTextMatrix(cr,2L)).IsEmpty())
		return;// no latitude
 //     TR = DEGREE_TO_RADIAN;
	 m_latitude = m_dms.ator(m_astro.GetTextMatrix(cr,1L));
	 m_longitude = m_dms.ator(m_astro.GetTextMatrix(cr,2L));
     m_HourAngle=m_GHAObj +m_longitude;
	  if(m_UT < 12.0)// sun east 
		  m_HourAngle = 2.0 * PI - m_HourAngle;

      m_AzimObj=Azimuth(m_latitude, m_DECLObj, m_HourAngle);

	  double cosd = cos(m_DECLObj);
	  double sind = sin(m_DECLObj);
//	  double sinha = sin(m_HourAngle);
	  double cosha = cos(m_HourAngle);
	  double cosl = cos(m_latitude);
	  double sinl = sin(m_latitude);
	  double sina = sind*sinl + cosd*cosha*cosl;
//	  double cosa = sqrt(1 - sina*sina);
//	  double sinA = -cosd*sinha / cosa;
//	  siaA = sind - 
/*	  if(m_DECLObj < 0.0 && m_UT <= 12.0)
	  		  m_AzimObj= 2.0*PI - m_AzimObj;// south, morning		  }
	  else if(m_DECLObj < 0.0 && m_UT > 12.0)
		  m_AzimObj+=PI;// south, afternoon
	  else if(m_DECLObj > 0.0 && m_UT > 12.0)
		  m_AzimObj+=2.0*PI;// north, afternoon
 */     
//	  while(m_AzimObj > 2.0*PI)
//		  m_AzimObj-=2.0 * PI;

      m_cAltObj=asin(sina);

}

BOOL CAstroView::CanAutoGenerate()
{
	long row=0, r=0, c=0, daterow=0;
	if(m_pAstroObj->AstroType == sunalmanac)
	{
	r = 6;
	daterow = 4;
	}
	else if(m_pAstroObj->AstroType == staralmanac)
	{
	r = 9;
	daterow = 7;
	}
	
	for(c = 1; c < 4; c++)
		if(m_astro.GetTextMatrix(daterow, c).IsEmpty())
			return FALSE;// dates empty

	for(row = r; row < r+2; row++)
		for(c = 1; c < 4; c++)
			if(m_astro.GetTextMatrix(row, c).IsEmpty())
				return FALSE;// fro and to UT empty

		if(m_astro.GetTextMatrix(row, 1L).IsEmpty())
			return FALSE;// time step empty
		
	return TRUE;
}



void CAstroView::GetDate(long daterow)
{
	m_day = float(s2d(m_astro.GetTextMatrix(daterow, 1L)));
	m_month = float(s2d(m_astro.GetTextMatrix(daterow, 2L)));
	m_year = float(s2d(m_astro.GetTextMatrix(daterow, 3L)));

}

void CAstroView::GetTime(long timerow)
{
	CString h, m, s;
	int ih, im, is;

	h = m_astro.GetTextMatrix(timerow, 1L);
	m = m_astro.GetTextMatrix(timerow, 2L);
	m = m_astro.GetTextMatrix(timerow, 3L);
	h.TrimLeft();
	m.TrimLeft();
	s.TrimLeft();
	if(ih = h.FindOneOf(_T("Hh")) != -1)
		h.SetAt(ih, '0');
	if(im = m.FindOneOf(_T("Mm")) != -1)
		m.SetAt(im, '0');
	if(is = s.FindOneOf(_T("Ss")) != -1)
		s.SetAt(is, '0');

	m_hour = float(s2d(h));
	m_minute = float(s2d(m));
	m_second = float(s2d(s));
}

double CAstroView::Altitude(double w, double p, double t)
{
	// p = polar distance or co-declination
	// w = co-latitude
	// t = hour angle
	//p = 0.5*PI - m_dms.ator(m_astro.GetTextMatrix(15L, i));
	//w = 0.5*PI - m_dms.ator(m_astro.GetTextMatrix(15L, i));
	//t = LST - RA :star
	//t = GHA + longitude :sun
	double sinh = cos(w)*cos(p) - sin(w)*sin(p)*cos(t);
	return asin(sinh);
}

double CAstroView::Azimuth(double w, double d, double t)
{
	// d = declination
	// w = latitude
	// t = local hour angle
	double cott = 1.0 / tan(t);
	double cosect = 1.0 / sin(t);
	double cotZ = tan(d) * cos(w) * cosect - sin(w)*cott;
    double tanZ = 1.0 / cotZ;
	double Z = atan(tanZ);
// sun's position 
	if(d < 0.0 && m_UT <= 12.0)// south, morning(east)
	  		Z = PI - Z;	
	else if(d < 0.0 && m_UT > 12.0)// south, afternoon(west)
			Z+=PI;
	else if(d > 0.0 && m_UT <= 12.0)// north, morning(east)
		    Z+=PI;
	else if(d > 0.0 && m_UT > 12.0)// north, afternoon(west)
		    Z = 2.0 * PI - Z;

    return Z;
}


void CAstroView::Convergence(long meanRow)
{
	if(m_astro.GetTextMatrix(meanRow, 1L).IsEmpty())
		return;
	double ml = m_ilatitude - m_latitude;
	double dl = m_cmd - m_longitude;
	double meanAzim = m_dms.ator(m_astro.GetTextMatrix(meanRow, 1L));
	m_GeodeticAzim = meanAzim - m_PrimeVerticalDeviation * tan(m_latitude);
	m_MeridianConvergence = sin(ml) * dl;
	m_Bearing = m_GeodeticAzim + m_MeridianConvergence;
 	m_astro.SetTextMatrix(meanRow+1, 1L, m_dms.rtodms(m_MeridianConvergence));
 	m_astro.SetTextMatrix(meanRow+2, 1L, m_dms.rtodms(m_Bearing));

}

void CAstroView::meanAzimuth(long azimRow)
{
	double meanAzim;
	m_nObjects = 0;
	int i;
	for( i = 1; i < m_nCols; i++)
		if(!m_astro.GetTextMatrix(azimRow, i).IsEmpty())
			m_nObjects++;

	switch(m_nObjects)
	{
	case 0:
	return;
	case 1:
	meanAzim = m_dms.ator(m_astro.GetTextMatrix(azimRow, 1L));
	break;
	default:
		{
		meanAzim = 0.0;
		for(i = 1; i <= m_nObjects; i++)
		meanAzim += m_dms.ator(m_astro.GetTextMatrix(azimRow, i));
		meanAzim /= double(m_nObjects);
		}
	}
 	m_astro.SetTextMatrix(azimRow+1, 1L, m_dms.rtodms(meanAzim));
}

void CAstroView::TickMenu(ASTROTYPES astrotype)
{
	m_bSunalmanac = FALSE;
	m_bIdentification = FALSE;
	m_bStaralmanac = FALSE;
	m_bSunro = FALSE;
	m_bStarro = FALSE;
	m_bPositioning = FALSE;
	switch(m_pAstroObj->AstroType)
	{
	case staralmanac:
	m_bStaralmanac = TRUE;
	break;
	case sunalmanac:
	m_bSunalmanac = TRUE;
	break;
	case sunastrofix:
	case sunro:
	m_bSunro = TRUE;
	break;
	case starro:
	m_bStarro = TRUE;
	break;
	case positioning:
	m_bPositioning = TRUE;
	break;
	case identification:
	m_bIdentification = TRUE;
	break;
	}
}


void CAstroView::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CCalculator cal;
	cal.DoModal();
	CFormView::OnRButtonDown(nFlags, point);
}

void CAstroView::OnMouseDownAstrogrid(short Button, short Shift, long x, long y) 
{
 	y=300+m_astro.GetCaretPos().y;
 	if(Button == 1)// left button down
	{
		if(Shift == 2)//Ctrl Key + leftbutton
		{//use to pick point to plot
			m_bRedundant = TRUE;
			int sz = m_RowSel.GetSize();
			if(!sz)
				m_RowSel.Add((WORD)m_astro.GetRow());
			else
				if(m_RowSel[sz-1] != m_astro.GetRow())
					m_RowSel.Add((WORD)m_astro.GetRow());
		}else
		if(Shift == 1)// Shift Key + leftbutton
		{
			m_bRedundant = TRUE;
			int sz = m_ColSel.GetSize();
			if(!sz)
				m_ColSel.Add((WORD)m_astro.GetCol());
			else
				if(m_ColSel[sz-1] != m_astro.GetCol())
					m_ColSel.Add((WORD)m_astro.GetCol());
		}
	}
	else if(Button == 2)
	{
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	}
	{
	m_menuPopup.TrackPopupMenu(TPM_RIGHTALIGN || TPM_RIGHTBUTTON, x, y,this);
	}
/*
	if(Button == 2)
	{
	CCalculator cal;
	cal.DoModal();
	m_astro.SetText(cal.m_Value);
	}
*/	
		
}

void CAstroView::OnHelpAstrohelp() 
{
	
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_astronomy.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC, 0);
}

double CAstroView::Pressure(CString str)
{
	CString u, v;
	int l = str.GetLength();
	u = str.Right(4);
	v = str.Left(l - 4);
	u.MakeLower();

	if(u == "mbar")
		return s2d(v) / 1.331416;
	else if(u == "mmhg")
		return s2d(v);
	return s2d(v);// default to mmHg

}

double CAstroView::Temperature(CString str)
{
	CString u, v;
	int l = str.GetLength();
	u = str.Right(1);
	v = str.Left(l - 1);
	u.MakeLower();

	if(u == "f")
		return (s2d(v) - 32) * 5.0 / 9.0;
	else if(u == "c")
		return s2d(v);
	return s2d(v);// default to c

}

void CAstroView::AstroTableParm(ASTROTYPES at)
{
	m_FixedRows = 1;
	m_FixedCols = 0;
	switch(at)
	{
	case staralmanac:
	m_pAstroObj->nRows = 13;
	m_pAstroObj->nCols = 9;
	m_pAstroObj->nFCols = 0;
	break;
	case sunalmanac:
	m_pAstroObj->nRows = 10;
	m_pAstroObj->nCols = 8;
	m_pAstroObj->nFCols = 0;
		break;
	case identification:
	case sunro:
	case sunastrofix:
	m_pAstroObj->nRows = 24;
	m_pAstroObj->nCols = 7;
	break;
	case starro:
	case positioning:
	m_pAstroObj->nRows = 26;
	m_pAstroObj->nCols = 8;
	break;
	}

}
void CAstroView::GetCellStates()
{
	long r, c;
	int n, rows = m_astro.GetRows();
	int cols = m_astro.GetCols();
	int nObjects = m_pAstroObj->GridTexts.GetSize();
	if(nObjects)
	{
		for (n = 0; n < nObjects; n++)
		{
			delete m_pAstroObj->GridTexts[n];
		}
		m_pAstroObj->GridTexts.RemoveAll();
	m_pAstroObj->GridTexts.SetSize(0);
	}

	for(r = 0; r < rows; r++)
	{
		for(c = 0; c < cols; c++)
		{
	//		if(m_astro.GetTextMatrix(r, c).IsEmpty())
		//		continue;
			m_pCellState = new CCellState();
			m_pCellState->CellRow = r;
			m_pCellState->CellCol = c;
			m_pCellState->CellText = m_astro.GetTextMatrix(r, c);
			m_pAstroObj->GridTexts.Add(m_pCellState); 
		}
	}
	m_pDoc->m_astroArray.SetAtGrow(m_nCurrentAstro - 1, m_pAstroObj);
	m_pDoc->SetModifiedFlag();
}

void CAstroView::SetCellStates()
{
	for(int index = 0; index < m_pAstroObj->GridTexts.GetSize(); index++)
		{
		m_pCellState = m_pAstroObj->GridTexts[index];
		m_astro.SetTextMatrix(m_pCellState->CellRow, m_pCellState->CellCol, m_pCellState->CellText);
		}

}
BOOL CAstroView::ExtractList()
{
	CAstroObj* pAstroObj;
	m_wList.SetSize(0);
	int i;
	for(i = 0; i < m_pDoc->m_astroArray.GetSize(); i++)
	{
	if((pAstroObj = m_pDoc->m_astroArray[i]) == NULL)
		continue;
	m_wList.Add(int(pAstroObj->AstroType));
	}

	i = m_wList.GetSize();
	return i;
}

LRESULT CAstroView::OnSetListing(WPARAM wParam, LPARAM lParam)
{
	CString string;
	int i, iCurrent = int(wParam);
	i = m_pDoc->m_astroArray.GetSize();
	if(iCurrent == m_pDoc->m_astroArray.GetSize() + 1)
	{

		string.Format(IDS_WANT_NEW);
		if(AfxMessageBox( string, MB_YESNO ) == IDNO)
			return 0;
		m_nCurrentAstro = --iCurrent;
		OnEditNew();
	}
	else
	{
	UpdateAstro();
	m_nCurrentAstro = iCurrent;
	SetValues();
	}
	return 0;	
}

void CAstroView::ListTabing()
{
	CString string;
	if(m_pListTabs == NULL)
		m_pListTabs = new CListTabs(this);
	if(!m_pListTabs->IsWindowVisible())
		m_pListTabs->ShowWindow(SW_SHOW);
	string = m_pWnd->GetTitle() + "-"+m_pDoc->GetTitle();
	m_pListTabs->SetWindowText(string);
	ExtractList();
	m_pListTabs->SetTitle(m_wList, IDS_ASTROTYPE1, IDS_ASTROTYPE_NEW);
	

}

void CAstroView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CAstroView::OnAddtoreport()
{
	// TODO: Add your command handler code here
}

void CAstroView::OnUpdateAddtoreport(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
void CAstroView::OnSetFocus(CWnd* pOldWnd)
{
//	SetVoiceParent( this );
	CFormView::OnSetFocus(pOldWnd);
}

void CAstroView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
	// TODO: Add your command update UI handler code here
}

