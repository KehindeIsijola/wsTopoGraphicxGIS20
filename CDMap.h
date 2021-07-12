// CDMap.h  : Declaration of ActiveX Control wrapper class(es) created by Microsoft Visual C++

#pragma once

/////////////////////////////////////////////////////////////////////////////
// CDMap

class CDMap : public CWnd
{
protected:
	DECLARE_DYNCREATE(CDMap)
public:
	CLSID const& GetClsid()
	{
		static CLSID const clsid
			= { 0x54F4C2F7, 0xED40, 0x43B7, { 0x9D, 0x6F, 0xE4, 0x59, 0x65, 0xDF, 0x7F, 0x95 } };
		return clsid;
	}
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
						const RECT& rect, CWnd* pParentWnd, UINT nID,
						CCreateContext* pContext = nullptr)
	{
		return CreateControl(GetClsid(), lpszWindowName, dwStyle, rect, pParentWnd, nID);
	}

	BOOL Create(LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
				UINT nID, CFile* pPersist = nullptr, BOOL bStorage = FALSE,
				BSTR bstrLicKey = nullptr)
	{
		return CreateControl(GetClsid(), lpszWindowName, dwStyle, rect, pParentWnd, nID,
		pPersist, bStorage, bstrLicKey);
	}

// Attributes
public:

