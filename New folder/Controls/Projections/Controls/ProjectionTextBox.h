#pragma once

#include <string>
#include <vector>
#include "stringhelper.h"

// ----------------------------------------------------------------------------
// MapWindow.Controls.Projections: store controls to work with EPSG projections
// database
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			/// <summary>
			/// Rich text box enhanced with method of formatting OGC WKT projection string
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [ToolboxBitmap(typeof(RichTextBox))] public class ProjectionTextBox : RichTextBox
			class ProjectionTextBox : public RichTextBox
			{
				/// <summary>
				/// Constructor. Setting desired font
				/// </summary>
			public:
				ProjectionTextBox();

				/// <summary>
				/// Shows nicely formatted projection string
				/// </summary>
				void ShowProjection(const std::wstring &projection);

				/// <summary>
				/// Formats OGC WKT string in the textbox. It is assumed that the whole text in the text box is projection string
				/// </summary>
			private:
				void FormatProjection();

				/// <summary>
				/// Formats OGC WKT string in the textbox. Position where projection string located can be specified.
				/// </summary>
				void FormatProjection(int start, int end);

				/// <summary>
				/// A structure for FormatWkt function
				/// </summary>
			public:
				class Break
				{
				public:
					int Position = 0;
					int Level = 0;

					Break(int position, int level);

					Break() = default;
				};

				/// <summary>
				/// Formats WKT string so as each new parameter start with the new line with appropriate indent
				/// </summary>
				/// <param name="s">Unformatted WKT string without newline characters</param>
			private:
				std::wstring FormatWkt(const std::wstring &s);
			};
		}
	}
}
