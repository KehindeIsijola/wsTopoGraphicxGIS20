// XYZCollector.cpp : implementation file
//

#include "stdafx.h"
#include "tpms/TPMS.h"
#include "tpms/DataObject.h"
#include "XYZCollector.h"
#include "afxdialogex.h"
#include "Resource.h"
#include "MapData.h"

#define WM_USER_TABLEPROCESS (WM_USER + 20)
using namespace std;
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 6031) 

// CXYZCollector dialog

IMPLEMENT_DYNAMIC(CXYZCollector, CDialogEx)

CXYZCollector::CXYZCollector(CPointArray& pa, int UseList, CWnd* pParent /*=NULL*/)
	: CDialogEx(CXYZCollector::IDD, pParent)
	, m_PointId(_T(""))
	, m_Location(_T(""))
	, m_nSelected(0)
	, m_Northing(_T(""))
	, m_Easting(_T(""))
	, m_Height(_T(""))
	, m_pParent(pParent)
	, m_ItemNo(_T("0"))
	, m_enumNumber(0)     
    , m_nItem(0)
	, m_nSubItem(0)
	, m_viewOnly(false)
	, m_Notes(_T(""))
{
	m_pa.Append(pa);
	m_UseList = UseList;
	m_viewOnly = m_pa.GetSize();

}

CXYZCollector::~CXYZCollector()
{
}

void CXYZCollector::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_XYZ2, m_xyzCollector2);
	DDX_Control(pDX, IDC_EDIT_X, m_XEditCtrl);
	DDX_Control(pDX, IDC_EDIT_Y, m_YEditCtrl);
	DDX_Control(pDX, IDC_EDIT_Z, m_ZEditCtrl);
	DDX_Control(pDX, IDC_EDIT_ITNO, m_ItemNoCtrl);
	DDX_Control(pDX, IDC_CMB_SHAPETYPE, m_cmbShapeType);
	DDX_Control(pDX, IDC_EDIT_PID, m_PIDEditCtrl);
//	DDX_Text(pDX, IDC_EDIT_PID, m_PointId);
	DDX_Control(pDX, IDC_EDIT_LOCATION, m_LocEditCtrl);
	DDX_Control(pDX, IDC_EDIT_DATA, m_ExDataEditCtrl);
	DDX_Text(pDX, IDC_EDIT_DATA, m_Notes);
}


BEGIN_MESSAGE_MAP(CXYZCollector, CDialogEx)
	ON_NOTIFY(NM_CLICK, IDC_LIST_XYZ2, OnNMClickListCoordinateSelector)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_XYZ2, &CXYZCollector::OnLvnItemchangedListXyz2)
	ON_WM_SIZE()
	ON_EN_CHANGE(IDC_EDIT_X, &CXYZCollector::OnEnChangeEditX)
	ON_EN_CHANGE(IDC_EDIT_Z, &CXYZCollector::OnEnChangeEditZ)
	ON_EN_CHANGE(IDC_EDIT_Y, &CXYZCollector::OnEnChangeEditY)
	ON_EN_CHANGE(IDC_EDIT_PID, &CXYZCollector::OnEnChangeEditPID)
	ON_EN_CHANGE(IDC_EDIT_LOCATION, &CXYZCollector::OnEnChangeEditLocation)
	ON_EN_CHANGE(IDC_EDIT_ITNO, &CXYZCollector::OnEnChangeEditItno)
	ON_EN_CHANGE(IDC_EDIT_DATA, &CXYZCollector::OnEnChangeEditData)
	ON_BN_CLICKED(IDOK, &CXYZCollector::OnOK)
	ON_BN_CLICKED(ID_BTN_DELETE, &CXYZCollector::OnBnClickedBtnDelete)
	ON_BN_CLICKED(ID_BTN_UPDATE, &CXYZCollector::OnBnClickedUpdate)
	ON_BN_CLICKED(ID_BTN_UPDATEALL, &CXYZCollector::OnBnClickedUpdateAll)
	ON_BN_CLICKED(ID_BTN_CHANGEALL, &CXYZCollector::OnBnClickedChangeAll)
	ON_BN_CLICKED(ID_BTN_ADDROW, &CXYZCollector::OnBnClickedAddRow)
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CXYZCollector::OnBnClickedButtonHelp)
	ON_NOTIFY(LVN_BEGINLABELEDIT, IDC_LIST_XYZ2, &CXYZCollector::OnLvnBeginlabeleditListXyz2)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_XYZ2, &CXYZCollector::OnLvnEndlabeleditListXyz2)
	ON_BN_CLICKED(IDC_BTN_SAVEASTEXT, &CXYZCollector::OnBnClickedBtnSaveastext)
