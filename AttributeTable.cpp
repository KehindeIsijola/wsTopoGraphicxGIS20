// AttributeTable.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "AttributeTable.h"
#include "afxdialogex.h"
#include "tpms\tpms.h"

using namespace System;
using namespace _MapWinGIS;


// CAttributeTable dialog

IMPLEMENT_DYNAMIC(CAttributeTable, CDialogEx)

CAttributeTable::CAttributeTable(CDMap* map, long layerHandle, CWnd* pParent /*=NULL*/)
	: CDialogEx(CAttributeTable::IDD, pParent)
{
    _layerHandle = layerHandle;
    _map = map;
	Create(IDD, pParent);
    IndexField = "_NTS_ID_";
    IndexValue = 0;
}

CAttributeTable::~CAttributeTable()
{
}

void CAttributeTable::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TABLE_LIST, m_List);
}

void CAttributeTable::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialogEx::PostNcDestroy();
}

void CAttributeTable::OnCancelMode() 
{
	
	DestroyWindow();
	
}

BEGIN_MESSAGE_MAP(CAttributeTable, CDialogEx)
	ON_WM_KILLFOCUS()
	ON_WM_CANCELMODE()
	ON_NOTIFY(NM_CLICK, IDC_TABLE_LIST, OnClickList)
    ON_BN_CLICKED(IDC_MFCBTN_ZOOMTOSELECTED, &CAttributeTable::OnBnClickedMfcbtnZoomtoselected)
    ON_BN_CLICKED(IDC_MFCBTN_SHOWSELECTED, &CAttributeTable::OnBnClickedMfcbtnShowselected)
    ON_BN_CLICKED(IDC_MFCBTN_OPENFIELDCALCULATOR, &CAttributeTable::OnBnClickedMfcbtnOpenfieldcalculator)
    ON_BN_CLICKED(IDC_MFCBTN_OPENQUERYBUILDER, &CAttributeTable::OnBnClickedMfcbtnOpenquerybuilder)
    ON_BN_CLICKED(IDC_MFCBTN_IMPORTFIELD, &CAttributeTable::OnBnClickedMfcbtnImportfield)
    ON_BN_CLICKED(IDC_MFCBTN_SHAPEFILE, &CAttributeTable::OnBnClickedMfcbtnShapefile)
    ON_BN_CLICKED(IDC_MFCBTN_JOINEXTERNAL, &CAttributeTable::OnBnClickedMfcbtnJoinexternal)
    ON_BN_CLICKED(IDOK, &CAttributeTable::OnBnClickedApply)
END_MESSAGE_MAP()

void CAttributeTable::InsertItems()
{
	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_TABLE_LIST);
//	IShapefilePtr _sf;
    _sf.CreateInstance(__uuidof(_MapWinGIS::Shapefile));
    _sf = _map->get_Shapefile(_layerHandle);
	// Set the LVCOLUMN structure with the required column information
	        //Inserts the column
 	        LVCOLUMN list;
	        list.mask =  LVCF_TEXT |LVCF_WIDTH| LVCF_FMT |LVCF_SUBITEM;
	        list.fmt = LVCFMT_LEFT;
	        list.cx = 100;
	        list.iSubItem = 0;

           for (int i = _sf->NumFields-1; i >= 0; i--)
            {
                CString fieldname(_sf->Field[i]->Name);
                fieldname.MakeUpper();
	            list.pszText   = _bstr_t(fieldname);
	            ::SendMessage(hWnd,LVM_INSERTCOLUMN, (WPARAM)0,(WPARAM)&list);
            }
            
           for(int r = 0; r < _sf->NumShapes; r++)
               for (int c = 0; c < _sf->NumFields; c++)
            {

                FieldType fieldType = _sf->Field[c]->Type;
                VARIANT Val;
                VariantInit(&Val);

                HRESULT hResult = _sf->get_CellValue((long)c, (long)r, &Val);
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
                    SetCell(hWnd,s,r,c);
                else 
                    SetCell(hWnd,GetDefaultValue(fieldType),r,c);
                 VariantClear(&Val);
            }

}
void CAttributeTable::Populate(IShapefilePtr sf)
    {

	HWND hWnd = ::GetDlgItem(m_hWnd, IDC_TABLE_LIST);
    m_List.DeleteAllItems();
    _sf.CreateInstance(__uuidof(Shapefile));
    _sf->Union(false, sf, false);
	// Set the LVCOLUMN structure with the required column information
	        //Inserts the column
 	LVCOLUMN list;
	list.mask =  LVCF_TEXT |LVCF_WIDTH| LVCF_FMT |LVCF_SUBITEM;
	list.fmt = LVCFMT_LEFT;
	list.cx = 100;
	list.iSubItem = 0;

    for (int i = _sf->NumFields-1; i >= 0; i--)
    {
        CString fieldname(_sf->Field[i]->Name);
        fieldname.MakeUpper();
	    list.pszText   = _bstr_t(fieldname);
	    ::SendMessage(hWnd,LVM_INSERTCOLUMN, (WPARAM)0,(WPARAM)&list);
    }
            
    for(int r = 0; r < _sf->NumShapes; r++)
        for (int c = 0; c < _sf->NumFields; c++)
        {

        FieldType fieldType = _sf->Field[c]->Type;
        VARIANT Val;
        VariantInit(&Val);

        HRESULT hResult = _sf->get_CellValue((long)c, (long)r, &Val);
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
            SetCell(hWnd,s,r,c);
        else 
            SetCell(hWnd,GetDefaultValue(fieldType),r,c);
            VariantClear(&Val);
    }

}



