#pragma once
#include <afxdialogex.h>
class CDistanceReduction :	public CDialogEx
{
public:
	CDistanceReduction(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CIntersection)
	enum { IDD = IDD_DLG_DISTRED };
	virtual void DoDataExchange(CDataExchange* pDX);
public:
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	CEdit m_editDist;
	double m_Hdist;
	CDms m_dms;
	CEdit m_editHeight;
	double m_Height;
	CEdit m_editSDist;
	double m_Sdist;
	CEdit m_editZenAngle;
	CString m_ZenAngle;
	CButton m_chkCurvature;
	CButton m_chkRefraction;
	double m_dCurvature;
	double m_dRefraction;
	double m_zenithAngle;
	afx_msg void OnBnClickedChkRefraction();
	afx_msg void OnBnClickedChkCurvature();
	afx_msg void OnEnChangeEditHdist();
	afx_msg void OnEnChangeEditSdist();
	afx_msg void OnEnChangeEditZenangle();
	afx_msg void OnEnChangeEditHeight();
private:
	double TempCor(double d, double c, double ft, double st);
	double RefrCor(double d);
	double CurvCor(double d);
	double ZenithCor(double z);
	double MslCor(double altitude);
	double PressCor(double d);
	double SlopeCor(double zenithangle, double heightdif);
	double SagCor();
	double GridCor(double E, double F, double x, double y);

public:
	CButton m_RadioDms;
	CButton m_RadioDegrees;
	CButton m_RadioRadian;
	CButton m_RadioGrad;
	CButton m_chkMsl;
	CButton m_chkTemp;
	CEdit m_editRadius;
	CString m_strRadius;
	CEdit m_editAltitude;
	double m_dAltitude;
	CButton m_chkSlope;
	CButton m_chkSag;
	CButton m_chkGrid;
	CButton m_chkPressure;
	CEdit m_editEasting;
	double m_dEasting;
	CEdit m_editNorthing;
	double m_dNorthing;
	CEdit m_editScaleF;
	double m_dScaleFactor;
	CEdit m_editMerDistance;
	double m_dMerDistance;
	CEdit m_editFieldTemp;
	double m_dFieldTemp;
	CEdit m_editStandardTemp;
	double m_dStandardTemp;
	afx_msg void OnEnChangeEditEarthradius();
	afx_msg void OnEnChangeEditX();
	afx_msg void OnEnChangeEditY();
	afx_msg void OnEnChangeEditScale();
	afx_msg void OnEnChangeEditMeridiandistance();
	afx_msg void OnEnChangeEdit1Std();
	afx_msg void OnEnChangeEdit1Field();
};

