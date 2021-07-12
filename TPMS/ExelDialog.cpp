// ExelDialog.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "ExelDialog.h"
#include "afxdialogex.h"
#include <ole2.h> // OLE2 Definitions

// CExelDialog dialog
// excel elements as file scope variables
	   IDispatch *pXlApp;
	   IDispatch *pXlBooks;
	   IDispatch *pXlBook;
	   IDispatch *pXlSheet;
	   IDispatch *pXlRange;
	   VARIANT arr;

IMPLEMENT_DYNAMIC(CExelDialog, CDialogEx)

CExelDialog::CExelDialog(CWnd* pParent /*=NULL*/)
	: CDialogEx(CExelDialog::IDD, pParent)
{

	Create(IDD, pParent);

}

CExelDialog::~CExelDialog()
{
}

void CExelDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CExelDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_CLOSEEXCEL, OnClickedCloseExcel)
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CExelDialog::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

void CExelDialog::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialog::PostNcDestroy();
}
void CExelDialog::OnClickedCloseExcel()
{
	QuitExcel();
}
// CExelDialog message handlers
	// AutoWrap() - Automation helper function...
	HRESULT AutoWrap(int autoType, VARIANT *pvResult, IDispatch *pDisp, LPOLESTR ptName, int cArgs...) {
	    // Begin variable-argument list...
	    va_list marker;
	    va_start(marker, cArgs);
	
	    if(!pDisp) {
	        MessageBox(NULL, _T("NULL IDispatch passed to AutoWrap()"), _T("Error"), 0x10010);
	        _exit(0);
	    }
	
	    // Variables used...
	    DISPPARAMS dp = { NULL, NULL, 0, 0 };
	    DISPID dispidNamed = DISPID_PROPERTYPUT;
	    DISPID dispID;
	    HRESULT hr;
	    char buf[200];
	    char szName[200];
	
	    
	    // Convert down to ANSI
	    WideCharToMultiByte(CP_ACP, 0, ptName, -1, szName, 256, NULL, NULL);
	    
	    // Get DISPID for name passed...
	    hr = pDisp->GetIDsOfNames(IID_NULL, &ptName, 1, LOCALE_USER_DEFAULT, &dispID);
	    if(FAILED(hr)) {
	        sprintf_s(buf, "IDispatch::GetIDsOfNames(\"%s\") failed w/err 0x%08lx", szName, hr);
		USES_CONVERSION;
		LPSTR psz = (LPSTR)(LPCSTR)buf;
		LPTSTR lpSTR= A2T(psz);
	        MessageBox(NULL, lpSTR, CA2T("AutoWrap()"), 0x10010);
	        _exit(0);
	        return hr;
	    }
	    
	    // Allocate memory for arguments...
	    VARIANT *pArgs = new VARIANT[cArgs+1];
	    // Extract arguments...
	    for(int i=0; i<cArgs; i++) {
	        pArgs[i] = va_arg(marker, VARIANT);
	    }
	    
	    // Build DISPPARAMS
	    dp.cArgs = cArgs;
	    dp.rgvarg = pArgs;
	    
	    // Handle special-case for property-puts!
	    if(autoType & DISPATCH_PROPERTYPUT) {
	        dp.cNamedArgs = 1;
	        dp.rgdispidNamedArgs = &dispidNamed;
	    }
	    
	    // Make the call!
	    hr = pDisp->Invoke(dispID, IID_NULL, LOCALE_SYSTEM_DEFAULT, autoType, &dp, pvResult, NULL, NULL);
	    if(FAILED(hr)) {
	        sprintf_s(buf, "IDispatch::Invoke(\"%s\"=%08lx) failed w/err 0x%08lx", szName, dispID, hr);
		USES_CONVERSION;
		LPSTR psz = (LPSTR)(LPCSTR)buf;
		LPTSTR lpSTR= A2T(psz);
	        MessageBox(NULL, lpSTR, CA2T("AutoWrap()"), 0x10010);
	        _exit(0);
	        return hr;
	    }
	    // End variable-argument section...
	    va_end(marker);
	    
	    delete [] pArgs;
	    
	    return hr;
	}


int  CExelDialog::RunExcel(CMSFlexGrid* exTable, CWordArray selectedColumns, int travTable)
	{
		if(!exTable)
		{
			MessageBox(_T("First open document and populate your data table"), _T("Undefined data table"));
		return 0;
			}

	   // Initialize COM for this thread...
   CoInitialize(NULL);

   // Get CLSID for our server...
   CLSID clsid;
   HRESULT hr = CLSIDFromProgID(L"Excel.Application", &clsid);

   if(FAILED(hr)) {

	      ::MessageBox(NULL, _T("CLSIDFromProgID() failed"), _T("Error"), 0x10010);
	      return -1;
	   }
	
	   // Start server and get IDispatch...
//	   IDispatch *pXlApp;
	   hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, IID_IDispatch, (void **)&pXlApp);
	   if(FAILED(hr)) {
	      ::MessageBox(NULL, _T("Excel not registered properly"), _T("Error"), 0x10010);
	      return -2;
	   }
	
	   // Make it visible (i.e. app.visible = 1)
	   {
	
	      VARIANT x;

	      x.vt = VT_I4;
	      x.lVal = 1;
	      AutoWrap(DISPATCH_PROPERTYPUT, NULL, pXlApp, L"Visible", 1, x);
	   }
	
	   // Get Workbooks collection