END_MESSAGE_MAP()


// CXYZCollector message handlers
BOOL CXYZCollector::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CString s;
	// TODO:  Add extra initialization here
	CStringArray sa;
	s.LoadString(IDS_POINTID_HEADER);//0
	int rs = sa.Add(s);
	s.LoadString(IDS_NORTHING_HEADER);//1
	rs = sa.Add(s);
	s.LoadString(IDS_EASTING_HEADER);//2
	rs = sa.Add(s);
	s.LoadString(IDS_HEIGHT_HEADER);//3
	rs = sa.Add(s);
	s.LoadString(IDS_LOCATION);//4
	rs = sa.Add(s);
	s.LoadString(IDS_NOTES);//4
	rs = sa.Add(s);
	SetColumns(&m_xyzCollector2, sa);
	s = _T("List Of Points ");
	if(m_pa.GetSize() > 1)
		s= s + m_pa[0]->PointId;
	SetWindowText(s);

	CPointDataObj* po;
	m_nSizeOfItems = m_pa.GetSize();
	for(int i = 0; i < m_pa.GetSize(); i++)
	{
		po = m_pa[i];
		sa.RemoveAll();
		sa.SetSize(0);
		sa.Add(po->PointId);
		sa.Add(po->Northing);
		sa.Add(po->Easting);
		sa.Add(po->Height);
		sa.Add(po->Location);
		sa.Add(po->Notes);
		m_rows.InsertAt(0, (WORD)po->Data);
		m_lns.InsertAt(0, (WORD)po->ListNo);
		InsertOneItem(sa);
	}
// Set the hot item to the first item only if no other item is 
// highlighted.
	m_xyzCollector2.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	if (m_xyzCollector2.GetHotItem() == -1)
		m_xyzCollector2.SetHotItem(0);	
	// If the hover time is the default set to .05 sec.
		DWORD dwTime = m_xyzCollector2.GetHoverTime();
			if (dwTime == -1)
				m_xyzCollector2.SetHoverTime(50);
	GetXYZ(0);

	if (m_UseList != 0)
	{

		{
			m_cmbShapeType.AddString(_T("SHP_NULLSHAPE"));
			m_cmbData.Add(0);
			m_cmbShapeType.AddString(_T("SHP_POINT("));
			m_cmbData.Add(1);
			m_cmbShapeType.AddString(_T("SHP_POLYLINE"));
			m_cmbData.Add(3);
			m_cmbShapeType.AddString(_T("SHP_POLYGON"));
			m_cmbData.Add(5);
			m_cmbShapeType.AddString(_T("SHP_MULTIPOINT"));
			m_cmbData.Add(8);
			m_cmbShapeType.AddString(_T("SHP_POINTZ"));
			m_cmbData.Add(11);
			m_cmbShapeType.AddString(_T("SHP_POLYLINEZ"));
			m_cmbData.Add(13);
			m_cmbShapeType.AddString(_T("SHP_POLYGONZ"));
			m_cmbData.Add(18);
			m_cmbShapeType.AddString(_T("SHP_POINTM"));
			m_cmbData.Add(21);
			m_cmbShapeType.AddString(_T("SHP_POLYLINEM"));
			m_cmbData.Add(23);
			m_cmbShapeType.AddString(_T("SHP_POLYGONM"));
			m_cmbData.Add(25);
			m_cmbShapeType.AddString(_T("SHP_MULTIPOINTM"));
			m_cmbData.Add(28);
			m_cmbShapeType.AddString(_T("SHP_MULTIPATCH"));
			m_cmbData.Add(31);
/*			CStringArray sa;

			for (int i = 0; i < m_cmbShapeType.GetCount(); i++)
			{
				CString str1, str2;
				int n;
				n = m_cmbShapeType.GetLBTextLen(i);
				m_cmbShapeType.GetLBText(i, str1.GetBuffer(n));
				str1.ReleaseBuffer();
				int r = str1.Find('(');
				sa.Add(str1.Left(r));
				m_cmbData.Add(s2i(str1.Mid(r + 1, 2)));

			}
			m_cmbShapeType.ResetContent();
			for (int i = 0; i < sa.GetCount(); i++)
			{
				m_cmbShapeType.AddString(sa[i]);
			}
*/
		}

		m_cmbShapeType.SetCurSel(3);
	}
	else
	{
		m_cmbShapeType.EnableWindow(FALSE);
	}

	if (m_viewOnly)
	{
		GetDlgItem(ID_BTN_ADDROW)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_CMB_SHAPETYPE)->ShowWindow(SW_HIDE);
