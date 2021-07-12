#pragma once
#include <afxdialogex.h>
#include "MyStatic.h"
#include "TEdit.h"

#ifdef TPMS_IMPL
#define CLASS_DECL_TPMS   __declspec(dllexport)
#else
#define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CAnnotate dialog

class CLASS_DECL_TPMS CAngleReduction :	public CDialogEx
{
public:
	CAngleReduction(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CIntersection)
	enum { IDD = IDD_DLG_ANGLERED };
	virtual void DoDataExchange(CDataExchange* pDX);
protected:

	// Generated message map functions
	//{{AFX_MSG(CSatStation)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CTMaskedEdit/*CEdit*/ m_editBS;
	CTMaskedEdit/*CEdit*/ m_editFS;

	CMyStatic m_DrawCanvas;
	CString m_strBS;
	CString m_strFS;
	double m_dAngleA;
	double m_dAngleB;
	double GetMeasured(double AngleA, double AngleB);
	void DrawCanvas();
	afx_msg void OnEnChangeEditBs();
	afx_msg void OnEnChangeEditFs();
	CButton m_RadioDms;
	CButton m_RadioRadian;
	CButton m_RadioDegrees;
	CButton m_RadioGrad;
	CEdit m_editMeasured;
	CString m_strMeasured;
};

