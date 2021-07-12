#pragma once



// CRegElements command target

class CRegElements : public CObject
{
public:
	CRegElements();
	virtual ~CRegElements();
	CString GethPath(void);
	CString GetVersion(void);
	int GetuCount(void);
	CString GetpCode(void);
	CString GetOrg(void);
	CString GetSerialNumber(void);
	CString GetuDate(void);
	CString GetOwner(void);
protected:
	HKEY m_hKey;
	HKEY m_hIPKey;
	HKEY m_hPKey;
	HKEY m_hUKey;
};