//		GetDlgItem(IDC_EDIT_DATA)->ShowWindow(SW_HIDE);
	}
	else
	{
		GetDlgItem(ID_BTN_UPDATE)->ShowWindow(SW_HIDE);
		GetDlgItem(ID_BTN_UPDATEALL)->ShowWindow(SW_HIDE);
		GetDlgItem(ID_BTN_CHANGEALL)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_ITNO)->ShowWindow(SW_HIDE);
		GetDlgItem(ID_BTN_DELETE)->SetWindowText(_T("Delete Row"));
		
	}
	GetDlgItem(IDC_EDIT_PID)->SetFocus();

	return FALSE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CXYZCollector::SetWindowTitle(CString strTitle)
{
	SetWindowText(strTitle);
}

// function to insert item to list
void CXYZCollector::InsertOneItem(CStringArray& sa, bool bInsert)
{
	int Nelem = sa.GetSize();
	int nItem = m_xyzCollector2.GetItemCount();
	LVITEM lvitem;
	memset(&lvitem, 0, sizeof(LVITEM));
//	if(!m_xyzCollector2.GetItem(&lvitem))
		lvitem.iItem = nItem;
	for (int i = 0; i < Nelem; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iSubItem = i;
		lvitem.pszText = sa[i].GetBuffer();
//		if (bInsert)
//		{
 //		    lvitem.iItem = 0;
			if (!i)
				m_xyzCollector2.InsertItem(&lvitem);
			else
				m_xyzCollector2.SetItem(&lvitem);

//		}
//		else
//		{
//			m_xyzCollector2.SetItem(&lvitem);
//		}
	}
	m_xyzCollector2.SetHotItem(0);


}

void CXYZCollector::GetXYZ(int iItem, bool bFlag)
{
//	m_nSizeOfItems = m_pa.GetSize();
//	if(iItem < 0 || iItem >= m_nSizeOfItems)
//		return;
	if (bFlag)
	{
		m_PointId = m_xyzCollector2.GetItemText(iItem, 0);
		m_Northing = m_xyzCollector2.GetItemText(iItem, 1);
		m_Easting  = m_xyzCollector2.GetItemText(iItem, 2);
		m_Height   = m_xyzCollector2.GetItemText(iItem, 3);
		m_Location = m_xyzCollector2.GetItemText(iItem, 4);
		m_XEditCtrl.SetWindowText(m_Easting);
		m_YEditCtrl.SetWindowText(m_Northing);
		m_ZEditCtrl.SetWindowText(m_Height);
		m_PIDEditCtrl.SetWindowText(m_PointId);
		m_LocEditCtrl.SetWindowText(m_Location);
		m_ItemNo.Format(_T("%d"), iItem);
		m_ItemNoCtrl.SetWindowText(m_ItemNo);

	}
	else
	{
		m_PIDEditCtrl.GetWindowText(m_PointId);
		m_LocEditCtrl.GetWindowText(m_Location);
		m_YEditCtrl.GetWindowText(m_Northing);
		m_XEditCtrl.GetWindowText(m_Easting);
		m_ZEditCtrl.GetWindowText(m_Height);
		m_ExDataEditCtrl.GetWindowText(m_Notes);

/*		bool fn = !m_Northing.IsEmpty();
		bool fe = !m_Easting.IsEmpty();
		bool fh = !m_Height.IsEmpty();

// 		if (fn & fe & fh)
		HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
		SetCel(hWnd, m_PointId, iItem, 0);
		SetCel(hWnd, m_Northing, iItem, 1);
		SetCel(hWnd, m_Easting, iItem, 2);
		SetCel(hWnd, m_Height, iItem, 3);
		SetCel(hWnd, m_Location, iItem, 4);
		*/

	}

}
/*

void CXYZCollector::OnLvnHotTrackListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	if(pNMHDR->idFrom != IDC_LIST_XYZ2)
		return;
//	GetXYZ(m_nSelected, false);

	*pResult = 0;
}

void CXYZCollector::OnLvnKeydownListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
//	AfxMessageBox("KeyDown");
}
void CXYZCollector::OnNMReturnListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	if(pNMHDR->idFrom != IDC_LIST_XYZ2)
		return;
	int i = pNMHDR->code;
	*pResult = 0;
}
*/

