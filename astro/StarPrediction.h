//{{AFX_INCLUDES()
#include "..\tpms\tpms.h"
//}}AFX_INCLUDES

#pragma once
// StarPrediction.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStarPrediction dialog
#ifdef ASTRO_IMPL
   #define CLASS_DECL_ASTRO   __declspec(dllexport)
#else
	#define CLASS_DECL_ASTRO   __declspec(dllimport)
#endif

class CLASS_DECL_ASTRO  CStarPrediction : public CDialog
{
// Construction
public:
	double m_oAltObj;
	double m_CentralTime;
	long m_utRow;
	double JC();
	void SetTable(CMSFlexGrid* table);
	void SetData(CString& heights, CString& uts);
	CMSFlexGrid* m_astro;
	long m_presRow;
	long m_tempRow;
	long m_CurCol;
	int ObjDirection;
	double m_HourAngle;
	double m_R;
	BOOL m_bNoCoordinates;
	double m_AltObj;
	double m_cAltObj;
	double m_AzimObj;
	double m_latitude;
	double m_longitude;
	double m_Refraction;
	double m_Curvature;
	double m_RAObj;
	double m_DECLObj;
	int m_year;
	int m_month;
	int m_day;
//	BOOL m_PredictStar;
	double m_da;
	double m_UT;
	long m_dateRow;
	long m_coordRow;
	double m_jc;// julian centuries from 1900
	CString m_StarName;
	CStarPrediction(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStarPrediction)
	enum { IDD = IDD_DIALOG_STARPRE };
	CButton	m_CurValuesCtrl;
	CEdit	m_UTsCtrl;
	CEdit	m_HeightsCtrl;
	CComboBox	m_StarListCtrl;
	CStatic	m_RaStaticCtrl;
	CStatic	m_PmraStaticCtrl;
	CStatic	m_PmdeStaticCtrl;
	CButton	m_Ep1950StaticCtrl;
	CStatic	m_DecStaticCtrl;
	CEdit	m_RaEditCtrl;
	CEdit	m_PmraEditCtrl;
	CEdit	m_PmdeEditCtrl;
	CEdit	m_DecEditCtrl;
	CStatic	m_StaticPredsCtrl;
	CString	m_StaticPreds;
	CString	m_DecEdit;
	CString	m_PmdeEdit;
	CString	m_PmraEdit;
	CString	m_RaEdit;
	CString	m_StarList;
	CString	m_Heights;
	CString	m_UTs;
	CString	m_StaticHeights;
	CString	m_StaticUTs;
	BOOL	m_bChange1950;
	BOOL	m_bUseEdit;
	int		m_nStarNumber;
	BOOL	m_bCentralTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStarPrediction)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStarPrediction)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditPmde();
	afx_msg void OnChangeEditPmra();
	afx_msg void OnChangeEditRa();
	afx_msg void OnChangeEditDec();
	afx_msg void OnEditchangeComboStarlist();
	afx_msg void OnSelchangeComboStarlist();
	afx_msg void OnChangeEditUTs();
	afx_msg void OnChangeEditHeights();
	afx_msg void OnCheck1950();
	afx_msg void OnCheckUse();
	afx_msg void OnChangeEditStarno();
	afx_msg void OnCheckApplyct();
	afx_msg void OnCheckSetparms();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	double Temperature(CString str);
	double Pressure(CString str);
	double sadays();
	BOOL IsDates(long dr);
	BOOL m_bCurvature;
	BOOL m_bRefraction;
	void StarDirection();
	int m_nAltUT;
	void GetData();
	void StarData();
	void Open1950Window(BOOL flag = FALSE);
	double GHA();
//	BOOL m_bsouwest;
//	BOOL m_bsoueast;
	void RAtoAZ();
//	int m_PR;
	void Celest();
	CDms m_dms;
	double nudx(double& W, double& Lm, double& Ls, double& Ws, double& Wm, double& t);
	double nude(double& W, double& Lm, double& Ls, double& Ws, double& Wm, double& t);
	void farg(double& W, double& Lm, double& Ls, double& Ws, double& Wm);
	void ParmPolate();
	CArray<int,int> m_ira;
	CArray<double, double>m_AltArray;
	CArray<double, double>m_UTArray;
//	int m_nObject;
	float m_EPOCH;
	float m_DEPM;
	double m_DE1950;
	float m_RAPM;
	double m_RA1950;
	float m_SMGTD;
	int m_nStars;
	int m_RecordLength;
	void eTerms(double& eR, double& eD, double& Ws, double& EP, double& RA, double& DE);
	CDms m_angle;
	void GetParms(CString str);
	BOOL ReadStar();
	void SetPreds();
	CStdioFile* m_StarFile;
    int m_FK4No,m_SALSNo,m_RADVEL,m_SPECTYP;
	BOOL picked;
	BOOL theobj;
//	BOOL lyes;
    CString m_SSPCT;
};

