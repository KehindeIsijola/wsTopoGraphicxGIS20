// dllmain.h : Declaration of module class.

class CTopoGraphicxGISHandlersModule : public ATL::CAtlDllModuleT< CTopoGraphicxGISHandlersModule >
{
public :
	DECLARE_LIBID(LIBID_TopoGraphicxGISHandlersLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_TOPOGRAPHICXGISHANDLERS, "{B433C8D5-C64F-475B-9AF2-6A05B4A28683}")
};

extern class CTopoGraphicxGISHandlersModule _AtlModule;