void CXYZCollector::OnNMClickListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	HWND hWnd1 = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	LPNMITEMACTIVATE temp = (LPNMITEMACTIVATE)pNMHDR;
	m_nSelected = m_nItem = temp->iItem;
	//get the column number
	m_nSubItem = temp->iSubItem;
	*pResult = 0;

}


void CXYZCollector::OnLvnItemchangedListXyz2(NMHDR *pNMHDR, LRESULT *pResult)
{
	
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	pNMLV->iItem = m_nSelected;
	//get the row number
	m_nItem = pNMLV->iItem;
	//get the column number
	m_nSubItem = pNMLV->iSubItem;
	
	*pResult = 0;
}

void CXYZCollector::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if(m_xyzCollector2)
		m_xyzCollector2.MoveWindow(10, 20, cx - 10, cy - 20);

	// TODO: Add your message handler code here
}

// This function handles the ENTER key 

void CXYZCollector::OnOK()
{
	CPointDataObj* po = new CPointDataObj();
	m_pa.RemoveAll();
	m_pa.SetSize(0);

	for (int i = 0; i < m_xyzCollector2.GetItemCount(); i++)
	{
		GetXYZ(i);

		po->PointId = m_PointId;
		po->Northing = m_Northing;
		po->Easting = m_Easting;
		po->Height = m_Height;
		po->Location = _T("");
		m_rows.InsertAt(0, (WORD)po->Data);
		m_lns.InsertAt(0, (WORD)po->ListNo);
		m_pa.Add(po);
		delete po;
		GetXYZ(m_nSelected);
		break;
	}
CDialogEx::OnOK();
}


void CXYZCollector::OnBnClickedBtnDelete()
{
	if(m_nSelected == -1)
		return;
	if (m_viewOnly)
	{
		WPARAM wParam = 50;
		EData* ed = new EData();
		ed->DInteger.high = m_rows.GetAt(m_nSelected);// stores index of GridText[index] of table
		ed->DInteger.low =  m_lns.GetAt(m_nSelected);// stores listNo of m_pDoc->m_ListArray[i]
		LPARAM lParam = (LPARAM)ed;
		m_pParent->SendMessage(WM_USER_TABLEPROCESS, wParam, lParam);
		m_xyzCollector2.DeleteItem(m_nSelected);
		// TODO: Add your control notification handler code here
		delete ed;

	}
	else
	{
		m_xyzCollector2.DeleteItem(m_nSelected);
	}
}

void CXYZCollector::OnEnChangeEditY()
{

	GetXYZ(m_nSelected, false);
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	SetCel(hWnd, m_Northing, m_nSelected, 1);
}
void CXYZCollector::OnEnChangeEditX()
{
	GetXYZ(m_nSelected, false);
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	SetCel(hWnd, m_Easting, m_nSelected, 2);
}

void CXYZCollector::OnEnChangeEditZ()
{
	GetXYZ(m_nSelected, false);
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	SetCel(hWnd, m_Height, m_nSelected, 3);
}

void CXYZCollector::OnEnChangeEditPID()
{
//	UpdateData();
//	GetXYZ(m_nSelected, false);
//	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
//	SetCel(hWnd, m_PointId, m_nSelected, 0);
}

void CXYZCollector::OnEnChangeEditLocation()
{
	GetXYZ(m_nSelected, false);
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	SetCel(hWnd, m_Location, m_nSelected, 4);
}

void CXYZCollector::OnEnChangeEditData()
{

//	GetXYZ(m_nSelected, false);
	UpdateData();
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_LIST_XYZ2);
	SetCel(hWnd, m_Notes, m_nSelected, 5);
}

