// Machine generated IDispatch wrapper class(es) created with Add Class from Typelib Wizard

#import "C:\\dev\\MapWinGIS\\MapWinGIS.ocx" no_namespace
// CImage wrapper class

class CImage : public COleDispatchDriver
    {
    public:
        CImage(){} // Calls COleDispatchDriver default constructor
        CImage(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
        CImage(const CImage& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

        // Attributes
    public:

        // Operations
    public:


        // IImage methods
    public:
        BOOL Open(LPCTSTR ImageFileName, long FileType, BOOL InRam, LPDISPATCH cBack)
            {
            BOOL result;
            static BYTE parms[] = VTS_BSTR VTS_I4 VTS_BOOL VTS_DISPATCH ;
            InvokeHelper(0x1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ImageFileName, FileType, InRam, cBack);
            return result;
            }
        BOOL Save(LPCTSTR ImageFileName, BOOL WriteWorldFile, long FileType, LPDISPATCH cBack)
            {
            BOOL result;
            static BYTE parms[] = VTS_BSTR VTS_BOOL VTS_I4 VTS_DISPATCH ;
            InvokeHelper(0x2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ImageFileName, WriteWorldFile, FileType, cBack);
            return result;
            }
        BOOL CreateNew(long NewWidth, long NewHeight)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 VTS_I4 ;
            InvokeHelper(0x3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, NewWidth, NewHeight);
            return result;
            }
        BOOL Close()
            {
            BOOL result;
            InvokeHelper(0x4, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        BOOL Clear(unsigned long CanvasColor, LPDISPATCH cBack)
            {
            BOOL result;
            static BYTE parms[] = VTS_UI4 VTS_DISPATCH ;
            InvokeHelper(0x5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, CanvasColor, cBack);
            return result;
            }
        BOOL GetRow(long Row, long * Vals)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 VTS_PI4 ;
            InvokeHelper(0x6, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Row, Vals);
            return result;
            }
        long get_Width()
            {
            long result;
            InvokeHelper(0x7, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        long get_Height()
            {
            long result;
            InvokeHelper(0x8, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        double get_YllCenter()
            {
            double result;
            InvokeHelper(0x9, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_YllCenter(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x9, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_XllCenter()
            {
            double result;
            InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_XllCenter(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_dY()
            {
            double result;
            InvokeHelper(0xb, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_dY(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0xb, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_dX()
            {
            double result;
            InvokeHelper(0xc, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_dX(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0xc, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_Value(long Row, long col)
            {
            long result;
            static BYTE parms[] = VTS_I4 VTS_I4 ;
            InvokeHelper(0xd, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, parms, Row, col);
            return result;
            }
        void put_Value(long Row, long col, long newValue)
            {
            static BYTE parms[] = VTS_I4 VTS_I4 VTS_I4 ;
            InvokeHelper(0xd, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, Row, col, newValue);
            }
        BOOL get_IsInRam()
            {
            BOOL result;
            InvokeHelper(0xe, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        unsigned long get_TransparencyColor()
            {
            unsigned long result;
            InvokeHelper(0xf, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
            return result;
            }
        void put_TransparencyColor(unsigned long newValue)
            {
            static BYTE parms[] = VTS_UI4 ;
            InvokeHelper(0xf, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_UseTransparencyColor()
            {
            BOOL result;
            InvokeHelper(0x10, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_UseTransparencyColor(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x10, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_LastErrorCode()
            {
            long result;
            InvokeHelper(0x11, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        CString get_ErrorMsg(long ErrorCode)
            {
            CString result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x12, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, parms, ErrorCode);
            return result;
            }
        CString get_CdlgFilter()
            {
            CString result;
            InvokeHelper(0x13, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_GlobalCallback()
            {
            LPDISPATCH result;
            InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void put_GlobalCallback(LPDISPATCH newValue)
            {
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        CString get_Key()
            {
            CString result;
            InvokeHelper(0x15, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        void put_Key(LPCTSTR newValue)
            {
            static BYTE parms[] = VTS_BSTR ;
            InvokeHelper(0x15, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_FileHandle()
            {
            long result;
            InvokeHelper(0x16, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        long get_ImageType()
            {
            long result;
            InvokeHelper(0x17, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_Picture()
            {
            LPDISPATCH result;
            InvokeHelper(0x18, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void putref_Picture(LPDISPATCH newValue)
            {
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x18, DISPATCH_PROPERTYPUTREF, VT_EMPTY, NULL, parms, newValue);
            }
        CString get_Filename()
            {
            CString result;
            InvokeHelper(0x19, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        BOOL GetImageBitsDC(long hDC)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x1a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, hDC);
            return result;
            }
        BOOL SetImageBitsDC(long hDC)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x1b, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, hDC);
            return result;
            }
        void SetVisibleExtents(double newMinX, double newMinY, double newMaxX, double newMaxY, long newPixelsInView, float transPercent)
            {
            static BYTE parms[] = VTS_R8 VTS_R8 VTS_R8 VTS_R8 VTS_I4 VTS_R4 ;
            InvokeHelper(0x1c, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newMinX, newMinY, newMaxX, newMaxY, newPixelsInView, transPercent);
            }
        BOOL SetProjection(LPCTSTR Proj4)
            {
            BOOL result;
            static BYTE parms[] = VTS_BSTR ;
            InvokeHelper(0x1d, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, Proj4);
            return result;
            }
        CString GetProjection()
            {
            CString result;
            InvokeHelper(0x1e, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        long get_OriginalWidth()
            {
            long result;
            InvokeHelper(0x1f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        long get_OriginalHeight()
            {
            long result;
            InvokeHelper(0x20, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        BOOL Resource(LPCTSTR newImgPath)
            {
            BOOL result;
            static BYTE parms[] = VTS_BSTR ;
            InvokeHelper(0x21, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, newImgPath);
            return result;
            }
        BOOL _pushSchemetkRaster(LPDISPATCH cScheme)
            {
            BOOL result;
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x22, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, cScheme);
            return result;
            }
        BOOL get_AllowHillshade()
            {
            BOOL result;
            InvokeHelper(0x29, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_AllowHillshade(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x29, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_SetToGrey()
            {
            BOOL result;
            InvokeHelper(0x2a, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_SetToGrey(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x2a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_UseHistogram()
            {
            BOOL result;
            InvokeHelper(0x2b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_UseHistogram(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x2b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_HasColorTable()
            {
            BOOL result;
            InvokeHelper(0x2c, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        CString get_PaletteInterpretation()
            {
            CString result;
            InvokeHelper(0x2d, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        long get_BufferSize()
            {
            long result;
            InvokeHelper(0x2e, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_BufferSize(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x2e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_NoBands()
            {
            long result;
            InvokeHelper(0x2f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        long get_ImageColorScheme()
            {
            long result;
            InvokeHelper(0x30, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_ImageColorScheme(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x30, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_DrawingMethod()
            {
            long result;
            InvokeHelper(0x31, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_DrawingMethod(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x31, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL BuildOverviews(long ResamplingMethod, long NumOverviews, SAFEARRAY * OverviewList)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 VTS_I4 VTS_NONE ;
            InvokeHelper(0x32, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, ResamplingMethod, NumOverviews, OverviewList);
            return result;
            }
        BOOL get_ClearGDALCache()
            {
            BOOL result;
            InvokeHelper(0x33, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_ClearGDALCache(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x33, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_TransparencyPercent()
            {
            double result;
            InvokeHelper(0x34, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_TransparencyPercent(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x34, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        unsigned long get_TransparencyColor2()
            {
            unsigned long result;
            InvokeHelper(0x35, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
            return result;
            }
        void put_TransparencyColor2(unsigned long newValue)
            {
            static BYTE parms[] = VTS_UI4 ;
            InvokeHelper(0x35, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_DownsamplingMode()
            {
            long result;
            InvokeHelper(0x36, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_DownsamplingMode(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x36, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_UpsamplingMode()
            {
            long result;
            InvokeHelper(0x37, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_UpsamplingMode(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x37, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        LPDISPATCH get_Labels()
            {
            LPDISPATCH result;
            InvokeHelper(0x38, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void put_Labels(LPDISPATCH newValue)
            {
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x38, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        LPDISPATCH get_Extents()
            {
            LPDISPATCH result;
            InvokeHelper(0x39, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void ProjectionToImage(double ProjX, double ProjY, long * ImageX, long * ImageY)
            {
            static BYTE parms[] = VTS_R8 VTS_R8 VTS_PI4 VTS_PI4 ;
            InvokeHelper(0x3a, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ProjX, ProjY, ImageX, ImageY);
            }
        void ImageToProjection(long ImageX, long ImageY, double * ProjX, double * ProjY)
            {
            static BYTE parms[] = VTS_I4 VTS_I4 VTS_PR8 VTS_PR8 ;
            InvokeHelper(0x3b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ImageX, ImageY, ProjX, ProjY);
            }
        void ProjectionToBuffer(double ProjX, double ProjY, long * BufferX, long * BufferY)
            {
            static BYTE parms[] = VTS_R8 VTS_R8 VTS_PI4 VTS_PI4 ;
            InvokeHelper(0x3c, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ProjX, ProjY, BufferX, BufferY);
            }
        void BufferToProjection(long BufferX, long BufferY, double * ProjX, double * ProjY)
            {
            static BYTE parms[] = VTS_I4 VTS_I4 VTS_PR8 VTS_PR8 ;
            InvokeHelper(0x3d, DISPATCH_METHOD, VT_EMPTY, NULL, parms, BufferX, BufferY, ProjX, ProjY);
            }
        BOOL get_CanUseGrouping()
            {
            BOOL result;
            InvokeHelper(0x3e, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_CanUseGrouping(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x3e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_OriginalXllCenter()
            {
            double result;
            InvokeHelper(0x3f, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_OriginalXllCenter(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x3f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_OriginalYllCenter()
            {
            double result;
            InvokeHelper(0x40, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_OriginalYllCenter(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x40, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_OriginalDX()
            {
            double result;
            InvokeHelper(0x41, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_OriginalDX(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x41, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_OriginalDY()
            {
            double result;
            InvokeHelper(0x42, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, NULL);
            return result;
            }
        void put_OriginalDY(double newValue)
            {
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x42, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long GetUniqueColors(double MaxBufferSizeMB, VARIANT * Colors, VARIANT * Frequencies)
            {
            long result;
            static BYTE parms[] = VTS_R8 VTS_PVARIANT VTS_PVARIANT ;
            InvokeHelper(0x43, DISPATCH_METHOD, VT_I4, (void*)&result, parms, MaxBufferSizeMB, Colors, Frequencies);
            return result;
            }
        void SetNoDataValue(double Value, BOOL * result)
            {
            static BYTE parms[] = VTS_R8 VTS_PBOOL ;
            InvokeHelper(0x44, DISPATCH_METHOD, VT_EMPTY, NULL, parms, Value, result);
            }
        long get_NumOverviews()
            {
            long result;
            InvokeHelper(0x45, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        BOOL LoadBuffer(double maxBufferSize)
            {
            BOOL result;
            static BYTE parms[] = VTS_R8 ;
            InvokeHelper(0x46, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, maxBufferSize);
            return result;
            }
        long get_SourceType()
            {
            long result;
            InvokeHelper(0x47, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        CString Serialize(BOOL SerializePixels)
            {
            CString result;
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x48, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, SerializePixels);
            return result;
            }
        void Deserialize(LPCTSTR newVal)
            {
            static BYTE parms[] = VTS_BSTR ;
            InvokeHelper(0x49, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
            }
        BOOL get_Warped()
            {
            BOOL result;
            InvokeHelper(0x4a, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        CString get_SourceGridName()
            {
            CString result;
            InvokeHelper(0x4b, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        BOOL get_IsGridProxy()
            {
            BOOL result;
            InvokeHelper(0x4c, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_CustomColorScheme()
            {
            LPDISPATCH result;
            InvokeHelper(0x4d, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void put_CustomColorScheme(LPDISPATCH newValue)
            {
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x4d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_AllowGridRendering()
            {
            long result;
            InvokeHelper(0x4f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_AllowGridRendering(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x4f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_GridRendering()
            {
            BOOL result;
            InvokeHelper(0x50, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void SetTransparentColor(unsigned long Color)
            {
            static BYTE parms[] = VTS_UI4 ;
            InvokeHelper(0x51, DISPATCH_METHOD, VT_EMPTY, NULL, parms, Color);
            }
        BOOL get_IsRgb()
            {
            BOOL result;
            InvokeHelper(0x52, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH OpenAsGrid()
            {
            LPDISPATCH result;
            InvokeHelper(0x53, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        CString get_SourceFilename()
            {
            CString result;
            InvokeHelper(0x54, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
            return result;
            }
        long get_SourceGridBandIndex()
            {
            long result;
            InvokeHelper(0x55, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_SourceGridBandIndex(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x55, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        LPDISPATCH get_GridProxyColorScheme()
            {
            LPDISPATCH result;
            InvokeHelper(0x56, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_GeoProjection()
            {
            LPDISPATCH result;
            InvokeHelper(0x57, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        void put_GeoProjection(LPDISPATCH newValue)
            {
            static BYTE parms[] = VTS_DISPATCH ;
            InvokeHelper(0x57, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_IsEmpty()
            {
            BOOL result;
            InvokeHelper(0x58, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_Band(long bandIndex)
            {
            LPDISPATCH result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x59, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, bandIndex);
            return result;
            }
        long get_PaletteInterpretation2()
            {
            long result;
            InvokeHelper(0x5a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_ActiveBand()
            {
            LPDISPATCH result;
            InvokeHelper(0x5b, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        float get_Brightness()
            {
            float result;
            InvokeHelper(0x5c, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_Brightness(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x5c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        float get_Contrast()
            {
            float result;
            InvokeHelper(0x5d, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_Contrast(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x5d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        float get_Saturation()
            {
            float result;
            InvokeHelper(0x5e, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_Saturation(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x5e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        float get_Hue()
            {
            float result;
            InvokeHelper(0x5f, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_Hue(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x5f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        float get_Gamma()
            {
            float result;
            InvokeHelper(0x60, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_Gamma(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x60, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        float get_ColorizeIntensity()
            {
            float result;
            InvokeHelper(0x61, DISPATCH_PROPERTYGET, VT_R4, (void*)&result, NULL);
            return result;
            }
        void put_ColorizeIntensity(float newValue)
            {
            static BYTE parms[] = VTS_R4 ;
            InvokeHelper(0x61, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        unsigned long get_ColorizeColor()
            {
            unsigned long result;
            InvokeHelper(0x62, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
            return result;
            }
        void put_ColorizeColor(unsigned long newValue)
            {
            static BYTE parms[] = VTS_UI4 ;
            InvokeHelper(0x62, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL ClearOverviews()
            {
            BOOL result;
            InvokeHelper(0x63, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_GdalDriver()
            {
            LPDISPATCH result;
            InvokeHelper(0x64, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }
        long get_RedBandIndex()
            {
            long result;
            InvokeHelper(0x65, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_RedBandIndex(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x65, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_GreenBandIndex()
            {
            long result;
            InvokeHelper(0x66, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_GreenBandIndex(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x66, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_BlueBandIndex()
            {
            long result;
            InvokeHelper(0x67, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_BlueBandIndex(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x67, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_UseRgbBandMapping()
            {
            BOOL result;
            InvokeHelper(0x68, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_UseRgbBandMapping(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x68, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_ForceSingleBandRendering()
            {
            BOOL result;
            InvokeHelper(0x69, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_ForceSingleBandRendering(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x69, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_AlphaBandIndex()
            {
            long result;
            InvokeHelper(0x6a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        void put_AlphaBandIndex(long newValue)
            {
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x6a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_UseActiveBandAsAlpha()
            {
            BOOL result;
            InvokeHelper(0x6b, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_UseActiveBandAsAlpha(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x6b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        double get_BandMinimum(long bandIndex)
            {
            double result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x6c, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, parms, bandIndex);
            return result;
            }
        double get_BandMaximum(long bandIndex)
            {
            double result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x6d, DISPATCH_PROPERTYGET, VT_R8, (void*)&result, parms, bandIndex);
            return result;
            }
        BOOL SetBandMinMax(long bandIndex, double min, double max)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 VTS_R8 VTS_R8 ;
            InvokeHelper(0x6e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, bandIndex, min, max);
            return result;
            }
        BOOL SetDefaultMinMax(long bandIndex)
            {
            BOOL result;
            static BYTE parms[] = VTS_I4 ;
            InvokeHelper(0x6f, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, bandIndex);
            return result;
            }
        BOOL get_ReverseGreyscale()
            {
            BOOL result;
            InvokeHelper(0x70, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_ReverseGreyscale(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x70, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        BOOL get_IgnoreColorTable()
            {
            BOOL result;
            InvokeHelper(0x71, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
            return result;
            }
        void put_IgnoreColorTable(BOOL newValue)
            {
            static BYTE parms[] = VTS_BOOL ;
            InvokeHelper(0x71, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
            }
        long get_RenderingMode()
            {
            long result;
            InvokeHelper(0x72, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        unsigned long get_ValueWithAlpha(long Row, long col)
            {
            unsigned long result;
            static BYTE parms[] = VTS_I4 VTS_I4 ;
            InvokeHelper(0x73, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, parms, Row, col);
            return result;
            }
        void put_ValueWithAlpha(long Row, long col, unsigned long newValue)
            {
            static BYTE parms[] = VTS_I4 VTS_I4 VTS_UI4 ;
            InvokeHelper(0x73, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, Row, col, newValue);
            }
        long get_BufferOffsetX()
            {
            long result;
            InvokeHelper(0x74, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        long get_BufferOffsetY()
            {
            long result;
            InvokeHelper(0x75, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
            return result;
            }
        LPDISPATCH get_ActiveColorScheme()
            {
            LPDISPATCH result;
            InvokeHelper(0x76, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
            return result;
            }

        // IImage properties
    public:

    };
