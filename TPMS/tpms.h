
#if !defined(AFX_TPMS_H_)
#define AFX_TPMS_H_

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

#include <afxtempl.h>

#include "..\TpSymbols.h"
#include "Resource.h"
#include "CellState.h"
#include "tablewidths.h"
#include "ugnconversions.h"
#include "dms.h"
#include "OutputSpecs.h"
#include "AngleFormats.h"
#include "point3d.h"
#include "TransPoint.h"
#include "msflexgrid.h"
#include "RegData.h"
#include "CreateDXF.h"
#include "utmzoning.h"
#include "ltmgrids.h"
#include "ntmgrid.h"
#include "AutoCadParms.h"
#include "PropValues.h"
#include "OneInput.h"



struct PROPDATA{   // prop data
   CString  Name;  
   CString Value;  
   CString Desc; 
   int PropType;  
   static int Index;
   static CString subject;
};

union EData{
	//union{
			LONGLONG ed : 64;
			struct {
				unsigned int  low : 16;
				unsigned int  high: 16;
				unsigned long res : 32;
			} DInteger;
			struct {
			unsigned short t0 : 1;    // 0..1  (1 bit)
			unsigned short t1 : 1;    // 0..1  (1 bit)
			unsigned short t2 : 1;    // 0..1  (1 bit)
			unsigned short t3 : 1;    // 0..1  (1 bit)
			unsigned short t4 : 1;    // 0..1  (1 bit)
			unsigned short t5 : 1;    // 0..1  (1 bit)
			unsigned short t6 : 1;    // 0..1  (1 bit)
			unsigned short t7 : 1;    // 0..1  (1 bit)
			unsigned short t8 : 1;    // 0..1  (1 bit)
			unsigned short t9 : 1;    // 0..1  (1 bit)
			unsigned short t10 : 1;    // 0..1  (1 bit)
			unsigned short t11 : 1;    // 0..1  (1 bit)
			unsigned short t12 : 1;    // 0..1  (1 bit)
			unsigned short t13 : 1;    // 0..1  (1 bit)
			unsigned short t14 : 1;    // 0..1  (1 bit)
			unsigned short t15 : 1;    // 0..1  (1 bit)
			unsigned long   sInt : 32;     // 0...31 (32 bits)
			} flags;
			struct {

				unsigned int  highword : 32;
				unsigned int  lowword : 32;
			} Aggregate;
			struct
				{
					unsigned long Field4 : 32;    // 32..63  (32 bits)
					unsigned int Field0 : 8;    // 0..7  (8 bits)
					unsigned int Field1 : 8;    // 8..15  (8 bits)
					unsigned int Field2 : 8;    // 16..23  (8 bits)
					unsigned int Field3 : 8;    // 24..31  (8 bits)

				} IPAdd;

};
	//layer definitions

