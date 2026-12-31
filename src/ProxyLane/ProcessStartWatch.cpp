#include "stdafx.h"
#include "ProcessStartWatch.h"
#include <Wbemidl.h>

#pragma comment(lib, "wbemuuid.lib")

namespace
{
template <typename T>
void Release(T*& value)
{
	if (value) value->Release();
	value = NULL;
}

bool SetProxyBlanket(IUnknown* proxy)
{
	return SUCCEEDED(CoSetProxyBlanket(proxy, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL,
		RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE));
}
}

ProcessStartWatch::ProcessStartWatch()
	: m_target(NULL), m_message(0), m_generation(0), m_stopEvent(NULL), m_readyEvent(NULL), m_startResult(E_PENDING)
{
}

ProcessStartWatch::~ProcessStartWatch()
{
	Stop();
}

bool ProcessStartWatch::Start(HWND target, UINT message, WPARAM generation)
{
	Stop();
	if (!target || !message || !generation) return false;
	m_stopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	m_readyEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (!m_stopEvent || !m_readyEvent)
	{
		if (m_stopEvent) CloseHandle(m_stopEvent);
		if (m_readyEvent) CloseHandle(m_readyEvent);
		m_stopEvent = m_readyEvent = NULL;
		return false;
	}
	m_target = target;
	m_message = message;
	m_generation = generation;
	try
	{
		m_thread = std::thread(&ProcessStartWatch::Run, this);
	}
	catch (...)
	{
		Stop();
		SetLastError(ERROR_NOT_ENOUGH_MEMORY);
		return false;
	}
	const DWORD wait = WaitForSingleObject(m_readyEvent, 10000);
	const HRESULT startResult = m_startResult;
	if (wait != WAIT_OBJECT_0 || FAILED(startResult))
	{
		Stop();
		SetLastError(startResult == E_PENDING ? ERROR_TIMEOUT : HRESULT_CODE(startResult));
		return false;
	}
	return true;
}

void ProcessStartWatch::Stop()
{
	if (m_stopEvent) SetEvent(m_stopEvent);
	if (m_thread.joinable()) m_thread.join();
	if (m_stopEvent) CloseHandle(m_stopEvent);
	if (m_readyEvent) CloseHandle(m_readyEvent);
	m_stopEvent = m_readyEvent = NULL;
	m_target = NULL;
	m_message = 0;
	m_generation = 0;
}

void ProcessStartWatch::Run()
{
	const HRESULT initialized = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(initialized))
	{
		m_startResult = initialized;
		SetEvent(m_readyEvent);
		PostMessage(m_target, m_message, m_generation, static_cast<LPARAM>(initialized));
		return;
	}

	IWbemLocator* locator = NULL;
	IWbemServices* services = NULL;
	IEnumWbemClassObject* events = NULL;
	HRESULT result = CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT,
		RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
	if (result == RPC_E_TOO_LATE) result = S_OK;
	if (SUCCEEDED(result)) result = CoCreateInstance(CLSID_WbemLocator, NULL, CLSCTX_INPROC_SERVER,
		IID_IWbemLocator, reinterpret_cast<void**>(&locator));
	BSTR nameSpace = SysAllocString(L"ROOT\\CIMV2");
	BSTR language = SysAllocString(L"WQL");
	BSTR query = SysAllocString(L"SELECT * FROM Win32_ProcessStartTrace");
	if (SUCCEEDED(result) && nameSpace)
		result = locator->ConnectServer(nameSpace, NULL, NULL, NULL, 0, NULL, NULL, &services);
	else if (SUCCEEDED(result)) result = E_OUTOFMEMORY;
	if (SUCCEEDED(result) && !SetProxyBlanket(services)) result = E_ACCESSDENIED;
	if (SUCCEEDED(result) && language && query)
		result = services->ExecNotificationQuery(language, query,
			WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &events);
	else if (SUCCEEDED(result)) result = E_OUTOFMEMORY;
	SysFreeString(nameSpace);
	SysFreeString(language);
	SysFreeString(query);
	if (SUCCEEDED(result) && !SetProxyBlanket(events)) result = E_ACCESSDENIED;
	m_startResult = result;
	SetEvent(m_readyEvent);
	if (FAILED(result))
	{
		PostMessage(m_target, m_message, m_generation, static_cast<LPARAM>(result));
	}
	else
	{
		while (WaitForSingleObject(m_stopEvent, 0) == WAIT_TIMEOUT)
		{
			IWbemClassObject* event = NULL;
			ULONG returned = 0;
			const HRESULT next = events->NextEvent(500, 1, &event, &returned);
			if (SUCCEEDED(next) && returned == 1 && event)
			{
				VARIANT processId;
				VariantInit(&processId);
				if (SUCCEEDED(event->Get(L"ProcessID", 0, &processId, NULL, NULL)))
				{
					const LONG value = processId.vt == VT_I4 ? processId.lVal :
						processId.vt == VT_UI4 ? static_cast<LONG>(processId.ulVal) : 0;
					if (value > 0) PostMessage(m_target, m_message, m_generation, static_cast<LPARAM>(value));
				}
				VariantClear(&processId);
				event->Release();
			}
			else if (FAILED(next) && next != WBEM_E_TIMED_OUT)
			{
				PostMessage(m_target, m_message, m_generation, static_cast<LPARAM>(next));
				break;
			}
		}
	}

	Release(events);
	Release(services);
	Release(locator);
	CoUninitialize();
}