void CAttributeTable::SetCell(HWND hWnd1, CString value, int nRow, int nCol)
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


void CAttributeTable::OnClickList(NMHDR* pNMHDR, LRESULT* pResult) 
{

	Invalidate();
	HWND hWnd1 =  ::GetDlgItem (m_hWnd,IDC_TABLE_LIST);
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
CString CAttributeTable::GetItemText(HWND hWnd, int nItem, int nSubItem) const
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

   CString CAttributeTable::GetDefaultValue(FieldType type)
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

    CString CAttributeTable::GetShortFieldType(FieldType type)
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

bool CAttributeTable::Save()
{
	HWND hWnd1 =  ::GetDlgItem (m_hWnd,IDC_TABLE_LIST);
	IShapefilePtr _sf;
    _sf.CreateInstance(__uuidof(Shapefile));
    _sf = _map->get_Shapefile(_layerHandle);
    long nShape = _sf->NumShapes;
    for(int _shapeIndex = 0; _shapeIndex < _sf->NumShapes; _shapeIndex++)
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
                    //    char* p;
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
                        Val.vt = VT_R8;
                    //    char* p;
                        double val = s2d(str);

/*                        if (*p != 0)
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

// CAttributeTable message handlers
BOOL CAttributeTable::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	//Set the style to listControl
	ListView_SetExtendedListViewStyle(::GetDlgItem(m_hWnd,IDC_TABLE_LIST),LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); 
	InsertItems();

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CAttributeTable::OnBnClickedMfcbtnZoomtoselected()
    {
    // TODO: Add your control notification handler code here
    }


void CAttributeTable::OnBnClickedMfcbtnShowselected()
    {
    // TODO: Add your control notification handler code here
    }


void CAttributeTable::OnBnClickedMfcbtnOpenfieldcalculator()
    {
    // TODO: Add your control notification handler code here
    }


void CAttributeTable::OnBnClickedMfcbtnOpenquerybuilder()
    {
    // TODO: Add your control notification handler code here
    }


void CAttributeTable::OnBnClickedMfcbtnImportfield()
    {

 //       private bool ImportFieldsFromDbf()
           BOOL filemustExist = true;
           TCHAR szFilters[]= _T("Rich Text Files (*.dbf)|*.DBF");
           CFileDialog dlg(TRUE,_T("dbf"),_T("*.dbf"),(filemustExist ? OFN_FILEMUSTEXIST : OFN_CREATEPROMPT) | OFN_HIDEREADONLY, szFilters, this);  
           
           IShapefilePtr sf;// = new FeatureSet();
	       sf.CreateInstance(__uuidof(Shapefile));

           IShapefilePtr sfTemp;// = new FeatureSet();
	       sfTemp.CreateInstance(__uuidof(Shapefile));

           // sfTemp->CopyFeatures(_sf, true);
            sfTemp->Union(false, _sf, false);

            if( dlg.DoModal() != IDOK)
                return;

            CString shapeFilePath2 = dlg.GetPathName();
            int count = shapeFilePath2.GetLength();
            shapeFilePath2.Left(shapeFilePath2.GetLength() - 4);// = shapeFilePath2.Remove(count - 4, 4);//remove the extension of the file
			shapeFilePath2.Append(shapeFilePath2);
			shapeFilePath2.Append(_T(".shp"));//add 
            sf->Open(_bstr_t(shapeFilePath2), nullptr);
            //fs.FillAttributes();//No need to fill since we take only schema.

            int noOfCol = sf->NumFields;//.DataTable.Columns.Count;
            //Add all column header
            for (int i = 0; i < noOfCol; i++)
            {
              //  DataColumn dtcol = new DataColumn(fs.DataTable.Columns[i].ColumnName, fs.DataTable.Columns[i].DataType);
                //sfTemp.DataTable.Columns.Contains(sf.DataTable.Columns[i].ColumnName) == false)
            //sfTemp.DataTable.Columns.Add(dtcol);
            if (!FieldExist(sfTemp, sf->Field[i]->GetName()))
                sf->EditAddField(sf->Field[i]->GetName(), sf->Field[i]->GetType(), sf->Field[i]->Precision, sf->Field[i]->Width);
            
            
            
            IShapefilePtr sfs;
            sfs.CreateInstance(__uuidof(Shapefile));
            sfs = sfTemp->Merge(false, sf, false);
            Populate(sfs);// fill ListView with new data;
            return;// true;
        }
    }

void CAttributeTable::OnBnClickedMfcbtnShapefile()
    {
    // TODO: Add your control notification handler code here
    }


void CAttributeTable::OnBnClickedMfcbtnJoinexternal()
    {
    // TODO: Add your control notification handler code here
    }

gcroot <DataTable^> CAttributeTable::GetDataTable()
        {
	        DataTable^ dataTable = gcnew DataTable();
	        DataRow^ row;
	        HWND hWnd = ::GetDlgItem(m_hWnd, IDC_TABLE_LIST);

            CHeaderCtrl* myHeaderCtrl = m_List.GetHeaderCtrl();
            int colCount = myHeaderCtrl->GetItemCount();
            HDITEM hdi;
            enum   { sizeOfBuffer = 256 };
            TCHAR  lpBuffer[sizeOfBuffer];

            hdi.mask = HDI_TEXT;
            hdi.pszText = lpBuffer;
            hdi.cchTextMax = sizeOfBuffer;
            if(colCount == 0)
                return nullptr;

            for (int i=0; i < colCount; i++)
            {
               myHeaderCtrl->GetItem(i, &hdi);
	// Create first column and add to the DataTable.
                System::String^ str = gcnew System::String(CString(hdi.pszText));
	            DataColumn^ column = gcnew DataColumn(str);
	            column->DataType = System::Type::GetType( "System.String");
	            column->AutoIncrement = false;
                column->Caption = gcnew System::String(hdi.pszText);
	            column->ReadOnly = true;
	            column->Unique = false;
	            // Add the column to the DataColumnCollection.
	            dataTable->Columns->Add(column);

             }

        for (int i=0; i < m_List.GetItemCount(); i++)
        {
		    row = dataTable->NewRow();
            for(int col = 0; col < colCount; col++)
            {
		        System::String^ str = gcnew System::String(GetItemText(hWnd, i, col));
                myHeaderCtrl->GetItem(col, &hdi);
                System::String^ colStr = gcnew System::String(hdi.pszText);
		        row[colStr] = str;
            }
		    dataTable->Rows->Add(row);
	    }
        return dataTable;
  }

void CAttributeTable::OnBnClickedApply()
    {
    // TODO: Add your control notification handler code here
    DataTable^ dataTable = GetDataTable();
	//DataRow^ row;
//            DataTable dt = dataGridView1.DataSource as DataTable;
            if (dataTable == nullptr) return;
            int noOfCol = dataTable->Columns->Count;
            if (noOfCol == 0)
            {
                AfxMessageBox(_T("NoRowInTable"));
                return;
            }

            //Add all column header
            for (int i = 0; i < dataTable->Columns->Count; i++)
            {
                DataColumn^ dtcol = gcnew DataColumn(dataTable->Columns[i]->ToString(), dataTable->Columns[i]->DataType);

            //    if (_sf.DataTable.Columns.Contains(dtcol->ColumnName) == false)//Do not copy if already exist
            //        _sf.DataTable.Columns.Add(dtcol);
            if (!FieldExist(_sf, _bstr_t(CString(dtcol->ColumnName))))
                _sf->EditAddField(_sf->Field[i]->GetName(), _sf->Field[i]->GetType(), _sf->Field[i]->Precision, _sf->Field[i]->Width);
            }


            //Add all the records
  /*          for(int r=0;r<dataTable->Rows->Count;r++)
            {
                //Create new datarow that match to the table.
             //   DataRow dr = _fs->DataTable.NewRow();
                //Add all the cloum field to that particular dataRow
                for (int i = 0; i < noOfCol; i++)
                {
                    VARIANT varValue; VariantInit(&varValue);

                    varValue.vt = VT_BSTR;
                   // _sf->Table->CellValue[r][i] = dataTable->Rows[r]->ItemArray[i];
                    System::String^ obj = gcnew System::String(dataTable->Rows[r]->ItemArray[i]);
                    BSTR val = _bstr_t(obj);
                    varValue.pbstrVal = &val;
                    varValue.bstrVal = val;
                  //   _sf->Field[r][i] = _bstr_t(CString(dataTable->Rows[r]->ItemArray[i]));
                   _sf->EditCellValue(i, r, varValue);
                   VariantClear(&varValue);
                }
            }*/
            _sf->Save(nullptr);
            return;
  //  CDialogEx::OnOK();
    }
/*
std::wstring CAttributeTable::CAttributeTable::FromCLI(System::String^ input)
    {
    std::wstring result;
    if( input != nullptr && input->Length >0)
        {
        cli::array<wchar_t>^ warr = input->ToCharArray();
        cli::pin_ptr<wchar_t> pin = &warr[0];
        result.assign(pin, input->Length);
        }
    return result;
    }*/
int CAttributeTable::Count()
    {
          return attributes.GetCount();
    }

/// <summary>
/// Returns a <c>string</c> array containing 
/// all names of present attributes.
/// </summary>
/// <returns></returns>
CStringArray* CAttributeTable::GetNames()
{
    int index = 0;
 //   CStringArray names;
    m_names.SetSize(Count());
    CMapStringToString::CPair* pCurVal;
    pCurVal = attributes.PGetFirstAssoc();
    while (pCurVal != NULL)
    {
            m_names[index++] = pCurVal->key;
            pCurVal= attributes.PGetNextAssoc(pCurVal);
    }          
    return &m_names;
}

CStringArray*  CAttributeTable::GetValues()
    {            
    int index = 0;
 //   CStringArray values;
    m_values.SetSize(Count());
    CMapStringToString::CPair* pCurVal;
    pCurVal = attributes.PGetFirstAssoc();
    while (pCurVal != NULL)
    {
            m_values[index++] = pCurVal->value;
            pCurVal= attributes.PGetNextAssoc(pCurVal);
    }          
    return &m_values;
}
        
/// <summary>
/// Verifies if attribute specified already exists.
/// </summary>
/// <param name="attributeName"></param>
/// <returns></returns>
bool CAttributeTable::Exists(LPCTSTR attributeName)
{               
    return attributes.LookupKey( attributeName, attributeName );
           
}

bool CAttributeTable::ColumnExists(LPCTSTR columnName)
    {
	LPCTSTR lpszmyString = columnName;

    CHeaderCtrl* myHeaderCtrl = m_List.GetHeaderCtrl();
    // Find the item whose text matches lpszmyString, and
    // return true if found;
    int    i, nCount = myHeaderCtrl->GetItemCount();
    HDITEM hdi;
    enum   { sizeOfBuffer = 256 };
    TCHAR  lpBuffer[sizeOfBuffer];
    bool   fFound = false;

    hdi.mask = HDI_TEXT;
    hdi.pszText = lpBuffer;
    hdi.cchTextMax = sizeOfBuffer;

    for (i=0; !fFound && (i < nCount); i++)
    {
        myHeaderCtrl->GetItem(i, &hdi);

        if (_tcsncmp(hdi.pszText, lpszmyString, sizeOfBuffer) == 0)
        {
//              _tcscpy_s(hdi.pszText, sizeOfBuffer, lpszmyString2);
//              myHeaderCtrl->SetItem(i, &hdi);
            fFound = true;
        }
        }
    return fFound;
}
bool CAttributeTable::FieldExist(IShapefilePtr _sf, BSTR fieldName)
    {
    return 0;
    }


void CAttributeTable::AddAttribute(LPCTSTR attributeName, LPCTSTR& attributeValue)
{

    CInvalidArgException ex;

    if (!Exists(attributeName))
    {
       TCHAR   szCause[255];
       CString strFormatted;

       ex.GetErrorMessage(szCause, 255);
       strFormatted = _T("Operation failed due to error: ");
       strFormatted += szCause;

       AfxMessageBox(strFormatted);
    }
    else
    {
         attributes.SetAt(attributeName, attributeValue);
    }
}        
void CAttributeTable::DeleteAttribute(LPCTSTR  attributeName)
{
    CInvalidArgException ex;

    if (!Exists(attributeName))
    {
       TCHAR   szCause[255];
       CString strFormatted;

       ex.GetErrorMessage(szCause, 255);
       strFormatted = _T("Operation failed due to error: ");
       strFormatted += szCause;

       AfxMessageBox(strFormatted);
    }
    else
    {
        attributes.RemoveKey(attributeName);
   }
}

/// <summary>
/// Get the value of the specified attribute.
/// </summary>
/// <param name="attributeName"></param>
/// <returns></returns>
LPCTSTR CAttributeTable::GetValue(LPCTSTR attributeName)
{
    CInvalidArgException ex;

    if (!Exists(attributeName))
    {
       TCHAR   szCause[255];
       CString strFormatted;

       ex.GetErrorMessage(szCause, 255);
       strFormatted = _T("Operation failed due to error: ");
       strFormatted += szCause;

       AfxMessageBox(strFormatted);
	   return (LPCTSTR)0;
    }
    else
    {
         return attributes[attributeName];
    }
	return (LPCTSTR)0;
}

/// <summary>
/// Set the value of the specified attribute.
/// </summary>
/// <param name="attributeName"></param>
/// <param name="attributeValue"></param>
void CAttributeTable::SetValue(LPCTSTR attributeName, LPCTSTR& attributeValue)
{
 
    CInvalidArgException ex;

    if (!Exists(attributeName))
    {
       TCHAR   szCause[255];
       CString strFormatted;

       ex.GetErrorMessage(szCause, 255);
       strFormatted = _T("Operation failed due to error: ");
       strFormatted += szCause;

       AfxMessageBox(strFormatted);
    }
    else
    {
    attributes[attributeName] = attributeValue;
    }
}
LPCTSTR CAttributeTable::GetValue( LPCTSTR& attributeName)
{
    CInvalidArgException ex;

    if (!Exists(attributeName))
    {
       TCHAR   szCause[255];
       CString strFormatted;

       ex.GetErrorMessage(szCause, 255);
       strFormatted = _T("Operation failed due to error: ");
       strFormatted += szCause;

       AfxMessageBox(strFormatted);
    }
    else
    {
         return attributes[attributeName];
    }
	return false;
}

/*        




        /// <summary>
        /// Return the <c>System.Type</c> of the specified attribute, 
        /// useful for casting values retrieved with GetValue methods.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <returns></returns>
        public virtual Type GetType(string attributeName)
        {
            if (!Exists(attributeName))
                throw new ArgumentException("Attribute " + attributeName + " not exists!");
            return attributes[attributeName].GetType();
        }


        /// <summary>
        /// Get / Set the value of the specified attribute.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <returns></returns>
        public virtual object this[string attributeName]
        {
            get
            {
                return GetValue(attributeName);
            }
            set
            {
                SetValue(attributeName, value);
            }
        }
*/