#pragma once

#include <string>

namespace MapWindow
{
	namespace Controls
	{

		class Globals final
		{
			/// <summary>
			/// Resizes columns by both header and content
			/// Probably it's possible to do without additional codeing, but I haven't found how
			/// </summary>
		public:
			static void AutoResizeColumns(ListView *listView1);

			/// <summary>
			/// Shows message box with exclamation icon
			/// </summary>
			static void MessageBoxExlamation(const std::wstring &message, const std::wstring &caption);

			/// <summary>
			/// Shows message box with exclamation icon
			/// </summary>
			static void MessageBoxInformation(const std::wstring &message, const std::wstring &caption);
		};
	}
}
