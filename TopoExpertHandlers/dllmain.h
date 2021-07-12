// dllmain.h : Declaration of module class.

class CTopoExpertHandlersModule : public ATL::CAtlDllModuleT< CTopoExpertHandlersModule >
{
public :
	DECLARE_LIBID(LIBID_TopoExpertHandlersLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_TOPOEXPERTHANDLERS, "{6E06B8A1-6190-46DD-9FC3-80A5FC63F43D}")
};

extern class CTopoExpertHandlersModule _AtlModule;