//	   IDispatch *pXlBooks;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrap(DISPATCH_PROPERTYGET, &result, pXlApp, L"Workbooks", 0);
	      pXlBooks = result.pdispVal;
	   }
	
	   // Call Workbooks.Add() to get a new workbook...
//	   IDispatch *pXlBook;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrap(DISPATCH_PROPERTYGET, &result, pXlBooks, L"Add", 0);
	      pXlBook = result.pdispVal;
	   }
	   	long rows = exTable->GetRows();
		long cols = 0;
	   if( (cols = (long)selectedColumns.GetSize()) != 0)
	   {
			   // Create a  safearray of variants...
//	   VARIANT arr;
		arr.vt = VT_ARRAY | VT_VARIANT;
		{
	      SAFEARRAYBOUND sab[2];
		  sab[0].lLbound = 1; sab[0].cElements = rows;
		  sab[1].lLbound = 1; sab[1].cElements = cols;
	      arr.parray = SafeArrayCreate(VT_VARIANT, 2, sab);
		}
	   // Fill safearray with some values...
		for(int i=0; i<rows; i++) {// Title headers first
		   for(int j=0; j<cols; j++) {
	         // Create entry value for (i,j)
	         VARIANT tmp;
			 tmp.vt = VT_BSTR;// will always come as string
			 tmp.bstrVal = exTable->GetTextMatrix(i, selectedColumns[j]).AllocSysString();
	         // Add to safearray...
	         long indices[] = {i+1,j+1};
	         SafeArrayPutElement(arr.parray, indices, (void *)&tmp);
	      }
		}
	}
	   else
	   {
		long cols = exTable->GetCols();
	
	   // Create a  safearray of variants...
//	   VARIANT arr;
		arr.vt = VT_ARRAY | VT_VARIANT;
		{
	      SAFEARRAYBOUND sab[2];
		  sab[0].lLbound = 1; sab[0].cElements = rows;
		  sab[1].lLbound = 1; sab[1].cElements = cols;
	      arr.parray = SafeArrayCreate(VT_VARIANT, 2, sab);
		}
	   // Fill safearray with some values...
		for(int i=0; i<rows; i++) {// Title headers first
		   for(int j=0; j<cols; j++) {
	         // Create entry value for (i,j)
	         VARIANT tmp;
			 tmp.vt = VT_BSTR;// will always come as string
			 tmp.bstrVal = exTable->GetTextMatrix(i, j).AllocSysString();
	         // Add to safearray...
	         long indices[] = {i+1,j+1};
	         SafeArrayPutElement(arr.parray, indices, (void *)&tmp);
	      }
		}
	   }
	   // Get ActiveSheet object
//	   IDispatch *pXlSheet;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrap(DISPATCH_PROPERTYGET, &result, pXlApp, L"ActiveSheet", 0);
	      pXlSheet = result.pdispVal;
	   }
	
	   // Get Range object for the Range A1:O15...
//	   IDispatch *pXlRange;
	   {
	      VARIANT parm;
	      parm.vt = VT_BSTR;
		  CString ps;
		  ps.Format(_T("%s%03d"), _T("A1:"),rows);
		  char c = 'A' + (int)cols - 1;
		  ps.Insert(3,c);
		  parm.bstrVal = ps.AllocSysString();
	
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrap(DISPATCH_PROPERTYGET, &result, pXlSheet, L"Range", 1, parm);
	      VariantClear(&parm);
	
	      pXlRange = result.pdispVal;
	   }
	
	   // Set range with our safearray...
	   AutoWrap(DISPATCH_PROPERTYPUT, NULL, pXlRange, L"Value", 1, arr);
	
	   // Wait for user...
	//   ::MessageBox(NULL, "All done.", "Notice", 0x10000);
	
	   // Set .Saved property of workbook to FALSE so we are prompted
	   // to save when we tell Excel to quit...
	   {
	      VARIANT x;
	      x.vt = VT_I4;
	      x.lVal = 0;
	      AutoWrap(DISPATCH_PROPERTYPUT, NULL, pXlBook, L"Saved", 1, x);
	   }
	
	   // Tell Excel to quit (i.e. App.Quit)
	   AutoWrap(DISPATCH_METHOD, NULL, pXlApp, L"Quit", 0);
	
	   // Release references...
	   pXlRange->Release();
	   pXlSheet->Release();
	   pXlBook->Release();
	   pXlBooks->Release();
	   pXlApp->Release();
	   VariantClear(&arr);
	
	   // Uninitialize COM for this thread...
	   CoUninitialize();

	   return 0;
	}

	void CExelDialog::QuitExcel()
	{
	/*		   // Tell Excel to quit (i.e. App.Quit)
	   AutoWrap(DISPATCH_METHOD, NULL, pXlApp, L"Quit", 0);
	
	   // Release references...
	   pXlRange->Release();
	   pXlSheet->Release();
	   pXlBook->Release();
	   pXlBooks->Release();
	   pXlApp->Release();
	   VariantClear(&arr);
	
	   // Uninitialize COM for this thread...
	CoUninitialize();
	DestroyWindow();
*/
	}



	void CExelDialog::OnBnClickedButtonHelp()
	{
		// TODO: Add your control notification handler code here
	}
