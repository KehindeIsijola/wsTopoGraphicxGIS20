// LayerAttribFields.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "LayerAttribFields.h"
#include "afxdialogex.h"
#include "ComboItem.h"
#include "EditItem.h"
#include "EditList.h"
#include "tpms/TPMS.h"


// LayerAttribFields dialog

IMPLEMENT_DYNAMIC(CLayerAttribFields, CDialogEx)
// this function is sent to CEditList 
// there it is used to determine which type of ctrl to create 
// when cell is being edited

static int _List_Type(int col)
{
	if (col == 1)
		return CEditList::eCombo;
	// else :
	return CEditList::eEdit;
}



CLayerAttribFields::CLayerAttribFields(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_LAYERATTRIB, pParent)
{
	m_nSelected = -1;
}

CLayerAttribFields::~CLayerAttribFields()
{
}

void CLayerAttribFields::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_FIELDS, m_cList);
}


BEGIN_MESSAGE_MAP(CLayerAttribFields, CDialogEx)
	ON_NOTIFY(NM_CLICK, IDC_ATTRIBLIST, OnClickList)
	ON_BN_CLICKED(IDOK, &CLayerAttribFields::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CLayerAttribFields::OnBnClickedClear)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CLayerAttribFields::OnBnClickedRemove)
	ON_BN_CLICKED(ID_BTN_ADDROW, &CLayerAttribFields::OnBnClickedBtnAddrow)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_ATTRIBLIST, &CLayerAttribFields::OnItemchangedList)
END_MESSAGE_MAP()


// CLayerAttribFields message handlers


