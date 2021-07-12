#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/21/2009 11:04:37 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// ClipArgs
		/// </summary>
		public ref class ClipArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			List<Rectangle^> ^_clipRegions;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ClipArgs
			/// </summary>
		public:
			ClipArgs(List<Rectangle^> ^clipRectangles);
			/// <summary>
			/// Creates a ClipArg from a single rectangle instead of a list of rectangles
			/// </summary>
			/// <param name="clipRectangle">The clip rectangle</param>
			ClipArgs(Rectangle ^clipRectangle);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the ClipRectangle for this event.
			/// </summary>
			property List<Rectangle^> ^ClipRectangles
			{
				List<Rectangle^> ^get();
			protected:
				void set(List<Rectangle^> ^value);
			}

			#pragma endregion



		};
	}
}
