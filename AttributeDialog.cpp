// AttributeDialog.cpp : implementation file
//

#include "stdafx.h"
#include "afxdialogex.h"
#include "TopoGraphicxGIS.h"
#include "AttributeDialog.h"
#include "tpms\tpms.h"

#include <math.h>
// CAttributeDialog dialog
using namespace _MapWinGIS;

IMPLEMENT_DYNAMIC(CAttributeDialog, CDialogEx)


CAttributeDialog::CAttributeDialog(IShapefilePtr sf, long shapeIndex, CWnd* pParent/*=NULL*/ )
	: CDialogEx(CAttributeDialog::IDD, pParent)
{
	_sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
    _sf = sf;
    _shapeIndex = shapeIndex;

}

CAttributeDialog::~CAttributeDialog()
{
}


// CAttributeDialog message handlers
void CAttributeDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAttributeDialog)
	DDX_Control(pDX, IDC_ATTRIBLIST, m_List);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAttributeDialog, CDialogEx)
	//{{AFX_MSG_MAP(CAttributeDialog)
//	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
//	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, OK)
	ON_BN_CLICKED(IDC_BUTTON2, OnExit)
	ON_NOTIFY(NM_CLICK, IDC_ATTRIBLIST, OnClickList)
	//}}AFX_MSG_MAP
    ON_BN_CLICKED(IDC_BUTTON3, &CAttributeDialog::OnBnClickedButton3)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAttributeDialog message handlers

BOOL CAttributeDialog::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	//Set the style to listControl
	ListView_SetExtendedListViewStyle(::GetDlgItem(m_hWnd,IDC_ATTRIBLIST),LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); 
	InsertItems();
	::ShowWindow(::GetDlgItem(m_hWnd,IDC_EDIT1),SW_HIDE);


	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CAttributeDialog::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
// This function handles the ENTER key 
void CAttributeDialog::OnOK() 
{	
    CWnd* pwndCtrl = GetFocus();
    // get the control ID which is presently having the focus
	int ctrl_ID = pwndCtrl->GetDlgCtrlID();
	CString str;
    switch (ctrl_ID)
	{	//if the control is the EditBox	
        case IDC_EDIT1:
			//get the text from the EditBox
			GetDlgItemText(IDC_EDIT1,str);
			//set the value in the listContorl with the specified Item & SubItem values
			SetCell(::GetDlgItem (m_hWnd,IDC_ATTRIBLIST),str,nItem,nSubItem);
			::SendDlgItemMessage(m_hWnd,IDC_EDIT1,WM_KILLFOCUS,0,0);
			::ShowWindow(::GetDlgItem(m_hWnd,IDC_EDIT1),SW_HIDE);
            break;     
        default:
            break;
    }
}
void CAttributeDialog::OK() 
{
	CDialog::EndDialog (0);	
}

void CAttributeDialog::OnExit() 
{
	CDialog::EndDialog (0);	

}

// This function inserts the default values into the listControl
void CAttributeDialog::InsertItems()
{
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_ATTRIBLIST);

	// Set the LVCOLUMN structure with the required column information
	        LVCOLUMN list;
	        list.mask =  LVCF_TEXT |LVCF_WIDTH| LVCF_FMT |LVCF_SUBITEM;
	        list.fmt = LVCFMT_LEFT;
	        list.cx = 100;
	        list.pszText   = L"Field";
	        list.iSubItem = 0;
	        //Inserts the column
	        ::SendMessage(hWnd,LVM_INSERTCOLUMN, (WPARAM)0,(WPARAM)&list);
	
	        list.pszText   = L"Value";
	        list.iSubItem = 1;
	        ::SendMessage(hWnd  ,LVM_INSERTCOLUMN, (WPARAM)1,(WPARAM)&list);
            long g = _sf->NumFields;
            for (int i = 0; i < _sf->NumFields; i++)
            {
            VARIANT Val;
            VariantInit(&Val);

            CString name(_sf->Field[i]->Name);name.MakeUpper();
            FieldType fieldType = _sf->Field[i]->Type;
// Inserts first Row with four column .
	            SetCell(hWnd,name,i,0);

            HRESULT hResult = _sf->get_CellValue((long)i, (long)_shapeIndex, &Val);
            CString s;
            switch (Val.vt)
            {
                case VT_BSTR:
                    {
                    s = CString(Val.bstrVal);
                        break;
                    }
                case VT_I4:
                    {
                    s.Format(_T("%d"),Val.intVal);
                        break;
                    }
                case VT_R8:
                    {
                    s.Format(_T("%f"),Val.dblVal);
                        break;
                    }
            }
                if(!s.IsEmpty())
                    SetCell(hWnd,s,i,1);
                else 
                    SetCell(hWnd,GetDefaultValue(fieldType),i,1);
                VariantClear(&Val);
        }

}


void CAttributeDialog::SetCell(HWND hWnd1, CString value, int nRow, int nCol)
{
	TCHAR     szString [256];
	wsprintf(szString,value ,0);

	//Fill the LVITEM structure with the values given as parameters.
	LVITEM lvItem;
	lvItem.mask = LVIF_TEXT;
	lvItem.iItem = nRow;
	lvItem.pszText = szString;
	lvItem.iSubItem = nCol;
	if(nCol >0)
	//set the value of listItem
	::SendMessage(hWnd1,LVM_SETITEM, (WPARAM)0,(WPARAM)&lvItem);
	else
	//Insert the value into List
	ListView_InsertItem(hWnd1,&lvItem);

}