// Operations
public:

	void put_GlobalCallback(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0xf, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	LPDISPATCH get_GlobalCallback()
	{
		LPDISPATCH result;
		InvokeHelper(0xf, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	void put_Extents(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x11, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	LPDISPATCH get_Extents()
	{
		LPDISPATCH result;
		InvokeHelper(0x11, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	void Redraw()
	{
		InvokeHelper(0x15, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	void LockWindow(long LockMode)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2a, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LockMode);
	}
	void Redraw2(long redrawType)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xdc, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, redrawType);
	}
	void Redraw3(long redrawType, BOOL reloadTiles)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x104, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, redrawType, reloadTiles);
	}
	void put_Projection(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xd9, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_Projection()
	{
		long result;
		InvokeHelper(0xd9, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void ProjToPixel(double ProjX, double ProjY, double * pixelX, double * pixelY)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0x24, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, ProjX, ProjY, pixelX, pixelY);
	}
	void PixelToProj(double pixelX, double pixelY, double * ProjX, double * ProjY)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0x25, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, pixelX, pixelY, ProjX, ProjY);
	}
	BOOL ProjToDegrees(double ProjX, double ProjY, double * degreesLngX, double * degreesLatY)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0xde, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ProjX, ProjY, degreesLngX, degreesLatY);
		return result;
	}
	BOOL DegreesToProj(double degreesLngX, double degreesLatY, double * ProjX, double * ProjY)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0xdf, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, degreesLngX, degreesLatY, ProjX, ProjY);
		return result;
	}
	BOOL PixelToDegrees(double pixelX, double pixelY, double * degreesLngX, double * degreesLatY)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0xe0, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, pixelX, pixelY, degreesLngX, degreesLatY);
		return result;
	}
	BOOL DegreesToPixel(double degreesLngX, double degreesLatY, double * pixelX, double * pixelY)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0xe1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, degreesLngX, degreesLatY, pixelX, pixelY);
		return result;
	}
	double get_PixelsPerDegree()
	{
		double result;
		InvokeHelper(0xbc, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, nullptr);
		return result;
	}
	double GeodesicDistance(double projX1, double projY1, double projX2, double projY2)
	{
		double result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_R8 ;
		InvokeHelper(0xf7, DISPATCH_METHOD, VT_R8, (void*)&result, parms, projX1, projY1, projX2, projY2);
		return result;
	}
	double GeodesicLength(LPDISPATCH polyline)
	{
		double result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0xf8, DISPATCH_METHOD, VT_R8, (void*)&result, parms, polyline);
		return result;
	}
	double GeodesicArea(LPDISPATCH polygon)
	{
		double result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0xf9, DISPATCH_METHOD, VT_R8, (void*)&result, parms, polygon);
		return result;
	}
	long AddLayer(LPDISPATCH Object, BOOL Visible)
	{
		long result;
		static BYTE parms[] = VTS_DISPATCH VTS_BOOL ;
		InvokeHelper(0x16, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Object, Visible);
		return result;
	}
	void RemoveLayer(long LayerHandle)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x17, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle);
	}
	void RemoveLayerWithoutClosing(long LayerHandle)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x8a, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle);
	}
	void RemoveAllLayers()
	{
		InvokeHelper(0x18, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	BOOL MoveLayerUp(long InitialPosition)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x19, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, InitialPosition);
		return result;
	}
	BOOL MoveLayerDown(long InitialPosition)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, InitialPosition);
		return result;
	}
	BOOL MoveLayer(long InitialPosition, long TargetPosition)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x1b, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, InitialPosition, TargetPosition);
		return result;
	}
	BOOL MoveLayerTop(long InitialPosition)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1c, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, InitialPosition);
		return result;
	}
	BOOL MoveLayerBottom(long InitialPosition)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1d, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, InitialPosition);
		return result;
	}
	long get_LayerHandle(long LayerPosition)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x38, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerPosition);
		return result;
	}
	long AddLayerFromFilename(LPWSTR Filename, long OpenStrategy, BOOL Visible)
	{
		long result;
		static BYTE parms[] = VTS_UNKNOWN VTS_I4 VTS_BOOL ;
		InvokeHelper(0xd2, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Filename, OpenStrategy, Visible);
		return result;
	}
	long AddLayerFromDatabase(LPWSTR connectionString, LPWSTR LayerNameOrQuery, BOOL Visible)
	{
		long result;
		static BYTE parms[] = VTS_UNKNOWN VTS_UNKNOWN VTS_BOOL ;
		InvokeHelper(0xed, DISPATCH_METHOD, VT_I4, (void*)&result, parms, connectionString, LayerNameOrQuery, Visible);
		return result;
	}
	void ZoomToMaxExtents()
	{
		InvokeHelper(0x1e, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	void ZoomToLayer(long LayerHandle)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1f, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle);
	}
	void ZoomToShape(long LayerHandle, long Shape)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x20, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, Shape);
	}
	void ZoomIn(double Percent)
	{
		static BYTE parms[] = VTS_R8 ;
		InvokeHelper(0x21, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, Percent);
	}
	void ZoomOut(double Percent)
	{
		static BYTE parms[] = VTS_R8 ;
		InvokeHelper(0x22, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, Percent);
	}
	long ZoomToPrev()
	{
		long result;
		InvokeHelper(0x23, DISPATCH_METHOD, VT_I4, (void*)&result, nullptr);
		return result;
	}
	long ZoomToNext()
	{
		long result;
		InvokeHelper(0xff, DISPATCH_METHOD, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void ClearExtentHistory()
	{
		InvokeHelper(0x102, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	BOOL ZoomToSelected(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xc0, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	BOOL ZoomToWorld()
	{
		BOOL result;
		InvokeHelper(0xc8, DISPATCH_METHOD, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_GeoProjection(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0xc0, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	LPDISPATCH get_GeoProjection()
	{
		LPDISPATCH result;
		InvokeHelper(0xc0, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	LPDISPATCH get_GeographicExtents()
	{
		LPDISPATCH result;
		InvokeHelper(0xc1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	BOOL SetGeographicExtents(LPDISPATCH pVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0xc2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, pVal);
		return result;
	}
	void ZoomToMaxVisibleExtents()
	{
		InvokeHelper(0x6b, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	BOOL ZoomToTileLevel(long zoom)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xc5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, zoom);
		return result;
	}
	void put_CurrentZoom(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xd6, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_CurrentZoom()
	{
		long result;
		InvokeHelper(0xd6, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_CurrentScale(double newValue)
	{
		static BYTE parms[] = VTS_R8 ;
		InvokeHelper(0x9c, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	double get_CurrentScale()
	{
		double result;
		InvokeHelper(0x9c, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, nullptr);
		return result;
	}
	BOOL SetGeographicExtents2(double xLongitude, double yLatitude, double widthKilometers)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 ;
		InvokeHelper(0xd0, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, xLongitude, yLatitude, widthKilometers);
		return result;
	}
	LPDISPATCH GetKnownExtents(long Extents)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xd1, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Extents);
		return result;
	}
	void put_Latitude(float newValue)
	{
		static BYTE parms[] = VTS_R4 ;
		InvokeHelper(0xd4, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	float get_Latitude()
	{
		float result;
		InvokeHelper(0xd4, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, nullptr);
		return result;
	}
	void put_Longitude(float newValue)
	{
		static BYTE parms[] = VTS_R4 ;
		InvokeHelper(0xd5, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	float get_Longitude()
	{
		float result;
		InvokeHelper(0xd5, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, nullptr);
		return result;
	}
	void put_KnownExtents(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xda, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_KnownExtents()
	{
		long result;
		InvokeHelper(0xda, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	BOOL get_LayerVisible(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x39, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerVisible(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x39, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	CString get_LayerKey(long LayerHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x36, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerKey(long LayerHandle, LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x36, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_LayerPosition(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x37, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	CString get_LayerName(long LayerHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5b, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerName(long LayerHandle, LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x5b, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	void ReSourceLayer(long LayerHandle, LPCTSTR newSrcPath)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x8f, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, newSrcPath);
	}
	CString get_LayerFilename(long LayerHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xbd, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, LayerHandle);
		return result;
	}
	double get_LayerMaxVisibleScale(long LayerHandle)
	{
		double result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xa7, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerMaxVisibleScale(long LayerHandle, double newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 ;
		InvokeHelper(0xa7, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	double get_LayerMinVisibleScale(long LayerHandle)
	{
		double result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xa8, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerMinVisibleScale(long LayerHandle, double newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 ;
		InvokeHelper(0xa8, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL get_LayerDynamicVisibility(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xa9, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerDynamicVisibility(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0xa9, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_LayerMaxVisibleZoom(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xc6, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerMaxVisibleZoom(long LayerHandle, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0xc6, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_LayerMinVisibleZoom(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xc7, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerMinVisibleZoom(long LayerHandle, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0xc7, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	LPDISPATCH get_LayerLabels(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xab, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerLabels(long LayerHandle, LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0xab, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	LPDISPATCH get_Shapefile(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xae, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_Shapefile(long LayerHandle, LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0xae, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	LPDISPATCH get_Image(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xaf, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_Image(long LayerHandle, LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0xaf, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	LPDISPATCH get_GetObject(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5a, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	BOOL get_LayerVisibleAtCurrentScale(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xee, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	LPDISPATCH get_OgrLayer(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xec, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	LPDISPATCH get_WmsLayer(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x103, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	LPDISPATCH GetColorScheme(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x30, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	BOOL SetImageLayerColorScheme(long LayerHandle, LPDISPATCH ColorScheme)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x5c, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle, ColorScheme);
		return result;
	}
	LPDISPATCH get_layerExtents(long LayerHandle)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xfd, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, LayerHandle);
		return result;
	}
	void ClearDrawing(long DrawHandle)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x26, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, DrawHandle);
	}
	void ClearDrawings()
	{
		InvokeHelper(0x27, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	long NewDrawing(long Projection)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x31, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Projection);
		return result;
	}
	void DrawPoint(double x, double y, long pixelSize, unsigned long Color)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_I4 VTS_UI4 ;
		InvokeHelper(0x32, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, x, y, pixelSize, Color);
	}
	void DrawLine(double x1, double y1, double x2, double y2, long pixelWidth, unsigned long Color)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_R8 VTS_I4 VTS_UI4 ;
		InvokeHelper(0x33, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, x1, y1, x2, y2, pixelWidth, Color);
	}
	void DrawCircle(double x, double y, double pixelRadius, unsigned long Color, BOOL fill)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_UI4 VTS_BOOL ;
		InvokeHelper(0x34, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, x, y, pixelRadius, Color, fill);
	}
	void DrawPolygon(VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill)
	{
		static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT VTS_I4 VTS_UI4 VTS_BOOL ;
		InvokeHelper(0x35, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, xPoints, yPoints, numPoints, Color, fill);
	}
	void DrawWidePolygon(VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill, short Width)
	{
		static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT VTS_I4 VTS_UI4 VTS_BOOL VTS_I2 ;
		InvokeHelper(0x86, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, xPoints, yPoints, numPoints, Color, fill, Width);
	}
	void DrawWideCircle(double x, double y, double pixelRadius, unsigned long Color, BOOL fill, short Width)
	{
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_UI4 VTS_BOOL VTS_I2 ;
		InvokeHelper(0x87, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, x, y, pixelRadius, Color, fill, Width);
	}
	void DrawLineEx(long LayerHandle, double x1, double y1, double x2, double y2, long pixelWidth, unsigned long Color)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 VTS_R8 VTS_R8 VTS_I4 VTS_UI4 ;
		InvokeHelper(0x73, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, x1, y1, x2, y2, pixelWidth, Color);
	}
	void DrawPointEx(long LayerHandle, double x, double y, long pixelSize, unsigned long Color)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 VTS_I4 VTS_UI4 ;
		InvokeHelper(0x74, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, x, y, pixelSize, Color);
	}
	void DrawCircleEx(long LayerHandle, double x, double y, double pixelRadius, unsigned long Color, BOOL fill)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 VTS_R8 VTS_UI4 VTS_BOOL ;
		InvokeHelper(0x75, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, x, y, pixelRadius, Color, fill);
	}
	void DrawPolygonEx(long LayerHandle, VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill)
	{
		static BYTE parms[] = VTS_I4 VTS_PVARIANT VTS_PVARIANT VTS_I4 VTS_UI4 VTS_BOOL ;
		InvokeHelper(0x9b, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, xPoints, yPoints, numPoints, Color, fill);
	}
	void DrawWideCircleEx(long LayerHandle, double x, double y, double radius, unsigned long Color, BOOL fill, short OutlineWidth)
	{
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 VTS_R8 VTS_UI4 VTS_BOOL VTS_I2 ;
		InvokeHelper(0xa0, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, x, y, radius, Color, fill, OutlineWidth);
	}
	void DrawWidePolygonEx(long LayerHandle, VARIANT * xPoints, VARIANT * yPoints, long numPoints, unsigned long Color, BOOL fill, short OutlineWidth)
	{
		static BYTE parms[] = VTS_I4 VTS_PVARIANT VTS_PVARIANT VTS_I4 VTS_UI4 VTS_BOOL VTS_I2 ;
		InvokeHelper(0xa1, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, xPoints, yPoints, numPoints, Color, fill, OutlineWidth);
	}
	void SetDrawingLayerVisible(long LayerHandle, BOOL Visible)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x78, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, LayerHandle, Visible);
	}
	LPDISPATCH get_DrawingLabels(long DrawingLayerIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x9d, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, DrawingLayerIndex);
		return result;
	}
	void put_DrawingLabels(long DrawingLayerIndex, LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x9d, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, DrawingLayerIndex, newValue);
	}
	CString get_DrawingKey(long DrawHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x53, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, DrawHandle);
		return result;
	}
	void put_DrawingKey(long DrawHandle, LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x53, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, DrawHandle, newValue);
	}
	long DrawLabel(LPCTSTR Text, double x, double y, double Rotation)
	{
		long result;
		static BYTE parms[] = VTS_BSTR VTS_R8 VTS_R8 VTS_R8 ;
		InvokeHelper(0xf5, DISPATCH_METHOD, VT_I4, (void*)&result, parms, Text, x, y, Rotation);
		return result;
	}
	long DrawLabelEx(long DrawHandle, LPCTSTR Text, double x, double y, double Rotation)
	{
		long result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_R8 VTS_R8 VTS_R8 ;
		InvokeHelper(0xf6, DISPATCH_METHOD, VT_I4, (void*)&result, parms, DrawHandle, Text, x, y, Rotation);
		return result;
	}
	void ClearDrawingLabels(long DrawHandle)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x79, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, DrawHandle);
	}
	void put_DrawingLabelsVisible(long DrawHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x82, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, DrawHandle, newValue);
	}
	unsigned long get_ShapeLayerFillColor(long LayerHandle)
	{
		unsigned long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerFillColor(long LayerHandle, unsigned long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_UI4 ;
		InvokeHelper(0x3a, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	unsigned long get_ShapeFillColor(long LayerHandle)
	{
		unsigned long result;
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0x3b, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeFillColor(long LayerHandle, unsigned long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_UI4;
		InvokeHelper(0x3b, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	unsigned long get_ShapeLineColor(long LayerHandle)
	{
		unsigned long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3c, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerLineColor(long LayerHandle, unsigned long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_UI4 ;
		InvokeHelper(0x3c, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	unsigned long get_ShapeLayerPointColor(long LayerHandle)
	{
		unsigned long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3e, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerPointColor(long LayerHandle, unsigned long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_UI4 ;
		InvokeHelper(0x3e, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL get_ShapeLayerDrawFill(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x40, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerDrawFill(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x40, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL get_ShapeLayerDrawLine(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x42, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerDrawLine(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x42, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL get_ShapeLayerDrawPoint(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x44, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerDrawPoint(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x44, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	float get_ShapeLayerLineWidth(long LayerHandle)
	{
		float result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x46, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerLineWidth(long LayerHandle, float newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R4 ;
		InvokeHelper(0x46, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	float get_ShapeLayerPointSize(long LayerHandle)
	{
		float result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x48, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerPointSize(long LayerHandle, float newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R4 ;
		InvokeHelper(0x48, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	float get_ShapeLayerFillTransparency(long LayerHandle)
	{
		float result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4a, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerFillTransparency(long LayerHandle, float newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_R4 ;
		InvokeHelper(0x4a, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_ShapeLayerLineStipple(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4c, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerLineStipple(long LayerHandle, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x4c, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_ShapeLayerFillStipple(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4e, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerFillStipple(long LayerHandle, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x4e, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	long get_ShapeLayerPointType(long LayerHandle)
	{
		long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x54, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerPointType(long LayerHandle, long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x54, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	unsigned long get_ShapeLayerStippleColor(long LayerHandle)
	{
		unsigned long result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x90, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerStippleColor(long LayerHandle, unsigned long newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_UI4 ;
		InvokeHelper(0x90, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL get_ShapeLayerStippleTransparent(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x93, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_ShapeLayerStippleTransparent(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0x93, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	LPDISPATCH SnapShot(LPDISPATCH BoundBox)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x28, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, BoundBox);
		return result;
	}
	LPDISPATCH SnapShot2(long ClippingLayerNbr, double zoom, long pWidth)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_R8 VTS_I4 ;
		InvokeHelper(0x88, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, ClippingLayerNbr, zoom, pWidth);
		return result;
	}
	LPDISPATCH SnapShot3(double left, double right, double top, double bottom, long Width)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_R8 VTS_I4 ;
		InvokeHelper(0x99, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, left, right, top, bottom, Width);
		return result;
	}
	BOOL SnapShotToDC(void * hDC, LPDISPATCH Extents, long Width)
	{
		BOOL result;
		static BYTE parms[] = VTS_UNKNOWN VTS_DISPATCH VTS_I4 ;
		InvokeHelper(0x9f, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, hDC, Extents, Width);
		return result;
	}
	BOOL SnapShotToDC2(void * hDC, LPDISPATCH Extents, long Width, float OffsetX, float OffsetY, float ClipX, float ClipY, float clipWidth, float clipHeight)
	{
		BOOL result;
		static BYTE parms[] = VTS_UNKNOWN VTS_DISPATCH VTS_I4 VTS_R4 VTS_R4 VTS_R4 VTS_R4 VTS_R4 VTS_R4 ;
		InvokeHelper(0xca, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, hDC, Extents, Width, OffsetX, OffsetY, ClipX, ClipY, clipWidth, clipHeight);
		return result;
	}
	void DrawBackBuffer(long * * hDC, long ImageWidth, long ImageHeight)
	{
		static BYTE parms[] = VTS_UNKNOWN VTS_I4 VTS_I4 ;
		InvokeHelper(0xaa, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, hDC, ImageWidth, ImageHeight);
	}
	BOOL LoadTilesForSnapshot(LPDISPATCH Extents, long Width, LPWSTR Key)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH VTS_I4 VTS_UNKNOWN ;
		InvokeHelper(0xc9, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Extents, Width, Key);
		return result;
	}
	CString SerializeLayer(long LayerHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xb0, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, LayerHandle);
		return result;
	}
	BOOL DeserializeLayer(long LayerHandle, LPCTSTR newVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0xb1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle, newVal);
		return result;
	}
	BOOL SaveMapState(LPCTSTR Filename, BOOL RelativePaths, BOOL Overwrite)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_BOOL VTS_BOOL ;
		InvokeHelper(0xb2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Filename, RelativePaths, Overwrite);
		return result;
	}
	BOOL LoadMapState(LPCTSTR Filename, LPDISPATCH Callback)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0xb3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Filename, Callback);
		return result;
	}
	BOOL SaveLayerOptions(long LayerHandle, LPCTSTR OptionsName, BOOL Overwrite, LPCTSTR Description)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_BOOL VTS_BSTR ;
		InvokeHelper(0xb4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle, OptionsName, Overwrite, Description);
		return result;
	}
	BOOL LoadLayerOptions(long LayerHandle, LPCTSTR OptionsName, BSTR * Description)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_PBSTR ;
		InvokeHelper(0xb5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle, OptionsName, Description);
		return result;
	}
	CString get_LayerDescription(long LayerHandle)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xb6, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerDescription(long LayerHandle, LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0xb6, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	BOOL DeserializeMapState(LPCTSTR state, BOOL LoadLayers, LPCTSTR BasePath)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_BOOL VTS_BSTR ;
		InvokeHelper(0xb7, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, state, LoadLayers, BasePath);
		return result;
	}
	CString SerializeMapState(BOOL RelativePaths, LPCTSTR BasePath)
	{
		CString result;
		static BYTE parms[] = VTS_BOOL VTS_BSTR ;
		InvokeHelper(0xb8, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, RelativePaths, BasePath);
		return result;
	}
	BOOL RemoveLayerOptions(long LayerHandle, LPCTSTR OptionsName)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0xb9, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, LayerHandle, OptionsName);
		return result;
	}
	BOOL get_LayerSkipOnSaving(long LayerHandle)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xba, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, parms, LayerHandle);
		return result;
	}
	void put_LayerSkipOnSaving(long LayerHandle, BOOL newValue)
	{
		static BYTE parms[] = VTS_I4 VTS_BOOL ;
		InvokeHelper(0xba, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, LayerHandle, newValue);
	}
	void ShowToolTip(LPCTSTR Text, long Milliseconds)
	{
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x2c, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, Text, Milliseconds);
	}
	void put_MapResizeBehavior(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x6c, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_MapResizeBehavior()
	{
		long result;
		InvokeHelper(0x6c, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	BOOL get_TrapRMouseDown()
	{
		BOOL result;
		InvokeHelper(0x94, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_TrapRMouseDown(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x94, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	void put_DisableWaitCursor(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x95, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	BOOL get_DisableWaitCursor()
	{
		BOOL result;
		InvokeHelper(0x95, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_ShowCoordinates(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0xdb, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ShowCoordinates()
	{
		long result;
		InvokeHelper(0xdb, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ShowCoordinatesFormat(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0xfe, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ShowCoordinatesFormat()
	{
		long result;
		InvokeHelper(0xfe, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ShowCoordinatesDisplay(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0x1bf/*447*/, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ShowCoordinatesDisplay()
	{
		long result;
		InvokeHelper(0x1c0/*448*/, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_GrabProjectionFromData(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0xdd, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	BOOL get_GrabProjectionFromData()
	{
		BOOL result;
		InvokeHelper(0xdd, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_InertiaOnPanning(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xe4, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_InertiaOnPanning()
	{
		long result;
		InvokeHelper(0xe4, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ReuseTileBuffer(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0xe5, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	BOOL get_ReuseTileBuffer()
	{
		BOOL result;
		InvokeHelper(0xe5, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_ZoomBarVerbosity(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xe6, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ZoomBarVerbosity()
	{
		long result;
		InvokeHelper(0xe6, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ZoomBarMinZoom(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xe9, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ZoomBarMinZoom()
	{
		long result;
		InvokeHelper(0xe9, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ZoomBarMaxZoom(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xea, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ZoomBarMaxZoom()
	{
		long result;
		InvokeHelper(0xea, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ZoomBehavior(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xcf, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ZoomBehavior()
	{
		long result;
		InvokeHelper(0xcf, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ShowZoomBar(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0xe2, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	BOOL get_ShowZoomBar()
	{
		BOOL result;
		InvokeHelper(0xe2, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_AnimationOnZooming(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xe3, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_AnimationOnZooming()
	{
		long result;
		InvokeHelper(0xe3, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ZoomBoxStyle(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xe7, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ZoomBoxStyle()
	{
		long result;
		InvokeHelper(0xe7, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_BackColor(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0x1, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	OLE_COLOR get_BackColor()
	{
		OLE_COLOR result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, nullptr);
		return result;
	}
	BOOL get_UseAlternatePanCursor()
	{
		BOOL result;
		InvokeHelper(0x105, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, nullptr);
		return result;
	}
	void put_UseAlternatePanCursor(BOOL newValue)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x105, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	void put_ShowScalebar(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0xc3, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ShowScalebar()
	{
		long result;
		InvokeHelper(0xc3, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ShowRedrawTime(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0xac, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ShowRedrawTime()
	{
		long result;
		InvokeHelper(0xac, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_ScalebarUnits(long newValue)
	{
		static BYTE parms[] = VTS_I4;
		InvokeHelper(0xcd, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_ScalebarUnits()
	{
		long result;
		InvokeHelper(0xcd, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void Resize(long Width, long Height)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x2b, DISPATCH_METHOD, VT_EMPTY, nullptr, parms, Width, Height);
	}
	void Clear()
	{
		InvokeHelper(0xce, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	CString get_ErrorMsg(long ErrorCode)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x52, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, ErrorCode);
		return result;
	}
	long HWnd()
	{
		long result;
		InvokeHelper(0x6d, DISPATCH_METHOD, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_UDCursorHandle(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_UDCursorHandle()
	{
		long result;
		InvokeHelper(0x5, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	void put_TileProvider(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xd8, DISPATCH_PROPERTYPUT, VT_EMPTY, nullptr, parms, newValue);
	}
	long get_TileProvider()
	{
		long result;
		InvokeHelper(0xd8, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, nullptr);
		return result;
	}
	BOOL FindSnapPoint(double Tolerance, double xScreen, double yScreen, double * xFound, double * yFound)
	{
		BOOL result;
		static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_PR8 VTS_PR8 ;
		InvokeHelper(0xcb, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Tolerance, xScreen, yScreen, xFound, yFound);
		return result;
	}
	void Undo()
	{
		InvokeHelper(0xf4, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
	}
	LPDISPATCH get_Tiles()
	{
		LPDISPATCH result;
		InvokeHelper(0xbf, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	long GetCursorMode()
	{
		long result;
		GetProperty(0x3, VT_I2, (void*)&result);
		return result;
	}
	void SetCursorMode(long propVal)
	{
		SetProperty(0x3, VT_I2, propVal);
	}
	LPDISPATCH GetShapeEditor()
	{
		LPDISPATCH result;
		InvokeHelper(0xeb, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	LPDISPATCH GetMeasuring()
	{
		LPDISPATCH result;
		InvokeHelper(0xc4, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	LPDISPATCH GetUndoList()
	{
		LPDISPATCH result;
		InvokeHelper(0xf1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	LPDISPATCH GetIdentifier()
	{
		LPDISPATCH result;
		InvokeHelper(0xf3, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, nullptr);
		return result;
	}
	long GetMapUnits()
	{
		long result;
		GetProperty(0x9e, VT_I2, (void*)&result);
		return result;
	}
	void SetMapUnits(long propVal)
	{
		SetProperty(0x9e, VT_I2, propVal);
	}
	void Put_SendMouseDown(VARIANT_BOOL _val)
	{
		SetProperty(0x6, VT_BOOL, _val);
	}
	void Put_SendMouseUp(VARIANT_BOOL _val)
	{
		SetProperty(0x7, VT_BOOL, _val);
	}
	void Put_SendSelectBoxDrag(VARIANT_BOOL _val)
	{
		SetProperty(0x9, VT_BOOL, _val);

	}
	void Put_SendSelectBoxFinal(VARIANT_BOOL _val)
	{
		SetProperty(0xA, VT_BOOL, _val);

	}
	long GetNumLayers()
	{
		long result;
		GetProperty(0x10, VT_I2, (void*)&result);
		return result;

	}
};
