// RegisterView.cpp : implementation of the CRegisterView class
//

#include "stdafx.h"
#include "..\Tpms\Resource.h"
#include "..\Tpms\RecordSelector.h"
#include "..\Tpms\tpms.h"
#include "..\tpms\PrintingColumns.h"
//#include <htmlhelp.h>
#include "Resource.h"
#include "..\comResource.h"
#include "Register.h"
#include "RegisterSet.h"
//#include "..\Mainfrm.h"
//#include "..\TopoGraphicxGIS.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CRegisterView

IMPLEMENT_DYNCREATE(CRegisterView, CRecordView)

BEGIN_MESSAGE_MAP(CRegisterView, CRecordView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CRecordView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CRecordView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CRecordView::OnFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_NOTIFY(NM_RETURN, IDC_LIST_RECORDSET, OnNMReturnListRecordset)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_RECORDSET, OnLvnColumnclickListRecordset)
	ON_NOTIFY(NM_RCLICK, IDC_LIST_RECORDSET, OnNMRclickListRecordset)
	ON_EN_CHANGE(IDC_EDIT_PID, OnEnChangeEditPid)
	ON_EN_CHANGE(IDC_EDIT_EAST, OnEnChangeEditEast)
	ON_EN_CHANGE(IDC_EDIT_NORTH, OnEnChangeEditNorth)
	ON_EN_CHANGE(IDC_EDIT_HT, OnEnChangeEditHt)
	ON_EN_CHANGE(IDC_EDIT_LOCATION, OnEnChangeEditLocation)
	ON_EN_CHANGE(IDC_EDIT_NOTE, OnEnChangeEditNote)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, OnButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_REFRESH, OnButtonRefresh)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, OnButtonClose)
	ON_COMMAND(ID_EDIT_FIND, OnEditFind)
	ON_COMMAND(ID_EDIT_FINDANDREPLACE, OnEditFindandreplace)
	ON_COMMAND(ID_TOOLS_CALCULATOR, OnToolsCalculator)
//	ON_COMMAND(ID_HELP, OnHelp)
	ON_COMMAND(ID_RECORD_SELECTRECORD, OnRecordSelectrecord)
	ON_UPDATE_COMMAND_UI(ID_RECORD_SELECTRECORD, OnUpdateRecordSelectrecord)
	ON_UPDATE_COMMAND_UI(ID_EDIT_FIND, OnUpdateEditFind)
	ON_UPDATE_COMMAND_UI(ID_EDIT_FINDANDREPLACE, OnUpdateEditFindandreplace)
	ON_COMMAND(ID_HELP_HELPREGISTER, OnHelpHelpregister)
	ON_COMMAND(ID_BOOKMARK_NEWBOOKMARK, OnNewbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_NEWBOOKMARK, OnUpdateNewbookmark)
	ON_COMMAND(ID_BOOKMARK_FIRSTBOOKMARK, OnFirstbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_FIRSTBOOKMARK, OnUpdateFirstbookmark)
	ON_COMMAND(ID_BOOKMARKS_LASTBOOKMARK, OnLastbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_LASTBOOKMARK, OnUpdateLastbookmark)
	ON_COMMAND(ID_BOOKMARK_NEXTBOOKMARK, OnNextbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_NEXTBOOKMARK, OnUpdateNextbookmark)
	ON_COMMAND(ID_BOOKMARKS_PREVIOUSBOOKMARK, OnPreviousbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_PREVIOUSBOOKMARK, OnUpdatePreviousbookmark)
	ON_COMMAND(ID_BOOKMARK_CLEARBOOKMARK, OnClearbookmark)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARK_CLEARBOOKMARK, OnUpdateClearbookmark)
	ON_WM_SETFOCUS()
END_MESSAGE_MAP()

// CRegisterView construction/destruction

CRegisterView::CRegisterView()
	: CRecordView(CRegisterView::IDD)
	, m_PointId(_T(""))
	, m_Easting(_T(""))
	, m_Northing(_T(""))
	, m_Height(_T(""))
	, m_Location(_T(""))
	, m_Notes(_T(""))
	, m_pDoc(NULL)
{
	EnableActiveAccessibility();
	m_pSet = NULL;
	// TODO: add construction code here

}

CRegisterView::~CRegisterView()
{
//	if (m_pSet)
//		delete m_pSet;
}