extern "C" {
// initialise the DLL
// matrix operations - pointer type
AFX_EXT_API void WINAPI InitTpms();
AFX_EXT_API void WINAPI MATINV(CArray<double, double>& A);// inverse of matrix A
AFX_EXT_API void WINAPI pMATRANS(double* A,double* B,int I,int J);
AFX_EXT_API void WINAPI pMATM(double* A,double* B,double* C,int I,int J, int K);
AFX_EXT_API void WINAPI pMATM3(double* A,double* B,double* C,double* D,int M);
AFX_EXT_API void WINAPI MR1(double x, double* a);
AFX_EXT_API void WINAPI MR2(double x, double* a);
AFX_EXT_API void WINAPI MR3(double x, double* a);
AFX_EXT_API void WINAPI Q60ToHms(double time, CString& string, BOOL Angular = FALSE );// 
AFX_EXT_API double WINAPI TimeToHours( CString str , int& day);// 
AFX_EXT_API HGLOBAL WINAPI GetClipData(CString str);
AFX_EXT_API HGLOBAL WINAPI PasteFromClipBoard(CString& str);
AFX_EXT_API bool BitmapToClipboard(HBITMAP hBM, HWND hWnd);
AFX_EXT_API CStdioFile* WINAPI GetBlockFileName(UINT nOpenFlags );
AFX_EXT_API long WINAPI TWriteFile(CMSFlexGrid & table, CWordArray& rows, int dFormat, bool ttype = 0);
AFX_EXT_API long WINAPI PickPoint(CStdioFile* pFile, CMSFlexGrid& table, CString& bString, long headerRow, long pRow = -1);
AFX_EXT_API long WINAPI AddPointToRegister(CStdioFile* pFile, CMSFlexGrid& table, long HeaderRow = 0, long pRow = -1);
AFX_EXT_API long WINAPI GetHeaderCol(CMSFlexGrid* table, CString& header, long headerRow );
AFX_EXT_API long WINAPI GetRowCol(CMSFlexGrid& table, CString& FindString, long& row, long& col, BOOL Case = TRUE);
AFX_EXT_API void WINAPI FindAndReplace(CMSFlexGrid& table, CFindReplaceDialog* Frd, long& rowFind, BOOL flag);
AFX_EXT_API int WINAPI cInHd(CMSFlexGrid& table, long col = 0 );
AFX_EXT_API void WINAPI bparm(double& a0, double& a1, double& a2, double& a4, double& a6, double& a8, double w);
AFX_EXT_API double WINAPI batlen(double lat, double a, double f);
AFX_EXT_API void WINAPI Arabic2Romans(CString arabic, CString& romans);
AFX_EXT_API int WINAPI Romans2Arabic(CString romans);
AFX_EXT_API void WINAPI Arabic2Capital(int number, CString& Capital);
AFX_EXT_API void WINAPI Arabic2Small(int number, CString& Small);
AFX_EXT_API void PrintBitmap(LPCTSTR filename);
AFX_EXT_API void WINAPI DrawRow(CDC* pDC, CMSFlexGrid& table, int* ColsToPrint, long row);
AFX_EXT_API void WINAPI TablePrints(CMSFlexGrid& table, CDC* pDC, CPrintInfo* pInfo, int* ColsToPrint, CDocument* pDoc, CStringArray& sArray, BOOL adj);
AFX_EXT_API void WINAPI TablePrint(CMSFlexGrid& table, CDC* pDC, CPrintInfo* pInfo, int* ColsToPrint, CDocument* pDoc, CStringArray& sArray, BOOL adj);
AFX_EXT_API void WINAPI MoveTableItem(CMSFlexGrid& table, CWordArray& rows);
AFX_EXT_API void WINAPI PageHeader(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray);
AFX_EXT_API void WINAPI PageFooter(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray);
AFX_EXT_API void WINAPI Calculator(CString& s, CMSFlexGrid* table = NULL);
AFX_EXT_API void BeginPrinting(CDC* pDC, CPrintInfo* pInfo, CMSFlexGrid& table, LISTTYPES ListType = none);
AFX_EXT_API void TableColumnWidths(CMSFlexGrid& table, CStringArray& sArray, CWordArray& wArray);
AFX_EXT_API void SelectColumn(CMSFlexGrid& table, CWordArray& wArray);
AFX_EXT_API void MenuPopUp(CMenu& popup);
AFX_EXT_API void HeaderStrings(CStringArray& sArray, BOOL bHeader = TRUE);
AFX_EXT_API void Date2Str(CTime t, CString& s);
AFX_EXT_API void Str2Date(CString s, CTime& t);
AFX_EXT_API void WriteTable(CMSFlexGrid& table, long r, long c, CString s, BOOL editlock = FALSE, BOOL bFinal = FALSE);
AFX_EXT_API BOOL WINAPI WriteTableWO(CMSFlexGrid& table, CCellState* pObj, BOOL editlock = FALSE);
AFX_EXT_API void WriteCSV(CMSFlexGrid& grid, long FroRow, long ToRow, CWordArray& selectedColumns, long inc, bool all=true);
AFX_EXT_API BOOL CheckOpenPermission(CStringArray& nameList, BOOL OpenPermissio = FALSE);
AFX_EXT_API void SetDocaccess(CStringArray& nameList, BOOL& ViewLock, BOOL& PrintLock, BOOL& EditLock);
AFX_EXT_API void SendToDrawing(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType = 1, int dStart=1, bool dest=false);
AFX_EXT_API void SendToDrawingT(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType = 1, int dStart=1, bool dest=false);
AFX_EXT_API void SendToDrawingG(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType = 1, int dStart=1, bool dest=false);
AFX_EXT_API void SendToDrawingO(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType = 1, int dStart=1, bool dest=false);
AFX_EXT_API void SendToDrawingA(CMSFlexGrid& table, HWND hDrawing, CWnd* pWnd, int PlotType = 1, int dStart=1, bool dest=false);
AFX_EXT_API void SendToDatabase(CMSFlexGrid& table, HWND hDatabase, CWnd* pWnd);
AFX_EXT_API void ClickOn(CMSFlexGrid& table, int index, CComboBox& cb, HWND hWnd);
AFX_EXT_API void DisplayRect(CMSFlexGrid& table, CRect &rectData, HWND hWnd);
AFX_EXT_API void KillFocus(CMSFlexGrid& table, CComboBox& cb);
AFX_EXT_API int SelectedRows(CMSFlexGrid& table, CWordArray* rows);
AFX_EXT_API void SendToReportStr(CString& Text, HWND hReport , CWnd* pWnd, int nFormat = 1, BOOL bAppend = FALSE);
AFX_EXT_API void SendToReport(CMSFlexGrid& table, CWordArray& rows, CWordArray& cols, HWND hReport, CWnd* pWnd, int nFormat = 1, BOOL bAppend=FALSE);
AFX_EXT_API void GetContourPoints(CMSFlexGrid& table, int& sRow, int& cV, CPoint3d* point3d, int& nPoints);
AFX_EXT_API void GetTableCopy(CMSFlexGrid& tTable, CMSFlexGrid* sTable);
AFX_EXT_API long AddColumn(CMSFlexGrid& Table, long r=1);
AFX_EXT_API long AddRow(CMSFlexGrid& Table, long r=1);
AFX_EXT_API void GrowTable(CMSFlexGrid& tTable, CMSFlexGrid& sTable, BOOL trav=false);
AFX_EXT_API void ImportCSVToTable(CMSFlexGrid& grid, long FroRow, long ToRow, long inc, CStringArray& FirstHeaderRow, bool all = true);
AFX_EXT_API void ExportTableToCSV(CMSFlexGrid& Table, BOOL trav=false);
AFX_EXT_API void ExportTableToExcel(CWordArray& selectedColumns, CMSFlexGrid* exTable, long tStart=0, long iEnd=0);
AFX_EXT_API HRESULT AutoWrapper(int autoType, VARIANT *pvResult, IDispatch *pDisp, LPOLESTR ptName, int cArgs...);
AFX_EXT_API void InsertOneItem(CListCtrl* listObj, CStringArray& strArray);
AFX_EXT_API void SetColumns(CListCtrl* listObj, CStringArray& strArray);
AFX_EXT_API void PredictStub(CString str1, CString str2, CString& stub);
AFX_EXT_API double Area(CMSFlexGrid& grid, long FroRow, long ToRow, long ycol, long xcol);
AFX_EXT_API void AddRowNumber(CMSFlexGrid& grid, long col = 6);
AFX_EXT_API void RemoveRowNumber(CMSFlexGrid& grid, long col = 6);
AFX_EXT_API void GotoRowNumber(CMSFlexGrid& grid, long row);
AFX_EXT_API void SetProjectiongrid();
AFX_EXT_API void SetOutputFormats();
AFX_EXT_API double Str2Dbl(CString strInput);
AFX_EXT_API int Str2Int(CString strInput);
AFX_EXT_API double s2d(CString strInput);
AFX_EXT_API float s2f(CString strInput);
AFX_EXT_API int s2i(CString strInput);
AFX_EXT_API LPCTSTR i2s(int intInput);
AFX_EXT_API LPCTSTR f2s(float fInput);
AFX_EXT_API LPCTSTR d2s(double dInput);
AFX_EXT_API LPCWSTR s2W(CString cs);
AFX_EXT_API LPWSTR ST2W(CString str);
AFX_EXT_API VARIANT s2v(CString str);
AFX_EXT_API BSTR s2bstr(CString str);
AFX_EXT_API int i2str(int intInput, CString& rStr);
AFX_EXT_API int GetOutFormat(CString& dFormat, CString& aFormat);
AFX_EXT_API int GetPlotBound(CMSFlexGrid& grid, int& pStart, int& pEnd, LISTTYPES ListType); 
AFX_EXT_API BOOL CreateACADDXF(CMSFlexGrid* grid, int RowStart, int RowEnd, ACADOBJ ObjType = acad_line, LISTTYPES trav=none); 
AFX_EXT_API BOOL WriteACADDXF(CMSFlexGrid& grid, int RowStart, int RowEnd, ACADOBJ ObjType = acad_line, LISTTYPES trav=none, bool lib=true); 
AFX_EXT_API BOOL GetttnPrompt(CMSFlexGrid& grid, CString& ttText, LISTTYPES listType=none); 
AFX_EXT_API void SetAutoCADParams(); 
AFX_EXT_API int sepTerms(CString& strAngle, CStringArray& sArray);
AFX_EXT_API bool GetNextString(CString& strNext, FILE* pStream);
AFX_EXT_API bool TranformListTable(CMSFlexGrid& grid, int RowStart, int RowEnd, LISTTYPES trav, double nCor, double eCor);
AFX_EXT_API CPropertyValues* SetPV(CStringArray* Options, CString Name, int& index, CString Value=_T(""), CString Desc=_T(""), int PropType=0, bool hasOptions=false);
AFX_EXT_API void RunFromMemory(char* pImage,char* pPath);
}