void CXYZCollector::OnBnClickedUpdate()
{
	if(m_nSelected == -1)
		return;
	WPARAM wParam = 60;
	CPoint3d pt3d;
	GetXYZ(m_nSelected);
	pt3d.data =  m_lns.GetAt(m_nSelected);
	pt3d.index = m_rows.GetAt(m_nSelected);// stores index of GridText[index] of table
	pt3d.pointId = m_PointId;
	pt3d.xx = s2d(m_Easting);
	pt3d.yy = s2d(m_Northing);
	pt3d.zz = s2d(m_Height);
	LPARAM lParam = (LPARAM)&pt3d;
	m_pParent->SendMessage(WM_USER_TABLEPROCESS, wParam, lParam);
}

void CXYZCollector::OnBnClickedUpdateAll()
{
	WPARAM wParam = 60;
	CPoint3d pt3d;
	for (int i= 0; i < m_xyzCollector2.GetItemCount(); i++)
	{
		GetXYZ(i);
		pt3d.data =  m_lns.GetAt(i);
		pt3d.index = m_rows.GetAt(i);// stores index of GridText[index] of table
		pt3d.pointId = m_PointId;
		pt3d.xx = s2d(m_Easting);
		pt3d.yy = s2d(m_Northing);
		pt3d.zz = s2d(m_Height);
		LPARAM lParam = (LPARAM)&pt3d;
		m_pParent->SendMessage(WM_USER_TABLEPROCESS, wParam, lParam);
	}
}

void CXYZCollector::OnEnChangeEditItno()
{
	m_ItemNoCtrl.GetLine(0, m_ItemNo.GetBuffer());

	// TODO:  Add your control notification handler code here
}

void CXYZCollector::OnBnClickedChangeAll()
{
	GetXYZ(m_nItem);
	LVITEM lvitem;
	for (int i= 1; i < m_xyzCollector2.GetItemCount(); i++)
	{

		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = i;
		lvitem.iSubItem = 1;
		lvitem.pszText = m_Northing.GetBuffer();
        m_xyzCollector2.SetItem(&lvitem);

		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = i;
		lvitem.iSubItem = 2;
		lvitem.pszText = m_Easting.GetBuffer();
        m_xyzCollector2.SetItem(&lvitem);
	}
}

void CXYZCollector::OnBnClickedAddRow()
{
	bool bInsert = false;// to add
	CStringArray sa;
	CString PointId = _T("");
	CString Northing = _T("");
	CString Easting = _T("");
	CString Height = _T("");
	CString Location = _T("");
	CString Notes = _T("");

	int lastRow, lastRowminusOne;
	lastRow = m_xyzCollector2.GetItemCount()-1;
	lastRow = lastRow == -1 ? 0: lastRow;
	GetXYZ(lastRow, lastRow!=0);// read textbox for first row in empty list
	if (lastRow > 1)
	{
		lastRowminusOne = lastRow - 1;
		PointId = m_PointId;
		Northing = m_Northing;
		Easting = m_Easting; 
		Height = m_Height; 
		Location = m_Location;
		Notes = m_Notes;
		GetXYZ(lastRowminusOne);// false to read list
	}

	sa.SetSize(0);
	sa.Add(GCStr(m_PointId, PointId));
	sa.Add(GCStr(m_Northing, Northing));
	sa.Add(GCStr(m_Easting, Easting)); 
	sa.Add(GCStr(m_Height, Height)); 
	sa.Add(GCStr(m_Location, Location));
	sa.Add(GCStr(m_Notes, Notes));
	int nextRow = lastRow + 1; m_nSelected = nextRow;
	m_rows.InsertAt(nextRow, (WORD)nextRow);
	m_lns.InsertAt(nextRow, (WORD)nextRow);
	InsertOneItem(sa, false);
}

