// MyMath.h : Declaration of the CMyMath

#pragma once
#include "resource.h"       // main symbols


#include "Lb3AutoSvr_i.h"



#if defined(_WIN32_WCE) && !defined(_CE_DCOM) && !defined(_CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA)
#error "Single-threaded COM objects are not properly supported on Windows CE platform, such as the Windows Mobile platforms that do not include full DCOM support. Define _CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA to force ATL to support creating single-thread COM object's and allow use of it's single-threaded COM object implementations. The threading model in your rgs file was set to 'Free' as that is the only threading model supported in non DCOM Windows CE platforms."
#endif

using namespace ATL;


// CMyMath

class ATL_NO_VTABLE CMyMath :
	public CComObjectRootEx<CComSingleThreadModel>,
	public CComCoClass<CMyMath, &CLSID_MyMath>,
	public ISupportErrorInfo,
	public IDispatchImpl<IMyMath, &IID_IMyMath, &LIBID_Lb3AutoSvrLib, /*wMajor =*/ 1, /*wMinor =*/ 0>,
	public IDispatchImpl<IVer, &IID_IVer, &LIBID_Lb3AutoSvrLib, /*wMajor =*/ 1, /*wMinor =*/ 0>
{
private:
	LONG Par1Val;
public:
	CMyMath(): Par1Val(1)
	{
	}

DECLARE_REGISTRY_RESOURCEID(106)


BEGIN_COM_MAP(CMyMath)
	COM_INTERFACE_ENTRY(IMyMath)
	COM_INTERFACE_ENTRY(IVer)
	COM_INTERFACE_ENTRY2(IDispatch, IMyMath)
	COM_INTERFACE_ENTRY(ISupportErrorInfo)
END_COM_MAP()

// ISupportsErrorInfo
	STDMETHOD(InterfaceSupportsErrorInfo)(REFIID riid);


	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		return S_OK;
	}

	void FinalRelease()
	{
	}

public:
	STDMETHOD(Add)(LONG x, LONG y, LONG* z);
	STDMETHOD(Sub)(LONG x, LONG y, LONG* z);
	STDMETHOD(Mul)(LONG x, LONG y, LONG* z);
	STDMETHOD(get_Param1)(LONG* pVal);
	STDMETHOD(put_Param1)(LONG newVal);
	STDMETHOD(Fun61)(int a, int b, FLOAT* result);
	STDMETHOD(Fun62)(int x, int y, int z, FLOAT* square);
	STDMETHOD(Fun63)(DOUBLE in, DOUBLE* out);

	STDMETHOD(GetAuthor)(const BSTR name, BSTR *msg);
};

OBJECT_ENTRY_AUTO(__uuidof(MyMath), CMyMath)