void CRegisterView::DoDataExchange(CDataExchange* pDX)
{
	CRecordView::DoDataExchange(pDX);
	// you can insert DDX_Field* functions here to 'connect' 
	// your controls to the database fields, ex.
	DDX_Control(pDX, IDC_EDIT_PID, m_PointIdCtrl);
	DDX_Control(pDX, IDC_EDIT_EAST, m_EastingCtrl);
	DDX_Control(pDX, IDC_EDIT_NORTH, m_NorthingCtrl);
	DDX_Control(pDX, IDC_EDIT_HT, m_HeightCtrl);
	DDX_Control(pDX, IDC_EDIT_LOCATION, m_LocationCtrl);
	DDX_Control(pDX, IDC_EDIT_NOTE, m_NotesCtrl);
	DDX_FieldText(pDX, IDC_EDIT_PID, m_pSet->m_PointId, m_pSet);
	DDX_FieldText(pDX, IDC_EDIT_EAST, m_pSet->m_Easting, m_pSet);
	DDX_FieldText(pDX, IDC_EDIT_NORTH, m_pSet->m_Northing, m_pSet);
	DDX_FieldText(pDX, IDC_EDIT_HT, m_pSet->m_Height, m_pSet);
	DDX_FieldText(pDX, IDC_EDIT_LOCATION, m_pSet->m_Location, m_pSet);
	DDX_FieldText(pDX, IDC_EDIT_NOTE, m_pSet->m_Notes, m_pSet);
	DDX_Control(pDX, IDC_LIST_RECORDSET, m_dbListCtrl);
}

BOOL CRegisterView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CRecordView::PreCreateWindow(cs);
}

void CRegisterView::OnInitialUpdate()
{
//	MenuPopUp(m_menuPopup);//popup menu
	m_pDoc = (CRegisterDoc*)GetDocument();
	m_pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	m_pWnd = (CMainFrame*)AfxGetMainWnd();
	if(!CheckOpenPermission(m_pApp->m_AllowedUsers, m_pApp->m_AllowedUsers.GetSize() > 0))
		exit(0);
	m_pWnd->m_DbHandle = this->m_hWnd;

	CDatabase* pDatabase = m_pDoc->GetDatabase();
	if (!pDatabase->IsOpen())
		return;
	m_pSet = &m_pDoc->m_RegisterSet;
	m_pSet->m_strSort = "PointId";
	m_pSet->m_pDatabase = pDatabase;
//	::SQLTables(
	CRecordView::OnInitialUpdate();
	if(m_pSet)
	{
	CString s;
	LVCOLUMN lvcolumn;
	lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	lvcolumn.fmt = LVCFMT_LEFT;
	lvcolumn.cx = 100;

	s.LoadString(IDS_POINTID_HEADER);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 0;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(0,&lvcolumn);

	s.LoadString(IDS_EASTING_HEADER);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 1;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(1,&lvcolumn);

	s.LoadString(IDS_NORTHING_HEADER);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 2;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(2,&lvcolumn);

	s.LoadString(IDS_HEIGHT_HEADER);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 3;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(3,&lvcolumn);

	s.LoadString(IDS_LOCATION);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 4;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(4,&lvcolumn);

	s.LoadString(IDS_NOTES);
	lvcolumn.pszText = s.GetBuffer();
	lvcolumn.iSubItem = 5;
	lvcolumn.cchTextMax = s.GetLength();
	m_dbListCtrl.InsertColumn(6,&lvcolumn);

	DWORD dwStyle = m_dbListCtrl.SendMessage(LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
	dwStyle |= LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES;
	m_dbListCtrl.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE, 0, dwStyle);
	}
	if(m_pSet->IsOpen())
	{
		m_pSet->MoveLast();
		while(!m_pSet->IsBOF())
		{
		m_Easting.Format(_T("%-.4f"), m_pSet->m_Easting);
		m_Northing.Format(_T("%-.4f"),m_pSet->m_Northing);
		m_Height.Format(_T("%-.4f"),m_pSet->m_Height);
		InsertOneItem(m_pSet->m_PointId, m_Easting, m_Northing, m_Height, m_pSet->m_Location, m_pSet->m_Notes);
		m_pSet->MovePrev();
		}
		m_pSet->MoveFirst();
	}

	}


// CRegisterView printing

BOOL CRegisterView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CRegisterView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* pInfo)
{
	int nPages = m_dbListCtrl.GetItemCount() / CPrintingColumns::RowsPerPage + (m_dbListCtrl.GetItemCount() % 
		CPrintingColumns::RowsPerPage > 0);
	pInfo->SetMinPage(1);
	pInfo->SetMaxPage(nPages);
}

