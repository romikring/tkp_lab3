#include <windows.h>
#include <stdio.h>

int main()
{
	DWORD clsctx;
	clsctx = CLSCTX_INPROC_SERVER;
	
	HRESULT hr = OleInitialize(NULL);
	if (FAILED(hr)) {
		printf("Failed to initialize. Code 0x%08X \n", hr);
		return 1;
	}

	// Get the CLSID for the application.
	wchar_t progid[] = L"Lb3AutoSvr.MyMath.1";
	CLSID clsid;

	hr = ::CLSIDFromProgID(progid, &clsid);
	if (FAILED(hr)) {
		printf("Failed to get CLSID.Code 0x%08X \n", hr);
		OleUninitialize();
		return 1;
	}

	// Create the component.
	IDispatch *pIDispatch = NULL;
	hr = ::CoCreateInstance(clsid, NULL, clsctx, IID_IDispatch, (void**)&pIDispatch);
	if (FAILED(hr)) {
		printf("Create instance failed.Code 0x%08X \n", hr);
		OleUninitialize();
		return 1;
	}

	printf("CoCreateInstance succeeded.\n");
	// First we need to get the IDs for the function names.
	printf("Get DispID for function \"Add\".\n");
	DISPID dispid;
	OLECHAR* name = (OLECHAR*)L"Add";//*

	hr = pIDispatch->GetIDsOfNames(IID_NULL, &name, 1, GetUserDefaultLCID(), &dispid);
	if (FAILED(hr)) {
		printf("Query GetIDsOfNames failed.Code %08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	// Build up the parameters for the invoke call.
	// Allocate and initialize a VARIANT argument.
	VARIANTARG vargs[2];//*
	::VariantInit(&vargs[0]); // Initialize the VARIANT.//*
	vargs[0].vt = VT_I4;
	// Type of VARIANT data//*
	vargs[0].lVal = 5;
	//Op2 Data for the VARIANT//*
	::VariantInit(&vargs[1]); // Initialize the VARIANT.
	vargs[1].vt = VT_I4;
	// Type of VARIANT data
	vargs[1].lVal = 4;
	//Op1 Data for the VARIANT
   //Аргументы справа на лево!!! (vargs[1], vargs[0])
   // Fill in the DISPPARAMS structure.
	DISPPARAMS param;
	param.cArgs = 2;
	// Number of arguments//*
	param.rgvarg = vargs;
	// Arguments//*
	param.cNamedArgs = 0;
	// Number of named args
	param.rgdispidNamedArgs = NULL; // Named arguments
	VARIANTARG varres;//*
	::VariantInit(&varres); // Initialize the VARIANT.//*
	varres.vt = VT_I4;
	// Type of VARIANT data//*
	varres.lVal = 0;
	// Data for the VARIANT//*
	printf("Invoke the function \"Add\".\n");

	hr = pIDispatch->Invoke(dispid, IID_NULL, GetUserDefaultLCID(), DISPATCH_METHOD, &param, &varres, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	// Display the returned Val.
	if (varres.vt == VT_I4) {
		printf("Returned from component: op1 %d + op2 %d = %d\n", vargs[1].lVal, vargs[0].lVal, varres.lVal);
	}

	::VariantClear(&varres);
	::VariantClear(&vargs[1]);
	::VariantClear(&vargs[0]);

	//==========================================
	

	printf("Get DispID for \"Param1\".\n");
	DISPID dispidProp;
	OLECHAR* nameProp = (OLECHAR*)L"Param1";//*
	
	hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameProp, 1, GetUserDefaultLCID(), &dispidProp);
	if (FAILED(hr)) {
		printf("Query GetIDsOfNames Prop failed.Code %08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}
	
	// Build up the parameters for the invoke call.
	// Allocate and initialize a VARIANT argument.
	VARIANTARG vargsProp;
	::VariantInit(&vargsProp); // Initialize the VARIANT.//*
	vargsProp.vt = VT_I4;
	// Type of VARIANT data//*
	vargsProp.lVal = 6;
	// Data for the VARIANT//*
   // Fill in the DISPPARAMS structure.
	DISPID dispPropPut = DISPID_PROPERTYPUT; ///ВНИМАНИЕ !!!!!!
	DISPPARAMS paramProp = {0};
	paramProp.cArgs = 1;
	// Number of arguments//*
	paramProp.rgvarg = &vargsProp;
	// Arguments//*
	paramProp.cNamedArgs = 1;
	// Number of named args //ВНИМАНИЕ
	paramProp.rgdispidNamedArgs = &dispPropPut; // Named arguments ///ВНИМАНИЕ

	printf("Invoke the Prop put\"Param1\".\n");
	
	hr = pIDispatch->Invoke(dispidProp, IID_NULL, GetUserDefaultLCID(), DISPATCH_PROPERTYPUT, &paramProp, NULL, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call Prop Put failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}
	////=====Значение свойства установлено =========================
	////=== Чтение свойства ========================================
	// Build up the parameters for the invoke call.
	// Fill in the DISPPARAMS structure.
	paramProp.cArgs = 0;
	// Number of arguments//*
	paramProp.rgvarg = NULL;
	// Arguments//*
	paramProp.cNamedArgs = 0;
	// Number of named args
	paramProp.rgdispidNamedArgs = NULL; // Named arguments
	VARIANTARG varresProp;//*
	::VariantInit(&varresProp); // Initialize the VARIANT.//*
	printf("Invoke the Prop Get\"Param1\".\n");
	
	hr = pIDispatch->Invoke(dispidProp, IID_NULL, GetUserDefaultLCID(), DISPATCH_PROPERTYGET, &paramProp, &varresProp, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call Prop Get failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}
	
	// Display the returned Value.
	if (varresProp.vt == VT_I4) {
		printf("Returned from component: Param1 %d\n", varresProp.lVal);
	}

	::VariantClear(&varresProp);
	::VariantClear(&vargsProp);
	
	//==============Fun61=======================
	
	VARIANTARG vargs61[2];
	::VariantInit(&vargs61[0]);
	vargs61[0].vt = VT_I4;
	vargs61[0].lVal = 100;

	::VariantInit(&vargs61[1]);
	vargs61[1].vt = VT_I4;
	vargs61[1].lVal = 500;

	DISPPARAMS params61 = {0};
	params61.cArgs = 2;
	params61.rgvarg = vargs61;

	VARIANTARG varres61;
	::VariantInit(&varres61);
	varres61.vt = VT_R4;
	varres61.fltVal = 0.0;

	printf("\nInvoke the function \"Fun61\".\n");
	DISPID idFun61 = 0L;
	OLECHAR *nameFun61 = (OLECHAR*)L"Fun61";

	hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameFun61, 1, GetUserDefaultLCID(), &idFun61);
	if (FAILED(hr)) {
		printf("Query GetIDsOfNames failed.Code %08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	hr = pIDispatch->Invoke(idFun61, IID_NULL, GetUserDefaultLCID(), DISPATCH_METHOD, &params61, &varres61, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	if (varres61.vt == VT_R4) {
		printf("Returned from component: Fun61(100, 500) = %.2f\n", varres61.fltVal);
	}

	::VariantClear(&varres61);
	::VariantClear(&vargs61[0]);
	::VariantClear(&vargs61[1]);

	//==========================================

	//==============Fun62=======================
	
	VARIANTARG vargs62[3];
	::VariantInit(&vargs62[0]);
	vargs62[0].vt = VT_I4;
	vargs62[0].lVal = 22;

	::VariantInit(&vargs62[1]);
	vargs62[1].vt = VT_I4;
	vargs62[1].lVal = 27;

	::VariantInit(&vargs62[2]);
	vargs62[2].vt = VT_I4;
	vargs62[2].lVal = 14;

	DISPPARAMS params62 = { 0 };
	params62.cArgs = 3;
	params62.rgvarg = vargs62;

	VARIANTARG varres62;
	::VariantInit(&varres62);
	varres62.vt = VT_R4;
	varres62.fltVal = 0.0;

	printf("\nInvoke the function \"Fun62\".\n");
	DISPID idFun62 = 0L;
	OLECHAR* nameFun62 = (OLECHAR*)L"Fun62";

	hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameFun62, 1, GetUserDefaultLCID(), &idFun62);
	if (FAILED(hr)) {
		printf("Query GetIDsOfNames failed.Code %08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	hr = pIDispatch->Invoke(idFun62, IID_NULL, GetUserDefaultLCID(), DISPATCH_METHOD, &params62, &varres62, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	if (varres62.vt == VT_R4) {
		printf("Returned from component: Fun62(22, 27, 14) = %.2f\n", varres62.fltVal);
	}

	::VariantClear(&varres62);
	::VariantClear(&vargs62[0]);
	::VariantClear(&vargs62[1]);
	::VariantClear(&vargs62[2]);

	//==============Fun63=======================
	
	VARIANTARG vargs63[1];
	::VariantInit(&vargs63[0]);
	vargs63[0].vt = VT_R8;
	vargs63[0].dblVal = 2.35;

	DISPPARAMS params63 = { 0 };
	params63.cArgs = 1;
	params63.rgvarg = vargs63;

	VARIANTARG varres63;
	::VariantInit(&varres63);
	varres63.vt = VT_R8;
	varres63.dblVal = 0.0;

	printf("\nInvoke the function \"Fun63\".\n");
	DISPID idFun63 = 0L;
	OLECHAR* nameFun63 = (OLECHAR*)L"Fun63";

	hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameFun63, 1, GetUserDefaultLCID(), &idFun63);
	if (FAILED(hr)) {
		printf("Query GetIDsOfNames failed.Code %08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	hr = pIDispatch->Invoke(idFun63, IID_NULL, GetUserDefaultLCID(), DISPATCH_METHOD, &params63, &varres63, NULL, NULL);
	if (FAILED(hr)) {
		printf("Invoke call failed.Code 0x%08X\n", hr);
		pIDispatch->Release();
		OleUninitialize();
		return 1;
	}

	if (varres63.vt == VT_R8) {
		printf("Returned from component: Fun63(2.35) = %.4f\n", varres63.dblVal);
	}

	::VariantClear(&varres63);
	::VariantClear(&vargs63[0]);

	// Release the dispatch interface.
	pIDispatch->Release();
	
	////////////////////////////////////////////////////
	// Uninitialize the OLE library.
	OleUninitialize();
	return 0;
}