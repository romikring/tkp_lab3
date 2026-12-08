#include <windows.h>
#include <stdio.h>

int main()
{
    HRESULT hr = OleInitialize(NULL);
    if (FAILED(hr)) {
        printf("Failed to initialize. Code 0x%08X\n", hr);
        return 1;
    }

    CLSID clsid = { 0x8E27C92B, 0x1264, 0x101C,{ 0x8A, 0x2F, 0x04, 0x02, 0x24, 0x00, 0x9C, 0x02 } };
    IDispatch* pIDispatch = NULL;
    hr = ::CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER, IID_IDispatch, (void**)&pIDispatch);
    if (FAILED(hr)) {
        printf("Create instance failed. Code 0x%08X\n", hr);
        OleUninitialize();
        return 1;
    }

    printf("Calendar - Task 6.\n");

    DISPID dispidYear, dispidMonth;
    OLECHAR* nameYear = (OLECHAR*)L"Year";
    OLECHAR* nameMonth = (OLECHAR*)L"Month";

    hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameYear, 1, GetUserDefaultLCID(), &dispidYear);
    if (FAILED(hr)) {
        printf("GetIDsOfNames(Year) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    hr = pIDispatch->GetIDsOfNames(IID_NULL, &nameMonth, 1, GetUserDefaultLCID(), &dispidMonth);
    if (FAILED(hr)) {
        printf("GetIDsOfNames(Month) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    DISPPARAMS paramGet = {0};
    VARIANTARG varYear, varMonth;
    ::VariantInit(&varYear);
    ::VariantInit(&varMonth);

    hr = pIDispatch->Invoke(dispidYear, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYGET, &paramGet, &varYear, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke get Year failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    hr = pIDispatch->Invoke(dispidMonth, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYGET, &paramGet, &varMonth, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke get Month failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    short year = varYear.iVal;
    short month = varMonth.iVal;

    printf("Get Year and Month: %d.%d\n", year, month);
    printf("Change date to 2011.11\n");

    DISPID dispPropPut = DISPID_PROPERTYPUT;

    VARIANTARG vargsYear;
    ::VariantInit(&vargsYear);
    vargsYear.vt = VT_I2;
    vargsYear.iVal = 2011;

    DISPPARAMS paramPutYear;
    paramPutYear.cArgs = 1;
    paramPutYear.rgvarg = &vargsYear;
    paramPutYear.cNamedArgs = 1;
    paramPutYear.rgdispidNamedArgs = &dispPropPut;

    hr = pIDispatch->Invoke(dispidYear, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYPUT, &paramPutYear, NULL, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke put Year failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    VARIANTARG vargsMonth;
    ::VariantInit(&vargsMonth);
    vargsMonth.vt = VT_I2;
    vargsMonth.iVal = 11;

    DISPPARAMS paramPutMonth;
    paramPutMonth.cArgs = 1;
    paramPutMonth.rgvarg = &vargsMonth;
    paramPutMonth.cNamedArgs = 1;
    paramPutMonth.rgdispidNamedArgs = &dispPropPut;

    hr = pIDispatch->Invoke(dispidMonth, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYPUT, &paramPutMonth, NULL, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke put Month failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    ::VariantClear(&varYear);
    ::VariantClear(&varMonth);
    ::VariantInit(&varYear);
    ::VariantInit(&varMonth);

    hr = pIDispatch->Invoke(dispidYear, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYGET, &paramGet, &varYear, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke get Year (after put) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    hr = pIDispatch->Invoke(dispidMonth, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYGET, &paramGet, &varMonth, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke get Month (after put) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    printf("Get Year and Month after date was changed: %d.%d\n", varYear.iVal, varMonth.iVal);

    vargsYear.iVal = year;
    vargsMonth.iVal = month;

    hr = pIDispatch->Invoke(dispidYear, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYPUT, &paramPutYear, NULL, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke put Year (restore) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    hr = pIDispatch->Invoke(dispidMonth, IID_NULL, GetUserDefaultLCID(),
        DISPATCH_PROPERTYPUT, &paramPutMonth, NULL, NULL, NULL);
    if (FAILED(hr)) {
        printf("Invoke put Month (restore) failed. Code 0x%08X\n", hr);
        pIDispatch->Release();
        OleUninitialize();
        return 1;
    }

    ::VariantClear(&varYear);
    ::VariantClear(&varMonth);
    ::VariantClear(&vargsYear);
    ::VariantClear(&vargsMonth);

    pIDispatch->Release();
    OleUninitialize();

    return 0;
}