void CRegisterView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CRegisterView::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
//	if(!m_pApp->m_Legal || m_pDoc->m_PrintLock)
//	{
//		AfxMessageBox(IDS_NOPRINT);
//		return;
//	}

	TablePrint(m_dbListCtrl,pDC,pInfo, m_RowSel, m_pDoc, m_pDoc->m_HFArray);
	CRecordView::OnPrint(pDC, pInfo);
}

void CRegisterView::DrawRow(CDC* pDC, CListCtrl& table, CWordArray& ColsToPrint, long row)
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
	CHeaderCtrl* pHeaderCtrl = table.GetHeaderCtrl();
	int nColCount = pHeaderCtrl->GetItemCount();
	HDITEM hdi;
	LVITEM pItem; 
	hdi.mask = HDI_TEXT;
	hdi.cchTextMax = 256;
	pItem.mask = LVIF_TEXT;
	pItem.cchTextMax = 256;

	for(int i = 0; i < nColCount; i++)
		if(ColsToPrint[i])
		{
		lx = i ? lx + gap*cxChar + cInHd(table, i - 1) * cxCaps : (1 + left)*cxChar;
		if(CPrintingColumns::StartRow + row > table.GetItemCount() - 1)
			return;
		if(row == 0)
		{
		    pHeaderCtrl->GetItem(i, &hdi);
			str = hdi.pszText;
		}
		else
		{
			pItem.iItem = row;
			pItem.iSubItem = i;
			table.GetItem(&pItem);
			str = pItem.pszText;
		}
		pDC->TextOut(lx, cyChar * ly, str);
		}
}

void CRegisterView::TablePrint(CListCtrl& table, CDC* pDC, CPrintInfo* pInfo, 
								  CWordArray& ColsToPrint, CDocument* pDoc, CStringArray& sArray)
{
	CString s, s0;
	CFont* oldfont;
	CFont font;
	CPrintingColumns::StartRow = CPrintingColumns::RowsPerPage * (pInfo->m_nCurPage - 1);
	long i, tableHeader = 1;

	
	//	if(!font.CreateFontIndirect(&m_pDoc->m_RegFont))
//		return;
	oldfont = pDC->SelectObject(&font);

	PageHeader(pDC, pInfo, pDoc, sArray);
	PageFooter(pDC, pInfo, pDoc, sArray);
	pDC->SetWindowOrg(pInfo->m_rectDraw.left,-pInfo->m_rectDraw.top);
	DrawRow(pDC, table, ColsToPrint, 0);
	for(i = 1; i <= CPrintingColumns::RowsPerPage; i++)
		DrawRow(pDC, table, ColsToPrint, i);

	pDC->SelectObject(oldfont);
//	call to this must be followed by CRecordView::OnPrint(pDC, pInfo);
}

void CRegisterView::PageHeader(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray)
{
	CString g, s, str, pn, dn;
	BOOL bPn, bDn, bB;
	int i, nPn, nDn, nHeader = 0, y = 0;// number of headers
	int left = CPrintingColumns::Left, gap = CPrintingColumns::Gap;
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	long cxChar = tm.tmAveCharWidth;
	long cyChar = tm.tmHeight + tm.tmExternalLeading;
	long cxCaps = (tm.tmPitchAndFamily & 1 ? 3 : 2) * cxChar / 2;
	CWordArray wa;
	wa.SetSize(99);// for maximum header lines
	for( i = 0; i < 99; i++)
		wa[i] = left;
	pn.LoadString(IDS_PAGENO);
	dn.LoadString(IDS_DOCNAME);
	// Specify left text alignment
	pDC->SetTextAlign(TA_LEFT);
	y = pInfo->m_rectDraw.top;

// Print page header strings
	for(i = 29; i < sArray.GetSize(); i++)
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

void CRegisterView::PageFooter(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray)
{
	CString g, s, str, pn, dn;
	BOOL bPn, bDn, bB;
	int i, nPn, nDn, nFooter = 0, y = 0;// number of footers
	int left = CPrintingColumns::Left, gap = CPrintingColumns::Gap;
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	long cxChar = tm.tmAveCharWidth;
	long cyChar = tm.tmHeight + tm.tmExternalLeading;
	long cxCaps = (tm.tmPitchAndFamily & 1 ? 3 : 2) * cxChar / 2;
	CWordArray wa;
	wa.SetSize(99);// for maximum header lines
	for( i = 0; i < 99; i++)
		wa[i] = left;// no of chars 
	pn.LoadString(IDS_PAGENO);
	dn.LoadString(IDS_DOCNAME);
// Specify left text alignment
	pDC->SetTextAlign(TA_LEFT);
	y = pInfo->m_rectDraw.bottom ;        // line 1/10th in. 

// Print page footer strings
	for(i = 29; i < sArray.GetSize(); i++)
	{
	s = sArray[i];
		if(s.Left(1) == _T("F"))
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
		}
		y =s2i(g)*cyChar;
		pDC->TextOut(wa[s2i(g)]*cxCaps, y, str);  // 1/4 inch from bottom
		wa[s2i(g)]+=str.GetLength() + gap;
		}
		pInfo->m_rectDraw.bottom -= y;
	}

