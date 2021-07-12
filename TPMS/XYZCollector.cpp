// XYZCollector.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "DataObject.h"
#include "XYZCollector.h"
#include "afxdialogex.h"

#define WM_USER_TABLEPROCESS (WM_USER + 20)

// CXYZCollector dialog

IMPLEMENT_DYNAMIC(CXYZCollector, CDialogEx)

CXYZCollector::CXYZCollector(CPointArray& pa, CWnd* pParent /*=NULL*/)
	: CDialogEx(CXYZCollector::IDD, pParent)
	, m_PointId(_T(""))
	, m_Location(_T(""))
	, m_nSelected(0)
	, m_Northing(_T(""))
	, m_Easting(_T(""))
	, m_Height(_T(""))
	, m_pParent(pParent)
	, m_ItemNo(_T("0"))
{
	m_pa.Append(pa);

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
	DDX_Control(pDX, IDC_EDIT_LOCATION, m_LocEditCtrl);
}


BEGIN_MESSAGE_MAP(CXYZCollector, CDialogEx)
	ON_NOTIFY(LVN_HOTTRACK, IDC_LIST_XYZ2, OnLvnHotTrackListCoordinateSelector)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_XYZ2, OnLvnKeydownListCoordinateSelector)
	ON_NOTIFY(NM_CLICK, IDC_LIST_XYZ2, OnNMClickListCoordinateSelector)
	ON_NOTIFY(NM_RETURN, IDC_LIST_XYZ2, OnNMReturnListCoordinateSelector)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_XYZ2, &CXYZCollector::OnLvnItemchangedListXyz2)
	ON_WM_SIZE()
	ON_BN_CLICKED(ID_BTN_DELETE, &CXYZCollector::OnBnClickedBtnDelete)
	ON_EN_CHANGE(IDC_EDIT_X, &CXYZCollector::OnEnChangeEditX)
	ON_EN_CHANGE(IDC_EDIT_Z, &CXYZCollector::OnEnChangeEditZ)
	ON_EN_CHANGE(IDC_EDIT_Y, &CXYZCollector::OnEnChangeEditY)
	ON_BN_CLICKED(IDOK, &CXYZCollector::OnOK)
	ON_BN_CLICKED(IDOK2, &CXYZCollector::OnBnClickedOk2)
	ON_BN_CLICKED(IDOK4, &CXYZCollector::OnBnClickedOk4)
	ON_EN_CHANGE(IDC_EDIT_ITNO, &CXYZCollector::OnEnChangeEditItno)
	ON_BN_CLICKED(IDOK5, &CXYZCollector::OnBnClickedOk5)
	ON_BN_CLICKED(IDC_BUTTON1, &CXYZCollector::OnBnClickedButton1)
	ON_EN_CHANGE(IDC_EDIT1, &CXYZCollector::OnEnChangeEditPID)
	ON_EN_CHANGE(IDC_EDIT_LOCATION, &CXYZCollector::OnEnChangeEditLocation)
END_MESSAGE_MAP()


// CXYZCollector message handlers


BOOL CXYZCollector::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString s;
	// TODO:  Add extra initialization here
	CStringArray sa;
	s.LoadString(IDS_POINTID_HEADER);//0
	sa.Add(s);
	s.LoadString(IDS_NORTHING_HEADER);//1
	sa.Add(s);
	s.LoadString(IDS_EASTING_HEADER);//2
	sa.Add(s);
	s.LoadString(IDS_HEIGHT_HEADER);//3
	sa.Add(s);
	s.LoadString(IDS_LOCATION);//4
	sa.Add(s);
	SetColumns(&m_xyzCollector2, sa);
	s = _T("Detected Duplicates Of ");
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
		m_rows.InsertAt(0, (WORD)po->Data);
		m_lns.InsertAt(0, (WORD)po->ListNo);
		InsertOneItem(sa);
	}
