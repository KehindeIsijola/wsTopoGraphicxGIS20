#pragma once
#include "CDMap.h"

//using namespace MapWinGIS;

class CMapObject
{
public:
	CMapObject();
	static CDMap *m_map; 
	static int m_epsgCode;// map projection epsg code
	static CRect m_mapSelection;// extent of map selection in screen coordinates
	static LPDISPATCH m_extents;

};