#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

#include "Dms.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Ltmgrids.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CLtmgrids dialog

class  CLASS_DECL_TPMS CLtmgrids : public CPropertyPage
{
	DECLARE_DYNCREATE(CLtmgrids)

// Construction
public:
	BOOL GetLocal();
	CString GetGrid();
	double GetSF();
	double GetFE();
	double GetFN();
	CDms GetCM();

	void SetGrid(CString& str);
	void SetSF(double sf);
	void SetFE(double fe);
	void SetFN(double radian);
	void SetCM(double radian);
	CLtmgrids();
	~CLtmgrids();

// Dialog Data
	//{{AFX_DATA(CLtmgrids)
	enum { IDD = IDD_LTMGRID };
	CButton	m_localCtrl;
	CEdit	m_fnCtrl;
	CEdit	m_sfCtrl;
	CEdit	m_LocalGridCtrl;
	CEdit	m_cmCtrl;
	CEdit	m_feCtrl;
	CString	m_sfStr;
	CString	m_feStr;
	CString	m_cmStr;
	CString	m_LocalGrid;
	CString	m_fnStr;
	BOOL	m_local;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CLtmgrids)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CLtmgrids)
	afx_msg void OnChangeEditFe();
	afx_msg void OnChangeEditCm();
	afx_msg void OnChangeEditFn();
	afx_msg void OnChangeEditSf();
	afx_msg void OnChangeEditGrid();
	afx_msg void OnCheckLtm();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CDms m_cm;
	double m_fn;
	double m_sf;
	double m_fe;
};

