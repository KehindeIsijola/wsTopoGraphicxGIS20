// StartPage.cpp : implementation file
//

#include "stdafx.h"
//#include "Resource.h"
#include "TopoGraphicxGIS.h"
#include "comresource.h"
#include "tpms\resource.h"
#include "StartPage.h"
#include <math.h>
#include "tpms\tpms.h"
#include "tpms\download.h"
using namespace std;
#include <cstdlib>


// CStartPage dialog
#define MAX_BUFLEN 1000

IMPLEMENT_DYNCREATE(CStartPage, CMultiPageDHtmlDialog)

CStartPage::CStartPage(CWnd* pParent /*=NULL*/)
	: CMultiPageDHtmlDialog(CStartPage::IDD, CStartPage::IDH, pParent)
	, m_pParent(pParent)
{
	Create(IDD, pParent);
}

CStartPage::~CStartPage()
{
}

void CStartPage::DoDataExchange(CDataExchange* pDX)
{
	CMultiPageDHtmlDialog::DoDataExchange(pDX);
	DDX_DHtml_ElementInnerText(pDX, _T("currDir"), m_strCurrDir);
	DDX_DHtml_ElementInnerText(pDX, _T("instructions"), m_strInstruct);
	DDX_DHtml_ElementInnerText(pDX, _T("productkey"), m_strProductKey);
	DDX_DHtml_ElementInnerText(pDX, _T("accesscode"), m_strAccessCode);
}

BOOL CStartPage::OnInitDialog()
{
	SetHostFlags(DOCHOSTUIFLAG_NO3DBORDER);
	CMultiPageDHtmlDialog::OnInitDialog();
	LoadFromResource(IDH_HTML_STARTPAGE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

BEGIN_MESSAGE_MAP(CStartPage, CMultiPageDHtmlDialog)
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
END_MESSAGE_MAP()

BEGIN_DHTML_URL_EVENT_MAP(CStartPage)

   BEGIN_EMBED_DHTML_EVENT_MAP(CStartPage, Page1)
	DHTML_EVENT_ONCLICK(_T("browse"), OnBrowse)
    DHTML_EVENT_ONCLICK(_T("productRegistration"), OnClickRegistration)
   	DHTML_EVENT_ONCLICK(_T("whatsnew"),  OnClickWhatsnew)
 	DHTML_EVENT_ONCLICK(_T("userlinks"),  OnClickUserlinks)
	DHTML_EVENT_ONCLICK(_T("next"), OnPage1Next)
    DHTML_EVENT_ONCLICK(_T("newfile"), OnNewFile)
    DHTML_EVENT_ONCLICK(_T("homepage"), OnClickHomePage)
//
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("hotElement"),  OnMouseOverElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOUT, _T("hotElement"),  OnMouseOutElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("folder"),  OnMouseOverElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOUT, _T("folder"),  OnMouseOutElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("file"),  OnMouseOverElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOUT, _T("file"),  OnMouseOutElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("folder"),  OnClickFolder)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONCLICK, _T("file"),  OnClickFile)
  END_EMBED_DHTML_EVENT_MAP()

   BEGIN_EMBED_DHTML_EVENT_MAP(CStartPage, Page3)
    DHTML_EVENT_ONCLICK(_T("Back"), OnPage3Back)
	DHTML_EVENT_ONCLICK(_T("downloaduser"), OnDownLoad)
	DHTML_EVENT_ONCLICK(_T("contactUs"), OnClickContactUs)
	DHTML_EVENT_ONCLICK(_T("e-mailaddress"),  OnClickEmailAdd)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("e-mailaddress"),  OnMouseOverElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOUT, _T("e-mailaddress"),  OnMouseOutElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOVER, _T("hotElement"),  OnMouseOverElement)
	DHTML_EVENT_CLASS(DISPID_HTMLELEMENTEVENTS_ONMOUSEOUT, _T("hotElement"),  OnMouseOutElement)
   END_EMBED_DHTML_EVENT_MAP()

   BEGIN_EMBED_DHTML_EVENT_MAP(CStartPage, Page2)
      DHTML_EVENT_ONCLICK(_T("Back"), OnPage3Back)
       DHTML_EVENT_ONCLICK(_T("Next"), OnPage2Next)