// Set the hot item to the first item only if no other item is 
// highlighted.
	if (m_xyzCollector2.GetHotItem() == -1)
		m_xyzCollector2.SetHotItem(0);	
	GetXYZ(0);
	// If the hover time is the default set to .05 sec.
		DWORD dwTime = m_xyzCollector2.GetHoverTime();
			if (dwTime == -1)
				m_xyzCollector2.SetHoverTime(50);
	/*
			for (int i = 0; i < m_cmbShapeType.GetCount(); i++)
			{
				CString s;
				m_cmbShapeType.GetLBText(i, s);
				int r = s.Find('(');
				m_cmbShapeType.InsertString(i, s.Left(r));
				m_cmbData.Add(s2i(s.Mid(r + 1, 2)));

			}*/
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

//helper functions
// function to insert item to list
void CXYZCollector::InsertOneItem(CStringArray& sa, bool bInsert)
{
	int Nelem = sa.GetSize();
	LVITEM lvitem;
	if(!m_xyzCollector2.GetItem(&lvitem))
		lvitem.iItem = Nelem-1;

	for (int i = 0; i < Nelem; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iSubItem = i;
		lvitem.pszText = sa[i].GetBuffer();
		if (bInsert)
		{
 		    lvitem.iItem = 0;
			if (!i)
				m_xyzCollector2.InsertItem(&lvitem);
			else
				m_xyzCollector2.SetItem(&lvitem);

		}
		else
		{
			m_xyzCollector2.SetItem(&lvitem);
		}
	}
	m_xyzCollector2.SetHotItem(0);


}
void CXYZCollector::AddOneItem(CStringArray& sa)
{

	int Nelem = sa.GetSize();
	int nItem = m_nSelected < m_pa.GetCount()? 0: Nelem;
	if(Nelem < 3)
		return;

	LVITEM lvitem;

	for (int i = 0; i < Nelem; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = nItem;
		lvitem.iSubItem = i;
		lvitem.pszText = sa[i].GetBuffer();
		if (!i)
			m_xyzCollector2.InsertItem(&lvitem);
		else
			m_xyzCollector2.SetItem(&lvitem);
	}
	m_xyzCollector2.SetHotItem(nItem);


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

	}

}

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
}

void CXYZCollector::OnNMClickListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	if(pNMHDR->idFrom != IDC_LIST_XYZ2)
		return;
//	m_nSelected = (int)m_xyzCollector2.GetFirstSelectedItemPosition() - 1;
//	GetXYZ(m_nSelected, false);
	*pResult = 0;
}

void CXYZCollector::OnNMReturnListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	if(pNMHDR->idFrom != IDC_LIST_XYZ2)
		return;
	int i = pNMHDR->code;
//	m_nSelected = (int)m_xyzCollector2.GetFirstSelectedItemPosition() - 1;
//	GetXYZ(m_nSelected, false);
	*pResult = 0;
}

void CXYZCollector::OnLvnItemchangedListXyz2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
//	m_nSelected = pNMLV->iItem;
//	GetXYZ(m_nSelected. false);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CXYZCollector::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if(m_xyzCollector2)
		m_xyzCollector2.MoveWindow(10, 20, cx - 10, cy - 20);

	// TODO: Add your message handler code here
}

void CXYZCollector::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	//GetXYZ((m_nSelected = m_xyzCollector2.GetHotItem()));
	if(m_nSelected == -1)
		return;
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
	}
	delete po;
	GetXYZ(m_nSelected);

	CDialogEx::OnOK();
}

