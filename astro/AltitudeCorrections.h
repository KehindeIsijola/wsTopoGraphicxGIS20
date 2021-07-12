#include "Resource.h"

#pragma once
// AltitudeCorrections.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAltitudeCorrections dialog
#ifdef ASTRO_IMPL
   #define CLASS_DECL_ASTRO   __declspec(dllexport)
#else
	#define CLASS_DECL_ASTRO   __declspec(dllimport)
#endif

class CLASS_DECL_ASTRO  CAltitudeCorrections : public CPropertyPage
{
	DECLARE_DYNCREATE(CAltitudeCorrections)

// Construction
public:
	int m_PandR;
	CAltitudeCorrections();
	~CAltitudeCorrections();

// Dialog Data
	//{{AFX_DATA(CAltitudeCorrections)
	enum { IDD = IDD_PROPPAGE_PAREF };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CAltitudeCorrections)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CAltitudeCorrections)
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioPo();
	afx_msg void OnRadioRo();
	afx_msg void OnRadioBoth();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