int CRegisterView::cInHd(CListCtrl& table, long col)
{
// gets the maximum characters for column col
	CHeaderCtrl* pHeaderCtrl = table.GetHeaderCtrl();
	int nColCount = pHeaderCtrl->GetItemCount();
	HDITEM hdi;
	LVITEM pItem; 
	hdi.mask = HDI_TEXT;
	hdi.cchTextMax = 256;
	pItem.mask = LVIF_TEXT;
	pItem.cchTextMax = 256;

	long row = pHeaderCtrl->GetItemCount();
	int l = 0;
	CString str;
	for(long r = 0; r < row; r++)
	{
		table.GetItem(&pItem); str = pItem.pszText;
		l = __max(l, str.GetLength() + 1);
	}
	return l;

}

// CRegisterView diagnostics

#ifdef _DEBUG
void CRegisterView::AssertValid() const
{
	CRecordView::AssertValid();
}

void CRegisterView::Dump(CDumpContext& dc) const
{
	CRecordView::Dump(dc);
}

CRegisterDoc* CRegisterView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CRegisterDoc)));
	return (CRegisterDoc*)m_pDocument;
}
#endif //_DEBUG


// CRegisterView database support
CRecordset* CRegisterView::OnGetRecordset()
{
	return m_pSet;
}



// CRegisterView message handlers


//helper functions
// function to insert item to list
void CRegisterView::InsertOneItem(CString PointId, CString Easting, CString Northing, CString Height, CString Location, CString Notes)
{
	int inewitem;
	LVITEM lvitem;

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 0;
	lvitem.pszText = PointId.GetBuffer();
	inewitem = m_dbListCtrl.InsertItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 1;
	lvitem.pszText = Easting.GetBuffer();
	inewitem = m_dbListCtrl.SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 2;
	lvitem.pszText = Northing.GetBuffer();
	inewitem = m_dbListCtrl.SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 3;
	lvitem.pszText = Height.GetBuffer();
	inewitem = m_dbListCtrl.SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 4;
	lvitem.pszText = Location.GetBuffer();
	inewitem = m_dbListCtrl.SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = 0;
	lvitem.iSubItem = 5;
	lvitem.pszText = Notes.GetBuffer();
	inewitem = m_dbListCtrl.SetItem(&lvitem);
}


