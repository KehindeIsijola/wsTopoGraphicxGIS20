#include "TabControlEx.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

			void FixedTabControl::OnHandleCreated(EventArgs *e)
			{
				SetWindowTheme(this->getHandle(), L"", L"");
				TabControl::OnHandleCreated(e);
			}
		}
	}
}