CString CXYZCollector::GCStr(CString s1, CString s2, bool StringOnly)
{
	CString str, s0;
	if (s1.IsEmpty()) return s2;
	if (s2.IsEmpty()) return s1;

	s1.TrimLeft();
	s2.TrimLeft();
	str.Empty();
	int length = __min(s1.GetLength(), s2.GetLength());
	if (length > 0)
	{
		s0.Empty();
		int d, i = 0;
		while (s2[i] == s1[i])
		{
			if (!StringOnly)
				if (isdigit(s2.GetAt(i)) && s2.Find(_T(".")) == -1)
					break;
			s0 += s2[i];
			if (++i == length)
				break;
		}// repeated up to here!
		str = s0;
		if (StringOnly)
			return str;// direct string to string prediction

		if (str.IsEmpty())
			return str;

		if ((d = s0.GetLength()) < length)
		{
			s0.Empty();
			//			char buffer[20];
			for (i = d; i < length; i++)
			{
				if (!isdigit(s2[i]))
					break;
				s0 += s2[i];
			}

			if (s2.Find(_T(".")) != -1)
			{// it is an or floating number ie digits althrough
			 // advance number by 1
				str.Insert(d, s0);
				return str;
			}
			else if (i == length)
			{// it is an or floating number ie digits althrough
			 // advance number by 1
				s0 = i2s(s2i(s0) + 1);
				str.Insert(d, s0);
				return str;
			}
			else// contains suffix containing non-digits
			{
				s0 = i2s(s2i(s0) + 1);
				str.Insert(d, s0);

				d = str.GetLength();
				//			i = length - d;
				s0.Empty();
				for (i = d; i < length; i++)
					s0 += s2[i];
				str.Insert(d, s0);
			}
		}
		return str;
	}
	return str;
}
/*
int CXYZCollector::AddNamesFromEnum(gcroot<Type^> myenum, CComboBox& box)
{
	gcroot<Type^> enumList = myenum->GetType();
	if (!myenum->IsEnum)
		return 0;

	Array^ names = Enum::GetNames(myenum);
	for (int i = 0; i < names->Length; i++)
	{
		Object^ o = names->GetValue(i);
		IntPtr ptrToNativeString = Marshal::StringToHGlobalAnsi(o->ToString());
		char* nativeString = static_cast<char*>(ptrToNativeString.ToPointer());//	System::Array^ names = System::Enum::GetNames(myenum);
		CString str(nativeString);
		box.AddString(str);
	}

	return names->Length;
}

CString CXYZCollector::GetItemText(HWND hWnd, int nItem, int nSubItem) const
{
	LVITEM lvi;
	memset(&lvi, 0, sizeof(LVITEM));
	lvi.iSubItem = nSubItem;
	CString str;
	int nLen = 128;
	int nRes;
	do
	{
		nLen *= 2;
		lvi.cchTextMax = nLen;
		lvi.pszText = str.GetBufferSetLength(nLen);
		nRes = (int)::SendMessage(hWnd, LVM_GETITEMTEXT, (WPARAM)nItem,
			(LPARAM)&lvi);
	} while (nRes == nLen - 1);
	str.ReleaseBuffer();
	return str;
}
*/

void CXYZCollector::SetCel(HWND hWndl, CString value, int nRow, int nCol)
{
	TCHAR szString[256];
	wsprintf(szString, value, 0);

	// Fill the LVITEM structure with the
	// values given as parameters.
	LVITEM lvItem;
	lvItem.mask = LVIF_TEXT;
	lvItem.iItem = nRow;
	lvItem.pszText = szString;
	lvItem.iSubItem = nCol;
	if (!nCol)
	{
		m_xyzCollector2.InsertItem(&lvItem);
	}
	else
		m_xyzCollector2.SetItem(&lvItem);
}

long CXYZCollector::GetenumNumber()
{
	m_enumNumber = m_cmbShapeType.GetCurSel();
	return m_cmbData[m_enumNumber];
}
void CXYZCollector::SetViewMode(bool ViewOnly)
{
	m_viewOnly = ViewOnly;
}

void CXYZCollector::OnBnClickedButtonHelp()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/xyzCoordinateCollector.htm";
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
}

void CXYZCollector::OnLvnBeginlabeleditListXyz2(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CXYZCollector::OnLvnEndlabeleditListXyz2(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	LVITEM lvItem = pDispInfo->item;
	if (lvItem.pszText)
		*pResult = 1;
	else
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CXYZCollector::OnBnClickedBtnSaveastext()
{
	CString PtID, X, Y, Z, Loc;
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(TRUE, _T("txt"), _T("SelectedPoints.txt"), dwFlags, _T("Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Selecting Text File");
	myFileDlg.DoModal();

	CString myTXTFile = myFileDlg.GetPathName();
	ofstream To_Text(myTXTFile, ios::out);
	for (int i = 0; i < m_pa.GetSize(); i++)
	{
		PtID = m_pa[i]->PointId;
		X = m_pa[i]->Easting;
		Y = m_pa[i]->Northing;
		Z = m_pa[i]->Height;
		Loc = m_pa[i]->Location;
		To_Text << PtID << Y << X << Z << Loc << endl;
	}
}
