#pragma once
#include <afxhtml.h>
class CHomePageView :	public CHtmlView
{
protected: // create from serialization only
	CHomePageView();
	DECLARE_DYNCREATE(CHomePageView)

	// Attributes
public:
	//CHomePageDoc* GetDocument();

	// Operations
public:

	// Overrides
		// ClassWizard generated virtual function overrides
		//{{AFX_VIRTUAL(CIEDemoView)
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnDocumentComplete(LPCTSTR lpszURL);
	virtual void OnTitleChange(LPCTSTR lpszText);
	virtual void OnBeforeNavigate2(LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName, CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel);
	virtual void OnInitialUpdate();
	virtual void OnProgressChange(long nProgress, long nProgressMax);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CHomePageView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void Refresh(void);
	CComPtr<IHTMLElement> m_spCurrElement;
	CString m_strCtxFileName;
	CString m_strCurrDir;
	CString m_strInstruct;

	// Generated message map functions
protected:
	//{{AFX_MSG(CHomePageView)
	//afx_msg void OnGoBack();
	//afx_msg void OnGoForward();
	//afx_msg void OnGoSearchTheWeb();
	//afx_msg void OnGoStartPage();
	//afx_msg void OnViewStop();
	//afx_msg void OnViewRefresh();
	//afx_msg void OnViewFontsLargest();
	//afx_msg void OnViewFontsLarge();
	//afx_msg void OnViewFontsMedium();
	//afx_msg void OnViewFontsSmall();
	//afx_msg void OnViewFontsSmallest();
	afx_msg void OnFileOpen();
	//afx_msg void OnUpdateGoForward(CCmdUI* pCmdUI);
	//afx_msg void OnUpdateGoBack(CCmdUI* pCmdUI);
	//afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	virtual void DoDataExchange(CDataExchange* pDX);
public:
//	virtual HRESULT accDoDefaultAction(VARIANT varChild);
};

