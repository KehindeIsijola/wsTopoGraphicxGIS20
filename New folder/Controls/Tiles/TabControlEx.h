#pragma once

#include <string>
#include <any>


namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
			class FixedTabControl : public TabControl
			{
//C# TO C++ CONVERTER NOTE: The following .NET DllImport attribute was converted using the Microsoft-specific __declspec(dllimport):
//[DllImportAttribute("uxtheme.dll")]
			private:
				__declspec(dllimport) static int SetWindowTheme(std::any hWnd, const std::wstring &appname, const std::wstring &idlist);

			protected:
				void OnHandleCreated(EventArgs *e) override;
			};
		}
	}
}
