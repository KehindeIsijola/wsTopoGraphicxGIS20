// dllmain.h : Declaration of module class.

class CPrintLayoutHandlersModule : public ATL::CAtlDllModuleT<CPrintLayoutHandlersModule>
{
public :
	DECLARE_LIBID(LIBID_PrintLayoutHandlersLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_PRINTLAYOUTHANDLERS, "{cd47cfae-0b16-4392-a510-5d693bcd5cf1}")
};

extern class CPrintLayoutHandlersModule _AtlModule;
