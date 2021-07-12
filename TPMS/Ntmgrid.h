#include "Dms.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Ntmgrid.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CNtmgrids dialog

class CLASS_DECL_TPMS CNtmgrid : public CPropertyPage
{
	DECLARE_DYNCREATE(CNtmgrid)

// Construction
public:
	BOOL GetLocal();
	CString GetBelt();
	double GetSF();
	double GetFE();
	double GetFN();
	CDms GetCM();

	void SetGrid(CString& str);
	void SetSF(double sf);
	void SetFE(double fe);
	void SetFN(double fn);
	void SetCM(double radian);
	CNtmgrid();
	~CNtmgrid();

// Dialog Data
	//{{AFX_DATA(CNtmgrid)
	enum { IDD = IDD_PROP_NTM };
	CStatic	m_BeltInfoCtrl;
	CComboBox	m_ntmgridCtrl;
	CString	m_ntmgrid;
	CString	m_BeltInfo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CNtmgrid)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CNtmgrid)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboNtm();
	afx_msg void OnSelchangeComboNtm();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	void Update();
	CDms m_cm;
	double m_fe;//false easting
	double m_fn;//false northing
	double m_sf;//central meridian scale factor
};
