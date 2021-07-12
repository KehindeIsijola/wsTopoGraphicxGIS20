// Machine generated IDispatch wrapper class(es) created with Add Class from Typelib Wizard

#import "C:\\Program Files\\Microsoft Office\\Office12\\MSACC.OLB" no_namespace
// CHyperlink wrapper class

class CHyperlink : public COleDispatchDriver
{
public:
	CHyperlink(){} // Calls COleDispatchDriver default constructor
	CHyperlink(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHyperlink(const CHyperlink& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// Attributes
public:

	// Operations
public:


	// _Hyperlink methods
public:
	CString get_SubAddress()
	{
		CString result;
		InvokeHelper(0x886, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_SubAddress(VARIANT& newValue)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x886, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, &newValue);
	}
	CString get_Address()
	{
		CString result;
		InvokeHelper(0x887, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_Address(VARIANT& newValue)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x887, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, &newValue);
	}
	void AddToFavorites()
	{
		InvokeHelper(0x888, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void Follow(BOOL NewWindow, BOOL AddHistory, VARIANT& ExtraInfo, long Method, LPCTSTR HeaderInfo)
	{
		static BYTE parms[] = VTS_BOOL VTS_BOOL VTS_VARIANT VTS_I4 VTS_BSTR ;
		InvokeHelper(0x889, DISPATCH_METHOD, VT_EMPTY, NULL, parms, NewWindow, AddHistory, &ExtraInfo, Method, HeaderInfo);
	}
	CString get_EmailSubject()
	{
		CString result;
		InvokeHelper(0x8a1, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_EmailSubject(VARIANT& newValue)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x8a1, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, &newValue);
	}
	CString get_ScreenTip()
	{
		CString result;
		InvokeHelper(0x8a3, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_ScreenTip(VARIANT& newValue)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x8a3, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, &newValue);
	}
	CString get_TextToDisplay()
	{
		CString result;
		InvokeHelper(0x8b7, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_TextToDisplay(VARIANT& newValue)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x8b7, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, &newValue);
	}
	void CreateNewDocument(LPCTSTR FileName, BOOL EditNow, BOOL Overwrite)
	{
		static BYTE parms[] = VTS_BSTR VTS_BOOL VTS_BOOL ;
		InvokeHelper(0x8b8, DISPATCH_METHOD, VT_EMPTY, NULL, parms, FileName, EditNow, Overwrite);
	}
	BOOL IsMemberSafe(long dispid)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x990, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, dispid);
		return result;
	}

	// _Hyperlink properties
public:

};
