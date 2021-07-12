#pragma once
#include "afxwin.h"


// CCommon2CPC dialog

class CCommon2CPC : public CDialogEx
{
	DECLARE_DYNAMIC(CCommon2CPC)

public:
	CCommon2CPC(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCommon2CPC();

// Dialog Data
	enum { IDD = IDD_DIALOG_2CP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
    CEdit m_Point1Ctrl;
    CEdit m_Point2Ctrl;
    CEdit m_PT1ONCtrl;
    CEdit m_PT1OECtrl;
    CEdit m_PT1NNCtrl;
    CEdit m_PT1NECtrl;
    CEdit m_PT2ONCtrl;
    CEdit m_PT2OECtrl;
    CEdit m_PT2NNCtrl;
    CEdit m_PT2NECtrl;
    CString m_Point1;
    CString m_Point2;
    CString m_PT1ON;
    CString m_PT1OE;
    CString m_PT1NN;
    CString m_PT1NE;
    CString m_PT2ON;
    CString m_PT2OE;
    CString m_PT2NN;
    CString m_PT2NE;
    afx_msg void OnEnChangeEditPt1();
    afx_msg void OnEnChangeEditPt1On();
    afx_msg void OnEnChangeEditPt1Oe();
    afx_msg void OnEnChangeEditPt1Nn();
    afx_msg void OnEnChangeEditPt1Ne();
    afx_msg void OnEnChangeEditPt2();
    afx_msg void OnEnChangeEditPt2On();
    afx_msg void OnEnChangeEditPt2Oe();
    afx_msg void OnEnChangeEditPt2Nn();
    afx_msg void OnEnChangeEditPt2Ne();
    };
