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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/6/2008 11:17:32 AM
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
	namespace Components
	{


		/// <summary>
		/// DefaultTools
		/// </summary>
		public enum class ToolModes
		{
			/// <summary>
			/// Mousewheel still zooms the map, but left clicking brings items into the view.
			/// </summary>
			Info,
			/// <summary>
			/// Zooms into the map with the left mouse button and zooms out with the right mouse button. 
			/// </summary>
			Zoom,
			/// <summary>
			/// Pans the map with the left mouse button, context with the right and zooms with the mouse wheel
			/// </summary>
			Pan,
			/// <summary>
			/// Selects shapes with the left mouse button, context with the right and zooms with the mouse wheel
			/// </summary>
			Select,
			/// <summary>
			/// Left button selects, moves or edits, right produces a context menu
			/// </summary>
			Label,
			/// <summary>
			/// Disables all the tools
			/// </summary>
			None,

		};
	}
}
