#pragma once

#include <windows.h>
#include <thread>

class ProcessStartWatch
{
public:
	ProcessStartWatch();
	~ProcessStartWatch();
	bool Start(HWND target, UINT message, WPARAM generation);
	void Stop();

private:
	void Run();

	HWND m_target;
	UINT m_message;
	WPARAM m_generation;
	HANDLE m_stopEvent;
	HANDLE m_readyEvent;
	HRESULT m_startResult;
	std::thread m_thread;
};
