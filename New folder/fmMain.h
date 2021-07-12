#include <string>
#include <vector>
#include <any>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace EPSG_Reference { class COPYDATASTRUCT; }

// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

// additional operations not intended for end users will be avialable
//#define UTILITIES

namespace EPSG_Reference
{
	using namespace MapWindow::Controls::Projections;

	class frmMain : public System::Windows::Forms::Form
	{
//		#region Local variables



	private:
		static const std::wstring BTN_ZOOM_IN;
		static const std::wstring BTN_ZOOM_OUT;
		static const std::wstring BTN_ZOOM_PAN;
		static const std::wstring BTN_SELECT;
		static const std::wstring BTN_CLEAR;
//		#endregion


//		#region public variables
	public:
		int epsgCode = 0;
//		#endregion

//		#region Initialization
		/// <summary>
		/// Creates as new instance of frmMain class
		/// </summary>
		frmMain();

		/// <summary>
		/// Checks the necessary files and initializes app
		/// </summary>
	private:
		bool Initialize();
//		#endregion

//		#region Toolbar
		/// <summary>
		/// Handling item clicked event of toolstrip
		/// </summary>
		void toolStrip1_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e);
//		#endregion

		/// <summary>
		/// Updates status bar with information about the number of selected CS
		/// </summary>
		void UpdateStatusBar(int gcsCount, int pcsCount);

//		#region Map Events
		/// <summary>
		/// Chooses extents to show in tree view
		/// </summary>
		void axMap1_SelectBoxFinal(std::any sender, AxMapWinGIS::_DMapEvents_SelectBoxFinalEvent *e);

		/// <summary>
		/// Shows cursor position in projected coordinates
		/// </summary>
		void axMap1_MouseMoveEvent(std::any sender, AxMapWinGIS::_DMapEvents_MouseMoveEvent *e);
//		#endregion

//		#region TreeView Events
		/// <summary>
		/// Showing selection coordinate system
		/// </summary>
		/// <param name="cs"></param>
		void projectionTreeView1_CoordinateSystemSelected(Territory *cs);


//		#endregion

//		#region Utilities
		/// <summary>
		/// Fills country by field table in EPSG database
		/// </summary>
		/// <param name="sender"></param>
		/// <param name="e"></param>
		void btnFillCountryByArea_Click(std::any sender, EventArgs *e);
//		#endregion

		void btnOk_Click(std::any sender, EventArgs *e);

		void btnCancel_Click(std::any sender, EventArgs *e);

	};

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

//stringhelper.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some string methods, including
//	conversions to or from strings.
//----------------------------------------------------------------------------------------
#include <string>
#include <sstream>
#include <vector>
#include <exception>

class StringHelper
{
public:
	static std::wstring toLower(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::tolower);
		return source;
	}

	static std::wstring toUpper(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::toupper);
		return source;
	}

	static std::wstring trimStart(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(0, source.find_first_not_of(trimChars));
	}

	static std::wstring trimEnd(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(source.find_last_not_of(trimChars) + 1);
	}

	static std::wstring trim(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return trimStart(trimEnd(source, trimChars), trimChars);
	}

	static std::wstring replace(std::wstring source, const std::wstring &find, const std::wstring &replace)
	{
		size_t pos = 0;
		while ((pos = source.find(find, pos)) != std::string::npos)
		{
			source.replace(pos, find.length(), replace);
			pos += replace.length();
		}
		return source;
	}

	static bool startsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(0, value.length(), value) == 0;
	}

	static bool endsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(source.length() - value.length(), value.length(), value) == 0;
	}

	static std::vector<std::wstring> split(const std::wstring &source, wchar_t delimiter)
	{
		std::vector<std::wstring> output;
		std::wistringstream ss(source);
		std::wstring nextItem;

		while (std::getline(ss, nextItem, delimiter))
		{
			output.push_back(nextItem);
		}

		return output;
	}

	template<typename T>
	static std::wstring toString(const T &subject)
	{
		std::wostringstream ss;
		ss << subject;
		return ss.str();
	}

	template<typename T>
	static T fromString(const std::wstring &subject)
	{
		std::wistringstream ss(subject);
		T target;
		ss >> target;
		return target;
	}

	static bool isEmptyOrWhiteSpace(const std::wstring &source)
	{
		if (source.length() == 0)
			return true;
		else
		{
			for (int index = 0; index < source.length(); index++)
			{
				if (!std::isspace(source[index]))
					return false;
			}

			return true;
		}
	}

	template<typename T>
	static std::wstring formatSimple(const std::wstring &input, T arg0)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2, typename T3>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1, T3 arg2)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else if (index == L"2")
						ss << arg2;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}
};

//tangible_filesystem.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some static .NET file and folder method calls
//	with std::filesystem method calls.
//----------------------------------------------------------------------------------------
#include <string>
#include <filesystem>

class FileSystem
{
public:
	static void createDirectory(const std::wstring &path)
	{
		std::filesystem::create_directory(pathFromString(path));
	}

	static bool fileExists(const std::wstring &path)
	{
		return std::filesystem::is_regular_file(pathFromString(path));
	}

	static bool directoryExists(const std::wstring &path)
	{
		return std::filesystem::is_directory(pathFromString(path));
	}

	static std::wstring combine(const std::wstring &path1, const std::wstring &path2)
	{
		return (pathFromString(path1) / pathFromString(path2)).generic_wstring();
	}

	static bool isPathRooted(const std::wstring &path)
	{
		return pathFromString(path).has_root_path();
	}

	static std::wstring getFullPath(const std::wstring &path)
	{
		return std::filesystem::absolute(pathFromString(path)).generic_wstring();
	}

	static std::wstring getFileName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).filename().generic_wstring();
	}

	static std::wstring getDirectoryName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).parent_path().generic_wstring();
	}

	static std::wstring getCurrentDirectory()
	{
		return std::filesystem::current_path().generic_wstring();
	}

	static void copyFile(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::copy_file(pathFromString(path1), pathFromString(path2));
	}

	static void renamePath(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::rename(pathFromString(path1), pathFromString(path2));
	}

	static wchar_t preferredSeparator()
	{
		return std::filesystem::path::preferred_separator;
	}

private:
	static std::filesystem::path pathFromString(const std::wstring &path)
	{
		return std::filesystem::path(&path[0]);
	}
};