END_EMBED_DHTML_EVENT_MAP()

   BEGIN_URL_ENTRIES(CStartPage)
      URL_EVENT_ENTRY(CStartPage, _T("211"), Page1)
      URL_EVENT_ENTRY(CStartPage, _T("212"), Page2)
      URL_EVENT_ENTRY(CStartPage, _T("213"), Page3)
   //   URL_EVENT_ENTRY(CStartPage, _T("212"), Page2)
      // Note: IDR_PAGE1 = 144, IDR_PAGE2 = 145, IDR_PAGE3 = 146
   END_URL_ENTRIES()

END_DHTML_URL_EVENT_MAP(CStartPage)


// CStartPage message handlers


HRESULT CStartPage::OnNewFile(IHTMLElement *pElement)
{
//	SendMessage(ID_FILE_NEW);
	return S_OK;
}

HRESULT CStartPage::OnPage1Next(IHTMLElement *pElement)
{
//	RegistrationPage.htm";
   LoadFromResource(IDH_HTML_USERLIST);
   return S_OK;
}

HRESULT CStartPage::OnPage2Next(IHTMLElement *pElement)
{
    LoadFromResource(IDH_HTML_USERDOWNLOAD);
  return S_OK;
}

HRESULT CStartPage::OnPage2Back(IHTMLElement *pElement)
{
   LoadFromResource(IDH_HTML_STARTPAGE);
   return S_OK;
}