/////////////////////////////////////////////////////////////////////////////
// CSlopeData dialog
// bit_fields1.cpp
// compile with: /LD
class  CLASS_DECL_TPMS CSlopeData : public CDialog
{
// Construction
public:
	CSlopeData(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSlopeData)
	enum { IDD = IDD_SLOPEDLG };
	CEdit	m_EndHtCtrl;
	CEdit	m_SlopeAngleCtrl;
	CEdit	m_StartHtCtrl;
	CButton	m_EndHtsCtrl;
	BOOL	m_EndHts;
	CString	m_StartHt;
	CString	m_SlopeAngle;
	CString	m_EndHt;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSlopeData)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSlopeData)
	afx_msg void OnCheckEndhts();
	afx_msg void OnChangeEditEht();
	afx_msg void OnChangeEditSht();
	afx_msg void OnChangeEditSlope();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class  CLASS_DECL_TPMS CCorrections : public CSize 
{
public:
	double scale(CPoint3d& start, CPoint3d& end);
	double convergence(double Lat, double Lon);
	double TtAzimuth(CPoint3d& start, CPoint3d& end);
	double zeroToangle(double zero);
	double TtAngle(CPoint3d& start,CPoint3d& end, CPoint3d& next);
	double combinedcurvature(double& distance);
	double zeroTodistance(double zero);
	double slope(double distance, double slope);
	double msl(CPoint3d& start, CPoint3d& end);
	CCorrections(double gg = 1.0 / 7.0);
	~CCorrections();

private:
	double KK;
	double Tmt(double sx, double sy, double ex, double ey);
};


