#include "stdafx.h"
#include "LayerObject.h"

#pragma region Layerproperty

IMPLEMENT_SERIAL(CLayerProperty, CObject, 0)
CLayerProperty::CLayerProperty()
{
	m_LayerHandle = 0;
	m_LayerPath = _T("");
	m_LayerName = _T("");
	m_LayerKey = _T("");
	m_IsVisible = true;
	m_useDynamicVisibility = false;
	m_dynamicVisibilityWidth = 0;
	m_EditLock = false;
	m_PrintLock = false;
    m_InteractiveEditing = false;
	m_ShapefileType = safe_cast<_MapWinGIS::ShpfileType>(1);
    m_Fields.SetSize(0);

}

CLayerProperty::~CLayerProperty()
{
}

void CLayerProperty::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << m_LayerHandle;
		ar << m_LayerPath;
		ar << m_LayerName;
		ar << m_LayerKey;
		ar << m_IsVisible;
		ar << m_useDynamicVisibility;
		ar << m_dynamicVisibilityWidth;
		ar << m_EditLock;
		ar << m_PrintLock;
        ar << m_InteractiveEditing;
		ar << (int)m_ShapefileType;

	}
	else
	{
		ar >> m_LayerHandle;
		ar >> m_LayerPath;
		ar >> m_LayerName;
		ar >> m_LayerKey;
		ar >> m_IsVisible;
		ar >> m_useDynamicVisibility;
		ar >> m_dynamicVisibilityWidth;
		ar >> m_EditLock;
		ar >> m_PrintLock;
        ar >> m_InteractiveEditing;
		int i;
		ar >> i;
		m_ShapefileType = (_MapWinGIS::ShpfileType)i;
	}
    m_Fields.Serialize(ar);
}

#pragma endregion Layerproperty