HRESULT CStartPage::OnPage3Back(IHTMLElement *pElement)
{
   LoadFromResource(IDH_HTML_USERLIST);
   return S_OK;
}
void CStartPage::OnDocumentComplete(LPDISPATCH pDisp, LPCTSTR szUrl)
{
	CMultiPageDHtmlDialog::OnDocumentComplete(pDisp, szUrl);
	CString sUrl = szUrl;
	sUrl = sUrl.Right(3);
	if(sUrl.Find(_T("211")) == 0)
        Refresh();
	else if(sUrl.Find(_T("212")) == 0)
		//GetUsers();
		return;
	else if(sUrl.Find(_T("213")) == 0)
		GetUsers();
		return;

		

	// TODO: Add your specialized code here and/or call the base class
}
/*// This function displays the download progress as a percentage
void showprogress(unsigned long total, unsigned long part)
{
    int val = (int) ((double)part / total * 100);
    printf("progress: %i%%\n", val);
}
*/
void CStartPage::Refresh(void)
{
	CTempBuffer<TCHAR, MAX_PATH> strBuffer(MAX_PATH);
	strBuffer[0] = _T('\0');
	DWORD length = GetCurrentDirectory(MAX_PATH, strBuffer);

	if (length > MAX_PATH)
	{
		// We need to reallocate the string => MAX_PATH wasn't space enough.
		strBuffer.Reallocate(length);
		strBuffer[0] = _T('\0');
		GetCurrentDirectory(length, strBuffer);
	}

	m_strCurrDir = strBuffer;
	UpdateData(FALSE);

	CString strTable;
	strTable = _T("<TABLE border=1 cols=4 width=100%>\n")
		_T("<THEAD><TR><TD width=20>&nbsp;</TD><TD>File Name</TD><TD>Size</TD><TD>Modified</TD></TR></THEAD>");


	// recreate the filelist table
	CComPtr<IHTMLElement> spfileList;
	GetElementInterface(_T("fileList"), IID_IHTMLElement, (void **) &spfileList);
	
	if (spfileList == NULL)
		return;

	CString strFilter = m_strCurrDir + _T("\\*.*");
	WIN32_FIND_DATA finddata;
	HANDLE hFind = FindFirstFile(strFilter, &finddata);
	if (hFind==INVALID_HANDLE_VALUE)
		return;
	CWaitCursor cur;
	CString str, strDate;

	do
	{

		CTime t(finddata.ftLastWriteTime);
		strDate = t.Format(_T("%A, %B %d, %Y"));
		
		str.Format(_T("<TR><TD width=20><IMG src=%s.gif></TD><TD><SPAN class=%s>%s</SPAN></TD><TD>%lu</TD><TD>%s</TD></TR>"),
			((finddata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? _T("folder") : _T("file")),
			((finddata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? _T("folder") : _T("file")),
			finddata.cFileName, finddata.nFileSizeLow, (LPCTSTR) strDate);
		strTable += str;
	} while (FindNextFile(hFind, &finddata));
	strTable += _T("</TABLE>");
	FindClose(hFind);
	CComBSTR bstrTable = strTable;
	spfileList->put_innerHTML(bstrTable);
}

// User link table
void CStartPage::GetUsers(void)
{
	CString strTable;

	strTable = _T("<BR> <TABLE border=1 cols=6 align=\"left\" style=\"WIDTH: 100%; HEIGHT: 34px\">\n")
		_T("<THEAD><TR bgColor=\"blue\"><TD>SNo</TD><TD>Name</TD><TD>E-mail Add</TD><TD>Contact Add</TD><TD>Telephone Number</TD><TD>Postal Add</TD></TR></THEAD>");


	// recreate the filelist table
	CComPtr<IHTMLElement> spusersList;
	GetElementInterface(_T("usersList"), IID_IHTMLElement, (void **) &spusersList);
	
	if (spusersList == NULL)
		return;

	CString str;
	CString sNo, uName, uTel, Email, uContact, Padd, uPsw, rDate;
	int m, r = 0;
	CString fpath, fileName;


	CString url = _T("http://www.isurvey.com.ng/assets/_core/doc/ClientList.txt");
	bool reload = false;
	CDownload dl;
	dl.update = true;
		fileName.LoadString(IDS_USERFILE);
	if(!dl.download(fileName, url, reload))
		AfxMessageBox(_T("Download Not Complete\nWill use resident data"));
//	int ll = GetCurrentDirectory(MAX_PATH, fpath.GetBuffer());
	int ll = dl.GetCurDir(fpath);
	fpath = fpath+("/")+fileName;
//	AfxMessageBox(fpath);

	CString userDetails = _T("");
	if ((fopen_s(&m_pStream, (const char *)fpath.GetBuffer(), "r")) != NULL) 
	{
		int ret = fpath.LoadString(CG_IDS_FILE_ABSENT);
		return;
	} 
	else
	{
		bool stop = true;
		CStringArray strArray; 
		strArray.SetSize(8);
		while(stop)
		{
			for(int i = 0; i < 7; i++)
			{
				stop = GetNextString(userDetails);
				userDetails.Remove('*');
				strArray[i] = userDetails;
			}

		sNo =   strArray[0];
		uName = strArray[1];
		Email = strArray[2];
		uContact = strArray[3];
		uTel =  strArray[4];
		Padd  = strArray[5];
	//	rDate = strArray[6];
		uPsw = strArray[6];

		m = (int)fmod(float(r), float(2));
		r++; 
		if(!m)
			{
             str.Format(_T("<TR bgColor=\"white\"><TD>%s</TD><TD>%s</TD><TD><SPAN class=%s>%s</SPAN></TD><TD>%s</TD><TD>%s</TD><TD>%s</TD>"),
				sNo, uName, _T("e-mailaddress"), Email, uContact, uTel, Padd);
			}
		else
			{//<TD>%s</TD>
             str.Format(_T("<TR bgColor=\"lightblue\"><TD>%s</TD><TD>%s</TD><TD><SPAN class=%s>%s</SPAN></TD><TD>%s</TD><TD>%s</TD><TD>%s</TD>"),
				sNo, uName, _T("e-mailaddress"), Email, uContact, uTel, Padd);
			}
	
			strTable += str;
		} 
	}
	strTable += _T("</TABLE>");
	BSTR bstrTable = strTable.AllocSysString();
	spusersList->put_innerHTML(bstrTable);
	SysFreeString(bstrTable);
	}

//}

bool CStartPage::GetNextString(CString& strNext)
{
	LPTSTR lpsz = strNext.GetBuffer(MAX_BUFLEN);

	// This routine identifies the next string that needs to be
	// read from the tips file
	BOOL bStop = FALSE;
	while (!bStop) 
	{
		if (_fgetts(lpsz, MAX_BUFLEN, m_pStream) == NULL) 
		{
			// We have either reached EOF or enocuntered some problem
			// In both cases reset the pointer to the beginning of the file
			// This behavior is same as VC++ Tips file
			//if (fseek(m_pStream, 0, SEEK_SET) != 0) 
			//	AfxMessageBox(CG_IDP_FILE_CORRUPT);
			return false;
		} 
		else 
		{
			if (*lpsz != ' ' && *lpsz != '\t' && 
				*lpsz != '\n' && *lpsz != ';') 
			{
				// There should be no space at the beginning of the tip
				// This behavior is same as VC++ Tips file
				// Comment lines are ignored and they start with a semicolon
				bStop = true;
			}
		}
	}
	strNext.ReleaseBuffer();
	return true;
}

HRESULT CStartPage::OnBrowse(IHTMLElement* /*phtmlElement*/)
{
	BROWSEINFO bi;
	TCHAR szDisplayName[MAX_PATH];
	memset(&bi, 0x00, sizeof(bi));
	bi.hwndOwner = m_hWnd;
	bi.pszDisplayName = szDisplayName;
	bi.ulFlags = BIF_RETURNONLYFSDIRS;
	LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
	if (pidl)
	{
		SHGetPathFromIDList(pidl, szDisplayName);
		SetCurrentDirectory(szDisplayName);
		Refresh();

		// free the pidl
		CComPtr<IMalloc> spSHMalloc;
		SHGetMalloc(&spSHMalloc);
		if (spSHMalloc != NULL)
			spSHMalloc->Free(pidl);
	}

	return S_OK;
}

HRESULT CStartPage::OnMouseOverElement(IHTMLElement *phtmlElement)
{
	IHTMLStyle *phtmlStyle;
	phtmlElement->get_style(&phtmlStyle);
	if (phtmlStyle)
	{
		VARIANT varColor;
		varColor.vt = VT_I4;
		varColor.lVal = 0xff0000;
		phtmlStyle->put_textDecorationUnderline(VARIANT_TRUE);
		phtmlStyle->put_color(varColor);
		phtmlStyle->put_cursor(L"hand");
		phtmlStyle->Release();
	}
	m_spCurrElement = phtmlElement;
	return S_OK;
}

HRESULT CStartPage::OnMouseOutElement(IHTMLElement *phtmlElement)
{
	IHTMLStyle *phtmlStyle;
	phtmlElement->get_style(&phtmlStyle);
	if (phtmlStyle)
	{
		VARIANT varColor;
		varColor.vt = VT_I4;
		varColor.lVal = 0x000000;
		phtmlStyle->put_textDecorationUnderline(VARIANT_FALSE);
		phtmlStyle->put_color(varColor);
		phtmlStyle->Release();
	}
	m_spCurrElement = NULL;
	return S_OK;
}

HRESULT CStartPage::OnClickFolder(IHTMLElement *phtmlElement)
{
	CComBSTR bstr;
	phtmlElement->get_innerText(&bstr);
	if (bstr)
	{
		CString strNewDir;
		strNewDir = m_strCurrDir + _T("\\") + CString(bstr);
		SetCurrentDirectory(strNewDir);
		Refresh();
	}
	return S_OK;
}

HRESULT CStartPage::OnClickFile(IHTMLElement *phtmlElement)
{
	CComBSTR bstr;
	phtmlElement->get_innerText(&bstr);
	if (bstr)
	{
		CString strFullPath;
		strFullPath = m_strCurrDir + _T("\\") + CString(bstr);
		ShellExecute(NULL, NULL, strFullPath, NULL, NULL, SW_SHOWNORMAL);
	}
	return S_OK;
}

HRESULT CStartPage::OnClickEmailAdd(IHTMLElement *phtmlElement)
{
	return S_OK;
}

HRESULT CStartPage::OnDownLoad(IHTMLElement *phtmlElement)
{
/*
An Internet File Donloader
Can download (large) files from internet and resume the download after an
interuption

Based on an example from the book "The Art of C++" by Herbert Schildt

Jos de Jong, sept 2007
c++ program

*/

    CString url = _T("http://isurvey.com.ng/assets/_core/doc/ClientList.txt");
    bool reload = false;
	CDownload dl;
	dl.update = true;
	CString fileName; fileName.LoadString(IDS_USERFILE);

    try
    {
        if(!dl.download(fileName, url, reload))
		AfxMessageBox(_T("Download Not Complete\nWill use resident data"));
    }
  //  catch(CMemoryException *e)
    catch(CFileException *e)
    {
       // Don't forget to free the exception
		AfxMessageBox(e->m_cause);
			e->Delete();
    //   printf("%s\n", exc.geterr());
    //    printf("Download interrupted\n");
    }

    system("PAUSE");
    return EXIT_SUCCESS;

/*
	UpdateData();//get productCode string
	CString pstrServer, userFileName;
	pstrServer.LoadString(IDS_SERVER);
	userFileName.LoadString(IDS_USERFILE);
	DWORD dwAccess = GENERIC_READ, dwFlags = FTP_TRANSFER_TYPE_ASCII, dwContent=1;
	CFtpConnection *pConn = NULL;
	CInternetSession m_iSession;
	try
	{
		pConn = m_iSession.GetFtpConnection(_T("ftp.isurvey.com.ng"),_T("isurveyc"),_T("55aJUnan2"),INTERNET_INVALID_PORT_NUMBER,TRUE);
		if(pConn == NULL)
			return 0;
//		sTemp = sFileName.Right(sFileName.GetLength() - sFileName.ReverseFind('\\') - 1);
		CInternetFile* iFile = pFtpCon->OpenFile(userFileName, dwAccess, dwFlags, dwContent);
		bRet = pConn->PutFile(sFileName,_T("./wwwroot/assets/core/doc/") + sTemp);

		char* filebuf = m_strProductKey.GetBuffer();
		int index;
		while(iFile->Read(filebuf, 296 ))
		{
			index = m_strProductKey.Find(m_strAccessCode);
			if(index =! -1)
			{
				m_strProductKey = m_strProductKey.Right(40);
				break;
			}
	
		UpdateData(FALSE);
		}
		m_strProductKey.ReleaseBuffer( );
		}
		catch (CInternetException * pEx)
	{
      TCHAR sz[1024];
	  CString strError;
      pEx->GetErrorMessage(sz, 1024);
	  strError.Format("%s %s","ERROR!", sz);
      AfxMessageBox(strError);
      pEx->Delete();
   }
		pConn->Close();
		m_iSession->Close();	
*/	
	return S_OK;
}

HRESULT CStartPage::OnClickRegistration(IHTMLElement *phtmlElement)
{
    LoadFromResource(IDH_HTML_REGISTER);// 
//	return S_OK;
/*
	STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
    ZeroMemory( &pi, sizeof(pi) );
	

    // Start the child process. 
	if( !CreateProcess( _T("TopoAccess.exe"),   // No module name (use command line)
        NULL,        // Command line
        NULL,           // Process handle not inheritable
        NULL,           // Thread handle not inheritable
        FALSE,          // Set handle inheritance to FALSE
        0,              // No creation flags
        NULL,           // Use parent's environment block
        NULL,           // Use parent's starting directory 
        &si,            // Pointer to STARTUPINFO structure
        &pi )           // Pointer to PROCESS_INFORMATION structure
    ) 
    {
		CString msg;msg.Format(_T("CreateProcess failed (%d)\n"), GetLastError());
        AfxMessageBox( msg  );
        return S_FALSE;
    }

    // Wait until child process exits.
    WaitForSingleObject( pi.hProcess, INFINITE );

    // Close process and thread handles. 
    CloseHandle( pi.hProcess );
    CloseHandle( pi.hThread );

	*/
	return S_OK;
	}
HRESULT CStartPage::OnClickWhatsnew(IHTMLElement *phtmlElement)
{
	CString s;
	int ret = s.LoadString(IDS_WHATSNEW);
	Navigate(s);//topoplan what'snew page
//   LoadFromResource(IDH_HTML_STARTPAGE3);
	return S_OK;
}
HRESULT CStartPage::OnClickUserlinks(IHTMLElement *phtmlElement)
{
	CString s;
	int ret = s.LoadString(IDS_USERLIST);
	Navigate(s);//topoplan user page
   // LoadFromResource(IDH_HTML_STARTPAGE3);
	return S_OK;
}
HRESULT CStartPage::OnClickContactUs(IHTMLElement *phtmlElement)
{
    LoadFromResource(IDH_HTML_COYINFO);
//	CString s;
//	int ret = s.LoadString(IDS_CONTACTUS);
//	Navigate(s);//topoplan contact page
	return S_OK;
}
HRESULT CStartPage::OnClickHomePage(IHTMLElement *phtmlElement)
  {
	CString s;
	int ret = s.LoadString(IDS_KIC_HOME_PAGE);
//	Navigate(s);//topoplan contact page
	return S_OK;
  }

void CStartPage::OnContextExit() 
{
	// TODO: Add your command handler code here
	EndDialog(IDOK);
}




