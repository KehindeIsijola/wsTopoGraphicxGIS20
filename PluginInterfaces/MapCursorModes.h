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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 3:55:28 PM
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
	namespace PluginInterfaces
	{


		/// <summary>
		/// MapCursorModes
		/// </summary>
		/// <item>AppStarting</item>
		/// <item>Arrow</item>
		/// <item>Cross</item>
		/// <item>Help</item>
		/// <item>IBeam</item>
		/// <item>MapDefault</item>
		/// <item>No</item>
		/// <item>SizeAll</item>
		/// <item>SizeNESW</item>
		/// <item>SizeNS</item>
		/// <item>SizeNWSE</item>
		/// <item>SizeWE</item>
		/// <item>UpArrow</item>
		/// <item>UserDefined</item>
		/// <item>Wait</item>
		public enum class MapCursorModes
		{
			/// <summary>
			/// App starting icon
			/// </summary>
			AppStarting,
			/// <summary>
			/// typical white arrow with black border
			/// </summary>
			Arrow,
			/// <summary>
			/// A right angle cross
			/// </summary>
			Cross,
			/// <summary>
			/// Question mark
			/// </summary>
			Help,
			/// <summary>
			/// An IBeam like for editing text
			/// </summary>
			IBeam,
			/// <summary>
			/// An arrow
			/// </summary>
			MapDefault,
			/// <summary>
			/// A circle with a diagonal line
			/// </summary>
			No,
			/// <summary>
			/// Arrows pointing north, south, east and west
			/// </summary>
			SizeAll,
			/// <summary>
			/// A diagonal line with arrows pointing northeast and southwest
			/// </summary>
			SizeNESW,
			/// <summary>
			/// A vertical line with arrows up and down
			/// </summary>
			SizeNS,
			/// <summary>
			/// A diagonal line with arrows pointing northwest and southeast
			/// </summary>
			SizeNWSE,
			/// <summary>
			/// A horizontal line with arrows pointing west and east
			/// </summary>
			SizeWE,
			/// <summary>
			/// An up pointed arrow
			/// </summary>
			UpArrow,
			/// <summary>
			/// Use a custom icon
			/// </summary>
			UserDefined,
			/// <summary>
			/// Windows wait cursor (varies from system to system)
			/// </summary>
			Wait




		};
	}
}
