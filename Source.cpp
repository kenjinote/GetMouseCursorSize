#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include <windows.h>

TCHAR szClassName[] = TEXT("Window");

int GetCursorSizeMultiplier()
{
	HKEY hKey;
	if (RegOpenKeyExW(HKEY_CURRENT_USER,
		L"Software\\Microsoft\\Accessibility",
		0, KEY_READ, &hKey) != ERROR_SUCCESS)
		return 1;

	DWORD size = 1;
	DWORD dataSize = sizeof(DWORD);
	RegQueryValueExW(hKey, L"CursorSize", nullptr, nullptr, (LPBYTE)&size, &dataSize);
	RegCloseKey(hKey);

	return static_cast<int>(size); // 1=等倍
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static HWND hEdit;
	switch (msg)
	{
	case WM_CREATE:
		hEdit = CreateWindowEx(WS_EX_CLIENTEDGE, TEXT("EDIT"), 0, WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_AUTOHSCROLL | ES_AUTOVSCROLL, 0, 0, 0, 0, hWnd, 0, ((LPCREATESTRUCT)lParam)->hInstance, 0);
		SetTimer(hWnd, 1000, 1000, 0);
		break;
	case WM_SIZE:
		MoveWindow(hEdit, 0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
		break;
	case WM_TIMER:
		{
			SetWindowText(hEdit, 0);

			TCHAR szText[1024];

			int cursorWidth = GetSystemMetrics(SM_CXCURSOR);
			int cursorHeight = GetSystemMetrics(SM_CYCURSOR);

			wsprintf(szText, TEXT("GetSystemMetrics(SM_CXCURSOR): %d\r\n"), cursorWidth);
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
			wsprintf(szText, TEXT("GetSystemMetrics(SM_CYCURSOR): %d\r\n"), cursorHeight);
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);

			POINT pt = { 0, 0 };
			HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

			UINT dpiX = 96, dpiY = 96;
			typedef HRESULT(WINAPI* GetDpiForMonitor_t)(HMONITOR, int, UINT*, UINT*);
			static GetDpiForMonitor_t pGetDpiForMonitor =
				(GetDpiForMonitor_t)GetProcAddress(LoadLibraryW(L"Shcore.dll"), "GetDpiForMonitor");

			if (pGetDpiForMonitor)
				pGetDpiForMonitor(hMon, 0 /*MDT_EFFECTIVE_DPI*/, &dpiX, &dpiY);

			float scaleX = dpiX / 96.0f;
			float scaleY = dpiY / 96.0f;

			int scaledWidth = static_cast<int>(cursorWidth * scaleX);
			int scaledHeight = static_cast<int>(cursorHeight * scaleY);

			wsprintf(szText, TEXT("scaledWidth: %d\r\n"), scaledWidth);
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
			wsprintf(szText, TEXT("scaledHeight: %d\r\n"), scaledHeight);
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);

			{
				POINT pt = { 0, 0 };
				HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

				UINT dpiX = 96, dpiY = 96;
				typedef HRESULT(WINAPI* GetDpiForMonitor_t)(HMONITOR, int, UINT*, UINT*);
				static GetDpiForMonitor_t pGetDpiForMonitor =
					(GetDpiForMonitor_t)GetProcAddress(LoadLibraryW(L"Shcore.dll"), "GetDpiForMonitor");

				if (pGetDpiForMonitor)
					pGetDpiForMonitor(hMon, 0 /*MDT_EFFECTIVE_DPI*/, &dpiX, &dpiY);

				float scaleX = dpiX / 96.0f;
				float scaleY = dpiY / 96.0f;

				int scaledWidth = static_cast<int>(cursorWidth * scaleX);
				int scaledHeight = static_cast<int>(cursorHeight * scaleY);

				wsprintf(szText, TEXT("scaledWidth(DPI): %d\r\n"), scaledWidth);
				SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
				wsprintf(szText, TEXT("scaledHeight(DPI): %d\r\n"), scaledHeight);
				SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
			}

			wsprintf(szText, TEXT("scaledWidth(Reg): %d\r\n"), cursorWidth * GetCursorSizeMultiplier());
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
			wsprintf(szText, TEXT("scaledHeight(Reg): %d\r\n"), cursorHeight * GetCursorSizeMultiplier());
			SendMessage(hEdit, EM_REPLACESEL, 0, (LPARAM)szText);
		}
		break;
	case WM_DESTROY:
		KillTimer(hWnd, 1000);
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}
	return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPreInst, LPSTR pCmdLine, int nCmdShow)
{
	MSG msg;
	WNDCLASS wndclass = {
		CS_HREDRAW | CS_VREDRAW,
		WndProc,
		0,
		0,
		hInstance,
		0,
		LoadCursor(0,IDC_ARROW),
		(HBRUSH)(COLOR_WINDOW + 1),
		0,
		szClassName
	};
	RegisterClass(&wndclass);
	HWND hWnd = CreateWindow(
		szClassName,
		TEXT("Window"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
		CW_USEDEFAULT,
		0,
		CW_USEDEFAULT,
		0,
		0,
		0,
		hInstance,
		0
	);
	ShowWindow(hWnd, SW_SHOWDEFAULT);
	UpdateWindow(hWnd);
	while (GetMessage(&msg, 0, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return (int)msg.wParam;
}
