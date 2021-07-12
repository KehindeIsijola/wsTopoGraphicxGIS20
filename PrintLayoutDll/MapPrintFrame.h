#pragma once

#ifdef _WIN32_WCE
#error "CMDIChildWnd is not supported for Windows CE."
#endif 
class CMapLayoutView;
#include "drawobj.h"

#define ID_FORMAT_CONTEXT_TAB 1

// CMapPrintFrame frame with splitter

class CMapPrintFrame : public CMDIChildWndEx
{

protected:

	CMapPrintFrame();// noexcept;           // protected constructor used by dynamic creation

	DECLARE_DYNCREATE(CMapPrintFrame)

	struct XStyle
	{
		COLORREF clrFill;
		COLORREF clrLine;
	};

	virtual ~CMapPrintFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	CSplitterWnd m_wndSplitter;
	// Operations
public:
	COLORREF GetColorFromColorButton(int nButtonID);
	int GetWeightFromLineWeight(int nButtonID);
	BOOL GetStyleFromStyles(XStyle& style);
	void CreateDocumentColors();
	void ActivateRibbonContextCategory(UINT uiCategoryID);
	void UpdateUI(CMapPrintView* pCurrView);
	void UpdateContextTab(CMapPrintView* pCurrView);
	void UpdateContextTabFromObject(CDrawObjList& list);
	void SetRibbonContextCategory(UINT uiCategoryID);
	void AddContextTab_Format();

	// Document colors for demo:
	CList<COLORREF, COLORREF> m_lstMainColors;
	CList<COLORREF, COLORREF> m_lstAdditionalColors;
	CList<COLORREF, COLORREF> m_lstStandardColors;

protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);



protected:  // control bar embedded members
	CMFCRibbonBar     m_wndRibbonBar;
	CMFCRibbonApplicationButton m_MainButton;
	CMFCToolBarImages m_PanelImages;
	CMFCRibbonStatusBar  m_wndStatusBar;

	// Generated message map functions
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnFilePrint();
	afx_msg void OnFilePrintPreview();
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
	afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);
	afx_msg LRESULT OnHighlightRibbonListItem(WPARAM wp, LPARAM lp);
	DECLARE_MESSAGE_MAP()

};


