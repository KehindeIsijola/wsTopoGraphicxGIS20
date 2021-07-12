#pragma once
#include "MapData.h"
#include "TopoGraphicxGIS.h"
using namespace _MapWinGIS;

#if !defined(AFX_CLAYERPROPERTY_H__A2B0F0C4_9F51_4E8E_8F40_8315D9A5E7C5__INCLUDED_)
#define AFX_CLAYERPROPERTY_H__A2B0F0C4_9F51_4E8E_8F40_8315D9A5E7C5__INCLUDED_

class  CLayerProperty : public CObject
{
public:
	CLayerProperty();
	DECLARE_SERIAL(CLayerProperty)

	// Attributes
public:
	int m_LayerHandle;
	CString m_LayerName;
	CString m_LayerKey;
	CString m_LayerPath;
	bool m_IsVisible;
	bool m_useDynamicVisibility;
	double m_dynamicVisibilityWidth;
    bool m_InteractiveEditing;
	bool m_EditLock;
	bool m_PrintLock;
	_MapWinGIS::ShpfileType m_ShapefileType;
    CStringArray m_Fields;
	// Operations
public:
	void FormatProperty(double dY);

	// Implementation
public:
	virtual ~CLayerProperty();
	virtual void Serialize(CArchive& ar);
};

typedef CTypedPtrArray<CObArray, CLayerProperty*> CLayerObjPtrArray;
#endif // !defined(AFX_CLAYERPROPERTY_H__A2B0F0C4_9F51_4E8E_8F40_8315D9A5E7C5__INCLUDED_)
