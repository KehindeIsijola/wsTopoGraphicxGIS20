#pragma once

using namespace _MapWinGIS;
using namespace System::Data;

// CAttributeTable dialog

class CAttributeTable : public CDialogEx
{
	DECLARE_DYNAMIC(CAttributeTable)

public:
	CAttributeTable(CDMap* map, long layerHandle, CWnd* pParent = NULL);   // standard constructor
	virtual ~CAttributeTable();

// Dialog Data
	enum { IDD = IDD_TABLE_DIALOG };
	CListCtrl	m_List;
    private: 
        int _layerHandle;
        CDMap* _map;
      //  ILayerPtr _ifeatureLayer;
        bool _showSelectedRows;
        int _index;
        IShapefilePtr _sf;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();

    void InsertItems();
    void Populate(IShapefilePtr sf);
//    std::wstring FromCLI(System::String^ input);

        /// <summary>
        /// Returns a <c>DataTable^</c>  Object containing 
        /// all values of present attributes.
        /// </summary>
        /// <returns>DataTable^</returns>
    gcroot <DataTable^> GetDataTable();
	void SetCell(HWND hWnd1, CString value, int nRow, int nCol);
	CString GetItemText(HWND hWnd, int nItem, int nSubItem) const;
   CString GetDefaultValue(_MapWinGIS::FieldType type);
   CString GetShortFieldType(_MapWinGIS::FieldType type);
   bool FieldExist(IShapefilePtr _sf, BSTR fieldName);
    bool Save();

	int nItem, nSubItem;
	CStringArray m_names;
	CStringArray m_values;
	DECLARE_MESSAGE_MAP()
	afx_msg void OnCancelMode();
	afx_msg void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
public:
    afx_msg void OnBnClickedMfcbtnZoomtoselected();
    afx_msg void OnBnClickedMfcbtnShowselected();
    afx_msg void OnBnClickedMfcbtnOpenfieldcalculator();
    afx_msg void OnBnClickedMfcbtnOpenquerybuilder();
    afx_msg void OnBnClickedMfcbtnImportfield();
    afx_msg void OnBnClickedMfcbtnShapefile();
    afx_msg void OnBnClickedMfcbtnJoinexternal();
    afx_msg void OnBnClickedApply();
 
           
        private:
        /*const */CString IndexField;
        /*const */int IndexValue;
        CMapStringToString  attributes;
        int Count();
        bool ColumnExists(LPCTSTR columnName);

public:

        /// <summary>
        /// Returns a <c>object</c> array containing 
        /// all values of present attributes.
        /// </summary>
        /// <returns></returns>
    CStringArray* GetNames();
        /// <summary>
        /// Returns a <c>object</c> array containing 
        /// all values of present attributes.
        /// </summary>
        /// <returns></returns>
    CStringArray*  GetValues();
        /// <summary>
        /// Verifies if attribute specified already exists.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <returns></returns>
        bool Exists(LPCTSTR attributeName);

        /// <summary>
        /// Build a field with the given value and add it to attributes table.        
        /// </summary>
        /// <param name="attributeName">Name of the new attribute.</param>        
        /// <param name="attributeValue">Value for attribute (can be null).</param>
        /// <exception cref="ArgumentException">If attribute already exists.</exception>
        void AddAttribute(LPCTSTR attributeName, LPCTSTR& attributeValue);
        /// <summary>
        /// Delete the specified attribute from the table.
        /// </summary>
        /// <param name="attributeName"></param>       
        void DeleteAttribute(LPCTSTR attributeName);
        /// <summary>
        /// Return the <c>System.Type</c> of the specified attribute, 
        /// useful for casting values retrieved with GetValue methods.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <returns></returns>
        /// <summary>
        /// Get the value of the specified attribute.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <returns></returns>
        LPCTSTR GetValue(LPCTSTR attributeName);
        
        /// <summary>
        /// Set the value of the specified attribute.
        /// </summary>
        /// <param name="attributeName"></param>
        /// <param name="attributeValue"></param>
        void SetValue(LPCTSTR attributeName, LPCTSTR& attributeValue);
        LPCTSTR GetValue( LPCTSTR& attribute);
 /*    


         Type GetType(LPCTSTR attributeName);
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
};
