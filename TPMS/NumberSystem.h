#if !defined(AFX_NUMBERSYSTEM_H__03A4F479_D93E_4F94_9AB3_E206321F1E9E__INCLUDED_)
#define AFX_NUMBERSYSTEM_H__03A4F479_D93E_4F94_9AB3_E206321F1E9E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NumberSystem.h : header file
//

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CNumberSystem dialog

class CLASS_DECL_TPMS CNumberSystem : public CDialog
{
// Construction
public:
	int m_NumberType;
	CNumberSystem(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CNumberSystem)
	enum { IDD = IDD_DIALOG_NUMBERTYPE };
	CComboBox	m_CmbNumberTypeCtrl;
	CString	m_CmbNumberType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNumberSystem)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNumberSystem)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditchangeComboNumbertype();
	afx_msg void OnSelchangeComboNumbertype();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NUMBERSYSTEM_H__03A4F479_D93E_4F94_9AB3_E206321F1E9E__INCLUDED_)
