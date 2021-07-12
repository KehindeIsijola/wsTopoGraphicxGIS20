
// TopoXGISDoc.h : interface of the CTopoXGISDoc class
//
#include "MapData.h"
#include "LayerObject.h"

#pragma once


class CTopoXGISDoc : public CDocument
{
protected: // create from serialization only
	CTopoXGISDoc();
	DECLARE_DYNCREATE(CTopoXGISDoc)

// Attributes
public:
    CString m_mapState;// map state string
	int m_epsgCode;// map projection epsg code
	CRect m_mapSelection;// extent of map selection in screen coordinates

	CLayerPropArray m_Layers;
	CStringArray m_layerAtribute;
	int layerHandle;
	CString m_StartupPath;
	CString m_strFilePath;
	void LoadLayers();

// Attributes
public:

// Operations
// Overrides
protected:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

public:
	virtual ~CTopoXGISDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
    };