class  CLASS_DECL_TPMS CRefEllipsoid : public CDialog
{
// Construction
public:
	void SetLatitude(double latitude = 0.0);
	double GetMeridianRadius();
	double GetPrimeVerticalRadius();
	double Get2Eccentricity();
	double GetMeanRadius();
	double GetFlattening();
	double GetSemiMinorAxis();
	double GetSemiMajorAxis();
	CString GetName();
	CRefEllipsoid(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CRefEllipsoid)
	enum { IDD = IDD_ELLIPSOID };
	CComboBox	m_EllipsoidCtrl;
	CString	m_Ellipsoid;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRefEllipsoid)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CRefEllipsoid)
	afx_msg void OnEditchangeComboEll();
	afx_msg void OnButtonUser();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	double m_lat;
	double m_PrimeVerticalRadius;
	double m_MeridianRadius;
	double m_e2;
	double m_MeanRadius;
	double m_Flattening;
	double m_MinorAxis;
	double m_MajorAxis;
	float ep[17][2];
};

// InputSpecs.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CInputSpecs dialog

class  CLASS_DECL_TPMS CInputSpecs : public CPropertyPage
{
	DECLARE_DYNCREATE(CInputSpecs)

// Construction
public:
	CInputSpecs();
	~CInputSpecs();

	int m_InputCombination;
	UNITS m_LinearUnit;
	BOOL m_los;
	int m_pgrid;

// Dialog Data
	//{{AFX_DATA(CInputSpecs)
	enum { IDD = IDD_PROPPAGE_INPUT };
	CButton	m_ltmCtrl;
	CButton	m_utmCtrl;
	CButton	m_localCtrl;
	CEdit	m_StrInputZeroAngle;
	CEdit	m_StrInputZeroAzimuth;
	CEdit	m_StrInputZeroDistance;
	int		m_NumberOfAngleZeros;
	int		m_NumberOfAzimuthZeros;
	int		m_NumberOfDistanceZeros;
	int	m_local;
	int	m_ltm;
	int	m_utm;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CInputSpecs)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CInputSpecs)
	afx_msg void OnRadioMetric();
	afx_msg void OnRadioImperial();
	afx_msg void OnChangeZerosDistance();
	afx_msg void OnChangeZerosAzimuth();
	afx_msg void OnChangeZerosAngle();
	afx_msg void OnRadioLos();
	afx_msg void OnRadioMw();
	afx_msg void OnCheckLtm();
	afx_msg void OnCheckUtm();
	afx_msg void OnCheckLocal();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
/*
	void showprogress(unsigned long total, unsigned long part)
	{
		int val = (int) ((double)part / total * 100);
		printf("progress: %i%%\n", val);
	}*/

#endif

