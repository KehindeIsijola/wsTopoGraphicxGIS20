#include "stdafx.h"
#include <UrlMon.h>
#include "resource.h"
#include "..\TopoGraphicxGIS.h"
//#include "tpms.h"
#include "Download.h"

// A file download subsystem
/**
Download a file

Pass the URL of the file to url

To specify an update function that is called after each buffer is read, pass a
pointer to that function as the third parameter. If no update function is
desired, then let the third parameter default to null.
*/
bool CDownload::download(CString fileName, CString url, bool reload)// void (*showprogress)(unsigned long, unsigned long))
{
 // Download The File
	USES_CONVERSION;
	CString fileDir, filepath = _T("");
	GetCurDir(fileDir);
	filepath = fileDir+("/")+fileName;
//	AfxMessageBox(filepath);
	int result =  URLDownloadToFile(0, url, filepath, 0, 0);
	switch(result)
	{
		case INET_E_INVALID_URL:       //(0x800C0002L)      
		case INET_E_NO_SESSION:            //(0x800C0003L)      
		case INET_E_CANNOT_CONNECT:            //(0x800C0004L)      
		case INET_E_RESOURCE_NOT_FOUND:            //(0x800C0005L)      
		case INET_E_OBJECT_NOT_FOUND:            //(0x800C0006L)      
		case INET_E_DATA_NOT_AVAILABLE:            //(0x800C0007L)      
		case INET_E_DOWNLOAD_FAILURE:            //(0x800C0008L)      
		case INET_E_AUTHENTICATION_REQUIRED:            //(0x800C0009L)      
		case INET_E_NO_VALID_MEDIA:            //(0x800C000AL)      
		case INET_E_CONNECTION_TIMEOUT:            //(0x800C000BL)      
		case INET_E_INVALID_REQUEST:            //(0x800C000CL)      
		case INET_E_UNKNOWN_PROTOCOL:            //(0x800C000DL)      
        case INET_E_SECURITY_PROBLEM:            //(0x800C000EL)      
        case INET_E_CANNOT_LOAD_DATA:            //(0x800C000FL)      
        case INET_E_CANNOT_INSTANTIATE_OBJECT:            //(0x800C0010L)      
        case INET_E_INVALID_CERTIFICATE:            //(0x800C0019L)      
        case INET_E_REDIRECT_FAILED:            //(0x800C0014L)      
        case INET_E_REDIRECT_TO_DIR:            //(0x800C0015L)      
        case INET_E_CANNOT_LOCK_REQUEST:            //(0x800C0016L)      
        case INET_E_USE_EXTEND_BINDING:            //(0x800C0017L)      
        case INET_E_TERMINATED_BIND:            //(0x800C0018L)      
        case INET_E_RESERVED_1:            //(0x800C001AL)      
        case INET_E_BLOCKED_REDIRECT_XSECURITYID:            //(0x800C001BL)      
        case INET_E_DOMINJECTIONVALIDATION:            //(0x800C001CL)      
 //       case INET_E_ERROR_FIRST:            //(0x800C0002L)      
        case INET_E_CODE_DOWNLOAD_DECLINED:            //(0x800C0100L)      
        case INET_E_RESULT_DISPATCHED:            //(0x800C0200L)      
        case INET_E_CANNOT_REPLACE_SFP_FILE:            //(0x800C0300L)      
        #if (_WIN32_IE >= _WIN32_IE_IE60SP2)
        case INET_E_CODE_INSTALL_SUPPRESSED:            //(0x800C0400L)      
        #endif //(_WIN32_IE >= _WIN32_IE_IE60SP2)
        case INET_E_CODE_INSTALL_BLOCKED_BY_HASH_POLICY:            //(0x800C0500L)      
        case INET_E_DOWNLOAD_BLOCKED_BY_INPRIVATE:            //(0x800C0501L)      
        case INET_E_CODE_INSTALL_BLOCKED_IMMERSIVE:            //(0x800C0502L)      
        case INET_E_FORBIDFRAMING:            //(0x800C0503L)      
        case INET_E_CODE_INSTALL_BLOCKED_ARM:            //(0x800C0504L)      
		case INET_E_BLOCKED_PLUGGABLE_PROTOCOL:            //(0x800C0505L)      
//		case INET_E_ERROR_LAST:                
//		case INET_E_BLOCKED_PLUGGABLE_PROTOCOL:
			return false;
		default:
			return true;
	}
/*
HRESULT URLDownloadToFile(
  LPUNKNOWN pCaller,
  LPCTSTR szURL,
  LPCTSTR szFileName,
  _Reserved_  DWORD dwReserved,
  LPBINDSTATUSCALLBACK lpfnCB
);

Parameters
pCaller
A pointer to the controlling IUnknown interface of the calling ActiveX component, if the caller is an ActiveX component. 
If the calling application is not an ActiveX component, this value can be set to NULL. Otherwise, the caller is a COM object 
that is contained in another component, such as an ActiveX control in the context of an HTML page. This parameter represents 
the outermost IUnknown of the calling component. The function attempts the download in the context of the ActiveX client 
framework, and allows the caller container to receive callbacks on the progress of the download.
szURL
A pointer to a string value that contains the URL to download. Cannot be set to NULL. If the URL is invalid, INET_E_DOWNLOAD_FAILURE is returned.
szFileName
A pointer to a string value containing the name or full path of the file to create for the download. If szFileName includes a path, the target 
directory must already exist.
dwReserved
Reserved. Must be set to 0.
lpfnCB
A pointer to the IBindStatusCallback interface of the caller. By using IBindStatusCallback::OnProgress, a caller can receive download status. 
URLDownloadToFile calls the IBindStatusCallback::OnProgress and IBindStatusCallback::OnDataAvailable methods as data is received. 
The download operation can be canceled by returning E_ABORT from any callback. This parameter can be set to NULL if status is not required.
Return value
This function can return one of these values.
Return code	Description
S_OK
The download started successfully.
E_OUTOFMEMORY
The buffer length is invalid, or there is insufficient memory to complete the operation.
INET_E_DOWNLOAD_FAILURE
The specified resource or callback interface was invalid.
 
Remarks
URLDownloadToFile binds to a host that supports IBindHost to perform the download. To do this, it first queries the controlling IUnknown 
passed as pCaller for IServiceProvider, then calls IServiceProvider::QueryService with SID_SBindHost. If pCaller does not support IServiceProvider, 
IOleObject or IObjectWithSite is used to query the object's host container. If no IBindHost interface is supported, or pCaller is NULL, 
URLDownloadToFile creates its own bind context to intercept download notifications.
URLDownloadToFile returns S_OK even if the file cannot be created and the download is canceled. If the szFileName parameter contains a file path, 
ensure that the destination directory exists before calling URLDownloadToFile. For best control over the download and its progress, an 
IBindStatusCallback interface is recommended.
Windows Internet Explorer 8. URLDownloadToFile does not support IBindStatusCallbackEx and cannot be used to download files over 4 gigabytes 
(GB) in size. Refer instead to IBindStatusCallbackEx::GetBindInfoEx for a code example.
Requirements
Minimum supported client
Windows XP
Minimum supported server
Windows 2000 Server
Product
Internet Explorer 3.0
Header
Urlmon.h
Library
Urlmon.lib
DLL
Urlmon.dll
Unicode and ANSI names
URLDownloadToFileW (Unicode) and URLDownloadToFileA (ANSI)




ofstream fout;              // output stream
    unsigned char buf[BUF_SIZE];// input buffer
    unsigned long numrcved;     // number of bytes read
    unsigned long filelen;      // length of the file on disk
    HINTERNET hIurl, hInet;     // internet handles
    unsigned long contentlen;   // length of content
    unsigned long len;          // length of contentlen
    unsigned long total = 0;    // running total of bytes received
    char header[80];            // holds Range header

    try
    {
        if(!ishttp(url))
            throw DLExc("Must be HTTP url");

      
  //      Open the file spcified by url.
  //      The open stream will be returned in fout. If reload is true, then any
  //      preexisting file will be truncated. The length of any preexisting file
  //      (after possible truncation) is returned.
    
        filelen = openfile(url, reload, fout);

        // See if internet connection is available
        if(InternetAttemptConnect(0) != ERROR_SUCCESS)
            throw DLExc("Can't connect");

        // Open internet connection
        hInet = InternetOpen(_T("downloader"), INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
        if(hInet == NULL)
            throw DLExc("Can't open connection");

        // Construct header requesting range of data
        sprintf(header, "Range:bytes=%d-", filelen);

        // Open the URL and request range
        //hIurl = InternetOpenUrl(hInet, url, header, -1, INTERNET_FLAG_NO_CACHE_WRITE, 0);
        hIurl = InternetOpenUrl(hInet, url, header, strlen(header), INTERNET_FLAG_NO_CACHE_WRITE, 0);
        if(hIurl == NULL)
            throw DLExc("Can't open url");

        // Confirm that HTTP/1.1 or greater is supported
        if(!httpverOK(hIurl))
            throw DLExc("HTTP/1.1 not supported");

        // Get content length
        len = sizeof contentlen;
        if(!HttpQueryInfo(hIurl, HTTP_QUERY_CONTENT_LENGTH | HTTP_QUERY_FLAG_NUMBER, &contentlen, &len, NULL))
            throw DLExc("File or content length not found");

        // If existing file (if any) is not complete, then finish downloading
        if(filelen != contentlen && contentlen)
        {
            do
            {
                // Read a buffer of info
                if(!InternetReadFile(hIurl, &buf, BUF_SIZE, &numrcved))
                    throw DLExc("Error occurred during download");

                // Write buffer to disk
                fout.write((const char *) buf, numrcved);
                if(!fout.good())
                    throw DLExc("Error writing file");

                // update running total
                total += numrcved;

                // Call update function, if specified
                if(update && numrcved > 0)
                    showprogress(contentlen + filelen, total + filelen);
            } while (numrcved > 0);
        }
        else
        {
            if(update)
                showprogress(filelen, filelen);
        }
    }
    catch (DLExc)
    {
        fout.close();
        InternetCloseHandle(hIurl);
        InternetCloseHandle(hInet);

        // rethrow the exception for use by the caller
        throw;
    }

    fout.close();
    InternetCloseHandle(hIurl);
    InternetCloseHandle(hInet);

 */   
	return result;

}
int CDownload::downloadByRecord(CString fileName, CString accessCode, CString userName)
	{

	CString pstrServer = _T("ftp.isurvey.com.ng"), ServerUserNAME = _T("isurveyc"), password = _T("55aJUnan2");
	CString FileName = fileName.Right(fileName.GetLength() - fileName.ReverseFind('\\') - 1);
	CString strFilePath = _T("./wwwroot/assets/core/doc/") + FileName;
	CString ProductKey;
	CString aCode, uName;
//	pstrServer.LoadString(IDS_SERVER);
//	FileName.LoadString(IDS_USERFILE);
	DWORD dwAccess = GENERIC_READ, dwFlags = FTP_TRANSFER_TYPE_ASCII, dwContent=1;
	CFtpConnection *pConn = NULL;
	CInternetSession m_iSession;
	pConn = m_iSession.GetFtpConnection(pstrServer, ServerUserNAME, password,INTERNET_INVALID_PORT_NUMBER,TRUE);
	if(pConn == NULL)
		return 0;
	if(accessCode.IsEmpty())
		return 1;
	if(userName.IsEmpty())
		return 1;
	bool buserName = false, baccessCode = false;
	try
	{
		CInternetFile* iFile = pConn->OpenFile(strFilePath, dwAccess, dwFlags, dwContent);
	//	int bRet = pConn->PutFile(FileName,_T("./wwwroot/assets/core/doc/") + sTemp);

		char* filebuf = (char*)ProductKey.GetBuffer();
		while(iFile->Read(filebuf, 260 ))
		{
			int pos = 0;
			aCode = ProductKey.Tokenize(_T(":"), pos);
			if(!baccessCode)
				while(aCode != _T(""))
				{
					aCode =  ProductKey.Tokenize(_T(":"), pos);
					baccessCode = aCode  == accessCode;
				}			
			uName = ProductKey.Tokenize(_T(":"), pos);
			if(!buserName)
				while(uName != _T(""))
				{
					uName =  ProductKey.Tokenize(_T(":"), pos);
					buserName = uName  == userName;
				}			

			if(buserName & baccessCode)
			{
					pConn->Close();
					m_iSession.Close();	
					ProductKey.ReleaseBuffer( );
					return 2;	
			}
		}
	}
	catch (CInternetException * pEx)
	{
      TCHAR sz[1024];
	  CString strError;
      pEx->GetErrorMessage(sz, 1024);
	  strError.Format(_T("%s %s"),_T("ERROR!"), sz);
      AfxMessageBox(strError);
      pEx->Delete();
   }
	ProductKey.ReleaseBuffer( );
	pConn->Close();
	m_iSession.Close();	
	return 1;
}

