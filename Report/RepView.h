#pragma once
#include <afxdlgs.h>
#include <afxext.h>
#include "Pageset.h"
#include "repdoc.h"

#include "..\TopoGraphicxGIS.h"
#include "..\MainFrm.h"

class CRepCntrItem;

// CRepView view

class CRepView : public CEditView
{
	DECLARE_DYNCREATE(CRepView)

// Attributes
public:
	// static init/term...
	static void Initialize();
	static void Terminate();

	CRepDoc* m_pDoc;
	CRepDoc* GetDocument()
		{ return (CRepDoc*)m_pDocument; }
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;

	// m_pSelection holds the selection to the current Cjunk3CntrItem.
	// For many applications, such a member variable isn't adequate to
	//  represent a selection, such as a multiple selection or a selection
	//  of objects that are not Cjunk3CntrItem objects.  This selection
	//  mechanism is provided just to help you get started

	// TODO: replace this selection mechanism with one appropriate to your app
	CRepCntrItem* m_pSelection;

// Operations
public:
	// Word wrap...
	BOOL IsWordWrap() const;
	BOOL SetWordWrap(BOOL bWordWrap);

protected:
	UINT m_uTimerID; // ==0 when no outstanding

	static LOGFONT NEAR m_lfDefFont;
	static LOGFONT NEAR m_lfDefFontOld;
	CFont m_font;

	static LOGFONT NEAR m_lfDefPrintFont;
	static LOGFONT NEAR m_lfDefPrintFontOld;
	CFont m_fontPrint;

	static UINT m_nDefTabStops;
	static UINT m_nDefTabStopsOld;
	static BOOL m_bDefWordWrap;
	static BOOL m_bDefWordWrapOld;
	void Encript();

	CRepView();           // protected constructor used by dynamic creation
	BOOL PreCreateWindow(CREATESTRUCT& cs);

	virtual ~CRepView();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	DECLARE_MESSAGE_MAP()
public:
// Generated message map functions
protected:
	afx_msg void OnDestroy();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnInsertObject();
	afx_msg void OnCancelEditCntr();
	afx_msg void OnFilePrint();

	afx_msg void OnChooseFont();
	afx_msg void OnChoosePrintFont();
	afx_msg void OnMirrorDisplayFont();
	afx_msg void OnUpdateMirrorDisplayFont(CCmdUI* pCmdUI);
	afx_msg void OnUpdateChoosePrintFont(CCmdUI* pCmdUI);
	afx_msg void OnWordWrap();
	afx_msg void OnUpdateWordWrap(CCmdUI* pCmdUI);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSetTabStops();
	afx_msg void OnPageSetup();
	afx_msg void OnEditChange();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnSettingsDocaccess();
public:
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnProcessTemplate();
	afx_msg void OnProcessCalculator();
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnHelpReporthelp();
	afx_msg void OnFileSaveastext();
	afx_msg void OnFileEncripted();
	afx_msg void OnUpdateFileSaveastext(CCmdUI *pCmdUI);
	afx_msg void OnUpdateFileEncripted(CCmdUI *pCmdUI);
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
public:
	virtual void OnInitialUpdate();
};
//extern CPageSetupDlg NEAR dlgPageSetup;

