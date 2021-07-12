//namespace TopoGraphicxGIS {

// TopoGraphicxGISDoc.cpp : implementation of the CTopoGraphicxGISDoc class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
#include "tpms\tpms.h"

#include "TopoGraphicxGISView.h"
#include "TopoGraphicxGISDoc.h"
#include "CntrItem.h"
#include "SrvrItem.h"


#include <propkey.h>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


#pragma region TopoGraphicxGISDoc



IMPLEMENT_DYNCREATE(CTopoGraphicxGISDoc, COleServerDocEx)

BEGIN_MESSAGE_MAP(CTopoGraphicxGISDoc, COleServerDocEx)
	// Enable default OLE container implementation
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &COleServerDocEx::OnUpdatePasteMenu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE_LINK, &COleServerDocEx::OnUpdatePasteLinkMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_CONVERT, &COleServerDocEx::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_OLE_EDIT_CONVERT, &COleServerDocEx::OnEditConvert)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_LINKS, &COleServerDocEx::OnUpdateEditLinksMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_VERB_POPUP, &CTopoGraphicxGISDoc::OnUpdateObjectVerbPopup)
	ON_COMMAND(ID_OLE_EDIT_LINKS, &COleServerDocEx::OnEditLinks)
	ON_UPDATE_COMMAND_UI_RANGE(ID_OLE_VERB_FIRST, ID_OLE_VERB_LAST, &COleServerDocEx::OnUpdateObjectVerbMenu)
END_MESSAGE_MAP()


// CTopoGraphicxGISDoc construction/destruction

CTopoGraphicxGISDoc::CTopoGraphicxGISDoc()
	: m_StartupPath(_T(""))
	, m_epsgCode(0)
	, m_DSN(_T(""))
	, m_MapBackColor(RGB(255, 255, 255))//White
	, m_MapForeColor(RGB(0, 0, 0))//Black
	, m_BorderRectangle(true)
{

    m_mapStateFile = theApp.m_docFolder + _T("mapState");
	// TODO: add one-time construction code here

    }

CTopoGraphicxGISDoc::~CTopoGraphicxGISDoc()
{
}

BOOL CTopoGraphicxGISDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	m_pMapData = new CMapData();

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}


COleServerItem* CTopoGraphicxGISDoc::OnGetEmbeddedItem()
{
	// OnGetEmbeddedItem is called by the framework to get the COleServerItem
	//  that is associated with the document.  It is only called when necessary.

	CTopoSrvrItem* pItem = new CTopoSrvrItem(this);
	ASSERT_VALID(pItem);
	return pItem;
}


// CTopoGraphicxGISDoc serialization



void CTopoGraphicxGISDoc::Serialize(CArchive& ar)
{

if (ar.IsStoring())
	{
        ar << m_mapStateFile;
        m_map.SaveMapState(m_mapStateFile, true, true);
        ar.Write(m_pMapData, sizeof(CMapData));
		// TODO: add storing code here
		ar << m_MapBackColor;
		ar << m_BorderRectangle;
	}
	else
	{
		// TODO: add loading code here
         ar >> m_mapStateFile;
         m_map.LoadMapState(m_mapStateFile, NULL);
         ar.Read(m_pMapData, sizeof(CMapData));
		 ar >> m_MapBackColor;
		 ar >> m_BorderRectangle;
	}
    m_Layers.Serialize(ar);
	COleServerDocEx::Serialize(ar);

}


// CTopoGraphicxGISDoc diagnostics

#ifdef _DEBUG
void CTopoGraphicxGISDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTopoGraphicxGISDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTopoGraphicxGISDoc commands
void CTopoGraphicxGISDoc::LoadLayers()
{
	int nLayer = m_Layers.GetCount();
//	CLayerProperty* tLayer;
	m_layerAtribute.RemoveAll();
	m_layerAtribute.SetSize(0);


	if(nLayer > 0)
	{
		for(int i=0; i < nLayer; i++)
		{
  //			tLayer= m_Layers.GetAt(i);
		}
//	((CMainFrame*)AfxGetMainWnd())->m_wndLayerView.FillLegendView(m_layerAtribute);
	}

}
void CTopoGraphicxGISDoc::Init(LPCTSTR lpszPathName)
{
	int epsg;
	char* sc = (char*)lpszPathName;
	std::string ss = sc;
	m_ir.ReadCSV(ss, epsg);
}


void CTopoGraphicxGISDoc::DataReader(LPCTSTR lpszPathName, int NoofDataPerRow)
        {
		char* sc = (char*)lpszPathName;
		std::string ss = sc;
		m_ir.Read(ss);
	//m_ir.Read(lpszPathName, NoofDataPerRow);
        }

CDatabase* CTopoGraphicxGISDoc::GetDatabase(void)
{
	try
	{
		if (!m_database.IsOpen())
			m_database.OpenEx(NULL);
	}
	catch (CDBException* e)
	{
		AfxMessageBox(e->m_strError);
	}

	return &m_database;
}

void CTopoGraphicxGISDoc::ComputePageSize()
{
	CSize new_size(850, 1100);  // 8.5" x 11" default

	CPrintDialog dlg(FALSE);
	if (AfxGetApp()->GetPrinterDeviceDefaults(&dlg.m_pd))
	{
		// GetPrinterDC returns a HDC so attach it
		CDC dc;
		HDC hDC = dlg.CreatePrinterDC();
		ASSERT(hDC != NULL);
		dc.Attach(hDC);

		// Get the size of the page in loenglish
		new_size.cx = MulDiv(dc.GetDeviceCaps(HORZSIZE), 1000, 254);
		new_size.cy = MulDiv(dc.GetDeviceCaps(VERTSIZE), 1000, 254);
	}

#ifndef SHARED_HANDLERS
	// if size changed then iterate over views and reset
	if (new_size != m_size)
	{
		m_size = new_size;
		POSITION pos = GetFirstViewPosition();
		while (pos != NULL)
			((CTopoGraphicxGISView*)GetNextView(pos))->SetPageSize(m_size);
	}
#endif
}

#pragma endregion CTopoGraphicxGISDoc
//}

