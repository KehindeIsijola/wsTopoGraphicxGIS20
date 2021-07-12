#include "stdafx.h"
#include "toolbarinfo.h"

CToolbarsInfo::CToolbarsInfo():
	m_strName(_T("Standard Toolbar")),
	m_checked( TRUE), 
	m_toolID(AFX_IDW_TOOLBAR)
{
}

CToolbarsInfo::CToolbarsInfo(LPCTSTR strName, BOOL checked, UINT toolID) :
	m_strName(strName),
	m_checked( checked), 
	m_toolID(toolID)
{
}

void CToolbarsInfo::SetToolsInfo(LPCTSTR strName, BOOL checked, UINT toolID)
{
	m_strName = strName;
	m_checked = checked; 
	m_toolID = toolID;
}
