// dllmain.h : Declaration of module class.

class CLb3AutoSvrModule : public ATL::CAtlDllModuleT< CLb3AutoSvrModule >
{
public :
	DECLARE_LIBID(LIBID_Lb3AutoSvrLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_LB3AUTOSVR, "{c502e2dc-fec7-43e7-a40f-c31b7b13ac76}")
};

extern class CLb3AutoSvrModule _AtlModule;
