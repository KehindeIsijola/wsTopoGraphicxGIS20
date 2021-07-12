#include "frmMain.h"

namespace EPSG_Reference
{
	using namespace MapWindow::Controls::Projections;

	bool MessageHelper::bringAppToFront(int hWnd)
	{
		return SetForegroundWindow(hWnd);
	}

	int MessageHelper::sendWindowsStringMessage(int hWnd, int wParam, const std::wstring &msg)
	{
		int result = 0;

		if (hWnd > 0)
		{
			std::vector<unsigned char> sarr = System::Text::Encoding::Default->GetBytes(msg);
			int len = sarr.size();
			COPYDATASTRUCT cds;
			cds.dwData = static_cast<std::any>(800);
			cds.lpData = msg;
			cds.cbData = len + 1;
			result = SendMessage(hWnd, WM_COPYDATA, wParam, cds);
		}

		return result;
	}

	int MessageHelper::sendWindowsMessage(int hWnd, int Msg, int wParam, int lParam)
	{
		int result = 0;

		if (hWnd > 0)
		{
			result = SendMessage(hWnd, Msg, wParam, lParam);
		}

		return result;
	}

	int MessageHelper::getWindowId(const std::wstring &className, const std::wstring &windowName)
	{
		return FindWindow(className, windowName);
	}
}
