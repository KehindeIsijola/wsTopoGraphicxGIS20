#pragma once

#include <string>
#include <vector>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace EPSG_Reference { class COPYDATASTRUCT; }

// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

// additional operations not intended for end users will be avialable
//#define UTILITIES

namespace EPSG_Reference
{
	using namespace MapWindow::Controls::Projections;


	class MessageHelper
	{
//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll")]
	private:
		__declspec(dllimport) static int RegisterWindowMessage(const std::wstring &lpString);

//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "FindWindow")]
	public:
		__declspec(dllimport) static int FindWindow(const std::wstring &lpClassName, const std::wstring &lpWindowName);

		//For use with WM_COPYDATA and COPYDATASTRUCT
//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "SendMessage")]
		__declspec(dllimport) static int SendMessage(int hWnd, int Msg, int wParam, COPYDATASTRUCT &lParam);

		//For use with WM_COPYDATA and COPYDATASTRUCT
//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "PostMessage")]
		__declspec(dllimport) static int PostMessage(int hWnd, int Msg, int wParam, COPYDATASTRUCT &lParam);

//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "SendMessage")]
		__declspec(dllimport) static int SendMessage(int hWnd, int Msg, int wParam, int lParam);

//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "PostMessage")]
		__declspec(dllimport) static int PostMessage(int hWnd, int Msg, int wParam, int lParam);

//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImport("User32.dll", EntryPoint = "SetForegroundWindow")]
		__declspec(dllimport) static bool SetForegroundWindow(int hWnd);

		static constexpr int WM_USER = 0x400;
		static constexpr int WM_COPYDATA = 0x4A;

		//Used for WM_COPYDATA for string messages
	public:
		class COPYDATASTRUCT
		{
		public:
			std::any dwData;
			int cbData = 0;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.LPStr)] public string lpData;
			std::wstring lpData;
		};

	public:
		bool bringAppToFront(int hWnd);

		static int sendWindowsStringMessage(int hWnd, int wParam, const std::wstring &msg);

		int sendWindowsMessage(int hWnd, int Msg, int wParam, int lParam);

	int getWindowId(const std::wstring &className, const std::wstring &windowName);
	};
}
