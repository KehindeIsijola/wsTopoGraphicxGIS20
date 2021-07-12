
// ChildFrm.h : interface of the CChildFrame class
//

#pragma once

class CChildHomeFrame : public CMDIChildWndEx
{
	DECLARE_DYNCREATE(CChildHomeFrame)
public:
	CChildHomeFrame();
	CStringArray m_astrFavoriteURLs;
// Attributes
protected:
	CSplitterWndEx m_wndSplitter;

// Attributes
public:
	// Home site
	void SetAddress(LPCTSTR lpszUrl);
	void StartAnimation();
	int BuildFavoritesMenu(LPCTSTR pszPath, int nStartPos, CMenu* pMenu);

// Operations
public:

// Overrides
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// Implementation
public:
	virtual ~CChildHomeFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
protected:
	CMenu*          m_pMenu;

	CToolBar    m_wndToolBar;
	CReBar      m_wndReBar;
	CMFCToolBar       m_wndZoomBar;
	CComboBoxEx m_wndAddress;
	CAnimateCtrl m_wndAnimate;
	afx_msg void DoNothing();
	afx_msg void OnNewAddress();
	afx_msg void OnNewAddressEnter();
	afx_msg void OnFavorite(UINT nID);
	afx_msg void OnDropDown(NMHDR* pNotifyStruct, LRESULT* pResult);
	afx_msg void OnKeyDownCombo(NMHDR* pNotifyStruct, LRESULT* result);
//	afx_msg LRESULT OnCommandDropDown(WPARAM wParam, LPARAM lParam);
	afx_msg void OnCommandDropDown();
	CToolBar    m_wndHomeToolBar;
	CReBar      m_wndHomeReBar;
	afx_msg void OnSelectItem(int nItem);
	afx_msg void OnAutoRepeat();

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnAddressButton();
	afx_msg void OnFavoritesDropdown();
};
