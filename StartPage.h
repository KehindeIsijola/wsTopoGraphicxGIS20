#pragma once
#include "Resource.h"
#include <afxdhtml.h>


// CStartPage dialog

class CStartPage : public CMultiPageDHtmlDialog
{
	DECLARE_DYNCREATE(CStartPage)

public:
	CStartPage(CWnd* pParent = NULL);   // standard constructor
	virtual ~CStartPage();
// Overrides
  // Declare the DHTML event handlers:
   HRESULT OnNewFile(IHTMLElement *pElement);
   HRESULT OnBrowse(IHTMLElement *phtmlElement);
   HRESULT OnPage1Next(IHTMLElement *pElement);
   HRESULT OnPage2Next(IHTMLElement *pElement);
   HRESULT OnPage2Back(IHTMLElement *pElement);
   HRESULT OnPage3Back(IHTMLElement *pElement);

   CString m_strCurrDir;
   CString m_strInstruct;
   CString m_strProductKey, m_strAccessCode;
   HRESULT OnMouseOverElement(IHTMLElement *phtmlElement);
   HRESULT OnMouseOutElement(IHTMLElement *phtmlElement);
   HRESULT OnClickFolder(IHTMLElement *phtmlElement);
   HRESULT OnClickFile(IHTMLElement *phtmlElement);
   HRESULT OnClickEmailAdd(IHTMLElement *phtmlElement);
   HRESULT OnDownLoad(IHTMLElement *phtmlElement);
   HRESULT OnClickRegistration(IHTMLElement *phtmlElement);
   HRESULT OnClickWhatsnew(IHTMLElement *phtmlElement);
   HRESULT OnClickUserlinks(IHTMLElement *phtmlElement);
   HRESULT OnClickContactUs(IHTMLElement *phtmlElement);
   HRESULT OnClickHomePage(IHTMLElement *phtmlElement);
//   HRESULT STDMETHODCALLTYPE ShowContextMenu(DWORD dwID, POINT *ppt, IUnknown *pcmdtReserved, IDispatch *pdispReserved);

	CComPtr<IHTMLElement> m_spCurrElement;
	CString m_strCtxFileName;

// Dialog Data
	enum { IDD = IDD_START_PAGE, IDH = IDH_HTML_STARTPAGE, IDH2 = IDH_HTML_USERDOWNLOAD, IDH3 = IDH_HTML_USERLIST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
    DECLARE_DHTML_URL_EVENT_MAP()
public:
	virtual void OnDocumentComplete(LPDISPATCH pDisp, LPCTSTR szUrl);
	void OnContextExit();
	void Refresh(void);
	void GetUsers(void);
	CWnd* m_pParent;
	FILE* m_pStream; 
	bool GetNextString(CString& strNext);
};
