#pragma once


// CSatelliteStation dialog

class CSatelliteStation : public CDialogEx
{
	DECLARE_DYNAMIC(CSatelliteStation)

public:
	CSatelliteStation(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CSatelliteStation();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_SATPOINT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	double m_c;
	// Northing of point C
	//double m_Cn;
	// Edit control for Easting of point A
	CEdit m_AeCtrl;
	// Easting of point A
	double m_Ae;
	// Edit Control for northing of point A
	CEdit m_AnCtrl;
	// Northing Coordinate of point A
	double m_An;
	// Edit Control of Easting of Point B
	CEdit m_BeCtrl;
	// Easting coordinate of point B
	double m_Be;
	// Northing coordinate of Point B
	double m_Bn;
	// CEdit Control for Northing of point B
	CEdit m_BnCtrl;
	// CEdit control of Easting of point C
	CEdit m_CeCtrl;
	// Easting of point C
	double m_Ce;
	// CEdit Control for distance A to C
	CEdit m_aCtrl;
	// Distance A to C
	double m_a;
	// CEdit Control for distance B to C
	CEdit m_bCtrl;
	// Distance from B to C
	double m_b;
	// CEdit Control for Northing of Point C
	CEdit m_CnCtrl;
	// Northing coordinate of Point C
	double m_Cn;
	afx_msg void OnPaint();
	afx_msg void OnEnChangeEditAn();
	afx_msg void OnEnChangeEditAe();
	afx_msg void OnEnChangeEditAc();
	afx_msg void OnEnChangeEditBn();
	afx_msg void OnEnChangeEditBe();
	afx_msg void OnEnChangeEditBc();
	afx_msg void OnEnChangeEditCn();
	afx_msg void OnEnChangeEditCe();
	// Compute PointC
	void PointC();
	double m_AngleB;
	double m_AngleA;
};
