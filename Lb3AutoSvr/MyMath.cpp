// MyMath.cpp : Implementation of CMyMath

#include "pch.h"
#include "MyMath.h"


// CMyMath

STDMETHODIMP CMyMath::InterfaceSupportsErrorInfo(REFIID riid)
{
	static const IID* const arr[] = 
	{
		&IID_IMyMath
	};

	for (int i=0; i < sizeof(arr) / sizeof(arr[0]); i++)
	{
		if (InlineIsEqualGUID(*arr[i],riid))
			return S_OK;
	}
	return S_FALSE;
}

STDMETHODIMP CMyMath::Add(LONG x, LONG y, LONG* z)
{
	*z = x + y;

	return S_OK;
}

STDMETHODIMP CMyMath::Sub(LONG x, LONG y, LONG* z)
{
	*z = x - y;

	return S_OK;
}

STDMETHODIMP CMyMath::Mul(LONG x, LONG y, LONG* z)
{
	*z = x * y;

	return S_OK;
}

STDMETHODIMP CMyMath::get_Param1(LONG* pVal)
{
	*pVal = Par1Val;

	return S_OK;
}

STDMETHODIMP CMyMath::put_Param1(LONG newVal)
{
	if (newVal < 0) {
		return Error("Param 1 must be positive");
	}
	else if (newVal > 40) {
		return Error("Param 1 must be less 40");
	}

	Par1Val = newVal;

	return S_OK;
}

STDMETHODIMP CMyMath::GetAuthor(const BSTR name, BSTR* msg)
{
	CComBSTR messageBSTR("Welcome, ");
	if (FAILED(messageBSTR.Append(name))) {
		return S_FALSE;
	}
	*msg = messageBSTR.Detach();

	return S_OK;
}

STDMETHODIMP CMyMath::Fun61(int a, int b, FLOAT* result)
{
	*result = static_cast<float>(a + b);

	return S_OK;
}

STDMETHODIMP CMyMath::Fun62(int x, int y, int z, FLOAT* square)
{
	if (x + y <= z || x + z <= y || y + z <= x) {
		return Error("Должно выполняться математическое сравнение сторон для треугольника");
	}

	double p = (x + y + z) / 2.0;
	*square = static_cast<float>(sqrt(p * (p - x) * (p - y) * (p - z)));

	return S_OK;
}

STDMETHODIMP CMyMath::Fun63(DOUBLE in, DOUBLE* out)
{
	*out = pow(in, 5);

	return S_OK;
}
