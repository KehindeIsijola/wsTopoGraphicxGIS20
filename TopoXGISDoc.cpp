
// TopoGraphicxGISDoc.cpp : implementation of the CTopoXGISDoc class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
#include "tpms\tpms.h"
//#include "LayerObject.h"

#include "TopoXGISDoc.h"


#include <propkey.h>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


#pragma region TopoXGISDoc



IMPLEMENT_DYNCREATE(CTopoXGISDoc, CDocument)

BEGIN_MESSAGE_MAP(CTopoXGISDoc, CDocument)
	// Enable default OLE container implementation
END_MESSAGE_MAP()


// CTopoXGISDoc construction/destruction

CTopoXGISDoc::CTopoXGISDoc()
: m_StartupPath(_T(""))
, m_epsgCode(0)
    {

 //   m_strFilePath = theApp.DocFolder();
	// TODO: add one-time construction code here

    }

CTopoXGISDoc::~CTopoXGISDoc()
{
}

BOOL CTopoXGISDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}


// CTopoXGISDoc serialization



void CTopoXGISDoc::Serialize(CArchive& ar)
{

if (ar.IsStoring())
	{
        ar << m_mapState;
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
         ar >> m_mapState;
   /*
    #pragma warning(disable:4996) // strlwr
void CTopoXGISDoc::::Serialize(CArchive& ar)
	{
		if (ar.IsStoring())
		{
			// TODO:
		}
		else
		{
			// TODO: 
			CFile *p_file = ar.GetFile();

			CString filePathTem = m_filePath;
			CString fileExtTem = m_fileExt;
			m_filePath = p_file->GetFilePath();

			char * nameTem = m_filePath.GetBuffer();
			char * ext = strlwr(strrchr(nameTem,'.') + 1);
			m_fileExt = ext;

			CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
			CTopoXGISView * pView = (CTopoXGISView *)pFrame->GetActiveView();
			if(m_fileExt == "tif")
			{
	
				pView->DrawImage(m_filePath);

			}
			else if(m_fileExt == "shp")
			{
	
				pView->DrawShp(m_filePath);
			}
			else
			{
				AfxMessageBox(_T(".tif *.shp"));
				return;
			}

		}

	}
*/
	}
	CDocument::Serialize(ar);

}


// CTopoXGISDoc diagnostics

#ifdef _DEBUG
void CTopoXGISDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTopoXGISDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTopoXGISDoc commands
void CTopoXGISDoc::LoadLayers()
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

#pragma endregion CTopoXGISDoc