BOOL CLayerAttribFields::OnInitDialog()
{
	CDialogEx::OnInitDialog();
//	ListView_SetExtendedListViewStyle(::GetDlgItem(m_hWnd, IDC_LIST_FIELDS), LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	BuildList();
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerAttribFields::OnClickList(NMHDR* pNMHDR, LRESULT* pResult)
{

	Invalidate();
	HWND hWnd1 = ::GetDlgItem(m_hWnd, IDC_ATTRIBLIST);
	LPNMITEMACTIVATE temp = (LPNMITEMACTIVATE)pNMHDR;
	RECT rect;
	//get the row number
	m_nSelected = nItem = temp->iItem;
	//get the column number
	nSubItem = temp->iSubItem;
	if (nSubItem == 0 || nSubItem == -1 || nItem == -1)
		return;
	//Retrieve the text of the selected subItem from the list
	CString str = GetItemText(hWnd1, nItem, nSubItem);

	RECT rect1, rect2;
	// this macro is used to retrieve the Rectanle of the selected SubItem
	ListView_GetSubItemRect(hWnd1, temp->iItem, temp->iSubItem, LVIR_BOUNDS, &rect);
	//Get the Rectange of the listControl
	::GetWindowRect(temp->hdr.hwndFrom, &rect1);
	//Get the Rectange of the Dialog
	::GetWindowRect(m_hWnd, &rect2);

	int x = rect1.left - rect2.left;
	int y = rect1.top - rect2.top;

	if (nItem != -1)
		::SetWindowPos(::GetDlgItem(m_hWnd, IDC_EDIT1), HWND_TOP, rect.left + x, rect.top + 4, rect.right - rect.left - 3, rect.bottom - rect.top - 1, NULL);
	::ShowWindow(::GetDlgItem(m_hWnd, IDC_EDIT1), SW_SHOW);
	::SetFocus(::GetDlgItem(m_hWnd, IDC_EDIT1));
	//Draw a Rectangle around the SubItem
	::Rectangle(::GetDC(temp->hdr.hwndFrom), rect.left, rect.top - 1, rect.right, rect.bottom);
	//Set the listItem text in the EditBox
	::SetWindowText(::GetDlgItem(m_hWnd, IDC_EDIT1), str);
	*pResult = 0;
}

//this function will returns the item text depending on the item and SubItem Index
CString CLayerAttribFields::GetItemText(HWND hWnd, int nItem, int nSubItem) const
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

void CLayerAttribFields::BuildList()
{
	m_cList.SetExtendedStyle(m_cList.GetExtendedStyle() | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	// determine the columns 
	m_cList.InsertColumn(0, L"Field Name");
	m_cList.InsertColumn(1, L"Field Type");
	m_cList.InsertColumn(2, L"Width");
	m_cList.InsertColumn(3, L"Precision");
	m_cList.InsertColumn(4, L"Default Value");

	m_cList.SetColumnWidth(0, 100);
	m_cList.SetColumnWidth(1, 140);
	m_cList.SetColumnWidth(2, 70);
	m_cList.SetColumnWidth(3, 70);
	m_cList.SetColumnWidth(4, 70);

	// set functionality of list according to column
	m_cList.SetColumnType((fGetType)_List_Type);
	FieldTypes.Add(L"STRING_FIELD");
	FieldTypes.Add(L"INTEGER_FIELD");
	FieldTypes.Add(L"DOUBLE_FIELD");

	// insert string elements  for the ComboBox : 
	for (int i = 0; i < 3; i++)
		m_cList.m_strList.AddTail(FieldTypes[i]);

	// insert a dummy row
	InsertEmpty();


}

void CLayerAttribFields::InsertEmpty()
{
	int num = m_cList.GetItemCount();

	m_cList.InsertItem(num, L"");
	LVITEM lvItem;
	lvItem.iItem = num;
	lvItem.mask = LVIF_TEXT;
	lvItem.iSubItem = 2;
	lvItem.pszText = L"10";// default precision
	m_cList.InsertItem(&lvItem);
	lvItem.iSubItem = 3;
	lvItem.pszText = L"10";// default width
	m_cList.InsertItem(&lvItem);
	lvItem.iSubItem = 4;
	lvItem.pszText = L"";// default name
	m_cList.InsertItem(&lvItem);
}

void CLayerAttribFields::OnAdd()
{
	// TODO: Add your control notification handler code here
	InsertEmpty();
}

void CLayerAttribFields::OnItemchangedList(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int     iItem = pNMListView->iItem;
	int     iSubItem = pNMListView->iSubItem;

	// retrieve the FieldName & load corresponding cells with 
	// FieldType and Precision
	CString sFieldName = m_cList.GetItemText(iItem, 1);

	for (int i = 0; i < 3; i++)
	{
		if (sFieldName == FieldTypes[i])
		{

			m_cList.SetItemText(iItem, ePrecision, L"10");
			m_cList.SetItemText(iItem, eWidth, L"10");
			break;
		}
		else
		{
			m_cList.SetItemText(iItem, eDefault	, L"XX");

		}
	}


	*pResult = 0;
}


void CLayerAttribFields::OnBnClickedOk()
{
	m_FieldTypes.RemoveAll();
	m_FieldNames.RemoveAll();
	m_Precision.RemoveAll();
	m_FieldWidth.RemoveAll();
	m_DefaultValues.RemoveAll();

	for (int i = 0; i < m_cList.GetItemCount(); i++)
	{
		m_FieldNames.Add(m_cList.GetItemText(i, 0));
		m_FieldTypes.Add(m_cList.GetItemText(i, 1));
		m_FieldWidth.Add(s2i(m_cList.GetItemText(i, 2)));
		m_Precision.Add(s2i(m_cList.GetItemText(i, 3)));
		m_DefaultValues.Add(m_cList.GetItemText(i, 4));
	}
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CLayerAttribFields::OnBnClickedClear()
{
	// Delete all of the items from the list view control.
	m_cList.DeleteAllItems();
	ASSERT(m_cList.GetItemCount() == 0);	// TODO: Add your control notification handler code here
	m_FieldTypes.RemoveAll();
	m_FieldNames.RemoveAll();
	m_Precision.RemoveAll();
	m_FieldWidth.RemoveAll();
	m_DefaultValues.RemoveAll();
}


void CLayerAttribFields::OnBnClickedRemove()
{
	if (m_nSelected |= -1)
	{
		m_cList.DeleteItem(m_nSelected);
		m_FieldTypes.RemoveAt(m_nSelected);
		m_FieldNames.RemoveAt(m_nSelected);
		m_Precision.RemoveAt(m_nSelected);
		m_FieldWidth.RemoveAt(m_nSelected);
		m_DefaultValues.RemoveAt(m_nSelected);

	}
	// TODO: Add your control notification handler code here
}


void CLayerAttribFields::OnBnClickedBtnAddrow()
{

	InsertEmpty();
}
