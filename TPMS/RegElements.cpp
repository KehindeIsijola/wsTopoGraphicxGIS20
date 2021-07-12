// RegElements.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "RegElements.h"


// CRegElements

CRegElements::CRegElements()
{
	// Open Registry key HKEY_LOCAL_MACHINE/KEHINDE ISIJOLA AND CO.
	RegOpenKeyEx(HKEY_CURRENT_USER,// handle to open key
	_T("KEHINDE ISIJOLA AND CO\\TopoGraphicxGIS\\InstallProperties"),  // address of name of subkey to open
	0,   // reserved
	KEY_QUERY_VALUE, // security access mask
	 &m_hIPKey // address of handle to open key
	);

	// Open Registry key HKEY_LOCAL_MACHINE/KEHINDE ISIJOLA AND CO.
	RegOpenKeyEx(HKEY_CURRENT_USER,// handle to open key
	_T("KEHINDE ISIJOLA AND CO\\TopoGraphicxGIS\\Paths"),  // address of name of subkey to open
	0,   // reserved
	KEY_QUERY_VALUE, // security access mask
	 &m_hPKey // address of handle to open key
	);

	RegOpenKeyEx(HKEY_CURRENT_USER,// handle to open key
	_T("KEHINDE ISIJOLA AND CO\\TopoGraphicxGIS\\Usage"),  // address of name of subkey to open
	0,   // reserved
	KEY_QUERY_VALUE, // security access mask
	 &m_hUKey // address of handle to open key
	);
}

CRegElements::~CRegElements()
{
	RegCloseKey(m_hIPKey);
	RegCloseKey(m_hPKey);
	RegCloseKey(m_hUKey);
}


// CRegElements member functions
CString CRegElements::GethPath(void)
{
	DWORD dwType, dwBufSize = 1024;
	// read RegDataPath
	TCHAR helpPath[1024]; 
	RegQueryValueEx(m_hPKey,  // handle to key to query
	  _T("HelpPath"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)helpPath,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (helpPath);
}

CString CRegElements::GetVersion(void)
{
	DWORD dwType, dwBufSize = 1024;
	// read VersionNumber
	TCHAR VersionNumber[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("VersionNumber"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)VersionNumber,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (VersionNumber);
}

int CRegElements::GetuCount(void)
{
	DWORD dwType, dwBufSize = 1024;
	TCHAR Usage[1024]; 
	RegQueryValueEx(m_hUKey,  // handle to key to query
	  _T("UsageCount"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)Usage,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	int i = s2i(Usage) + 1;
	return i;
}

CString CRegElements::GetpCode(void)
{
	DWORD dwType, dwBufSize = 1024;
	// read ProductCode
	TCHAR ProductCode[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("ProductCode"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)ProductCode,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (ProductCode);
}

CString CRegElements::GetOrg(void)
{
	DWORD dwType, dwBufSize = 1024;
	// read RegisteredCoy
	TCHAR RegisteredCoy[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("Organisation"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)RegisteredCoy,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (RegisteredCoy);
}

CString CRegElements::GetSerialNumber(void)
{	
	DWORD dwType, dwBufSize = 1024;
	TCHAR ProductId[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("SerialNumber"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)ProductId,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (ProductId);
}

CString CRegElements::GetuDate(void)
{
	DWORD dwType, dwBufSize = 1024;
	// read InstalledDate
	TCHAR date[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("InstalledDate"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)date,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (date);//10-19-2006
}

CString CRegElements::GetOwner(void)
{
	DWORD dwType, dwBufSize = 1024;
	TCHAR RegisteredOwner[1024]; 
	RegQueryValueEx(m_hIPKey,  // handle to key to query
	  _T("RegisteredOwner"),  // address of name of value to query
	  0,  // reserved
	  &dwType,      // address of buffer for value type
	  (LPBYTE)RegisteredOwner,       // address of data buffer
	  &dwBufSize     // address of data buffer size
	);
	return (RegisteredOwner);
}
