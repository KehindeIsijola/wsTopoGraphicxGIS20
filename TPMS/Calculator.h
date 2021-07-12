#if !defined(AFX_CALCULATOR_H__25BBFD40_48DF_463E_837F_839C56495F88__INCLUDED_)
#define AFX_CALCULATOR_H__25BBFD40_48DF_463E_837F_839C56495F88__INCLUDED_

#include "tpms.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Calculator.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CCalculator dialog

class CLASS_DECL_TPMS CCalculator : public CDialog
{
// Construction
public:
	CCalculator(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCalculator)
	enum { IDD = IDD_DIALOG_CALCULATOR };
	CEdit	m_ValueCtrl;
	CString	m_Value;
	CString m_OrgValue;
	BOOL	m_Hyperbola;
	BOOL	m_bInverse;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCalculator)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCalculator)
	afx_msg void OnClosebracket();
	afx_msg void OnContentCancel();
	afx_msg void OnCosine();
	afx_msg void OnE();
	afx_msg void OnEquation();
	afx_msg void OnExponentiation();
	afx_msg void OnFactorial();
	afx_msg void OnInversex();
	afx_msg void OnLog();
	afx_msg void OnMatrixDeterminant();
	afx_msg void OnMatrixInverse();
	afx_msg void OnMeanSeaLevel();
	afx_msg void OnMemorycancel();
	afx_msg void OnMemoryplus();
	afx_msg void OnMemoryrecall();
	afx_msg void OnNatlog();
	afx_msg void OnOpenbracket();
	afx_msg void OnPercent();
	afx_msg void OnPi();
	afx_msg void OnPowertwo();
	afx_msg void OnPowery();
	afx_msg void OnRadian2dms();
	afx_msg void OnRec2polar();
	afx_msg void OnSag();
	afx_msg void OnSine();
	afx_msg void OnSlopeDistance();
	afx_msg void OnSquareRoot();
	afx_msg void OnStandadization();
	afx_msg void OnTangent();
	afx_msg void OnTemperature();
	afx_msg void OnTension();
	afx_msg void OnBinRadio();
	afx_msg void OnChangeCalEdit();
	afx_msg void OnDecRadio();
	afx_msg void OnDmsRadio();
	afx_msg void OnGradRadio();
	afx_msg void OnHexRadio();
	afx_msg void OnHypCheck();
	afx_msg void OnInvCheck();
	afx_msg void OnOctRadio();
	afx_msg void OnRadianRadio();
	afx_msg void On44();
	afx_msg void On42();
	afx_msg void On40();
	afx_msg void On8();
	afx_msg void On48();
	afx_msg void On46();
	afx_msg void On45();
	afx_msg void On39();
	afx_msg void On38();
	afx_msg void On37();
	afx_msg void On36();
	afx_msg void On35();
	afx_msg void On34();
	afx_msg void On33();
	afx_msg void On32();
	afx_msg void On31();
	afx_msg void On30();
	afx_msg void On27();
	afx_msg void On13();
	afx_msg void On111();
	afx_msg void On110();
	afx_msg void On109();
	afx_msg void On107();
	afx_msg void On106();
	afx_msg void OnUpdateCalEdit();
	virtual BOOL OnInitDialog();
	afx_msg void OnConversionLinearMiletometre();
	afx_msg void OnUpdateConversionLinearMiletometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearLinktometre();
	afx_msg void OnUpdateConversionLinearLinktometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearInchestocentimetre();
	afx_msg void OnUpdateConversionLinearInchestocentimetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearFurlongtokilometre();
	afx_msg void OnUpdateConversionLinearFurlongtokilometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearFeettometre();
	afx_msg void OnUpdateConversionLinearFeettometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearFathomtometre();
	afx_msg void OnUpdateConversionLinearFathomtometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionLinearChaintometre();
	afx_msg void OnUpdateConversionLinearChaintometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaSquareyardtosquaremetre();
	afx_msg void OnUpdateConversionAreaSquareyardtosquaremetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaSquaremiletosquarekilometre();
	afx_msg void OnUpdateConversionAreaSquaremiletosquarekilometre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaSquareinchestosquarecentimetre();
	afx_msg void OnUpdateConversionAreaSquareinchestosquarecentimetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaSquarefoottosquaremetre();
	afx_msg void OnUpdateConversionAreaSquarefoottosquaremetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaSquarechaintosquaremetre();
	afx_msg void OnUpdateConversionAreaSquarechaintosquaremetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaRoodtosquaremetre();
	afx_msg void OnUpdateConversionAreaRoodtosquaremetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionAreaAcretosquaremetre();
	afx_msg void OnUpdateConversionAreaAcretosquaremetre(CCmdUI* pCmdUI);
	afx_msg void OnConversionVolumeCubicfeettometrecube();
	afx_msg void OnUpdateConversionVolumeCubicfeettometrecube(CCmdUI* pCmdUI);
	afx_msg void OnConversionVolumeCubicinchestocentimetrecube();
	afx_msg void OnUpdateConversionVolumeCubicinchestocentimetrecube(CCmdUI* pCmdUI);
	afx_msg void OnConversionVolumeCubicyardtometrecube();
	afx_msg void OnUpdateConversionVolumeCubicyardtometrecube(CCmdUI* pCmdUI);
	afx_msg void OnConversionVolumeGalliontolitre();
	afx_msg void OnUpdateConversionVolumeGalliontolitre(CCmdUI* pCmdUI);
	afx_msg void OnConversionVolumeGalliontometrecube();
	afx_msg void OnUpdateConversionVolumeGalliontometrecube(CCmdUI* pCmdUI);
	afx_msg void OnButtonThird();
	afx_msg void OnButtonFourth();
	afx_msg void On41();
	afx_msg void On43();
	afx_msg void OnCorrectionsSag();
	afx_msg void OnCorrectionsMsl();
	afx_msg void OnCorrectionsSlope();
	afx_msg void OnCorrectionsStandadization();
	afx_msg void OnCorrectionsTemperatue();
	afx_msg void OnCorrectionsTension();
	afx_msg void OnComplexMatrixdetetminant();
	afx_msg void OnComplexInverse();
	afx_msg void OnButtonMin();
	afx_msg void OnButtonMinc();
	afx_msg void OnButtonMout();
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnBnClickedHelp();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void EnableFunctions(BOOL flag = TRUE);
	CStringArray m_MemValues;
	CArray<double, double> m_dValues;
	int m_memIndex;
	double m_fourthValue;
	double m_thirdValue;
	void Angular();
	void Evaluate();
	void UpdateText();
	CDms m_dms;
	CString m_memoryValue;
	int m_AngularSystem;
	int m_NumberSystem;
	int m_operator;
	double m_secondValue;
	double m_firstValue;
	BOOL m_bfirstValue;
	BOOL m_bClean;
public:
	afx_msg void OnConversionLinearYardtometre();
	afx_msg void OnUpdateConversionLinearYardtometre(CCmdUI *pCmdUI);
	afx_msg void OnConversionAngular();
	afx_msg void OnTrianglesolutionsIntersection();
	afx_msg void OnGeomtoolsResection();
	afx_msg void OnGeomtoolsIntersection();
	afx_msg void OnGeomtoolsTriangle();
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnGeomtoolsHorizontalanglereduction();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnBnClickedOk();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALCULATOR_H__25BBFD40_48DF_463E_837F_839C56495F88__INCLUDED_)