void CXYZCollector::OnBnClickedBtnDelete()
{
	if(m_nSelected == -1)
		return;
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

void CXYZCollector::OnEnChangeEditX()
{
//	if (m_xyzCollector2.GetItemCount() == 0)
//		return;

	GetXYZ(m_nSelected, false);
	/*
	CStringArray sa;
	bool bInsert = false;// to add
	sa.SetSize(0);
	sa.Add(m_PointId);
	sa.Add(m_Northing); bool fn = !m_Northing.IsEmpty();
	sa.Add(m_Easting); bool fe = !m_Easting.IsEmpty();
	sa.Add(m_Height); bool fh = !m_Height.IsEmpty();
	sa.Add(_T(""));
	if (fn & fe & fh)
	{
	m_rows.InsertAt(m_nSelected, (WORD)m_nSelected);
	m_lns.InsertAt(m_nSelected, (WORD)m_nSelected);
	InsertOneItem(sa, bInsert);
	}
	*/
}

void CXYZCollector::OnEnChangeEditZ()
{
//	if (m_xyzCollector2.GetItemCount() == 0)
//		return;

	GetXYZ(m_nSelected, false);
	/*
	CStringArray sa;
	bool bInsert = false;// to add
	sa.SetSize(0);
	sa.Add(m_PointId);
	sa.Add(m_Northing); bool fn = !m_Northing.IsEmpty();
	sa.Add(m_Easting); bool fe = !m_Easting.IsEmpty();
	sa.Add(m_Height); bool fh = !m_Height.IsEmpty();
	sa.Add(_T(""));
	if (fn & fe & fh)
	{
	m_rows.InsertAt(m_nSelected, (WORD)m_nSelected);
	m_lns.InsertAt(m_nSelected, (WORD)m_nSelected);
	InsertOneItem(sa, bInsert);
	}
	*/
}

void CXYZCollector::OnEnChangeEditY()
{
//	if (m_xyzCollector2.GetItemCount() == 0)
//		return;

	GetXYZ(m_nSelected, false);
	/*
	CStringArray sa;
	bool bInsert = false;// to add
	sa.SetSize(0);
	sa.Add(m_PointId);
	sa.Add(m_Northing); bool fn = !m_Northing.IsEmpty();
	sa.Add(m_Easting); bool fe = !m_Easting.IsEmpty();
	sa.Add(m_Height); bool fh = !m_Height.IsEmpty();
	sa.Add(_T(""));
	if (fn & fe & fh)
	{
	m_rows.InsertAt(m_nSelected, (WORD)m_nSelected);
	m_lns.InsertAt(m_nSelected, (WORD)m_nSelected);
	InsertOneItem(sa, bInsert);
	}
	*/

//	LVITEM lvitem;
//
//		lvitem.mask = LVIF_TEXT;
//		lvitem.iItem = m_nSelected;
//		lvitem.iSubItem = 1;
//		lvitem.pszText = m_Northing.GetBuffer();
 //        m_xyzCollector2.SetItem(&lvitem);
	// TODO:  Add your control notification handler code here
}

void CXYZCollector::OnBnClickedOk2()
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

void CXYZCollector::OnBnClickedOk4()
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

void CXYZCollector::OnBnClickedOk5()
{
	GetXYZ(m_nSelected);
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

void CXYZCollector::OnBnClickedButton1()
{
	bool bInsert = false;// to add
	CStringArray sa;
	GetXYZ(m_nSelected, false);
	sa.SetSize(0);
	sa.Add(m_PointId);
	sa.Add(m_Northing); bool fn = m_Northing.IsEmpty();
	sa.Add(m_Easting); bool fe = m_Easting.IsEmpty();
	sa.Add(m_Height); bool fh = m_Height.IsEmpty();
	sa.Add(_T(""));
	if (fn || fe || fh)
		return;
	else
	{
		m_rows.InsertAt(m_nSelected, (WORD)m_nSelected);
		m_lns.InsertAt(m_nSelected, (WORD)m_nSelected);
		InsertOneItem(sa, false);
	}
}

void CXYZCollector::OnEnChangeEditPID()
{
//	if (m_xyzCollector2.GetItemCount() == 0)
//		return;

	GetXYZ(m_nSelected, false);
/*
	CStringArray sa;
	bool bInsert = false;// to add
	sa.SetSize(0);
	sa.Add(m_PointId);
	sa.Add(m_Northing); bool fn = !m_Northing.IsEmpty();
	sa.Add(m_Easting); bool fe = !m_Easting.IsEmpty();
	sa.Add(m_Height); bool fh = !m_Height.IsEmpty();
	sa.Add(_T(""));
	if (fn & fe & fh)
	{
		m_rows.InsertAt(m_nSelected, (WORD)m_nSelected);
		m_lns.InsertAt(m_nSelected, (WORD)m_nSelected);
		InsertOneItem(sa, bInsert);
	}
	*/
}

void CXYZCollector::OnEnChangeEditLocation()
{
	GetXYZ(m_nSelected, false);
}
