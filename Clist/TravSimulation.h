#pragma once
#include "afxwin.h"


// CTravSimulation dialog

class CTravSimulation : public CDialog
{
	DECLARE_DYNAMIC(CTravSimulation)

public:
	CTravSimulation(CWnd* pParent = NULL);   // standard constructor
	virtual ~CTravSimulation();

// Dialog Data
	enum { IDD = IDD_DIALOG_TRASIM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeEditYps();
	afx_msg void OnEnChangeEditXps();
	afx_msg void OnEnChangeEditAeps();
	// northing error per station
	CEdit m_yepsCtrl;
	// northing error per station
	CEdit m_xepsCtrl;
	// easting error per station
	CEdit m_aepsCtrl;
	// azimuth error per station
	float m_yeps;
	// easting error per station
	float m_xeps;
	// azimuth error per station in seconds
	float m_aeps;
};
