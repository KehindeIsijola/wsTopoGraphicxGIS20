//namespace TopoGraphicxGIS {
#pragma once

// TopoGraphicxGISDoc.h : interface of the CTopoGraphicxGISDoc class
//
#include "MapData.h"
#include "LayerObject.h"
#include "CDMap.h"
#include "InputReader.h"
#include "afxdb.h"
#include "RegisterSet.h"

using namespace _MapWinGIS;


class CdommySrvrItem;

class CTopoGraphicxGISDoc : public COleServerDocEx
{
protected: // create from serialization only
	CTopoGraphicxGISDoc();
	DECLARE_DYNCREATE(CTopoGraphicxGISDoc)

// Attributes
public:
	CDMap m_map;// main map object
    CString m_mapState;// map state string
    CString m_mapStateFile;// map state string
	int m_epsgCode;// map projection epsg code
	CRect m_mapSelection;// extent of map selection in screen coordinates
	CMapData* m_pMapData;
	IShapeDrawingOptionsPtr m_options;
	bool m_BorderRectangle;
	CRegisterSet m_RegisterSet;
	CDatabase m_database;
	CDatabase* GetDatabase(void);
	// //data source name
	CString m_DSN;
	CSize m_size;
	void ComputePageSize();

	CLayerObjPtrArray m_Layers;
	CStringArray m_layerAtribute;
	COLORREF m_MapBackColor;
	COLORREF m_MapForeColor;
	CString m_StartupPath;
	CString m_strFilePath;
	void LoadLayers();
public:
	InputReader m_ir;
    void DataReader(LPCTSTR lpszPathName, int NoofDataPerRow=3);
	void Init(LPCTSTR lpszPathName);

// Attributes
public:
	CdommySrvrItem* GetEmbeddedItem()
		{ return reinterpret_cast<CdommySrvrItem*>(COleServerDocEx::GetEmbeddedItem()); }

// Operations
// Overrides
protected:
	virtual COleServerItem* OnGetEmbeddedItem();

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

public:
	virtual ~CTopoGraphicxGISDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
};

//    }