int CDownload::GetCurDir(CString& filepath)
{
	LPTSTR lpsz = filepath.GetBuffer(MAX_PATH);
	int ll = GetCurrentDirectory(MAX_PATH, lpsz);
	filepath.ReleaseBuffer();
	return filepath.GetLength();
}


// Return true if HTTP version of 1.1 or greater
bool CDownload::httpverOK(HINTERNET hIurl)
{
    char str[80];
    unsigned long len = 79;

    if(!HttpQueryInfo(hIurl, HTTP_QUERY_VERSION, &str, &len, NULL))
        return false;

    // First, check major version number
    char *p = strchr(str, '/');
    p++;
    if(*p == '0')
        return false;       // can't use HTTP 0.x

    // Now, find start of minor HTTP version number
    p = strchr(str, '.');
    p++;

    // convert to int
    int minorVerNum = atoi(p);

    if(minorVerNum > 0)
        return true;

    return false;
}

// Extract the filename from the URL.
// Return false if the filename cannot be found
bool CDownload::getfname(char *url, char *fname)
{
    // Find last slash /
    char *p = strrchr(url, '/');

    // Copy filename afther the last slash
    if(p && (strlen(p) < MAX_FILENAME_SIZE))
    {
        p++;
        strcpy(fname, p);
        return true;
    }
    else
    {
        return false;
    }
}

/*
Open the output file, initialize the output stream, and return the file's
length. If reload is true, first truncate any preexisting file
*/
unsigned long CDownload::openfile(char *url, bool reload, ofstream &fout)
{
    char fname[MAX_FILENAME_SIZE];

    if(!getfname(url, fname))
        throw DLExc("File name error");

    if(!reload)
        fout.open(fname, ios::binary | ios::out | ios::app | ios::ate);
    else
        fout.open(fname, ios::binary | ios::out | ios::trunc);

    if(!fout)
        throw DLExc("Can't open output file");

    // get current file length
    return fout.tellp();
}

// Confirm that the URL specifies HTTP
bool CDownload::ishttp(char *url)
{
    char str[5] = "";

    // get the first four characters from the URL
    strncpy(str, url, 4);

    // convert to lowercase
    for(char *p = str; *p; p++)
        *p = tolower(*p);

    return !strcmp("http", str);
}

// This function displays the download progress as a percentage  

  