void CAttributeDialog::OnClickList(NMHDR* pNMHDR, LRESULT* pResult) 
{

	Invalidate();
	HWND hWnd1 =  ::GetDlgItem (m_hWnd,IDC_ATTRIBLIST);
	LPNMITEMACTIVATE temp = (LPNMITEMACTIVATE) pNMHDR;
	RECT rect;
	//get the row number
	nItem = temp->iItem;
	//get the column number
	nSubItem = temp->iSubItem;
	if(nSubItem == 0 || nSubItem == -1 || nItem == -1)
		return ;
	//Retrieve the text of the selected subItem from the list
	CString str = GetItemText(hWnd1,nItem ,nSubItem);

	RECT rect1,rect2;
	// this macro is used to retrieve the Rectanle of the selected SubItem
	ListView_GetSubItemRect(hWnd1,temp->iItem,temp->iSubItem,LVIR_BOUNDS,&rect);
	//Get the Rectange of the listControl
	::GetWindowRect(temp->hdr.hwndFrom,&rect1);
	//Get the Rectange of the Dialog
	::GetWindowRect(m_hWnd,&rect2);

	int x=rect1.left-rect2.left;
	int y=rect1.top-rect2.top;
	
	if(nItem != -1)	
	::SetWindowPos(::GetDlgItem(m_hWnd,IDC_EDIT1),HWND_TOP,rect.left+x,rect.top +4,rect.right-rect.left - 3,rect.bottom-rect.top -1,NULL);
	::ShowWindow(::GetDlgItem(m_hWnd,IDC_EDIT1),SW_SHOW);
	::SetFocus(::GetDlgItem(m_hWnd,IDC_EDIT1));
	//Draw a Rectangle around the SubItem
	::Rectangle(::GetDC(temp->hdr.hwndFrom),rect.left,rect.top-1,rect.right,rect.bottom);
	//Set the listItem text in the EditBox
	::SetWindowText(::GetDlgItem(m_hWnd,IDC_EDIT1),str);
	*pResult = 0;
}

//this function will returns the item text depending on the item and SubItem Index
CString CAttributeDialog::GetItemText(HWND hWnd, int nItem, int nSubItem) const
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
		nRes  = (int)::SendMessage(hWnd, LVM_GETITEMTEXT, (WPARAM)nItem,
			(LPARAM)&lvi);
	} while (nRes == nLen-1);
	str.ReleaseBuffer();
	return str;
}

CString CAttributeDialog::GetDefaultValue(FieldType type)
    {
        switch (type)
        {
            case FieldType::INTEGER_FIELD:
			{
				CString s("0");
				return s;
			}
			case FieldType::DOUBLE_FIELD:
			{
				CString s("0.0");
				return s;
			}
			case FieldType::STRING_FIELD:
            default:
			{
				CString s("");
				return s;
			}
		}
    }

CString CAttributeDialog::GetShortFieldType(FieldType type)
    {
        switch (type)
        {
            case FieldType::INTEGER_FIELD:
			{
				CString s("i");
				return s;
			}
            case FieldType::DOUBLE_FIELD:
			{
				CString s("d");
				return s;
			}
            case FieldType::STRING_FIELD:
            default:
			{
				CString s("s");
				return s;
			}
        }
    }

bool CAttributeDialog::Save()
{
	HWND hWnd1 =  ::GetDlgItem (m_hWnd,IDC_ATTRIBLIST);
    for (int i = 0; i < _sf->NumFields; i++)
    {
	//get the row number
	nItem = i;
	//get the column number
	nSubItem = 1;
	//Retrieve the text of the selected subItem from the list
	    CString str = GetItemText(hWnd1,nItem ,nSubItem);

        int fieldIndex = i;//(int)txt->Tag;
        IFieldPtr fld;
        fld.CreateInstance(__uuidof(Field));
        fld = _sf->Field[fieldIndex];
        VARIANT Val;
        VariantInit(&Val);
        switch (fld->Type)
        {
            case FieldType::STRING_FIELD:
                {
                    Val.vt = VT_BSTR;
                    Val.bstrVal = _bstr_t(str);
                    _sf->EditCellValue(fieldIndex, _shapeIndex, Val);
                    break;
                }
            case FieldType::INTEGER_FIELD:
                {
                    Val.vt = VT_I4;
           //         char* p;
                    int val = s2i(str);

                /*    if (*p != 0)
                    {
                        AfxMessageBox("Failed to parse integer value: " + str);
                        return false;
                    }*/
                    Val.intVal = val;
                    _sf->EditCellValue(fieldIndex, _shapeIndex, Val);
                    break;
                }
            case FieldType::DOUBLE_FIELD:
                {
                 //   char* p;
                    Val.vt = VT_R8;
                    double val = s2d(str);
          /*          if (*p != 0)
                    {
                        AfxMessageBox("Failed to parse double value: " + str);
                        return false;
                    }*/
                     Val.dblVal = val;
                    _sf->EditCellValue(fieldIndex, _shapeIndex, Val);
                    break;
                }
        }
    }
    return true;
}


void CAttributeDialog::OnBnClickedButton3()
    {
       Save();
    // TODO: Add your control notification handler code here
    }
