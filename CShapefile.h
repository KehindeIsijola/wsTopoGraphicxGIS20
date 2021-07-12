// Machine generated IDispatch wrapper class(es) created with Add Class from Typelib Wizard

//#import "C:\\dev\\MapWinGIS\\MapWinGIS.ocx" no_namespace
// CShapefile wrapper class

class CShapefile : public COleDispatchDriver
{
public:
	CShapefile(){} // Calls COleDispatchDriver default constructor
	CShapefile(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CShapefile(const CShapefile& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// Attributes
public:

	// Operations
public:


	// IShapefile methods
public:
	long get_NumShapes()
	{
		long result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_NumFields()
	{
		long result;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_Extents()
	{
		LPDISPATCH result;
		InvokeHelper(0x3, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	long get_ShapefileType()
	{
		long result;
		InvokeHelper(0x4, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_Shape(long ShapeIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, ShapeIndex);
		return result;
	}
	BOOL get_EditingShapes()
	{
		BOOL result;
		InvokeHelper(0x6, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	long get_LastErrorCode()
	{
		long result;
		InvokeHelper(0x7, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	CString get_CdlgFilter()
	{
		CString result;
		InvokeHelper(0x8, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_GlobalCallback()
	{
		LPDISPATCH result;
		InvokeHelper(0x9, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_GlobalCallback(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x9, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_Key()
	{
		CString result;
		InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_Key(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL Open(LPCTSTR ShapefileName, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0xb, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, cBack);
		return result;
	}
	BOOL CreateNew(LPCTSTR ShapefileName, long ShapefileType)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0xc, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, ShapefileType);
		return result;
	}
	BOOL SaveAs(LPCTSTR ShapefileName, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0xd, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, cBack);
		return result;
	}
	BOOL Close()
	{
		BOOL result;
		InvokeHelper(0xe, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL EditClear()
	{
		BOOL result;
		InvokeHelper(0xf, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL EditInsertShape(LPDISPATCH Shape, long * ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_PI4 ;
		InvokeHelper(0x10, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Shape, ShapeIndex);
		return result;
	}
	BOOL EditDeleteShape(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x11, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}
/*	BOOL SelectShapes(LPDISPATCH BoundBox, double Tolerance, long SelectMode, VARIANT * result)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_R8 VTS_I4 VTS_PVARIANT ;
		InvokeHelper(0x12, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, BoundBox, Tolerance, SelectMode, result);
		return result;
	}*/
	BOOL StartEditingShapes(BOOL StartEditTable, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH ;
		InvokeHelper(0x13, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, StartEditTable, cBack);
		return result;
	}
	BOOL StopEditingShapes(BOOL ApplyChanges, BOOL StopEditTable, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BOOL VTS_BOOL VTS_DISPATCH ;
		InvokeHelper(0x14, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ApplyChanges, StopEditTable, cBack);
		return result;
	}
	BOOL EditInsertField(LPDISPATCH NewField, long * FieldIndex, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_PI4 VTS_DISPATCH ;
		InvokeHelper(0x16, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, NewField, FieldIndex, cBack);
		return result;
	}
	BOOL EditDeleteField(long FieldIndex, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x17, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, FieldIndex, cBack);
		return result;
	}
	BOOL EditCellValue(long FieldIndex, long ShapeIndex, VARIANT& newVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_I4 VTS_VARIANT ;
		InvokeHelper(0x18, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, FieldIndex, ShapeIndex, &newVal);
		return result;
	}
	BOOL StartEditingTable(LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x19, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, cBack);
		return result;
	}
	BOOL StopEditingTable(BOOL ApplyChanges, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH ;
		InvokeHelper(0x1a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ApplyChanges, cBack);
		return result;
	}
	LPDISPATCH get_Field(long FieldIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1b, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, FieldIndex);
		return result;
	}
	VARIANT get_CellValue(long FieldIndex, long ShapeIndex)
	{
		VARIANT result;
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x1c, DISPATCH_PROPERTYGET, VT_VARIANT, (void*)&result, parms, FieldIndex, ShapeIndex);
		return result;
	}
	BOOL get_EditingTable()
	{
		BOOL result;
		InvokeHelper(0x1d, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	CString get_ErrorMsg(long ErrorCode)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x15, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, ErrorCode);
		return result;
	}
	long get_FileHandle()
	{
		long result;
		InvokeHelper(0x1e, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	CString get_Filename()
	{
		CString result;
		InvokeHelper(0x1f, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH QuickPoint(long ShapeIndex, long pointIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x20, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, ShapeIndex, pointIndex);
		return result;
	}
	LPDISPATCH QuickExtents(long ShapeIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x21, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, ShapeIndex);
		return result;
	}
	SAFEARRAY * QuickPoints(long ShapeIndex, long * numPoints)
	{
		static BYTE parms[] = VTS_I4 VTS_PI4 ;
		InvokeHelper(0x22, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ShapeIndex, numPoints);
	}
	BOOL PointInShape(long ShapeIndex, double x, double y)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 ;
		InvokeHelper(0x23, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapeIndex, x, y);
		return result;
	}
	long PointInShapefile(double x, double y)
	{
		long result;
		static BYTE parms[] = VTS_R8 VTS_R8 ;
		InvokeHelper(0x24, DISPATCH_METHOD, VT_I4, (void*)&result, parms, x, y);
		return result;
	}
	BOOL BeginPointInShapefile()
	{
		BOOL result;
		InvokeHelper(0x25, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void EndPointInShapefile()
	{
		InvokeHelper(0x26, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	CString get_Projection()
	{
		CString result;
		InvokeHelper(0x27, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_Projection(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x27, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_FieldByName(LPCTSTR FieldName)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x28, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, FieldName);
		return result;
	}
	long get_numPoints(long ShapeIndex)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x29, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, ShapeIndex);
		return result;
	}
	BOOL CreateNewWithShapeID(LPCTSTR ShapefileName, long ShapefileType)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x2a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, ShapefileType);
		return result;
	}
	BOOL get_UseSpatialIndex()
	{
		BOOL result;
		InvokeHelper(0x2b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_UseSpatialIndex(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x2b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL CreateSpatialIndex(LPCTSTR ShapefileName)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2c, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName);
		return result;
	}
	BOOL get_HasSpatialIndex()
	{
		BOOL result;
		InvokeHelper(0x2d, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_HasSpatialIndex(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x2d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL Resource(LPCTSTR newShpPath)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, newShpPath);
		return result;
	}
	BOOL get_CacheExtents()
	{
		BOOL result;
		InvokeHelper(0x2f, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_CacheExtents(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x2f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL RefreshExtents()
	{
		BOOL result;
		InvokeHelper(0x30, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL RefreshShapeExtents(long ShapeId)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x31, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapeId);
		return result;
	}
	BOOL get_UseQTree()
	{
		BOOL result;
		InvokeHelper(0x33, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_UseQTree(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x33, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL Save(LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x34, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, cBack);
		return result;
	}
	BOOL IsSpatialIndexValid()
	{
		BOOL result;
		InvokeHelper(0x35, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_SpatialIndexMaxAreaPercent(double newValue)
	{
		static BYTE parms[] = VTS_R8 ;
		InvokeHelper(0x36, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	double get_SpatialIndexMaxAreaPercent()
	{
		double result;
		InvokeHelper(0x36, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
		return result;
	}
	BOOL get_CanUseSpatialIndex(LPDISPATCH pArea)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x37, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, pArea);
		return result;
	}
	LPDISPATCH GetIntersection(BOOL SelectedOnlyOfThis, LPDISPATCH sf, BOOL SelectedOnly, long FileType, LPDISPATCH cBack)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x38, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlyOfThis, sf, SelectedOnly, FileType, cBack);
		return result;
	}
/*	BOOL SelectByShapefile(LPDISPATCH sf, long Relation, BOOL SelectedOnly, VARIANT * result, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_I4 VTS_BOOL VTS_PVARIANT VTS_DISPATCH ;
		InvokeHelper(0x39, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, sf, Relation, SelectedOnly, result, cBack);
		return result;
	}*/
	long get_NumSelected()
	{
		long result;
		InvokeHelper(0x3a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	BOOL get_ShapeSelected(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeSelected(long ShapeIndex, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x3b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	LPDISPATCH get_SelectionDrawingOptions()
	{
		LPDISPATCH result;
		InvokeHelper(0x3c, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_SelectionDrawingOptions(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void SelectAll()
	{
		InvokeHelper(0x3e, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void SelectNone()
	{
		InvokeHelper(0x3f, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void InvertSelection()
	{
		InvokeHelper(0x40, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	LPDISPATCH Dissolve(long FieldIndex, BOOL SelectedOnly)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x41, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, FieldIndex, SelectedOnly);
		return result;
	}
	LPDISPATCH get_Labels()
	{
		LPDISPATCH result;
		InvokeHelper(0x42, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_Labels(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x42, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long GenerateLabels(long FieldIndex, long Method, BOOL LargestPartOnly)
	{
		long result;
		static BYTE parms[] = VTS_I4 VTS_I4 VTS_BOOL ;
		InvokeHelper(0x43, DISPATCH_METHOD, VT_I4, (void*)&result, parms, FieldIndex, Method, LargestPartOnly);
		return result;
	}
	LPDISPATCH Clone()
	{
		LPDISPATCH result;
		InvokeHelper(0x44, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_DefaultDrawingOptions()
	{
		LPDISPATCH result;
		InvokeHelper(0x45, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_DefaultDrawingOptions(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x45, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_Categories()
	{
		LPDISPATCH result;
		InvokeHelper(0x46, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_Categories(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x46, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_Charts()
	{
		LPDISPATCH result;
		InvokeHelper(0x47, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_Charts(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x47, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_ShapeCategory(long ShapeIndex)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x48, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeCategory(long ShapeIndex, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x48, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	LPDISPATCH get_Table()
	{
		LPDISPATCH result;
		InvokeHelper(0x49, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	CString get_VisibilityExpression()
	{
		CString result;
		InvokeHelper(0x4a, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_VisibilityExpression(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x4a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL get_FastMode()
	{
		BOOL result;
		InvokeHelper(0x4b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_FastMode(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x4b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_MinDrawingSize()
	{
		long result;
		InvokeHelper(0x4c, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_MinDrawingSize(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_SourceType()
	{
		long result;
		InvokeHelper(0x4d, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH BufferByDistance(double Distance, long nSegments, BOOL SelectedOnly, BOOL MergeResults)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_R8 VTS_I4 VTS_BOOL VTS_BOOL ;
		InvokeHelper(0x4e, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Distance, nSegments, SelectedOnly, MergeResults);
		return result;
	}
	long get_GeometryEngine()
	{
		long result;
		InvokeHelper(0x4f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_GeometryEngine(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH Difference(BOOL SelectedOnlySubject, LPDISPATCH sfOverlay, BOOL SelectedOnlyOverlay)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x50, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlySubject, sfOverlay, SelectedOnlyOverlay);
		return result;
	}
	LPDISPATCH Clip(BOOL SelectedOnlySubject, LPDISPATCH sfOverlay, BOOL SelectedOnlyOverlay)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x51, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlySubject, sfOverlay, SelectedOnlyOverlay);
		return result;
	}
	LPDISPATCH SymmDifference(BOOL SelectedOnlySubject, LPDISPATCH sfOverlay, BOOL SelectedOnlyOverlay)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x52, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlySubject, sfOverlay, SelectedOnlyOverlay);
		return result;
	}
	LPDISPATCH Union(BOOL SelectedOnlySubject, LPDISPATCH sfOverlay, BOOL SelectedOnlyOverlay)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x53, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlySubject, sfOverlay, SelectedOnlyOverlay);
		return result;
	}
	LPDISPATCH ExplodeShapes(BOOL SelectedOnly)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x54, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnly);
		return result;
	}
	LPDISPATCH AggregateShapes(BOOL SelectedOnly, long FieldIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_I4 ;
		InvokeHelper(0x55, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnly, FieldIndex);
		return result;
	}
	LPDISPATCH ExportSelection()
	{
		LPDISPATCH result;
		InvokeHelper(0x56, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH Sort(long FieldIndex, BOOL Ascending)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x57, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, FieldIndex, Ascending);
		return result;
	}
	LPDISPATCH Merge(BOOL SelectedOnlyThis, LPDISPATCH sf, BOOL SelectedOnly)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x58, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnlyThis, sf, SelectedOnly);
		return result;
	}
	unsigned long get_SelectionColor()
	{
		unsigned long result;
		InvokeHelper(0x59, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
		return result;
	}
	void put_SelectionColor(unsigned long newValue)
	{
		static BYTE parms[] = VTS_UI4 ;
		InvokeHelper(0x59, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_SelectionAppearance()
	{
		long result;
		InvokeHelper(0x5a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_SelectionAppearance(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_CollisionMode()
	{
		long result;
		InvokeHelper(0x5b, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_CollisionMode(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned char get_SelectionTransparency()
	{
		unsigned char result;
		InvokeHelper(0x5c, DISPATCH_PROPERTYGET, VT_UI1, (void*)&result, NULL);
		return result;
	}
	void put_SelectionTransparency(unsigned char newValue)
	{
		static BYTE parms[] = VTS_UI1 ;
		InvokeHelper(0x5c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_StopExecution(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x5d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString Serialize(BOOL SaveSelection)
	{
		CString result;
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x5e, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, SaveSelection);
		return result;
	}
	void Deserialize(BOOL LoadSelection, LPCTSTR newVal)
	{
		static BYTE parms[] = VTS_BOOL VTS_BSTR ;
		InvokeHelper(0x5f, DISPATCH_METHOD, VT_EMPTY, NULL, parms, LoadSelection, newVal);
	}
	LPDISPATCH get_GeoProjection()
	{
		LPDISPATCH result;
		InvokeHelper(0x60, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_GeoProjection(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x60, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH Reproject(LPDISPATCH newProjection, long * reprojectedCount)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_DISPATCH VTS_PI4 ;
		InvokeHelper(0x61, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, newProjection, reprojectedCount);
		return result;
	}
	BOOL ReprojectInPlace(LPDISPATCH newProjection, long * reprojectedCount)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_PI4 ;
		InvokeHelper(0x62, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, newProjection, reprojectedCount);
		return result;
	}
	LPDISPATCH SimplifyLines(double Tolerance, BOOL SelectedOnly)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_R8 VTS_BOOL ;
		InvokeHelper(0x63, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Tolerance, SelectedOnly);
		return result;
	}
	BOOL FixUpShapes(LPDISPATCH * retVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_PDISPATCH ;
		InvokeHelper(0x64, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, retVal);
		return result;
	}
	long EditAddShape(LPDISPATCH Shape)
	{
		long result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x65, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Shape);
		return result;
	}
	long EditAddField(LPCTSTR Name, long Type, long Precision, long Width)
	{
		long result;
		static BYTE parms[] = VTS_BSTR VTS_I4 VTS_I4 VTS_I4 ;
		InvokeHelper(0x66, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Name, Type, Precision, Width);
		return result;
	}
	BOOL GetRelatedShapes(long referenceIndex, long Relation, VARIANT * resultArray)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_I4 VTS_PVARIANT ;
		InvokeHelper(0x67, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, referenceIndex, Relation, resultArray);
		return result;
	}
	BOOL GetRelatedShapes2(LPDISPATCH referenceShape, long Relation, VARIANT * resultArray)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_I4 VTS_PVARIANT ;
		InvokeHelper(0x68, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, referenceShape, Relation, resultArray);
		return result;
	}
	BOOL get_Identifiable()
	{
		BOOL result;
		InvokeHelper(0x69, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_Identifiable(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x69, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH Segmentize()
	{
		LPDISPATCH result;
		InvokeHelper(0x6a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	BOOL GetClosestVertex(double x, double y, double maxDistance, long * ShapeIndex, long * pointIndex, double * Distance)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_PI4 VTS_PI4 VTS_PR8 ;
		InvokeHelper(0x6b, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, x, y, maxDistance, ShapeIndex, pointIndex, Distance);
		return result;
	}
	BOOL HasInvalidShapes()
	{
		BOOL result;
		InvokeHelper(0x6d, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	CString get_ShapeCategory2(long ShapeIndex)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x6e, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeCategory2(long ShapeIndex, LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x6e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	LPDISPATCH get_ShapeCategory3(long ShapeIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x6f, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeCategory3(long ShapeIndex, LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x6f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	BOOL Dump(LPCTSTR ShapefileName, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0x70, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, cBack);
		return result;
	}
	BOOL LoadDataFrom(LPCTSTR ShapefileName, LPDISPATCH cBack)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0x71, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapefileName, cBack);
		return result;
	}
	LPDISPATCH get_LastInputValidation()
	{
		LPDISPATCH result;
		InvokeHelper(0x72, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_LastOutputValidation()
	{
		LPDISPATCH result;
		InvokeHelper(0x73, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void ClearCachedGeometries()
	{
		InvokeHelper(0x74, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	LPDISPATCH AggregateShapesWithStats(BOOL SelectedOnly, long FieldIndex, LPDISPATCH statOperations)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x75, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, SelectedOnly, FieldIndex, statOperations);
		return result;
	}
	LPDISPATCH DissolveWithStats(long FieldIndex, BOOL SelectedOnly, LPDISPATCH statOperations)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BOOL VTS_DISPATCH ;
		InvokeHelper(0x76, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, FieldIndex, SelectedOnly, statOperations);
		return result;
	}
	BOOL get_ShapeVisible(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x77, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}
	double get_ShapeRotation(long ShapeIndex)
	{
		double result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x78, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeRotation(long ShapeIndex, double newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 ;
		InvokeHelper(0x78, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	BOOL get_Volatile()
	{
		BOOL result;
		InvokeHelper(0x79, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_Volatile(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x79, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL EditUpdateShape(long ShapeIndex, LPDISPATCH shpNew)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x7a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ShapeIndex, shpNew);
		return result;
	}
	BOOL get_ShapeModified(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x7b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeModified(long ShapeIndex, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x7b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	BOOL get_InteractiveEditing()
	{
		BOOL result;
		InvokeHelper(0x7d, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_InteractiveEditing(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x7d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL get_ShapeIsHidden(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x7e, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}
	void put_ShapeIsHidden(long ShapeIndex, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x7e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, ShapeIndex, newValue);
	}
	BOOL get_Snappable()
	{
		BOOL result;
		InvokeHelper(0x7f, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	void put_Snappable(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x7f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString Serialize2(BOOL SaveSelection, BOOL SerializeCategories)
	{
		CString result;
		static BYTE parms[] = VTS_BOOL VTS_BOOL ;
		InvokeHelper(0x80, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, SaveSelection, SerializeCategories);
		return result;
	}
	long get_ShapefileType2D()
	{
		long result;
		InvokeHelper(0x81, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_FieldIndexByName(LPCTSTR FieldName)
	{
		long result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x82, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, FieldName);
		return result;
	}
	BOOL Move(double xOffset, double yOffset)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 ;
		InvokeHelper(0x83, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, xOffset, yOffset);
		return result;
	}
	BOOL RemoveSpatialIndex()
	{
		BOOL result;
		InvokeHelper(0x84, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL get_ShapeRendered(long ShapeIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x85, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, ShapeIndex);
		return result;
	}

	// IShapefile properties
public:

};
