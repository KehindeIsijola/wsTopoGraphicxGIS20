//{{AFX_INCLUDES()
#if !defined __AFXMSFLX_H__
#define __AFXMSFLX_H__
#include "msflexgrid.h"
#endif
//}}AFX_INCLUDES
#if !defined(AFX_LISTING_H__71F23D41_4015_11D6_808A_AA0DAF050975__INCLUDED_)
#define AFX_LISTING_H__71F23D41_4015_11D6_808A_AA0DAF050975__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Listing.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListing form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CListing : public CFormView
{
protected:
	CListing();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CListing)

// Form Data
public:
	//{{AFX_DATA(CListing)
	enum { IDD = IDD_LISTTYPE };
	CMSFlexGrid	m_xyzGrid;
	//}}AFX_DATA

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListing)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CListing();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CListing)
	afx_msg void OnKeyPressMsflexgridXyz(short FAR* KeyAscii);
	afx_msg void OnEnterCellMsflexgridXyz();
	afx_msg void OnLeaveCellMsflexgridXyz();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTING_H__71F23D41_4015_11D6_808A_AA0DAF050975__INCLUDED_)