void CRegisterView::OnNMReturnListRecordset(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CRegisterView::OnLvnColumnclickListRecordset(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CRegisterView::OnNMRclickListRecordset(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	int iItem = ((CListCtrl*)GetDlgItem(pNMHDR->idFrom))->GetHotItem();
	m_pSet->SetAbsolutePosition(++iItem);
	UpdateData();
	*pResult = 0;
}

void CRegisterView::OnEnChangeEditPid()
{
	UpdateData();// retreive data
	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnEnChangeEditEast()
{
	UpdateData();// retreive data

	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnEnChangeEditNorth()
{
	UpdateData();// retreive data

	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnEnChangeEditHt()
{
	UpdateData();// retreive data

	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnEnChangeEditLocation()
{
	UpdateData();// retreive data

	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnEnChangeEditNote()
{
	UpdateData();// retreive data

	// TODO:  Add your control notification handler code here
}

void CRegisterView::OnButtonHelp()
{
	// TODO: Add your control notification handler code here
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s.Append(_T("::/hid_process_Register.htm"));
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,	0);
}

void CRegisterView::OnButtonAdd()
{
	// TODO: Add your control notification handler code here
	if(!UpdateData())// retreive data
		return;
	m_pSet->AddNew();
	m_pSet->m_PointId = m_PointId;
	m_pSet->m_Easting = s2d(m_Easting.GetBuffer());
	m_pSet->m_Northing = s2d(m_Northing.GetBuffer());
	m_pSet->m_Height = s2d(m_Height.GetBuffer());
	m_pSet->m_Location = m_Location;
	m_pSet->m_Notes = m_Notes;
	OnButtonUpdate();
	OnButtonRefresh();

}

void CRegisterView::OnButtonUpdate()
{
	if(m_pSet->CanUpdate())
		m_pSet->Update();
}

void CRegisterView::OnButtonDelete()
{
	// TODO: Add your control notification handler code here
	try{
		m_pSet->Delete();
		}
	catch (CMemoryException *e)
		{
      // Handle the exception
      // Don't forget to free the exception
		//	AfxMessageBox(e->m_szMessage);
			e->Delete();
			return;
		}
		m_pSet->MoveNext();

	if(m_pSet->IsEOF())
	{
		m_pSet->MoveLast();
	}

	if(m_pSet->IsBOF())
	{
		m_pSet->SetFieldNull(NULL);
	}

	m_PointId = m_pSet->m_PointId;
	m_Easting.Format(_T("%-.4f"),m_pSet->m_Easting);
	m_Northing.Format(_T("%-.4f"),m_pSet->m_Northing);
	m_Height.Format(_T("%-.4f"),m_pSet->m_Height);
	m_Location = m_pSet->m_Location;
	m_Notes = m_pSet->m_Notes;
	UpdateData(FALSE);// update dialog texts
}

void CRegisterView::OnButtonRefresh()
{
	m_dbListCtrl.DeleteAllItems();

	if(m_pSet->IsOpen())
	{		

		if(!m_pSet->CanRestart())
			return;
		m_pSet->Requery();
		m_pSet->MoveLast();
		if(!m_pSet->IsBOF())
		{
		m_Easting.Format(_T("%-.4f"), m_pSet->m_Easting);
		m_Northing.Format(_T("%-.4f"),m_pSet->m_Northing);
		m_Height.Format(_T("%-.4f"),m_pSet->m_Height);
		InsertOneItem(m_pSet->m_PointId, m_Easting, m_Northing, m_Height, m_pSet->m_Location, m_pSet->m_Notes);
		m_pSet->MovePrev();
		}
		m_pSet->MoveFirst();;

	}
}
void CRegisterView::OnButtonClose()
{
	// TODO: Add your control notification handler code here
	m_pSet->Close();
	m_pDoc->m_database.Close();
	exit(1);
	
}

// Over-riden OnMove member function
BOOL CRegisterView::OnMove(UINT nIDMoveCommand)
{
		if (!UpdateData())
			return FALSE;
		if(!m_pSet->CanScroll())
			return 0;
		return CRecordView::OnMove(nIDMoveCommand);
	
}

BOOL CRegisterView::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct) 
{
	int nPoints = pCopyDataStruct->dwData;
	CPoint3d* userData = (CPoint3d*)pCopyDataStruct->lpData;
	// get the user coordinate value and convert to client coordinates 
	for(int i = 0; i < nPoints; i++)
	{
	m_pSet->AddNew();
	m_pSet->m_PointId = userData[i].pointId;
	m_pSet->m_Easting = userData[i].xx;
	m_pSet->m_Northing = userData[i].yy;
	m_pSet->m_Height = userData[i].zz;
	m_pSet->m_Location = _T("");
	m_pSet->m_Notes = _T("");
	OnButtonUpdate();
	}
	OnButtonRefresh();
	return 0;
}

void CRegisterView::OnEditFind()
{
	// TODO: Add your command handler code here
}

void CRegisterView::OnEditFindandreplace()
{
	// TODO: Add your command handler code here
}

void CRegisterView::OnToolsCalculator()
{
	CString s = _T("");
	Calculator(s, NULL);
}

void CRegisterView::OnRecordSelectrecord()
{
	// TODO: Add your command handler code here
	CRecordSelector rs;
	if(rs.DoModal() == IDOK)
	{
		if(rs.m_nRecordType == 0)// all items
		{
			m_RowSel.SetSize(m_dbListCtrl.GetItemCount());
			for(int i = 0; i < m_dbListCtrl.GetItemCount(); i++)
				m_RowSel[i] = i;
		}
		else if(rs.m_nRecordType == 3)// selected
		{
		UINT i, uSelectedCount = m_dbListCtrl.GetSelectedCount();
		int  nItem = -1;

		// get all of the selected items.
		if (uSelectedCount > 0)
			{
			for (i = 0;i < uSelectedCount;i++)
				{
				nItem = m_dbListCtrl.GetNextItem(nItem, LVNI_SELECTED);
				if(nItem != -1)
					m_RowSel[i] = nItem; 
				}
			}
		else
			{
			m_RowSel.SetSize(rs.m_RowSel.GetSize());
			for(int i = 0; i < rs.m_RowSel.GetSize(); i++)
				m_RowSel[i] = rs.m_RowSel[i];
			}
		}
	}
}

void CRegisterView::OnUpdateRecordSelectrecord(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_dbListCtrl.GetItemCount());

}

void CRegisterView::OnUpdateEditFind(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CRegisterView::OnUpdateEditFindandreplace(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CRegisterView::OnHelpHelpregister()
{
	OnButtonHelp();
}

void CRegisterView::OnNewbookmark()
{
	m_pSet->GetBookmark(m_pDoc->m_Bookmarks);
	m_pDoc->m_BookmarkArray.Add((WORD)m_pDoc->m_Bookmarks.m_lVal);
	// TODO: Add your command handler code here
}

void CRegisterView::OnUpdateNewbookmark(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pSet->CanBookmark());
	// TODO: Add your command update UI handler code here
}

void CRegisterView::OnFirstbookmark()
{
	// TODO: Add your command handler code here
	m_pDoc->m_Bookmarks.m_lVal = m_pDoc->m_BookmarkArray[0];
	m_pSet->SetBookmark(m_pDoc->m_Bookmarks);
}

void CRegisterView::OnUpdateFirstbookmark(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_pDoc->m_BookmarkArray.GetSize() > 1);
}

void CRegisterView::OnLastbookmark()
{
	// TODO: Add your command handler code here
	CDBVariant bookmark;
	bookmark.m_lVal = m_pDoc->m_BookmarkArray.GetSize() - 1;
    m_pSet->SetBookmark(bookmark);
}

void CRegisterView::OnUpdateLastbookmark(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	BOOL f = m_pDoc->m_Bookmarks.m_lVal < m_pDoc->m_BookmarkArray.GetSize() - 1;
	pCmdUI->Enable(f);
}

void CRegisterView::OnNextbookmark()
{
	// TODO: Add your command handler code here
	m_pDoc->m_Bookmarks.m_lVal++;
	m_pSet->SetBookmark(m_pDoc->m_Bookmarks);
}

void CRegisterView::OnUpdateNextbookmark(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	BOOL f1 = m_pDoc->m_Bookmarks.m_lVal >= 0;
	BOOL f2 = m_pDoc->m_BookmarkArray.GetSize() > 1;
	BOOL f3 = m_pDoc->m_Bookmarks.m_lVal < m_pDoc->m_BookmarkArray.GetSize() - 1;
	pCmdUI->Enable(f1 && f2 && f3);
}

void CRegisterView::OnPreviousbookmark()
{
	// TODO: Add your command handler code here
	m_pDoc->m_Bookmarks.m_lVal--;
	m_pSet->SetBookmark(m_pDoc->m_Bookmarks);
}

void CRegisterView::OnUpdatePreviousbookmark(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_pDoc->m_Bookmarks.m_lVal > 0);
}

void CRegisterView::OnClearbookmark()
{
	// TODO: Add your command handler code here
	m_pDoc->m_Bookmarks.m_lVal = -1;
	m_pDoc->m_BookmarkArray.SetSize(0);
}

void CRegisterView::OnUpdateClearbookmark(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(m_pDoc->m_BookmarkArray.GetSize() > 1);
}
void CRegisterView::OnSettingsDocaccess()
{
	SetDocaccess(m_pApp->m_AllowedUsers, m_pDoc->m_ViewLock, m_pDoc->m_PrintLock, m_pDoc->m_EditLock);
	m_pDoc->SetModifiedFlag();
}

void CRegisterView::OnSetFocus(CWnd* pOldWnd)
{
	CRecordView::OnSetFocus(pOldWnd);
//	SetVoiceParent( this );
	// TODO: Add your message handler code here
}

void CRegisterView::OnUpdateFilePrint(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_pApp->m_Legal || !m_pDoc->m_PrintLock);
}
